#include "unreal/object_reflection.hpp"
#include "core/suggest.hpp"
#include "formats/json.hpp"
#include "platform/services.hpp"
#include "unreal/reflected_name.hpp"
#include <algorithm>
#include <cstring>
#include <limits>

namespace infinifusion::unreal {
using json::quote;

ObjectReflection::RecordScope::RecordScope(ObjectReflection& owner, Observation& out) noexcept
    : owner(owner), previous(owner.recording_) {
    owner.recording_ = &out;
}

ObjectReflection::RecordScope::~RecordScope() {
    owner.recording_ = previous;
}

ObjectReflection::Error ObjectReflection::error(Code code, std::string message) {
    return core::make_error(code, std::move(message));
}

[[noreturn]] void ObjectReflection::fail(Code code, std::string message) {
    throw error(code, std::move(message));
}

ObjectReflection::ObjectReflection(ReflectionBindings& bindings, ObjectDiscovery& discovery) noexcept
    : bindings_(bindings), discovery_(discovery) {}

const void* ObjectReflection::address(const void* base, std::ptrdiff_t offset) noexcept {
    if (!base || offset < 0)
        return nullptr;
    const auto raw = reinterpret_cast<std::uintptr_t>(base);
    const auto amount = static_cast<std::uintptr_t>(offset);
    if (raw > std::numeric_limits<std::uintptr_t>::max() - amount)
        return nullptr;
    return reinterpret_cast<const void*>(raw + amount);
}

void ObjectReflection::record_read(const void* base, std::ptrdiff_t offset,
                                   std::span<const std::byte> source) {
    if (!recording_)
        return;
    if (source.empty() || source.size() > 80)
        fail(Code::LimitExceeded, "object role source certificate field size limit");
    const auto* read_address = address(base, offset);
    if (!read_address)
        fail(Code::ReadFailed, "inspection reflected address invalid");
    const auto [found, inserted] = recording_->read_indices.emplace(read_address, recording_->reads.size());
    if (inserted) {
        ReadFact fact;
        fact.address = read_address;
        fact.size = static_cast<std::uint8_t>(source.size());
        std::memcpy(fact.bytes.data(), source.data(), source.size());
        recording_->reads.push_back(fact);
        return;
    }
    auto& fact = recording_->reads[found->second];
    const auto compared = std::min<std::size_t>(fact.size, source.size());
    if (std::memcmp(fact.bytes.data(), source.data(), compared))
        fail(Code::LifetimeUnverifiable, "object role changed during observation");
    if (source.size() > fact.size) {
        fact.size = static_cast<std::uint8_t>(source.size());
        std::memcpy(fact.bytes.data(), source.data(), source.size());
    }
}

std::array<std::uint8_t, 80> ObjectReflection::required_bytes(const void* base, std::size_t size) {
    std::array<std::uint8_t, 80> bytes{};
    if (!base || size == 0 || size > bytes.size())
        fail(Code::ReadFailed, "inspection reflected layout extent invalid");
    auto output = std::span<std::byte>(reinterpret_cast<std::byte*>(bytes.data()), size);
    if (!bindings_.read_memory(base, output))
        fail(Code::ReadFailed, "inspection reflected layout unreadable");
    record_read(base, 0, std::span<const std::byte>(reinterpret_cast<const std::byte*>(bytes.data()), size));
    return bytes;
}

void ObjectReflection::reference(Observation& out, void* object, const ObjectDiscovery::Resolved* known) {
    if (out.certified.contains(object))
        return;

    std::vector<std::pair<void*, ObjectDiscovery::Resolved>> chain;
    for (auto* current = object; current;) {
        if (out.certified.contains(current)) {
            break;
        }
        if (std::ranges::find(chain, current, &decltype(chain)::value_type::first) != chain.end())
            fail(Code::LimitExceeded, "inspection outer chain cycle");
        ObjectDiscovery::Resolved live;
        if (current == object && known && known->object == object) {
            live = *known;
        } else {
            const auto certified = discovery_.certify(current, out.registry);
            if (!certified)
                throw certified.error();
            live = certified.value();
        }
        chain.emplace_back(current, live);
        if (recording_ == &out)
            out.references.push_back(live);
        const auto name = live.name;
        out.trace.insert(
            out.trace.end(),
            {reinterpret_cast<std::uintptr_t>(current), static_cast<std::uintptr_t>(live.index),
             static_cast<std::uintptr_t>(live.serial), reinterpret_cast<std::uintptr_t>(live.klass),
             live.flags, static_cast<std::uintptr_t>(name.comparison_index),
             static_cast<std::uintptr_t>(name.number), reinterpret_cast<std::uintptr_t>(live.outer)});
        current = live.outer;
    }
    out.certified.insert(chain.begin(), chain.end());
}

const std::string& ObjectReflection::object_path_cached(Observation& out, void* object) {
    reference(out, object);
    const auto old = out.object_paths.find(object);
    if (old != out.object_paths.end())
        return old->second;

    std::vector<std::string_view> parts;
    for (auto* current = object; current; current = out.certified.at(current).outer) {
        const auto& name = bindings_.name(out.certified.at(current).name);
        if (name.empty())
            fail(Code::NotReady, "inspection object path unavailable");
        parts.push_back(name);
    }
    std::string text;
    for (auto part = parts.rbegin(); part != parts.rend(); ++part) {
        if (part != parts.rbegin())
            text.push_back(part - parts.rbegin() == 2 ? ':' : '.');
        text += *part;
    }
    out.paths.push_back(text);
    return out.object_paths.emplace(object, std::move(text)).first->second;
}

std::string ObjectReflection::path_inside(Observation& out, void* outer, std::string_view name) {
    if (!outer)
        return std::string(name);
    const auto& path = object_path_cached(out, outer);
    auto* above = out.certified.at(outer).outer;
    return path + (above && !out.certified.at(above).outer ? ':' : '.') + std::string(name);
}

const std::string& ObjectReflection::object_name_cached(Observation& out, void* object) {
    reference(out, object);
    const auto old = out.object_names.find(object);
    if (old != out.object_names.end())
        return old->second;
    return out.object_names.emplace(object, bindings_.name(out.certified.at(object).name)).first->second;
}

std::string ObjectReflection::path(Observation& out, void* object) {
    return object ? quote(object_path_cached(out, object)) : "null";
}

const std::vector<void*>& ObjectReflection::hierarchy(Observation& out, void* klass) {
    const auto old = out.hierarchies.find(klass);
    if (old != out.hierarchies.end())
        return old->second;
    const auto root = klass;
    std::vector<void*> result;
    std::unordered_set<void*> seen;
    while (klass) {
        if (!seen.insert(klass).second)
            fail(Code::LimitExceeded, "inspection class hierarchy cycle/limit");
        reference(out, klass);
        result.push_back(klass);
        klass = required<void*>(klass, bindings_.reflection_layout().fields.super);
    }
    return out.hierarchies.emplace(root, std::move(result)).first->second;
}

bool ObjectReflection::is_a(Observation& out, void* object, std::string_view qualified) {
    reference(out, object);
    return base_class(bindings_, required<void*>(object, bindings_.reflection_layout().object_class),
                      qualified) != nullptr;
}

std::vector<void*> ObjectReflection::functions(Observation& out, void* klass) {
    std::unordered_set<void*> seen;
    std::unordered_set<std::string> names;
    std::vector<void*> result;
    const auto next = bindings_.reflection_layout().ufield_next;
    const auto first = bindings_.reflection_layout().structure_children;
    for (auto* current : hierarchy(out, klass)) {
        auto* child = required<void*>(current, first);
        while (child) {
            if (!seen.insert(child).second)
                fail(Code::LimitExceeded, "reflected UField function chain cycle/limit");
            reference(out, child);
            if (is_a(out, child, "/Script/CoreUObject.Function") &&
                names.insert(object_name_cached(out, child)).second)
                result.push_back(child);
            child = required<void*>(child, next);
        }
    }
    return result;
}

void* ObjectReflection::function_named(Observation& out, void* klass, std::string_view name) {
    const platform::ReadScope reads;
    const auto same = [&](const ObjectDiscovery::Resolved& kept) {
        const auto live = discovery_.certify(kept.object, out.registry);
        return live && live->index == kept.index && live->serial == kept.serial &&
               live->klass == kept.klass && live->name == kept.name && live->outer == kept.outer;
    };
    if (const auto known = known_functions_.find(klass); known != known_functions_.end()) {
        const auto function = known->second.functions.find(name);
        if (!same(known->second.klass))
            known_functions_.erase(known);
        else if (function != known->second.functions.end() && same(function->second))
            return function->second.object;
    }
    auto* function = search_function(out, klass, name);
    const auto owner = discovery_.certify(klass, out.registry);
    const auto found = discovery_.certify(function, out.registry);
    if (owner && found) {
        auto& known = known_functions_[klass];
        known.klass = owner.value();
        known.functions.insert_or_assign(std::string(name), found.value());
    }
    return function;
}

std::string ObjectReflection::no_function(Observation& out, void* klass, std::string_view shown,
                                          std::string_view name) {
    std::vector<std::string> names;
    for (auto* function : functions(out, klass))
        if (const auto& known = object_name_cached(out, function); !known.starts_with("ExecuteUbergraph"))
            names.push_back(known);
    return std::string(shown) + " has no function " + std::string(name) + core::known_names(name, names);
}

void* ObjectReflection::search_function(Observation& out, void* klass, std::string_view name) {
    const auto& layout = bindings_.reflection_layout();
    constexpr std::ptrdiff_t entry_size = 16, entry_blueprint = 12;
    for (auto* current : hierarchy(out, klass)) {
        if (auto* own = own_function(out, current, name))
            return own;
        const auto count = required<std::int32_t>(current, layout.class_interfaces + layout.array_num);
        auto* entries =
            count > 0 ? required<void*>(current, layout.class_interfaces + layout.array_data) : nullptr;
        for (std::int32_t i = 0; i < count; ++i) {
            auto* interface = required<void*>(entries, i * entry_size);
            auto* found = interface ? search_function(out, interface, name) : nullptr;

            constexpr std::uint32_t native = 0x400;
            if (found && !(required<std::uint8_t>(entries, i * entry_size + entry_blueprint) &&
                           (required<std::uint32_t>(found, layout.function_flags) & native)))
                return found;
        }
    }
    return nullptr;
}

void* ObjectReflection::own_function(Observation& out, void* klass, std::string_view name) {
    std::unordered_set<void*> seen;
    const auto next = bindings_.reflection_layout().ufield_next;
    const auto first = bindings_.reflection_layout().structure_children;
    for (auto* child = required<void*>(klass, first); child; child = required<void*>(child, next)) {
        if (!seen.insert(child).second)
            fail(Code::LimitExceeded, "reflected UField function chain cycle/limit");
        const auto record = bindings_.object(child);
        if (!record)
            fail(Code::ReadFailed, "reflected UField header unreadable");
        if (reflected_name_equal(bindings_.name(record->name), name) &&
            is_a(out, child, "/Script/CoreUObject.Function"))
            return child;
    }
    return nullptr;
}

const PropertyMetadata& ObjectReflection::metadata(Observation& out, void* property) {
    const auto old = out.metadata.find(property);
    if (old != out.metadata.end())
        return old->second;
    const auto& layout = bindings_.reflection_layout();
    const auto extent = layout.property.extent;
    if (!extent || extent > 80)
        fail(Code::ReadFailed, "inspection property header extent invalid");
    const auto header_bytes = required_bytes(property, extent);
    const auto decoded =
        decode_property_header(std::span<const std::uint8_t>(header_bytes.data(), extent), layout.property);
    if (!decoded)
        fail(Code::ReadFailed, "inspection property header incompatible");
    std::string field_type;
    if (decoded->field_class) {
        const auto field_class = reinterpret_cast<void*>(static_cast<std::uintptr_t>(decoded->field_class));
        const auto class_name = required<Name>(field_class, layout.field_class_name);
        field_type = bindings_.name(class_name);
        if (field_type.empty())
            fail(Code::ReadFailed, "inspection FFieldClass name unavailable");
    }
    const auto reflected_name = bindings_.name({decoded->name_index, decoded->name_number});
    if (reflected_name.empty())
        fail(Code::ReadFailed, "inspection FProperty name unavailable");
    auto info = bindings_.property(property);
    if (info.address != property || info.name != reflected_name ||
        (!field_type.empty() && info.type != field_type) || info.array_dim != decoded->array_dim ||
        info.element_size != decoded->element_size || info.offset != decoded->offset ||
        info.flags != decoded->flags)
        fail(Code::LifetimeUnverifiable, "inspection property metadata disagrees with copied header");
    const auto& copied = out.metadata.emplace(property, std::move(info)).first->second;
    if (recording_ == &out)
        out.properties.emplace_back(property, copied);
    return copied;
}

const std::vector<void*>& ObjectReflection::field_chain(Observation& out, void* structure) {
    const auto old = out.property_lists.find(structure);
    if (old != out.property_lists.end())
        return old->second;
    const auto& classes = hierarchy(out, structure);
    const auto& layout = bindings_.reflection_layout().fields;
    std::vector<void*> result;
    std::unordered_set<void*> seen;
    for (auto* klass : classes) {
        auto* field = required<void*>(klass, static_cast<std::ptrdiff_t>(layout.first_property));
        while (field) {
            if (!seen.insert(field).second)
                fail(Code::LimitExceeded, "inspection FProperty chain cycle/limit");
            const auto next = required<void*>(field, static_cast<std::ptrdiff_t>(layout.next_property));
            const auto field_name = required<Name>(field, static_cast<std::ptrdiff_t>(layout.property_name));
            auto name = bindings_.name(field_name);
            if (name.empty())
                fail(Code::ReadFailed, "inspection FProperty name unavailable");
            out.field_names.emplace(field, std::move(name));
            out.trace.insert(out.trace.end(),
                             {reinterpret_cast<std::uintptr_t>(field), reinterpret_cast<std::uintptr_t>(next),
                              static_cast<std::uintptr_t>(field_name.comparison_index),
                              static_cast<std::uintptr_t>(field_name.number)});
            result.push_back(field);
            field = next;
        }
    }
    return out.property_lists.emplace(structure, std::move(result)).first->second;
}

std::vector<void*> ObjectReflection::parameters(Observation& out, void* function) {
    const auto& layout = bindings_.reflection_layout();
    const auto bytes = required<std::uint16_t>(function, layout.function_parameter_bytes);
    std::vector<void*> result;
    std::unordered_set<void*> seen;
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
            bytes)
            fail(Code::TypeMismatch, "parameter " + info.name + " exceeds the parameter frame");
        result.push_back(property);
    }
    return result;
}

