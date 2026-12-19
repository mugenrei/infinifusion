#include "unreal/function_hooks.hpp"

#include "platform/services.hpp"
#include "unreal/object_reflection.hpp"
#include "unreal/property_scalar.hpp"
#include "unreal/reflected_name.hpp"

#include <algorithm>
#include <cstddef>
#include <atomic>
#include <cstring>
#include <exception>
#include <map>
#include <optional>
#include <set>
#include <shared_mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace infinifusion::unreal {
namespace {
using Native = ScriptCallLayout::Native;
using Code = core::ErrorCode;
constexpr std::string_view pre_point = "unreal.function.pre";
constexpr std::string_view post_point = "unreal.function.post";
constexpr std::uint64_t parameter_flag = 0x80, out_flag = 0x100, return_flag = 0x400;
constexpr std::uint32_t native_function_flag = 0x400;

template <class T> T& at(void* base, std::ptrdiff_t offset) noexcept {
    return *reinterpret_cast<T*>(static_cast<std::byte*>(base) + offset);
}

struct OutRecord {
    void* property;
    void* address;
    OutRecord* next;
};

struct Parameter {
    void* property{};
    PropertyMetadata info;
    std::optional<core::FieldType> scalar;
    bool out{}, returned{};
};

struct Hook {
    void* function{};
    ObjectDiscovery::Resolved identity;
    std::string path;
    std::vector<std::string> targets;
    Native original{};
    std::vector<Parameter> parameters;
    std::vector<void*> fields;
    std::size_t parameter_bytes{};
    bool script{};
    std::atomic<bool> wanted{};
    bool frame_failure_logged{}, argument_mismatch_logged{};
    std::atomic<bool> skip_logged{};
};

struct Pending {
    void* function;
    void* stack;
    const std::uint8_t* code;
};
thread_local Pending pending{};
std::atomic<FunctionHooks::Impl*> active{};

void thunk(void* context, void* stack, void* result);
void call_math(void* context, void* stack, void* result);
void script_marker(void* context, void* stack, void* result);
}

struct FunctionHooks::Impl : private ObjectReflection {
    Impl(host::Host& host, ReflectionBindings& bindings, ObjectDiscovery& discovery, ValueOperations& values,
         EngineAllocator& allocator, ManagedValueBridge::Log log)
        : ObjectReflection(bindings, discovery), host_(host), bridge_(bindings, values, allocator, log),
          log_(std::move(log)) {}

    host::Host& host_;
    ManagedValueBridge bridge_;
    ManagedValueBridge::Log log_;
    const ScriptCallLayout* layout_{};
    std::ptrdiff_t function_native_{};
    Native call_math_original_{};
    std::shared_mutex mutex_;
    std::unordered_map<void*, Hook*> by_function_;
    std::vector<std::unique_ptr<Hook>> hooks_;

    std::map<std::string, Hook*, std::less<>> by_path_;
    std::set<std::string, std::less<>> waiting_, rejected_;
    std::uint64_t generation_{~0ull};
    std::chrono::steady_clock::time_point next_retry_{}, next_check_{};

    void log(std::string_view level, const std::string& message) const {
        if (log_)
            log_(level, message);
    }
    Hook* find(void* function) {
        std::shared_lock lock(mutex_);
        const auto found = by_function_.find(function);
        return found == by_function_.end() ? nullptr : found->second;
    }

    class CallFrame;
    bool enable();
    void tick(std::chrono::steady_clock::time_point now);
    Hook* install(const std::string& path, std::chrono::steady_clock::time_point deadline);
    bool retire_unloaded();
    Hook* identify(void* stack);
    void run(Hook&, void* context, void* stack, void* result);
    void run_own_frame(Hook&, void* context, void* stack, void* result, Native original);
    Hook* script_hook(const void* stack) noexcept;
    void run_script(void* context, void* stack, void* result, Native body);
    void run_caller_frame(Hook&, void* context, void* stack, void* result);
    void dispatch(std::string_view point, const Hook& hook, CallFrame& frame);
    void step(void* object, void* stack, void* result) {
        auto& code = at<const std::uint8_t*>(stack, layout_->frame_code);
        const auto opcode = *code++;
        layout_->natives[opcode](object, stack, result);
    }
    bool same_type(void* first, void* second, int depth = 0);
    core::Result<core::Value> read(const Parameter&, void* address, void* owner);
    core::Error write(const Parameter&, void* address, void* owner, const core::Value&, bool apply);
};

