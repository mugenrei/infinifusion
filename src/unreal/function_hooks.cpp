#include "unreal/function_hooks.hpp"

#include "host/values.hpp"
#include "platform/services.hpp"
#include "unreal/object_reflection.hpp"
#include "unreal/reflected_name.hpp"
#include "unreal/value_reader.hpp"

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
    bool input{};
};

struct Hook {
    void* function{};
    ObjectDiscovery::Resolved identity;
    std::string path;
    std::vector<std::string> targets;

    std::vector<std::pair<std::string, void*>> inherited;
    std::vector<const FunctionHooks::Watch*> watches;
    Native original{};
    std::vector<Parameter> parameters;
    std::vector<void*> fields;
    std::size_t parameter_bytes{};
    bool script{};
    bool of_interface{};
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
         EngineAllocator& allocator, EngineLibraries& libraries, ManagedValueBridge::Log log)
        : ObjectReflection(bindings, discovery), host_(host), values_(values), libraries_(libraries),
          bridge_(bindings, values, allocator, log), log_(std::move(log)) {}

    host::Host& host_;
    ValueOperations& values_;
    EngineLibraries& libraries_;
    ManagedValueBridge bridge_;
    ManagedValueBridge::Log log_;
    const ScriptCallLayout* layout_{};
    std::ptrdiff_t function_native_{};
    Native call_math_original_{};
    std::shared_mutex mutex_;
    std::unordered_map<void*, Hook*> by_function_;
    std::vector<std::unique_ptr<Hook>> hooks_;

    std::map<std::string, Hook*, std::less<>> by_path_;
    std::map<std::string, ObjectDiscovery::Resolved, std::less<>> inheritors_;
    std::map<std::string, std::string, std::less<>> rejected_;
    std::map<std::string, std::vector<std::string>, std::less<>> waiting_;
    std::vector<std::unique_ptr<const Watch>> watches_;
    std::set<std::string, std::less<>> watched_;
    std::string last_asked_;

    std::unordered_map<void*, std::string> arriving_;
    std::atomic<bool> any_arriving_{};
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
    void attach(const std::string& target);
    bool ask(std::string_view klass);
    void first_run(void* object) noexcept;
    void look_again(std::chrono::steady_clock::time_point now);
    core::Result<Hook*> install(const std::string& path);
    core::Result<ObjectDiscovery::Resolved> inherited(const std::string& path);
    bool gone(const ObjectDiscovery::Resolved& seen, const ObjectRegistryView& registry);
    bool retire_unloaded();
    void* whole_object(void* part);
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
    core::Result<core::Value> read(const Parameter&, void* address);

    core::Result<core::Value> check(const Parameter&, void* address, const core::Value& value,
                                    const core::Value* earlier);
    core::Error write(const Parameter&, void* address, const core::Value& value);
};

class FunctionHooks::Impl::CallFrame final : public host::CallbackFrame {
public:
    CallFrame(Impl& owner, const Hook& hook, void* context)
        : owner_(owner), hook_(hook), context_(hook.of_interface ? owner.whole_object(context) : context),
          addresses_(hook.parameters.size()), passed_(hook.parameters.size()),
          foreign_(hook.parameters.size()) {}

    void bind(std::size_t index, void* address, void** passed = nullptr, bool foreign = false) {
        addresses_[index] = address;
        passed_[index] = passed;
        foreign_[index] = foreign;
    }
    void finish() { after_ = true; }
    void* self() const { return context_; }

    bool runs_on(void* klass) const {
        const auto& layout = owner_.bindings_.reflection_layout();
        auto* current = context_ ? at<void*>(context_, layout.object_class) : nullptr;
        while (current && current != klass)
            current = at<void*>(current, layout.fields.super);
        return current;
    }

    core::Result<core::Value> get(std::string_view name) const override {
        if (name == "self") {
            auto path = object_path(owner_.bindings_, context_);
            if (path.empty())
                return core::make_error(Code::ReadFailed, "the object's path cannot be read");
            return core::Value::string(std::move(path));
        }
        const auto index = parameter(name);
        if (!index)
            return index.error();
        return owner_.read(hook_.parameters[index.value()], addresses_[index.value()]);
    }
    core::Result<core::Value> check(std::string_view name, const core::Value& value,
                                    const core::Value* earlier) const override {
        const auto index = writable(name);
        if (!index)
            return index.error();
        return owner_.check(hook_.parameters[index.value()], addresses_[index.value()], value, earlier);
    }
    core::Error set(std::string_view name, const core::Value& value) override {
        const auto index = writable(name);
        if (!index)
            return index.error();
        const auto i = index.value();
        const auto& parameter = hook_.parameters[i];
        if (parameter.input && (passed_[i] || !parameter.scalar))
            return change_input(i, value);
        return owner_.write(parameter, addresses_[i], value);
    }

