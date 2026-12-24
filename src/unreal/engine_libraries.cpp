#include "unreal/engine_libraries.hpp"

#include "platform/services.hpp"
#include "unreal/engine_text.hpp"
#include "unreal/property_path.hpp"
#include "unreal/property_text.hpp"
#include "unreal/value_reader.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstring>
#include <memory>
#include <optional>
#include <utility>

namespace infinifusion::unreal {
namespace {
thread_local bool asking_engine{};
}

bool EngineLibraries::asking() noexcept {
    return asking_engine;
}
EngineLibraries::Asking::Asking() noexcept : before_(std::exchange(asking_engine, true)) {}
EngineLibraries::Asking::~Asking() {
    asking_engine = before_;
}

EngineLibraries::EngineLibraries(ReflectionBindings& bindings, ObjectDiscovery& discovery,
                                 ValueOperations& values, EngineAllocator& allocator,
                                 FunctionDispatcher& dispatcher, ManagedValueBridge::Log log)
    : ObjectReflection(bindings, discovery), dispatcher_(dispatcher),
      bridge_(bindings, values, allocator, std::move(log)) {}

void EngineLibraries::prepare(Function& known) {
    if (known.function)
        return;
    const auto registry = bindings_.registry();
    if (!registry)
        fail(Code::NotReady, "object registry unavailable");
    void* library{};
    if (&known == &find_) {
        if (const auto scanned = discovery_.scan(known.library))
            library = scanned->object;
    } else if (const auto found = find(std::string(known.library)))
        library = found.value();
    if (!library)
        fail(Code::NotReady, std::string(known.library) + " is not there yet");
    Observation out;
    out.registry = *registry;
    auto found = known;
    found.object = class_default(out, library);
    found.function = function_named(out, library, known.name);
    const auto differs = [&]() {
        fail(Code::CapabilityUnavailable, std::string(known.library) + ":" + std::string(known.name) +
                                              " is not the function this engine version has");
    };
    if (!found.function)
        differs();
    const auto& layout = bindings_.reflection_layout();
    found.parameter_bytes = required<std::uint16_t>(found.function, layout.function_parameter_bytes);
    for (auto* field : parameters(out, found.function)) {
        const auto& info = metadata(out, field);
        const bool returned = (info.flags & return_flag) != 0;
        auto*& slot = returned ? found.output : found.input;
        if (slot || info.type != (returned ? known.output_type : known.input_type))
            differs();
        slot = field;
        (returned ? found.output_offset : found.input_offset) = info.offset;
    }
    if (!found.input || !found.output)
        differs();
    const auto entry = dispatcher_.certify(found.object, false);
    if (!entry)
        throw entry.error();
    found.entry = entry.value();
    known = found;
}

void EngineLibraries::call(Function& known, const std::function<void(void*)>& fill,
                           const std::function<void(const void*)>& take) {
    if (!bindings_.on_game_thread())
        fail(Code::NotReady, "the engine is asked on the game thread only");
    prepare(known);
    const std::array<void*, 2> fields{known.input, known.output};
    auto frame = bridge_.parameter_frame(known.parameter_bytes, fields);
    auto* data = static_cast<std::uint8_t*>(frame.data());
    fill(data + known.input_offset);
    dispatch(known.entry, known.object, known.function, known.name, data, [&] { frame.quarantine(); });
    take(data + known.output_offset);
    frame.cleanup();
}

void EngineLibraries::dispatch(const DispatchEntry& entry, void* object, void* function,
                               std::string_view name, void* data, const std::function<void()>& abandon) {
    const Asking asking;
    const auto outcome = dispatcher_.invoke(entry, object, function, data);
    if (outcome.returned)
        return;
    if (outcome.entered)
        abandon();
    fail(Code::Faulted, std::string(name) + " did not return");
}

EngineLibraries::Question::Slot EngineLibraries::plain(const PropertyMetadata& info,
                                                       std::string_view function) {
    constexpr std::array<std::string_view, 9> types{"IntProperty",    "Int64Property", "ByteProperty",
                                                    "EnumProperty",   "BoolProperty",  "NameProperty",
                                                    "ObjectProperty", "ClassProperty", "FloatProperty"};
    if (std::find(types.begin(), types.end(), info.type) == types.end() || info.array_dim != 1 ||
        info.element_size < 1 || info.element_size > 8)
        fail(Code::TypeMismatch, std::string(function) + ": " + info.name + " is no number, name or object");
    return {info.offset, info.element_size};
}
std::vector<EngineLibraries::Question::Slot> EngineLibraries::slots(void* field, const PropertyMetadata& info,
                                                                    std::string_view function) {
    if (info.array_dim == 1 && info.type == "ArrayProperty" && is_output(info)) {
        const auto inner =
            bindings_.property(required<void*>(field, bindings_.reflection_layout().property_inner));
        if (inner.type == "ObjectProperty")
            return {{info.offset, info.element_size, true}};
    }
    constexpr std::int32_t piece = sizeof(std::int64_t);
    if (info.array_dim == 1 && info.type == "StructProperty" && is_input(info) &&
        (info.flags & plain_flags) == plain_flags && info.element_size % piece == 0) {
        std::vector<Question::Slot> pieces;
        for (std::int32_t at = 0; at < info.element_size; at += piece)
            pieces.push_back({info.offset + at, piece});
        return pieces;
    }
    return {plain(info, function)};
}

std::string EngineLibraries::no_function(void* klass, std::string_view library, std::string_view name) {
    Observation out;
    out.registry = bindings_.registry().value_or(ObjectRegistryView{});
    try {
        return ObjectReflection::no_function(out, klass, library, name);
    } catch (const Error&) {
        return std::string(library) + " has no function " + std::string(name);
    }
}

EngineLibraries::Question& EngineLibraries::question(void* object, std::string_view function) {
    const platform::ReadScope reads;
    const auto registry = bindings_.registry();
    if (!registry)
        fail(Code::NotReady, "object registry unavailable");
    const auto target = discovery_.certify(object, *registry);
    if (!target)
        throw target.error();
    const auto same = [&](const ObjectDiscovery::Resolved& kept) {
        const auto live = discovery_.recertify(kept, *registry);
        return live && live->serial == kept.serial && live->klass == kept.klass && live->name == kept.name &&
               live->outer == kept.outer;
    };
    auto key = std::pair(target->klass, std::string(function));
    if (const auto known = questions_.find(key); known != questions_.end()) {
        if (same(known->second.klass) && same(known->second.function))
            return known->second;
        questions_.erase(known);
    }
    Observation out;
    out.registry = *registry;
    auto* method = function_named(out, target->klass, function);
    if (!method)
        fail(Code::PathNotFound, ObjectReflection::no_function(
                                     out, target->klass, object_path_cached(out, target->klass), function));
    const auto owner = discovery_.certify(target->klass, *registry);
    const auto asked = discovery_.certify(method, *registry);
    if (!owner || !asked)
        throw owner ? asked.error() : owner.error();
    Question found;
    found.klass = owner.value();
    found.function = asked.value();
    found.actor = is_a(out, object, "/Script/Engine.Actor");
    const auto& layout = bindings_.reflection_layout();
    found.parameter_bytes = required<std::uint16_t>(method, layout.function_parameter_bytes);
    found.parameters = parameters(out, method);
    for (auto* field : found.parameters) {
        const auto& info = metadata(out, field);
        found.managed |= (info.flags & plain_flags) != plain_flags;
        if (info.type == "StructProperty" && (info.flags & return_flag)) {
            found.structure = required<void*>(field, layout.property_inner);
            found.returned = info.offset;
        } else {
            auto& given = is_input(info) ? found.inputs : found.outputs;
            const auto more = slots(field, info, function);
            given.insert(given.end(), more.begin(), more.end());
        }
    }
    return questions_.emplace(std::move(key), std::move(found)).first->second;
}

core::Result<std::vector<std::int64_t>> EngineLibraries::ask(void* object, std::string_view function,
                                                             std::span<const std::int64_t> inputs,
                                                             std::span<const std::string_view> fields) {
    try {
        if (!bindings_.on_game_thread())
            fail(Code::NotReady, "the engine is asked on the game thread only");
        std::optional<platform::ReadScope> reads(std::in_place);
        auto& known = question(object, function);
        if (inputs.size() != known.inputs.size() || fields.empty() == (known.structure != nullptr))
            fail(Code::InvalidArgument, std::string(function) + " takes or gives something else");
        const auto entry = dispatcher_.certify(object, known.actor);
        if (!entry)
            throw entry.error();
        reads.reset();
        std::unique_ptr<std::max_align_t[]> plain_frame;
        std::optional<ManagedValueBridge::ParameterFrame> frame;
        if (known.managed)
            frame = bridge_.parameter_frame(known.parameter_bytes, known.parameters);
        else
            plain_frame =
                std::make_unique<std::max_align_t[]>(known.parameter_bytes / sizeof(std::max_align_t) + 1);
        auto* data = static_cast<std::uint8_t*>(frame ? frame->data() : plain_frame.get());
        for (std::size_t i = 0; i < inputs.size(); ++i)
            std::memcpy(data + known.inputs[i].offset, &inputs[i],
                        static_cast<std::size_t>(known.inputs[i].size));
        dispatch(entry.value(), object, known.function.object, function, data, [&] {
            if (frame)
                frame->quarantine();
            else
                static_cast<void>(plain_frame.release());
        });
        std::vector<std::int64_t> answers;
        const auto take = [&](const Question::Slot& slot) {
            if (slot.list) {
                const auto& layout = bindings_.reflection_layout();
                const auto* entries = required<const std::int64_t*>(data, slot.offset + layout.array_data);
                const auto count = required<std::int32_t>(data, slot.offset + layout.array_num);
                for (std::int32_t i = 0; i < count; ++i)
                    answers.push_back(required<std::int64_t>(entries + i, 0));
                return;
            }
            std::int64_t value{};
            std::memcpy(&value, data + slot.offset, static_cast<std::size_t>(slot.size));
            answers.push_back(slot.size == 4 ? static_cast<std::int32_t>(value) : value);
        };
        if (fields.empty())
            for (const auto& slot : known.outputs)
                take(slot);
        for (const auto path : fields) {
            auto field = known.fields.find(path);
            if (field == known.fields.end()) {
                std::string why;
                auto* returned = data + known.returned;
                const auto leaf = resolve_leaf(bindings_, known.structure, returned, path, why);
                if (!leaf || leaf->dynamic_storage)
                    fail(Code::PathNotFound,
                         std::string(function) + " gives no " + std::string(path) + ": " + why);
                auto slot = plain(bindings_.property(leaf->property), function);
                slot.offset = static_cast<std::uint8_t*>(leaf->address) - data;
                field = known.fields.emplace(path, slot).first;
            }
            take(field->second);
        }
        if (frame)
            frame->cleanup();
        return answers;
    } catch (const Error& failure) {
        return failure;
    } catch (const std::exception& failure) {
        return error(Code::ReadFailed, failure.what());
    }
}

core::Result<std::int64_t> EngineLibraries::name(const std::string& text) {
    try {
        return std::bit_cast<std::int64_t>(bridge_.make_name(text));
    } catch (const std::exception& failure) {
        return error(Code::InvalidArgument, failure.what());
    }
}
std::string EngineLibraries::name(std::int64_t bits) {
    return bindings_.name(std::bit_cast<Name>(bits));
}
core::Result<std::vector<std::int64_t>> EngineLibraries::names(void* object, std::string_view list,
                                                               std::string_view field) {
    try {
        const platform::ReadScope reads;
        const auto registry = bindings_.registry();
        if (!registry)
            fail(Code::NotReady, "object registry unavailable");
        Observation out;
        out.registry = *registry;
        const auto entries = array(out, object, list);
        std::vector<std::int64_t> found;
        if (!entries.count)
            return found;
        std::string why;
        auto* structure = required<void*>(entries.inner, bindings_.reflection_layout().property_inner);
        const auto leaf = resolve_leaf(bindings_, structure, entries.data, field, why);
        if (!leaf || leaf->type != "NameProperty")
            fail(Code::PathNotFound,
                 std::string(list) + " has no name at " + std::string(field) + ": " + why);
        const auto offset =
            static_cast<std::uint8_t*>(leaf->address) - static_cast<std::uint8_t*>(entries.data);
        for (std::int32_t i = 0; i < entries.count; ++i)
            found.push_back(required<std::int64_t>(element(entries, i), offset));
        return found;
    } catch (const Error& failure) {
        return failure;
    } catch (const std::exception& failure) {
        return error(Code::ReadFailed, failure.what());
    }
}

void* EngineLibraries::still_there(const ObjectDiscovery::Resolved& found, std::string_view path) {
    const platform::ReadScope reads;
    const auto registry = bindings_.registry();
    const auto live = registry ? discovery_.recertify(found, *registry)
                               : core::Result<ObjectDiscovery::Resolved>(error(Code::NotReady, {}));
    return live && has_path(bindings_, live->object, path) ? live->object : nullptr;
}

void* EngineLibraries::object_at(Function& known, const std::string& path) {
    const auto text = to_property_text({{PropertyString{path}}});
    if (!text)
        throw text.error();
    void* object{};
    call(
        known, [&](void* input) { bridge_.import(known.input, text.value(), input, nullptr); },
        [&](const void* output) {
            const auto found = platform::safe_read<void*>(output);
            if (!found)
                fail(Code::ReadFailed, "the engine's lookup result is unreadable");
            object = *found;
        });
    return object;
}

core::Result<void*> EngineLibraries::load(const std::string& path) {
    try {
        return object_at(load_, path);
    } catch (const Error& failure) {
        return failure;
    } catch (const std::exception& failure) {
        return error(Code::ReadFailed, failure.what());
    }
}

core::Result<void*> EngineLibraries::find(const std::string& path) {
    try {
        if (const auto known = bindings_.on_game_thread() ? found_.find(path) : found_.end();
            known != found_.end()) {
            if (auto* object = still_there(known->second, path))
                return object;
            found_.erase(known);
        }
        auto* object = object_at(find_, path);
        if (const auto found = object ? discovery_.certify(object) : error(Code::NotFound, {})) {
            if (found_.size() >= sweep_at_) {
                std::erase_if(found_,
                              [&](const auto& known) { return !still_there(known.second, known.first); });
                sweep_at_ = std::max<std::size_t>(256, found_.size() * 2);
            }
            found_.insert_or_assign(path, found.value());
        }
        return object;
    } catch (const Error& failure) {
        return failure;
    } catch (const std::exception& failure) {
        return error(Code::ReadFailed, failure.what());
    }
}

void* EngineLibraries::kept(Observation& out, void* object, Kept& at) {
    auto* klass = required<void*>(object, bindings_.reflection_layout().object_class);
    if (klass != at.klass) {
        static_cast<void>(object_field(out, object, at.name));
        at.offset = metadata(out, field(out, klass, at.name)).offset;
        at.klass = klass;
    }
    return required<void*>(object, at.offset);
}

core::Result<void*> EngineLibraries::world() {
    try {
        const auto registry = bindings_.registry();
        if (!registry)
            fail(Code::NotReady, "object registry unavailable");
        Observation out;
        out.registry = *registry;
        if (!engine_) {
            void* subsystem{};
            call(
                subsystem_,
                [&](void* input) {
                    bridge_.import(subsystem_.input, "\"/Script/Engine.HLODEngineSubsystem\"", input,
                                   nullptr);
                },
                [&](const void* output) {
                    subsystem = platform::safe_read<void*>(output).value_or(nullptr);
                });
            const auto record = subsystem ? bindings_.object(subsystem) : std::nullopt;
            if (!record || !record->outer || !is_a(out, record->outer, "/Script/Engine.Engine"))
                fail(Code::NotReady, "the engine is not there yet");
            engine_ = record->outer;
        }
        const platform::ReadScope reads;
        auto* viewport = kept(out, engine_, viewport_);
        auto* world = viewport ? kept(out, viewport, world_) : nullptr;
        if (!world)
            fail(Code::NotReady, "the game has no world yet");
        reference(out, world);
        return world;
    } catch (const Error& failure) {
        return failure;
    } catch (const std::exception& failure) {
        return error(Code::ReadFailed, failure.what());
    }
}

core::Result<double> EngineLibraries::console_variable(const std::string& name, bool whole) {
    try {
        const auto text = to_property_text({{PropertyString{name}}});
        if (!text)
            return text.error();
        auto& asked = whole ? whole_variable_ : real_variable_;
        double number{};
        call(
            asked, [&](void* input) { bridge_.import(asked.input, text.value(), input, nullptr); },
            [&](const void* output) {
                number = whole ? required<std::int32_t>(output, 0) : required<float>(output, 0);
            });
        return number;
    } catch (const Error& failure) {
        return failure;
    } catch (const std::exception& failure) {
        return error(Code::ReadFailed, failure.what());
    }
}

std::string EngineLibraries::shown_text(const void* text) {
    std::string shown;
    call(
        text_, [&](void* input) { bridge_.copy_property(text_.input, input, text); },
        [&](const void* output) { shown = read_string(bindings_, output); });
    return shown;
}

}