class FunctionHooks::Impl::CallFrame final : public host::CallbackFrame {
public:
    CallFrame(Impl& owner, const Hook& hook, void* context)
        : owner_(owner), hook_(hook), context_(context), addresses_(hook.parameters.size()),
          foreign_(hook.parameters.size()) {}
    void bind(std::size_t index, void* address, bool foreign = false) {
        addresses_[index] = address;
        foreign_[index] = foreign;
    }
    void finish() { after_ = true; }

    core::Result<core::Value> get(std::string_view name) const override {
        if (name == "@object") {
            auto path = object_path(owner_.bindings_, context_);
            if (path.empty())
                return core::make_error(Code::ReadFailed, "receiver path unreadable");
            return core::Value::string(std::move(path));
        }
        const auto index = parameter(name);
        if (!index)
            return index.error();
        return owner_.read(hook_.parameters[index.value()], addresses_[index.value()], context_);
    }
    core::Error check(std::string_view name, const core::Value& value) const override {
        const auto index = writable(name);
        if (!index)
            return index.error();
        return owner_.write(hook_.parameters[index.value()], addresses_[index.value()], context_, value, false);
    }
    core::Error set(std::string_view name, const core::Value& value) override {
        const auto index = writable(name);
        if (!index)
            return index.error();
        return owner_.write(hook_.parameters[index.value()], addresses_[index.value()], context_, value, true);
    }

private:
    core::Result<std::size_t> parameter(std::string_view name) const {
        for (std::size_t i = 0; i < hook_.parameters.size(); ++i) {
            const auto& parameter = hook_.parameters[i];
            if (name.empty() ? !parameter.returned : !reflected_name_equal(parameter.info.name, name))
                continue;
            if (parameter.returned && !after_)
                return core::make_error(Code::NotReady, "the return value exists only after the call");
            if (!addresses_[i])
                return core::make_error(Code::NotFound, "this call did not pass " +
                                                            (name.empty() ? std::string("a result") : parameter.info.name));
            if (foreign_[i])
                return core::make_error(Code::TypeMismatch, parameter.info.name +
                                                                " was passed with another type than declared "
                                                                "(a wildcard function); it is not readable here");
            return i;
        }
        return core::make_error(Code::NotFound, name.empty() ? "the function returns nothing"
                                                             : "no parameter " + std::string(name));
    }
    core::Result<std::size_t> writable(std::string_view name) const {
        if (name == "@object")
            return core::make_error(Code::InvalidArgument, "@object is read-only");
        const auto index = parameter(name);
        if (index && after_ && !hook_.parameters[index.value()].out)
            return core::make_error(Code::InvalidArgument,
                                    "an input parameter can be changed only before the call");
        return index;
    }

    Impl& owner_;
    const Hook& hook_;
    void* context_;
    std::vector<void*> addresses_;
    std::vector<bool> foreign_;
    bool after_{};
};

namespace {
void thunk(void* context, void* stack, void* result) {
    auto* self = active.load(std::memory_order_acquire);
    auto* hook = self ? self->identify(stack) : nullptr;
    if (!hook) {

        if (self)
            self->log("ERROR", "FATAL: a hooked UFunction was entered by a path that does not name it");
        std::terminate();
    }
    self->run(*hook, context, stack, result);
}

void call_math(void* context, void* stack, void* result) {
    auto* self = active.load(std::memory_order_acquire);
    const auto& layout = *self->layout_;
    const auto* code = at<const std::uint8_t*>(stack, layout.frame_code);
    void* function{};
    std::memcpy(&function, code, sizeof(function));

    if (at<Native>(function, self->function_native_) == &thunk)
        pending = {function, stack, code + sizeof(void*)};
    self->call_math_original_(context, stack, result);
    pending = {};
}

void script_marker(void* context, void* stack, void* result) {
    active.load(std::memory_order_acquire)->layout_->script_function(context, stack, result);
}
}