void ObjectReflection::certify_field(Observation& out, void* field) {
    if (out.checked_fields.contains(field))
        return;
    const auto& info = metadata(out, field);
    if (info.name.empty() || info.type.empty() || info.array_dim <= 0 || info.element_size <= 0 ||
        info.offset < 0)
        fail(Code::ReadFailed, "inspection FProperty layout incompatible");
    out.trace.insert(out.trace.end(),
                     {reinterpret_cast<std::uintptr_t>(field), static_cast<std::uintptr_t>(info.array_dim),
                      static_cast<std::uintptr_t>(info.element_size),
                      static_cast<std::uintptr_t>(info.offset), static_cast<std::uintptr_t>(info.flags)});
    out.checked_fields.insert(field);
}

const std::vector<void*>& ObjectReflection::fields(Observation& out, void* structure) {
    const auto& result = field_chain(out, structure);
    for (auto* candidate : result)
        certify_field(out, candidate);
    return result;
}

void* ObjectReflection::field(Observation& out, void* structure, std::string_view name, bool optional) {
    for (auto* candidate : field_chain(out, structure)) {
        if (out.field_names.at(candidate) != name)
            continue;
        certify_field(out, candidate);
        return candidate;
    }
    if (!optional)
        fail(Code::CapabilityUnavailable, "inspection reflected field unavailable: " + std::string(name));
    return nullptr;
}