    void restore() {
        for (auto& input : changed_) {
            if (passed_[input.index]) {
                *passed_[input.index] = input.callers;
                continue;
            }
            std::memcpy(input.own.data(), input.callers, input.bytes.size());
            std::memcpy(input.callers, input.bytes.data(), input.bytes.size());
        }
        changed_.clear();
    }

private:
    struct Changed {
        std::size_t index{};
        void* callers{};
        std::vector<std::byte> bytes;
        ManagedValueBridge::Scratch own;
    };

    core::Error change_input(std::size_t index, const core::Value& value) {
        const auto& parameter = hook_.parameters[index];
        auto& address = addresses_[index];
        try {
            auto input = std::find_if(changed_.begin(), changed_.end(),
                                      [&](const Changed& each) { return each.index == index; });
            if (input == changed_.end()) {
                Changed next{
                    index, address, {}, owner_.bridge_.scratch_property(parameter.property, address)};
                if (passed_[index]) {
                    address = *passed_[index] = next.own.data();
                } else {
                    const auto size = static_cast<std::size_t>(parameter.info.element_size) *
                                      static_cast<std::size_t>(parameter.info.array_dim);
                    if (!platform::is_writable_range(address, size))
                        return core::make_error(Code::WriteFailed, parameter.info.name + " is not writable");
                    const auto* bytes = static_cast<const std::byte*>(address);
                    next.bytes.assign(bytes, bytes + size);
                }
                changed_.push_back(std::move(next));
                input = std::prev(changed_.end());
            }
            auto error = owner_.write(parameter, input->own.data(), value);
            if (!passed_[index])
                std::memcpy(address, input->own.data(), input->bytes.size());
            return error;
        } catch (const std::exception& error) {
            return core::make_error(Code::WriteFailed, error.what());
        }
    }
    core::Result<std::size_t> parameter(std::string_view name) const {
        for (std::size_t i = 0; i < hook_.parameters.size(); ++i) {
            const auto& parameter = hook_.parameters[i];
            if (!reflected_name_equal(parameter.info.name, name))
                continue;
            if (parameter.returned && !after_)
                return core::make_error(Code::NotReady, "the return value exists only after the call");
            if (!addresses_[i])
                return core::make_error(Code::NotFound, "this call did not pass " + parameter.info.name);
            if (foreign_[i])
                return core::make_error(Code::TypeMismatch, parameter.info.name +
                                                                " was passed with another type than declared "
                                                                "(a wildcard function); it is not readable here");
            return i;
        }
        std::string known = "self";
        for (const auto& parameter : hook_.parameters)
            known += ", " + parameter.info.name;
        return core::make_error(Code::NotFound,
                                "this call has no " + std::string(name) + "; it has " + known);
    }
    core::Result<std::size_t> writable(std::string_view name) const {
        if (name == "self")
            return core::make_error(Code::InvalidArgument, "self cannot be changed");
        const auto index = parameter(name);
        if (index && after_ && hook_.parameters[index.value()].input)
            return core::make_error(Code::InvalidArgument,
                                    "an input parameter can be changed only before the call");
        return index;
    }