Hook* FunctionHooks::Impl::script_hook(const void* stack) noexcept {
    auto* function = at<void*>(const_cast<void*>(stack), layout_->frame_node);

    return function && at<Native>(function, function_native_) == &script_marker ? find(function) : nullptr;
}

bool script_function_hooked(const void* stack) noexcept {
    auto* self = active.load(std::memory_order_acquire);
    if (!self)
        return false;
    auto* function = at<void*>(const_cast<void*>(stack), self->layout_->frame_node);
    return function && at<Native>(function, self->function_native_) == &script_marker;
}

void FunctionHooks::Impl::run_script(void* context, void* stack, void* result, Native body) {
    auto* hook = script_hook(stack);
    if (!hook || !hook->wanted.load(std::memory_order_acquire) || !bindings_.on_game_thread()) {
        body(context, stack, result);
        return;
    }

    run_own_frame(*hook, context, stack, result, body);
}

void run_script_function(void* context, void* stack, void* result, ScriptBody body) {
    if (script_function_hooked(stack))
        active.load(std::memory_order_acquire)->run_script(context, stack, result, body);
    else
        body(context, stack, result);
}

void script_function_skipped(const void* stack, const char* why) noexcept {
    auto* self = active.load(std::memory_order_acquire);
    auto* hook = self ? self->script_hook(stack) : nullptr;
    if (hook && !hook->skip_logged.exchange(true))
        self->log("WARN", "API hook " + hook->path + ": a call ran without callbacks (" + why + ")");
}

void FunctionHooks::Impl::dispatch(std::string_view point, const Hook& hook, CallFrame& frame) {

    const platform::ReadScope pass(platform::ReadScope::Kind::Pass);
    for (const auto& target : hook.targets)
        host_.dispatch(point, target, &frame);
}

bool FunctionHooks::Impl::enable() {
    const auto calls = bindings_.script_calls();
    if (!calls) {
        log("INFO", "API function hooks unavailable: " + calls.error().message);
        return false;
    }
    layout_ = calls.value();
    if (!layout_->script_bodies || !layout_->script_function) {
        log("INFO", "API function hooks unavailable: Blueprint function bodies are not routed on this build");
        layout_ = nullptr;
        return false;
    }
    if (layout_->out_property != static_cast<std::ptrdiff_t>(offsetof(OutRecord, property)) ||
        layout_->out_address != static_cast<std::ptrdiff_t>(offsetof(OutRecord, address)) ||
        layout_->out_next != static_cast<std::ptrdiff_t>(offsetof(OutRecord, next)) ||
        layout_->out_record_size != sizeof(OutRecord)) {
        log("ERROR", "API function hooks unavailable: FOutParmRec layout differs");
        layout_ = nullptr;
        return false;
    }
    function_native_ = bindings_.reflection_layout().function_native;
    auto& entry = layout_->natives[layout_->call_math];
    call_math_original_ = entry;
    active.store(this, std::memory_order_release);
    std::atomic_ref<Native>(entry).store(&call_math, std::memory_order_release);
    host_.set_service("unreal.function_hooks", true);
    log("INFO", "API function hooks enabled");
    return true;
}

void FunctionHooks::Impl::tick(std::chrono::steady_clock::time_point now) {
    if (!layout_)
        return;
    if (now >= next_check_) {
        next_check_ = now + std::chrono::seconds(1);
        if (retire_unloaded())
            generation_ = ~0ull;
    }
    const auto generation = host_.callback_generation();
    if (generation == generation_ && (waiting_.empty() || now < next_retry_))
        return;
    generation_ = generation;
    next_retry_ = now + std::chrono::seconds(1);
    std::set<std::string, std::less<>> targets;
    for (auto point : {pre_point, post_point})
        for (auto& target : host_.callback_targets(point))
            targets.insert(std::move(target));
    for (auto& hook : hooks_)
        hook->targets.clear();

    const auto deadline = now + std::chrono::milliseconds(4);
    std::set<std::string, std::less<>> still_waiting;
    for (const auto& target : targets) {

        auto path = target;
        std::replace(path.begin(), path.end(), ':', '.');
        if (rejected_.contains(path))
            continue;
        auto* hook = install(path, deadline);
        if (hook)
            hook->targets.push_back(target);
        else if (!rejected_.contains(path))
            still_waiting.insert(path);
    }
    waiting_ = std::move(still_waiting);
    for (auto& hook : hooks_)
        hook->wanted.store(!hook->targets.empty(), std::memory_order_release);
}