void* ObjectReflection::object_field(Observation& out, void* object, std::string_view name, bool optional) {
    reference(out, object);
    const auto& layout = bindings_.reflection_layout();
    auto* property = field(out, required<void*>(object, layout.object_class), name, optional);
    if (!property)
        return nullptr;
    const auto& info = metadata(out, property);
    if ((info.type != "ObjectProperty" && info.type != "ClassProperty") || info.array_dim != 1 ||
        info.element_size != static_cast<std::int32_t>(sizeof(void*)))
        fail(Code::TypeMismatch, "inspection reflected object field incompatible: " + std::string(name));
    auto* value = required<void*>(object, info.offset);
    if (value)
        reference(out, value);
    return value;
}

ObjectReflection::Array ObjectReflection::array(Observation& out, void* object, std::string_view name) {
    reference(out, object);
    const auto& layout = bindings_.reflection_layout();
    auto* property = field(out, required<void*>(object, layout.object_class), name);
    const auto& info = metadata(out, property);
    if (layout.array_data < 0 || layout.array_num < 0 || layout.array_max < 0 ||
        layout.array_data >
            std::numeric_limits<std::ptrdiff_t>::max() - static_cast<std::ptrdiff_t>(sizeof(void*)) ||
        layout.array_num >
            std::numeric_limits<std::ptrdiff_t>::max() - static_cast<std::ptrdiff_t>(sizeof(std::int32_t)) ||
        layout.array_max >
            std::numeric_limits<std::ptrdiff_t>::max() - static_cast<std::ptrdiff_t>(sizeof(std::int32_t)))
        fail(Code::ReadFailed, "inspection array layout offsets invalid");
    const auto array_data_end = layout.array_data + static_cast<std::ptrdiff_t>(sizeof(void*));
    const auto array_num_end = layout.array_num + static_cast<std::ptrdiff_t>(sizeof(std::int32_t));
    const auto array_max_end = layout.array_max + static_cast<std::ptrdiff_t>(sizeof(std::int32_t));
    const auto array_extent = std::max({array_data_end, array_num_end, array_max_end});
    if (info.type != "ArrayProperty" || info.array_dim != 1 || info.element_size != array_extent)
        fail(Code::TypeMismatch, "inspection reflected array incompatible: " + std::string(name));
    const auto* header = address(object, info.offset);
    auto* data = required<void*>(header, layout.array_data);
    const auto count = required<std::int32_t>(header, layout.array_num);
    const auto max = required<std::int32_t>(header, layout.array_max);
    auto* inner = required<void*>(property, layout.property_inner);
    if (!inner || count < 0 || max < count || (count && !data))
        fail(Code::ReadFailed, "inspection reflected array header invalid");
    const auto& inner_info = metadata(out, inner);
    const auto stride = inner_info.element_size;
    if (stride <= 0 || inner_info.array_dim != 1)
        fail(Code::ReadFailed, "inspection reflected array inner invalid");
    out.trace.insert(out.trace.end(),
                     {reinterpret_cast<std::uintptr_t>(data), static_cast<std::uintptr_t>(count),
                      static_cast<std::uintptr_t>(max), reinterpret_cast<std::uintptr_t>(inner),
                      static_cast<std::uintptr_t>(stride)});
    return {data, count, inner, stride};
}

