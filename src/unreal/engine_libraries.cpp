#include "unreal/engine_libraries.hpp"

#include "platform/services.hpp"
#include "unreal/engine_text.hpp"
#include "unreal/property_text.hpp"
#include "unreal/value_reader.hpp"
#include <algorithm>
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
    for (auto* field : field_chain(out, found.function)) {
        certify_field(out, field);
        const auto& info = metadata(out, field);
        if (!(info.flags & 0x80u))
            continue;
        const bool returned = (info.flags & 0x400u) != 0;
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
    const auto dispatch = [&] {
        const Asking asking;
        return dispatcher_.invoke(known.entry, known.object, known.function, data);
    }();
    if (!dispatch.returned) {
        if (dispatch.entered)
            frame.quarantine();
        fail(Code::Faulted, std::string(known.name) + " did not return");
    }
    take(data + known.output_offset);
    frame.cleanup();
}

void* EngineLibraries::still_there(const ObjectDiscovery::Resolved& found, std::string_view path) {
    const platform::ReadScope reads;
    const auto registry = bindings_.registry();
    const auto live = registry ? discovery_.recertify(found, *registry)
                               : core::Result<ObjectDiscovery::Resolved>(error(Code::NotReady, {}));
    return live && has_path(bindings_, live->object, path) ? live->object : nullptr;
}

core::Result<void*> EngineLibraries::find(const std::string& path) {
    try {
        if (const auto known = bindings_.on_game_thread() ? found_.find(path) : found_.end();
            known != found_.end()) {
            if (auto* object = still_there(known->second, path))
                return object;
            found_.erase(known);
        }
        const auto text = to_property_text({{PropertyString{path}}});
        if (!text)
            return text.error();
        void* object{};
        call(
            find_, [&](void* input) { bridge_.import(find_.input, text.value(), input, nullptr); },
            [&](const void* output) {
                const auto found = platform::safe_read<void*>(output);
                if (!found)
                    fail(Code::ReadFailed, "the engine's lookup result is unreadable");
                object = *found;
            });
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
        auto* viewport = object_field(out, engine_, "GameViewport");
        auto* world = viewport ? object_field(out, viewport, "World") : nullptr;
        if (!world)
            fail(Code::NotReady, "the game has no world yet");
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