    Impl& owner_;
    const Hook& hook_;
    void* context_;
    std::vector<void*> addresses_;
    std::vector<void**> passed_;
    std::vector<bool> foreign_;
    std::vector<Changed> changed_;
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

bool script_function_hooked(void* context, const void* stack) noexcept {
    auto* self = active.load(std::memory_order_acquire);
    if (!self)
        return false;
    if (self->any_arriving_.load(std::memory_order_relaxed))
        self->first_run(context);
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
    if (script_function_hooked(context, stack))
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
    if (point == pre_point)
        for (const auto* watch : hook.watches)
            if (watch->pre)
                watch->pre(frame.self());
    if (hook.inherited.empty())
        host_.dispatch_named(point, hook.targets, &frame);
    else {
        auto targets = hook.targets;
        for (const auto& [target, klass] : hook.inherited)
            if (frame.runs_on(klass))
                targets.push_back(target);
        host_.dispatch_named(point, targets, &frame);
    }
    if (point == post_point)
        for (const auto* watch : hook.watches)
            if (watch->post)
                watch->post(frame.self());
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
    host_.set_service("unreal.function.on", true);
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
    if (generation == generation_)
        return look_again(now);
    generation_ = generation;
    next_retry_ = now + std::chrono::seconds(1);
    std::set<std::string, std::less<>> targets;
    for (auto point : {pre_point, post_point})
        for (auto& target : host_.callback_targets(point))
            targets.insert(std::move(target));
    for (const auto& watch : watches_)
        if (watched_.contains(watch->path) || watch->wanted()) {
            watched_.insert(watch->path);
            targets.insert(watch->path);
        }
    for (auto& hook : hooks_) {
        hook->targets.clear();
        hook->inherited.clear();
        hook->watches.clear();
    }
    waiting_.clear();
    last_asked_.clear();
    for (const auto& target : targets)
        attach(target);
    for (auto& hook : hooks_)
        hook->wanted.store(!hook->targets.empty() || !hook->inherited.empty(), std::memory_order_release);
}

void FunctionHooks::Impl::attach(const std::string& target) {
    const auto path = engine_path(target);
    const auto hook = install(path);
    if (hook) {
        if (const auto heir = inheritors_.find(path); heir != inheritors_.end())
            hook.value()->inherited.emplace_back(target, heir->second.object);
        else
            hook.value()->targets.push_back(target);
        for (const auto& watch : watches_)
            if (watch->path == target && watched_.contains(target))
                hook.value()->watches.push_back(watch.get());
        hook.value()->wanted.store(true, std::memory_order_release);
    } else if (rejected_.contains(path)) {
        if (watched_.contains(target))
            log("ERROR", "API cannot watch " + target + " for what it tells mods: " + hook.error().message);
        host_.tell_watchers(target, 2, "cannot watch " + target + ": " + hook.error().message);
    } else {
        const auto klass = path.substr(0, path.rfind(':'));
        waiting_[klass].push_back(target);
        discovery_.watch_target(klass);
        host_.tell_watchers(target, 1, "will watch " + target + " once it loads: " + hook.error().message);
    }
}

bool FunctionHooks::Impl::ask(std::string_view klass) {
    const auto waits = waiting_.find(klass);
    if (waits == waiting_.end())
        return true;
    if (!discovery_.find(waits->first))
        return false;
    const auto targets = std::move(waits->second);
    waiting_.erase(waits);
    for (const auto& target : targets)
        attach(target);
    return true;
}

void FunctionHooks::Impl::first_run(void* object) noexcept {
    if (!bindings_.on_game_thread())
        return;
    try {
        const platform::ReadScope pass(platform::ReadScope::Kind::Pass);
        const auto& layout = bindings_.reflection_layout();
        for (auto* klass = at<void*>(object, layout.object_class); klass;
             klass = at<void*>(klass, layout.fields.super))
            if (const auto found = arriving_.find(klass); found != arriving_.end() && ask(found->second))
                arriving_.erase(klass);
        any_arriving_.store(!arriving_.empty(), std::memory_order_relaxed);
    } catch (const std::exception& error) {
        log("ERROR", std::string("API hooks of a class that loaded: ") + error.what());
    }
}

void FunctionHooks::Impl::look_again(std::chrono::steady_clock::time_point now) {
    if (!arriving_.empty()) {
        std::erase_if(arriving_, [&](const auto& each) { return ask(each.second); });
        any_arriving_.store(!arriving_.empty(), std::memory_order_relaxed);
    }
    if (now < next_retry_)
        return;
    auto next = waiting_.upper_bound(last_asked_);
    for (int asked = 0; asked < 8 && next != waiting_.end(); ++asked) {
        last_asked_ = next->first;
        ask(last_asked_);
        next = waiting_.upper_bound(last_asked_);
    }
    if (next == waiting_.end()) {
        last_asked_.clear();
        next_retry_ = now + std::chrono::seconds(1);
    }
}

core::Result<Hook*> FunctionHooks::Impl::install(const std::string& path) {
    if (const auto known = by_path_.find(path); known != by_path_.end())
        return known->second;
    if (const auto refused = rejected_.find(path); refused != rejected_.end())
        return core::make_error(Code::PathNotFound, refused->second);
    auto resolved = discovery_.find(path);
    if (!resolved && resolved.error().code == Code::NotFound)
        resolved = inherited(path);
    if (!resolved) {
        if (resolved.error().code == Code::PathNotFound)
            rejected_.emplace(path, resolved.error().message);
        return resolved.error();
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

        if (hook->script && !required<std::int32_t>(function, layout.structure_script + layout.array_num))
            fail(Code::CapabilityUnavailable,
                 "it has no code of its own, so it never runs; name the Blueprint "
                 "class that has its own version of this event");
        hook->of_interface =
            !hook->script && base_class(bindings_, required<void*>(function, layout.object_outer),
                                        "/Script/CoreUObject.Interface");
        hook->parameter_bytes = required<std::uint16_t>(function, layout.function_parameter_bytes);
        hook->original = required<Native>(function, layout.function_native);
        if (!hook->original)
            fail(Code::CapabilityUnavailable, "the function has no thunk to call");
        if (hook->script && hook->original != layout_->script_function)
            fail(Code::CapabilityUnavailable, "a Blueprint function whose Func is not Unreal's script entry");
        for (auto* property : parameters(out, function)) {
            const auto& info = metadata(out, property);
            Parameter parameter;
            parameter.property = property;
            parameter.info = info;
            parameter.out = (info.flags & out_flag) != 0;
            parameter.returned = (info.flags & return_flag) != 0;

            parameter.input = !parameter.returned && (!parameter.out || (info.flags & const_flag) != 0);
            if (info.array_dim == 1)
                if (auto scalar = ValueReader(bindings_, values_, bridge_, libraries_).scalar_type(property))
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
        rejected_.emplace(path, error.message);
        return error;
    } catch (const std::exception& error) {
        rejected_.emplace(path, error.what());
        return core::make_error(Code::Internal, error.what());
    }
}

core::Result<ObjectDiscovery::Resolved> FunctionHooks::Impl::inherited(const std::string& path) {

    const auto missing = path.starts_with("/Script/") ? Code::PathNotFound : Code::NotFound;
    const auto member = path.rfind(':');
    const auto klass = discovery_.find(path.substr(0, member));
    if (!klass || member == std::string::npos)
        return core::make_error(missing, path.substr(0, member) + (missing == Code::NotFound
                                                                       ? " is not loaded, or does not exist"
                                                                       : " does not exist"));
    try {
        const auto registry = bindings_.registry();
        if (!registry)
            fail(Code::NotReady, "object registry unavailable");
        Observation out;
        out.registry = *registry;
        if (!is_a(out, klass->object, "/Script/CoreUObject.Class"))
            return core::make_error(Code::PathNotFound, path.substr(0, member) + " is not a class");
        auto* function = function_named(out, klass->object, std::string_view(path).substr(member + 1));
        if (!function)
            return core::make_error(
                missing, no_function(out, klass->object, path.substr(0, member), path.substr(member + 1)));
        auto resolved = discovery_.certify(function, *registry);
        if (resolved)
            inheritors_.insert_or_assign(path, klass.value());
        return resolved;
    } catch (const core::Error& error) {
        return error;
    }
}

void* FunctionHooks::Impl::whole_object(void* part) {
    const platform::ReadScope pass(platform::ReadScope::Kind::Pass);
    const auto registry = bindings_.registry();
    for (auto* at = static_cast<void**>(part); registry && at; --at) {
        const auto record = bindings_.object(at);
        if (!record)
            break;
        if (const auto slot = bindings_.slot(*registry, record->index); slot && slot->object == at)
            return at;
    }
    return nullptr;
}

bool FunctionHooks::Impl::retire_unloaded() {
    const auto registry = bindings_.registry();
    if (!registry)
        return false;
    bool retired{};
    for (auto it = inheritors_.begin(); it != inheritors_.end();) {
        if (!gone(it->second, *registry)) {
            ++it;
            continue;
        }
        by_path_.erase(it->first);
        it = inheritors_.erase(it);
        retired = true;
    }
    std::set<const Hook*> dead;
    for (const auto& hook : hooks_)
        if (gone(hook->identity, *registry)) {
            log("INFO", "API hook target unloaded, it is hooked again when it loads: " + hook->path);
            dead.insert(hook.get());
        }
    if (dead.empty())
        return retired;
    std::erase_if(by_path_, [&](const auto& entry) { return dead.contains(entry.second); });
    std::unique_lock lock(mutex_);
    std::erase_if(by_function_, [&](const auto& entry) { return dead.contains(entry.second); });
    std::erase_if(hooks_, [&](const auto& hook) { return dead.contains(hook.get()); });
    return true;
}

bool FunctionHooks::Impl::gone(const ObjectDiscovery::Resolved& seen, const ObjectRegistryView& registry) {
    const auto live = discovery_.recertify(seen, registry);
    if (!live)
        return live.error().code == Code::TargetExpired;
    return !same_serial(seen.serial, live->serial) || live->name != seen.name || live->klass != seen.klass ||
           live->outer != seen.outer;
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
    if (!hook.wanted.load(std::memory_order_acquire) || !bindings_.on_game_thread() ||
        EngineLibraries::asking()) {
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
        void** passed{};

        if (parameter.returned && result)
            address = result;
        else if (parameter.out)
            for (auto* record = at<OutRecord*>(stack, layout_->frame_out_parms); record; record = record->next)
                if (record->property == parameter.property) {
                    address = record->address;
                    passed = &record->address;
                    break;
                }
        frame.bind(i, address, passed);
    }
    dispatch(pre_point, hook, frame);
    original(context, stack, result);
    frame.finish();
    dispatch(post_point, hook, frame);
    frame.restore();
}

void FunctionHooks::Impl::run_caller_frame(Hook& hook, void* context, void* stack, void* result) {
    const auto& layout = *layout_;
    auto& code = at<const std::uint8_t*>(stack, layout.frame_code);

    std::optional<platform::ReadScope> pass(platform::ReadScope::Kind::Pass);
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
            frame.bind(i, address, &records.back().address, foreign);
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
    pass.reset();
    code = program.data();
    locals = values.data();
    out_parms = records.empty() ? nullptr : records.data();
    hook.original(context, stack, result);
    pass.emplace(platform::ReadScope::Kind::Pass);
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
    frame.restore();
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

core::Result<core::Value> FunctionHooks::Impl::read(const Parameter& parameter, void* address) {
    try {
        if (!parameter.scalar)
            return ValueReader(bindings_, values_, bridge_, libraries_).value(parameter.property, address);
        std::vector<std::uint8_t> bytes(parameter.scalar->size);
        if (!platform::safe_copy(address, bytes.data(), bytes.size()))
            return core::make_error(Code::ReadFailed, parameter.info.name + " is unreadable");
        return surface_scalar(bytes, *parameter.scalar);
    } catch (const core::Error& error) {
        return error;
    } catch (const std::exception& error) {
        return core::make_error(Code::ReadFailed, error.what());
    }
}

core::Result<core::Value> FunctionHooks::Impl::check(const Parameter& parameter, void* address,
                                                     const core::Value& value, const core::Value* earlier) {
    try {
        if (parameter.scalar) {
            const auto encoded = core::encode_value(value, *parameter.scalar);
            if (!encoded)
                return encoded.error();
            return surface_scalar(encoded->bytes, *parameter.scalar);
        }
        auto scratch = bridge_.scratch_property(parameter.property, address);
        for (const auto* each : {earlier, &value})
            if (each)
                bridge_.import(parameter.property, host::values::import_text(*each), scratch.data(), nullptr);
        auto result =
            ValueReader(bindings_, values_, bridge_, libraries_).value(parameter.property, scratch.data());
        scratch.cleanup();
        return result;
    } catch (const core::Error& error) {
        return error;
    } catch (const std::exception& error) {
        return core::make_error(Code::TypeMismatch, error.what());
    }
}

core::Error FunctionHooks::Impl::write(const Parameter& parameter, void* address, const core::Value& value) {
    try {
        if (!parameter.scalar) {
            bridge_.import(parameter.property, host::values::import_text(value), address, nullptr);
            return {};
        }
        const auto encoded = core::encode_value(value, *parameter.scalar);
        if (!encoded)
            return encoded.error();
        auto* bytes = static_cast<std::uint8_t*>(address);
        for (std::size_t i = 0; i < encoded->bytes.size(); ++i)
            bytes[i] = static_cast<std::uint8_t>((bytes[i] & ~encoded->mask[i]) |
                                                 (encoded->bytes[i] & encoded->mask[i]));
        return {};
    } catch (const core::Error& error) {
        return error;
    } catch (const std::exception& error) {
        return core::make_error(Code::WriteFailed, error.what());
    }
}

FunctionHooks::FunctionHooks(host::Host& host, ReflectionBindings& bindings, ObjectDiscovery& discovery,
                             ValueOperations& values, EngineAllocator& allocator, EngineLibraries& libraries,
                             ManagedValueBridge::Log log)
    : impl_(new Impl(host, bindings, discovery, values, allocator, libraries, std::move(log))) {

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
void FunctionHooks::watch(Watch watch) {
    impl_->watches_.push_back(std::make_unique<const Watch>(std::move(watch)));
}
void FunctionHooks::refresh() {
    impl_->generation_ = ~0ull;
}
void FunctionHooks::object_loaded(void* object, std::string_view path) {
    if (!impl_->waiting_.contains(path))
        return;
    impl_->arriving_.insert_or_assign(object, std::string(path));
    impl_->any_arriving_.store(true, std::memory_order_relaxed);
}

}