Hook* FunctionHooks::Impl::install(const std::string& path,
                                                        std::chrono::steady_clock::time_point deadline) {
    if (const auto known = by_path_.find(path); known != by_path_.end())
        return known->second;
    if (std::chrono::steady_clock::now() < deadline)
        discovery_.find_now(path, deadline);
    const auto resolved = discovery_.resolve({"unreal.object", path, {}, {}});
    if (!resolved) {
        if (!waiting_.contains(path))
            log("WARN", "API hook target not loaded yet, will retry: " + path);
        return nullptr;
    }
    try {
        if (!bindings_.on_game_thread())
            fail(Code::NotReady, "hooks are installed on the game thread");
        const auto registry = bindings_.registry();
        if (!registry)
            fail(Code::NotReady, "object registry unavailable");
        Observation out;
        out.registry = *registry;
        auto* function = resolved->object;
        const auto identity = resolved.value();
        if (!is_a(out, function, "/Script/CoreUObject.Function"))
            fail(Code::TypeMismatch, "not a function");
        if (auto* existing = find(function)) {
            by_path_.emplace(path, existing);
            return existing;
        }
        const auto& layout = bindings_.reflection_layout();
        const auto flags = required<std::uint32_t>(function, layout.function_flags);
        auto hook = std::make_unique<Hook>();
        hook->function = function;
        hook->identity = identity;
        hook->path = path;
        hook->script = !(flags & native_function_flag);
        hook->parameter_bytes = required<std::uint16_t>(function, layout.function_parameter_bytes);
        hook->original = required<Native>(function, layout.function_native);
        if (!hook->original)
            fail(Code::CapabilityUnavailable, "the function has no thunk to call");
        if (hook->script && hook->original != layout_->script_function)
            fail(Code::CapabilityUnavailable, "a Blueprint function whose Func is not Unreal's script entry");
        std::set<void*> seen;
        for (auto* property = required<void*>(function, layout.fields.first_property); property;
             property = required<void*>(property, layout.fields.next_property)) {
            if (!seen.insert(property).second)
                fail(Code::ReadFailed, "function property chain cycle");
            certify_field(out, property);
            const auto& info = metadata(out, property);
            if (!(info.flags & parameter_flag))
                continue;
            if (static_cast<std::uint64_t>(info.offset) +
                    static_cast<std::uint64_t>(info.element_size) * static_cast<std::uint64_t>(info.array_dim) >
                hook->parameter_bytes)
                fail(Code::TypeMismatch, "parameter " + info.name + " exceeds the parameter frame");
            Parameter parameter;
            parameter.property = property;
            parameter.info = info;
            parameter.out = (info.flags & out_flag) != 0;
            parameter.returned = (info.flags & return_flag) != 0;
            if (info.array_dim == 1)
                if (auto scalar = scalar_field_type(bindings_, property, info.type))
                    parameter.scalar = std::move(scalar.value());
            hook->fields.push_back(property);
            hook->parameters.push_back(std::move(parameter));
        }

        auto* record = hook.get();
        {
            std::unique_lock lock(mutex_);
            by_function_.emplace(function, record);
            hooks_.push_back(std::move(hook));
        }
        std::atomic_ref<Native>(at<Native>(function, layout.function_native))
            .store(record->script ? &script_marker : &thunk, std::memory_order_release);
        by_path_.emplace(path, record);
        log("INFO", "API hook installed " + path + " parameters=" + std::to_string(record->parameters.size()) +
                        (record->script ? " (Blueprint function)" : " (native function)"));
        return record;
    } catch (const core::Error& error) {
        rejected_.insert(path);
        log("ERROR", "API hook target rejected: " + path + ": " + error.message);
    } catch (const std::exception& error) {
        rejected_.insert(path);
        log("ERROR", "API hook target rejected: " + path + ": " + error.what());
    }
    return nullptr;
}