void* ObjectReflection::element(const Array& values, std::int32_t index) {
    if (index < 0 || index >= values.count || !values.data || values.stride <= 0)
        return nullptr;
    const auto base = reinterpret_cast<std::uintptr_t>(values.data);
    const auto stride = static_cast<std::uintptr_t>(values.stride);
    const auto ordinal = static_cast<std::uintptr_t>(index);
    if (ordinal && stride > std::numeric_limits<std::uintptr_t>::max() / ordinal)
        return nullptr;
    const auto delta = ordinal * stride;
    if (base > std::numeric_limits<std::uintptr_t>::max() - delta)
        return nullptr;
    return reinterpret_cast<void*>(base + delta);
}

std::string ObjectReflection::optional_scalar(Observation& out, void* object, std::string_view name) {
    const auto& layout = bindings_.reflection_layout();
    auto* property = field(out, required<void*>(object, layout.object_class), name, true);
    if (!property)
        return "null";
    const auto& info = metadata(out, property);
    if (info.type == "NameProperty" && info.array_dim == 1 &&
        info.element_size == static_cast<std::int32_t>(sizeof(Name)))
        return quote(bindings_.name(required<Name>(object, info.offset)));
    if (info.type == "StructProperty" && info.array_dim == 1 && info.element_size == 16) {
        auto* structure = required<void*>(property, layout.property_inner);
        reference(out, structure);
        if (object_path_cached(out, structure) != "/Script/CoreUObject.Guid")
            fail(Code::TypeMismatch, "inspection GUID field has incompatible struct");
        std::string value = "[";
        for (int i = 0; i < 4; ++i) {
            if (i)
                value += ',';
            value += std::to_string(required<std::uint32_t>(object, info.offset + 4 * i));
        }
        return value + ']';
    }
    fail(Code::TypeMismatch, "inspection optional field incompatible: " + std::string(name));
}

