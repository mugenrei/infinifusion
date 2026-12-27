#include "unreal/engine_libraries.hpp"

#include "platform/services.hpp"
#include "unreal/engine_text.hpp"
#include "unreal/property_scalar.hpp"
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
std::vector<EngineLibraries::Question::Slot> EngineLibraries::slots(Observation& out, void* field,
                                                                    const PropertyMetadata& info,
                                                                    std::string_view function) {
    if (is_output(info) && (info.type == "TextProperty" || info.type == "StrProperty"))
        return {{info.offset, info.element_size, 0,
                 info.type == "TextProperty" ? "TextProperty" : "StrProperty"}};
    if (info.array_dim == 1 && info.type == "ArrayProperty" && is_output(info)) {
        auto each = bindings_.property(required<void*>(field, bindings_.reflection_layout().property_inner));
        each.name = info.name;
        return {{info.offset, info.element_size, plain(each, function).size}};
    }
    if (info.array_dim == 1 && info.type == "StructProperty" && is_input(info)) {
        std::vector<Question::Slot> members;
        for (auto* member :
             fields(out, required<void*>(field, bindings_.reflection_layout().property_inner)))
            for (auto slot : slots(out, member, metadata(out, member), function)) {
                slot.offset += info.offset;
                members.push_back(slot);
            }
        return members;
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

bool EngineLibraries::same(const ObjectDiscovery::Resolved& kept, const ObjectRegistryView& registry) {
    const auto live = discovery_.recertify(kept, registry);
    return live && live->serial == kept.serial && live->klass == kept.klass && live->name == kept.name &&
           live->outer == kept.outer;
}

EngineLibraries::Question& EngineLibraries::question(void* object, std::string_view function) {
    const platform::ReadScope reads;
    const auto registry = bindings_.registry();
    if (!registry)
        fail(Code::NotReady, "object registry unavailable");
    const auto target = discovery_.certify(object, *registry);
    if (!target)
        throw target.error();
    auto key = std::pair(target->klass, std::string(function));
    if (const auto known = questions_.find(key); known != questions_.end()) {
        if (same(known->second.klass, *registry) && same(known->second.function, *registry))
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
            const auto more = slots(out, field, info, function);
            given.insert(given.end(), more.begin(), more.end());
        }
    }
    return questions_.emplace(std::move(key), std::move(found)).first->second;
}

void EngineLibraries::answer(void* object, std::string_view function, std::span<const std::int64_t> inputs,
                             bool structure, const std::function<void(Question&, std::uint8_t*)>& take) {
    if (!bindings_.on_game_thread())
        fail(Code::NotReady, "the engine is asked on the game thread only");
    std::optional<platform::ReadScope> reads(std::in_place);
    auto& known = question(object, function);
    if (inputs.size() != known.inputs.size() || structure != (known.structure != nullptr))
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
    take(known, data);
    if (frame)
        frame->cleanup();
}

core::Result<std::vector<std::int64_t>> EngineLibraries::ask(void* object, std::string_view function,
                                                             std::span<const std::int64_t> inputs,
                                                             std::span<const std::string_view> fields) {
    try {
        std::vector<std::int64_t> answers;
        answer(object, function, inputs, !fields.empty(), [&](Question& known, std::uint8_t* data) {
            for (const auto& slot : fields.empty() ? known.outputs : std::vector<Question::Slot>{}) {
                if (!slot.text.empty())
                    fail(Code::TypeMismatch, std::string(function) + " gives a text");
                if (!slot.entry) {
                    gather({{}, slot.offset, slot.size, {}}, data, {}, answers);
                    continue;
                }
                const auto& layout = bindings_.reflection_layout();
                auto* entries = required<std::uint8_t*>(data, slot.offset + layout.array_data);
                const auto count = required<std::int32_t>(data, slot.offset + layout.array_num);
                for (std::int32_t i = 0; i < count; ++i)
                    gather({{}, std::ptrdiff_t{i} * slot.entry, slot.entry, {}}, entries, {}, answers);
            }
            for (const auto path : fields) {
                auto field = known.fields.find(path);
                if (field == known.fields.end()) {
                    Observation out;
                    out.registry = bindings_.registry().value_or(ObjectRegistryView{});
                    field = known.fields.emplace(path, way(out, known.structure, path)).first;
                }
                gather(field->second, data + known.returned, {}, answers);
            }
        });
        return answers;
    } catch (const Error& failure) {
        return failure;
    } catch (const std::exception& failure) {
        return error(Code::ReadFailed, failure.what());
    }
}

core::Result<std::string> EngineLibraries::ask_text(void* object, std::string_view function,
                                                    std::span<const std::int64_t> inputs,
                                                    std::string_view field) {
    try {
        std::string found;
        answer(object, function, inputs, !field.empty(), [&](Question& known, std::uint8_t* data) {
            if (field.empty() && known.outputs.size() == 1)
                found = text_at(known.outputs[0].text, data + known.outputs[0].offset);
            else if (known.structure) {
                Observation out;
                out.registry = bindings_.registry().value_or(ObjectRegistryView{});
                const auto to = way(out, known.structure, field);
                bool counted{};
                found = text_at(to.text, follow(to, data + known.returned, {}, counted).at(0));
            } else
                fail(Code::InvalidArgument, std::string(function) + " gives something else");
        });
        return found;
    } catch (const Error& failure) {
        return failure;
    } catch (const std::exception& failure) {
        return error(Code::ReadFailed, failure.what());
    }
}

EngineLibraries::Way EngineLibraries::way(Observation& out, void* structure, std::string_view path) {
    const auto& layout = bindings_.reflection_layout();
    Way found;
    for (std::string_view rest = path; !rest.empty();) {
        const auto cut = rest.find('.');
        auto name = rest.substr(0, cut);
        rest = cut == rest.npos ? std::string_view{} : rest.substr(cut + 1);
        const bool list = name.ends_with("[]");
        if (list)
            name.remove_suffix(2);
        if (!structure)
            fail(Code::TypeMismatch, std::string(path) + ": there is nothing in what comes before " +
                                         std::string(name));
        auto* property = field(out, structure, name, true);
        if (!property)
            fail(Code::PathNotFound, std::string(path) + ": " + no_field(bindings_, structure, name));
        auto info = metadata(out, property);
        found.leaf += info.offset;
        if (list) {
            if (info.type != "ArrayProperty")
                fail(Code::TypeMismatch, std::string(path) + ": " + info.name + " is no list");
            property = required<void*>(property, layout.property_inner);
            info = bindings_.property(property);
            found.lists.push_back({found.leaf, info.element_size});
            found.leaf = 0;
        }
        structure = info.type == "StructProperty" ? required<void*>(property, layout.property_inner) : nullptr;
        if (!rest.empty())
            continue;
        for (const auto type : {std::string_view("TextProperty"), std::string_view("StrProperty")})
            if (info.type == type)
                found.text = type;
        found.size = found.text.empty() ? plain(info, path).size : info.element_size;
    }
    return found;
}

std::vector<std::uint8_t*> EngineLibraries::follow(const Way& to, void* base,
                                                   std::span<const std::int32_t> at, bool& counted) {
    const auto& layout = bindings_.reflection_layout();
    if (at.size() > to.lists.size() || to.lists.size() > at.size() + 1)
        fail(Code::InvalidArgument, "one list of a path is answered whole, and the others by an entry");
    auto* place = static_cast<std::uint8_t*>(base);
    std::vector<std::uint8_t*> found;
    for (std::size_t i = 0; i < to.lists.size(); ++i) {
        const auto& list = to.lists[i];
        auto* data = required<std::uint8_t*>(place, list.offset + layout.array_data);
        const auto count = required<std::int32_t>(place, list.offset + layout.array_num);
        if (i == at.size()) {
            counted = true;
            for (std::int32_t entry = 0; entry < count; ++entry)
                found.push_back(data + std::ptrdiff_t{entry} * list.stride + to.leaf);
            return found;
        }
        if (at[i] < 0 || at[i] >= count)
            fail(Code::OutOfRange, "the list has " + std::to_string(count) + " entries, not one at " +
                                       std::to_string(at[i]));
        place = data + std::ptrdiff_t{at[i]} * list.stride;
    }
    return {place + to.leaf};
}

void EngineLibraries::gather(const Way& to, void* base, std::span<const std::int32_t> at,
                             std::vector<std::int64_t>& out) {
    if (!to.text.empty())
        fail(Code::TypeMismatch, "a text is no number");
    bool counted{};
    const auto places = follow(to, base, at, counted);
    if (counted)
        out.push_back(static_cast<std::int64_t>(places.size()));
    if (places.empty())
        return;

    const auto size = static_cast<std::size_t>(to.size);
    if (!platform::is_readable_range(places.front(),
                                     static_cast<std::size_t>(places.back() - places.front()) + size))
        fail(Code::ReadFailed, "the numbers of the list are unreadable");
    for (const auto* place : places) {
        const auto number = [&]<class T>(T value) {
            std::memcpy(&value, place, sizeof(value));
            return static_cast<std::int64_t>(value);
        };
        out.push_back(size == 1   ? number(std::uint8_t{})
                      : size == 2 ? number(std::uint16_t{})
                      : size == 4 ? number(std::int32_t{})
                                  : number(std::int64_t{}));
    }
}

std::string EngineLibraries::text_at(std::string_view type, const void* address) {
    if (type == "TextProperty")
        return shown_text(address);
    if (type != "StrProperty")
        fail(Code::TypeMismatch, "that is no text");
    return read_string(bindings_, address);
}

const EngineLibraries::Way& EngineLibraries::way_in(void* object, std::string_view path) {
    if (!bindings_.on_game_thread())
        fail(Code::NotReady, "the engine is read on the game thread only");
    const auto registry = bindings_.registry();
    if (!registry)
        fail(Code::NotReady, "object registry unavailable");
    const auto target = discovery_.certify(object, *registry);
    if (!target)
        throw target.error();
    auto known = known_ways_.find(target->klass);
    if (known != known_ways_.end() && !same(known->second.klass, *registry)) {
        known_ways_.erase(known);
        known = known_ways_.end();
    }
    if (known == known_ways_.end()) {
        const auto klass = discovery_.certify(target->klass, *registry);
        if (!klass)
            throw klass.error();
        known = known_ways_.emplace(target->klass, Known{klass.value(), {}}).first;
    }
    auto& ways = known->second.ways;
    if (const auto found = ways.find(path); found != ways.end())
        return found->second;
    Observation out;
    out.registry = *registry;
    return ways.emplace(std::string(path), way(out, target->klass, path)).first->second;
}

core::Result<std::vector<std::int64_t>> EngineLibraries::look(void* object,
                                                              std::span<const std::string_view> paths,
                                                              std::span<const std::int32_t> at) {
    try {
        const platform::ReadScope reads;
        std::vector<std::int64_t> found;
        for (const auto path : paths)
            gather(way_in(object, path), object, at, found);
        return found;
    } catch (const Error& failure) {
        return failure;
    } catch (const std::exception& failure) {
        return error(Code::ReadFailed, failure.what());
    }
}

core::Result<std::string> EngineLibraries::look_text(void* object, std::string_view path,
                                                     std::span<const std::int32_t> at) {
    try {
        bool counted{};
        const auto& to = way_in(object, path);
        const auto places = follow(to, object, at, counted);
        if (counted)
            fail(Code::InvalidArgument, std::string(path) + " is a whole list");
        return text_at(to.text, places.at(0));
    } catch (const Error& failure) {
        return failure;
    } catch (const std::exception& failure) {
        return error(Code::ReadFailed, failure.what());
    }
}

core::Error EngineLibraries::put(void* object, std::string_view path, std::span<const std::int32_t> at,
                                 std::span<const std::int64_t> values) {
    try {
        bool counted{};
        const auto& to = way_in(object, path);
        const auto places = follow(to, object, at, counted);
        if (!to.text.empty() || places.size() != values.size())
            fail(Code::InvalidArgument, std::string(path) + " holds " + std::to_string(places.size()) +
                                            " numbers, not " + std::to_string(values.size()));
        const auto size = static_cast<std::size_t>(to.size);
        for (auto* place : places)
            if (!platform::is_writable_range(place, size))
                fail(Code::WriteFailed, std::string(path) + " is not writable");
        for (std::size_t i = 0; i < places.size(); ++i)
            std::memcpy(places[i], &values[i], size);
        return {};
    } catch (const Error& failure) {
        return failure;
    } catch (const std::exception& failure) {
        return error(Code::WriteFailed, failure.what());
    }
}

void EngineLibraries::import_at(void* structure, void* data, std::string_view path, std::string_view text) {
    std::string why;
    const auto leaf = resolve_leaf(bindings_, structure, data, path, why, false, true);
    if (!leaf)
        fail(Code::PathNotFound, why);

    bridge_.import(leaf->property, text, leaf->address, nullptr, path.back() == ']');
}
core::Error EngineLibraries::set(void* object, std::string_view path, std::string_view text) {
    try {
        const auto target = discovery_.certify(object);
        if (!target)
            throw target.error();
        import_at(target->klass, object, path, text);
        return {};
    } catch (const Error& failure) {
        return failure;
    } catch (const std::exception& failure) {
        return error(Code::TypeMismatch, failure.what());
    }
}
core::Error EngineLibraries::set_shown(void* object, std::string_view path, std::string_view text) {
    try {
        const auto registry = bindings_.registry();
        if (!registry)
            fail(Code::NotReady, "object registry unavailable");
        const auto target = discovery_.certify(object, *registry);
        if (!target)
            throw target.error();
        const auto property = path.substr(0, path.find_first_of(".["));

        const bool marked =
            property.size() > 1 && property[0] == 'b' && property[1] >= 'A' && property[1] <= 'Z';
        const auto name = "Set" + std::string(property.substr(marked ? 1 : 0));
        Observation out;
        out.registry = *registry;
        auto* function = function_named(out, target->klass, name);
        if (!function)
            fail(Code::PathNotFound, ObjectReflection::no_function(
                                         out, target->klass, object_path_cached(out, target->klass), name));
        const auto taken = parameters(out, function);
        if (taken.size() != 1 || !is_input(metadata(out, taken[0])))
            fail(Code::PathNotFound, name + " takes more than one value");
        const auto info = metadata(out, taken[0]);
        const auto& layout = bindings_.reflection_layout();
        const auto entry = dispatcher_.certify(object, false);
        if (!entry)
            throw entry.error();
        auto frame = bridge_.parameter_frame(
            required<std::uint16_t>(function, layout.function_parameter_bytes), taken);
        auto* given = static_cast<std::uint8_t*>(frame.data()) + info.offset;
        if (auto* own =
                info.type == "StructProperty" ? find_field(bindings_, target->klass, property) : nullptr) {
            const auto held = bindings_.property(own);
            if (held.type == info.type && required<void*>(own, layout.property_inner) ==
                                              required<void*>(taken[0], layout.property_inner))
                bridge_.copy_property(taken[0], given,
                                      static_cast<const std::uint8_t*>(object) + held.offset);
        }
        import_at(function, frame.data(), info.name + std::string(path.substr(property.size())), text);
        dispatch(entry.value(), object, function, name, frame.data(), [&] { frame.quarantine(); });
        frame.cleanup();
        return {};
    } catch (const Error& failure) {
        return failure;
    } catch (const std::exception& failure) {
        return error(Code::TypeMismatch, failure.what());
    }
}

core::Result<std::vector<core::EnumEntry>> EngineLibraries::enumeration(const std::string& path) {
    const auto found = find(path);
    if (!found)
        return found.error();
    return found.value() ? enum_entries(bindings_, found.value())
                         : error(Code::NotFound, path + " is not there yet");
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