bool FunctionHooks::Impl::retire_unloaded() {
    const auto registry = bindings_.registry();
    if (!registry)
        return false;
    bool retired{};
    for (auto it = hooks_.begin(); it != hooks_.end();) {
        auto& hook = **it;
        const auto live = discovery_.recertify(hook.identity, *registry);
        const auto& seen = hook.identity;

        const bool gone = live ? (seen.serial && live.value().serial != seen.serial) || live.value().name != seen.name ||
                                     live.value().klass != seen.klass || live.value().outer != seen.outer
                               : live.error().code == Code::TargetExpired;
        if (!gone) {
            ++it;
            continue;
        }
        log("INFO", "API hook target unloaded, it is hooked again when it loads: " + hook.path);
        std::erase_if(by_path_, [&](const auto& entry) { return entry.second == &hook; });
        std::unique_lock lock(mutex_);
        if (const auto found = by_function_.find(hook.function); found != by_function_.end() && found->second == &hook)
            by_function_.erase(found);
        it = hooks_.erase(it);
        retired = true;
    }
    return retired;
}

Hook* FunctionHooks::Impl::identify(void* stack) {
    void* function{};
    if (pending.function && pending.stack == stack &&
        at<const std::uint8_t*>(stack, layout_->frame_code) == pending.code)
        function = pending.function;
    else
        function = at<void*>(stack, layout_->frame_current_native);
    pending = {};
    return function ? find(function) : nullptr;
}

void FunctionHooks::Impl::run(Hook& hook, void* context, void* stack, void* result) {
    if (!hook.wanted.load(std::memory_order_acquire) || !bindings_.on_game_thread()) {
        hook.original(context, stack, result);
        return;
    }

    if (at<void*>(stack, layout_->frame_node) == hook.function)
        run_own_frame(hook, context, stack, result, hook.original);
    else
        run_caller_frame(hook, context, stack, result);
}

void FunctionHooks::Impl::run_own_frame(Hook& hook, void* context, void* stack, void* result,
                                        Native original) {
    CallFrame frame(*this, hook, context);
    auto* locals = at<std::byte*>(stack, layout_->frame_locals);
    for (std::size_t i = 0; i < hook.parameters.size(); ++i) {
        const auto& parameter = hook.parameters[i];
        void* address = locals ? locals + parameter.info.offset : nullptr;

        if (parameter.returned && result)
            address = result;
        else if (parameter.out)
            for (auto* record = at<OutRecord*>(stack, layout_->frame_out_parms); record; record = record->next)
                if (record->property == parameter.property) {
                    address = record->address;
                    break;
                }
        frame.bind(i, address);
    }
    dispatch(pre_point, hook, frame);
    original(context, stack, result);
    frame.finish();
    dispatch(post_point, hook, frame);
}