void* ObjectReflection::member(Observation& out, void* data, void* property, std::int32_t stride,
                               std::string_view type) {
    const auto& info = metadata(out, property);
    if (info.offset < 0 || info.element_size <= 0 || info.array_dim != 1 || info.element_size > stride ||
        info.offset > stride - info.element_size)
        fail(Code::ReadFailed, "inspection record member range invalid");
    const bool pointer = type == "ObjectProperty" || type == "ClassProperty";
    if ((info.type != type &&
         !(pointer && (info.type == "ObjectProperty" || info.type == "ClassProperty"))) ||
        (pointer && info.element_size != static_cast<std::int32_t>(sizeof(void*))) ||
        (type == "NameProperty" && info.element_size != static_cast<std::int32_t>(sizeof(Name))))
        fail(Code::TypeMismatch, "inspection record member type incompatible");
    const auto base = reinterpret_cast<std::uintptr_t>(data);
    if (info.offset < 0 ||
        base > std::numeric_limits<std::uintptr_t>::max() - static_cast<std::uintptr_t>(info.offset))
        fail(Code::ReadFailed, "inspection record member address invalid");
    return reinterpret_cast<void*>(base + static_cast<std::uintptr_t>(info.offset));
}

void* ObjectReflection::class_default(Observation& out, void* klass) {
    const auto& layout = bindings_.reflection_layout();
    reference(out, klass);
    if (!is_a(out, klass, "/Script/CoreUObject.Class") || !bindings_.class_default_layout_certified())
        fail(Code::CapabilityUnavailable, "class-default layout certificate unavailable");
    auto* object = required<void*>(klass, layout.class_default_object);
    out.trace.push_back(reinterpret_cast<std::uintptr_t>(object));
    if (!object)
        fail(Code::NotReady, "class default object not constructed/loaded");
    reference(out, object);
    if (!(required<std::uint32_t>(object, layout.object_flags) & object_flag::class_default) ||
        required<void*>(object, layout.object_class) != klass)
        fail(Code::GuardMismatch, "class default object identity mismatch");
    return object;
}