void FunctionHooks::Impl::run_caller_frame(Hook& hook, void* context, void* stack, void* result) {
    const auto& layout = *layout_;
    auto& code = at<const std::uint8_t*>(stack, layout.frame_code);
    ManagedValueBridge::ParameterFrame values;
    try {
        if (hook.parameter_bytes)
            values = bridge_.parameter_frame(hook.parameter_bytes, hook.fields);
    } catch (const std::exception& error) {
        if (!std::exchange(hook.frame_failure_logged, true))
            log("ERROR", "API hook " + hook.path + ": no parameter frame (" + error.what() +
                             "); its calls from script run without callbacks");
        hook.original(context, stack, result);
        return;
    }
    const auto* start = code;
    auto* object = at<void*>(stack, layout.frame_object);
    auto& recent_property = at<void*>(stack, layout.frame_most_recent_property);
    auto& recent_address = at<void*>(stack, layout.frame_most_recent_address);
    auto* frame_data = static_cast<std::byte*>(values.data());
    CallFrame frame(*this, hook, context);
    std::vector<std::uint8_t> program;
    std::vector<OutRecord> records;
    records.reserve(hook.parameters.size());
    const auto emit = [&](std::uint8_t opcode, void* property) {
        program.push_back(opcode);
        const auto at_end = program.size();
        program.resize(at_end + sizeof(property));
        std::memcpy(program.data() + at_end, &property, sizeof(property));
    };
    bool complete = true;
    for (std::size_t i = 0; i < hook.parameters.size(); ++i) {
        const auto& parameter = hook.parameters[i];
        if (parameter.returned) {
            frame.bind(i, result);
            continue;
        }
        if (*code == layout.end_parameters) {
            complete = false;
            break;
        }
        auto* slot = frame_data + parameter.info.offset;
        if (parameter.out) {
            recent_property = nullptr;
            recent_address = nullptr;
            step(object, stack, nullptr);
            void* address = recent_address ? recent_address : slot;
            void* named = recent_property;
            const bool foreign = named && !same_type(named, parameter.property);

            const bool taken = std::any_of(records.begin(), records.end(),
                                           [&](const OutRecord& record) { return record.property == named; });
            void* key = named && !taken ? named : parameter.property;
            records.push_back({key, address, nullptr});
            emit(layout.local_out_variable, key);
            frame.bind(i, address, foreign);
        } else if (parameter.info.type == "BoolProperty" && parameter.scalar) {

            std::uint64_t scratch{};
            step(object, stack, &scratch);
            *reinterpret_cast<std::uint8_t*>(slot) =
                static_cast<std::uint32_t>(scratch) != 0 ? parameter.scalar->bool_true_bits : 0;
            emit(layout.local_variable, parameter.property);
            frame.bind(i, slot);
        } else {
            step(object, stack, slot);
            emit(layout.local_variable, parameter.property);
            frame.bind(i, slot);
        }
    }
    if (!complete || *code != layout.end_parameters) {
        if (!std::exchange(hook.argument_mismatch_logged, true))
            log("ERROR", "API hook " + hook.path +
                             ": the script passes other arguments than the function declares; such "
                             "calls run without callbacks");
        code = start;
        values.cleanup();
        hook.original(context, stack, result);
        return;
    }
    ++code;
    const auto* resume = code;
    program.push_back(layout.end_parameters);
    for (std::size_t i = 1; i < records.size(); ++i)
        records[i - 1].next = &records[i];
    auto& locals = at<void*>(stack, layout.frame_locals);
    auto& out_parms = at<OutRecord*>(stack, layout.frame_out_parms);
    const auto saved_locals = locals;
    const auto saved_out = out_parms;
    const auto saved_property = recent_property;
    const auto saved_address = recent_address;

    dispatch(pre_point, hook, frame);
    code = program.data();
    locals = values.data();
    out_parms = records.empty() ? nullptr : records.data();
    hook.original(context, stack, result);
    const bool consumed = code == program.data() + program.size();
    code = resume;
    locals = saved_locals;
    out_parms = saved_out;
    recent_property = saved_property;
    recent_address = saved_address;
    if (!consumed && !std::exchange(hook.argument_mismatch_logged, true))
        log("WARN", "API hook " + hook.path + ": the function read its arguments differently than declared");
    frame.finish();
    dispatch(post_point, hook, frame);
    try {
        values.cleanup();
    } catch (const std::exception& error) {
        log("ERROR", "API hook " + hook.path + ": parameter frame cleanup: " + error.what());
    }
}

bool FunctionHooks::Impl::same_type(void* first, void* second, int depth) {
    if (first == second)
        return true;

    if (!first || !second || depth > 3)
        return false;
    const auto a = bindings_.property(first), b = bindings_.property(second);
    if (a.type.empty() || a.type != b.type || a.element_size != b.element_size || a.array_dim != b.array_dim)
        return false;
    const auto& layout = bindings_.reflection_layout();
    const auto pointer = [](void* property, std::ptrdiff_t offset) {
        return platform::safe_read_at<void*>(property, offset).value_or(nullptr);
    };
    const auto& type = a.type;
    if (type == "ArrayProperty" || type == "SetProperty")
        return same_type(pointer(first, layout.property_inner), pointer(second, layout.property_inner), depth + 1);
    if (type == "MapProperty")
        return same_type(pointer(first, layout.property_inner), pointer(second, layout.property_inner), depth + 1) &&
               same_type(pointer(first, layout.property_second), pointer(second, layout.property_second), depth + 1);
    if (type == "EnumProperty")
        return pointer(first, layout.property_second) == pointer(second, layout.property_second);
    if (type == "ClassProperty" || type == "SoftClassProperty")
        return pointer(first, layout.property_inner) == pointer(second, layout.property_inner) &&
               pointer(first, layout.property_second) == pointer(second, layout.property_second);
    if (type == "StructProperty" || type == "ByteProperty" || type == "ObjectProperty" ||
        type == "WeakObjectProperty" || type == "LazyObjectProperty" || type == "SoftObjectProperty" ||
        type == "InterfaceProperty" || type == "DelegateProperty" || type == "MulticastInlineDelegateProperty" ||
        type == "MulticastSparseDelegateProperty")
        return pointer(first, layout.property_inner) == pointer(second, layout.property_inner);
    return true;
}

core::Result<core::Value> FunctionHooks::Impl::read(const Parameter& parameter, void* address, void* owner) {
    try {
        if (parameter.scalar) {
            std::vector<std::uint8_t> bytes(parameter.scalar->size);
            if (!platform::safe_copy(address, bytes.data(), bytes.size()))
                return core::make_error(Code::ReadFailed, parameter.info.name + " is unreadable");
            return core::decode_value(bytes, *parameter.scalar);
        }
        const auto text = bridge_.export_property(parameter.property, address, owner);
        return core::Value::bytes(std::vector<std::uint8_t>(text.begin(), text.end()));
    } catch (const core::Error& error) {
        return error;
    } catch (const std::exception& error) {
        return core::make_error(Code::ReadFailed, error.what());
    }
}

core::Error FunctionHooks::Impl::write(const Parameter& parameter, void* address, void* owner,
                                       const core::Value& value, bool apply) {
    try {
        if (parameter.scalar) {
            const auto encoded = core::encode_value(value, *parameter.scalar);
            if (!encoded)
                return encoded.error();
            if (apply) {
                auto* bytes = static_cast<std::uint8_t*>(address);
                for (std::size_t i = 0; i < encoded->bytes.size(); ++i)
                    bytes[i] = static_cast<std::uint8_t>((bytes[i] & ~encoded->mask[i]) |
                                                         (encoded->bytes[i] & encoded->mask[i]));
            }
            return {};
        }
        if (value.kind() != core::ValueKind::Bytes)
            return core::make_error(Code::TypeMismatch,
                                    parameter.info.name + " takes Unreal property text (kind property_text)");
        const auto& bytes = value.as_bytes();
        if (std::find(bytes.begin(), bytes.end(), 0) != bytes.end())
            return core::make_error(Code::InvalidArgument, "property text contains NUL");
        const std::string text(bytes.begin(), bytes.end());
        if (apply) {
            bridge_.import(parameter.property, text, address, owner);
            return {};
        }
        auto scratch = bridge_.scratch_property(parameter.property);
        bridge_.import(parameter.property, text, scratch.data(), owner);
        scratch.cleanup();
        return {};
    } catch (const core::Error& error) {
        return error;
    } catch (const std::exception& error) {
        return core::make_error(Code::WriteFailed, error.what());
    }
}

FunctionHooks::FunctionHooks(host::Host& host, ReflectionBindings& bindings, ObjectDiscovery& discovery,
                             ValueOperations& values, EngineAllocator& allocator, ManagedValueBridge::Log log)
    : impl_(new Impl(host, bindings, discovery, values, allocator, std::move(log))) {

    host.add_callback_point(std::string(pre_point), true);
    host.add_callback_point(std::string(post_point), true);
}

FunctionHooks::~FunctionHooks() {
    if (!impl_->layout_)
        delete impl_;
}
bool FunctionHooks::enable() {
    return impl_->enable();
}
void FunctionHooks::tick(std::chrono::steady_clock::time_point now) {
    impl_->tick(now);
}

}