std::array<std::uint32_t, 4> ObjectReflection::guid(Observation& out, void* base, void* property,
                                                    std::int32_t stride) {
    const auto& info = metadata(out, property);
    auto* data = member(out, base, property, stride, "StructProperty");
    auto* structure = required<void*>(property, bindings_.reflection_layout().property_inner);
    reference(out, structure);
    if (info.element_size != 16 || object_path_cached(out, structure) != "/Script/CoreUObject.Guid")
        fail(Code::TypeMismatch, "component node GUID layout incompatible");
    auto result = required<std::array<std::uint32_t, 4>>(data, 0);
    for (auto word : result)
        out.trace.push_back(word);
    return result;
}

ObjectReflection::ComponentTarget ObjectReflection::component(Observation& out, void* actual_class,
                                                              std::string_view variable) {
    const auto& layout = bindings_.reflection_layout();
    const auto& classes = hierarchy(out, actual_class);
    for (std::size_t owner_index = 0; owner_index < classes.size(); ++owner_index) {
        auto* owner = classes[owner_index];
        if (!is_a(out, owner, "/Script/Engine.BlueprintGeneratedClass"))
            continue;
        auto* scs = object_field(out, owner, "SimpleConstructionScript", true);
        if (!scs)
            continue;
        const auto nodes = array(out, scs, "AllNodes");
        if (metadata(out, nodes.inner).type != "ObjectProperty" ||
            nodes.stride != static_cast<std::int32_t>(sizeof(void*)))
            fail(Code::TypeMismatch, "SCS node array incompatible");
        for (int i = 0; i < nodes.count; ++i) {
            auto* node = required<void*>(element(nodes, i), 0);
            reference(out, node);
            if (optional_scalar(out, node, "InternalVariableName") != quote(variable))
                continue;
            auto* node_class = required<void*>(node, layout.object_class);
            auto* guid_field = field(out, node_class, "VariableGuid");
            const auto node_size = required<std::int32_t>(node_class, layout.structure_size);
            const auto key = guid(out, node, guid_field, node_size);
            ComponentTarget result{object_field(out, node, "ComponentTemplate"), owner, node};
            auto* cooked_field = field(out, node_class, "CookedComponentInstancingData", true);
            if (cooked_field) {
                result.cooked_data = member(out, node, cooked_field, node_size, "StructProperty");
                result.cooked_type = required<void*>(cooked_field, layout.property_inner);
            }
            bool cooked_override{};
            for (std::size_t derived = 0; derived < owner_index; ++derived) {
                auto* handler = object_field(out, classes[derived], "InheritableComponentHandler", true);
                if (!handler)
                    continue;
                const auto records = array(out, handler, "Records");
                if (metadata(out, records.inner).type != "StructProperty")
                    fail(Code::TypeMismatch, "component override array incompatible");
                auto* record_type = required<void*>(records.inner, layout.property_inner);
                reference(out, record_type);
                auto* key_field = field(out, record_type, "ComponentKey");
                auto* key_type = required<void*>(key_field, layout.property_inner);
                reference(out, key_type);
                auto* owner_field = field(out, key_type, "OwnerClass");
                auto* override_guid_field = field(out, key_type, "AssociatedGuid");
                auto* template_field = field(out, record_type, "ComponentTemplate");
                for (int record_index = 0; record_index < records.count; ++record_index) {
                    auto* record = element(records, record_index);
                    auto* record_key = member(out, record, key_field, records.stride, "StructProperty");
                    const auto key_size = metadata(out, key_field).element_size;
                    auto* key_owner =
                        required<void*>(member(out, record_key, owner_field, key_size, "ClassProperty"), 0);
                    reference(out, key_owner);
                    if (key_owner != owner || guid(out, record_key, override_guid_field, key_size) != key)
                        continue;
                    auto* candidate = required<void*>(
                        member(out, record, template_field, records.stride, "ObjectProperty"), 0);
                    if (!result.override_class && candidate) {
                        reference(out, candidate);
                        result.object = candidate;
                        result.override_class = classes[derived];
                    }
                    if (!cooked_override) {
                        auto* data_field = field(out, record_type, "CookedComponentInstancingData", true);
                        result.cooked_data =
                            data_field ? member(out, record, data_field, records.stride, "StructProperty")
                                       : nullptr;
                        result.cooked_type =
                            data_field ? required<void*>(data_field, layout.property_inner) : nullptr;
                        cooked_override = true;
                    }
                    break;
                }
            }
            if (!result.object || !is_a(out, result.object, "/Script/Engine.ActorComponent"))
                fail(Code::GuardMismatch, "effective SCS component template unavailable/incompatible");
            return result;
        }
    }
    for (auto* owner : classes) {
        if (!is_a(out, owner, "/Script/Engine.BlueprintGeneratedClass"))
            continue;
        const auto templates = array(out, owner, "ComponentTemplates");
        if (metadata(out, templates.inner).type != "ObjectProperty" ||
            templates.stride != static_cast<std::int32_t>(sizeof(void*)))
            fail(Code::TypeMismatch, "AddComponent template array incompatible");
        for (int i = 0; i < templates.count; ++i) {
            auto* candidate = required<void*>(element(templates, i), 0);
            reference(out, candidate);
            if (object_name_cached(out, candidate) != variable)
                continue;
            if (!is_a(out, candidate, "/Script/Engine.ActorComponent"))
                fail(Code::GuardMismatch, "AddComponent template class incompatible");
            return {candidate, owner};
        }
    }
    auto* defaults = class_default(out, actual_class);
    auto* native = object_field(out, defaults, variable, true);
    if (!native || !is_a(out, native, "/Script/Engine.ActorComponent") ||
        !(required<std::uint32_t>(native, layout.object_flags) & object_flag::default_subobject))
        fail(Code::PathNotFound, "selected component not found in SCS or native defaults");
    return {native, actual_class};
}

}
