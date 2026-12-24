#include "unreal/value_reader.hpp"

#include "core/field_name.hpp"
#include "formats/json.hpp"
#include "unreal/engine_text.hpp"
#include "unreal/object_discovery.hpp"
#include "unreal/property_chain.hpp"
#include "unreal/property_scalar.hpp"
#include "unreal/reflected_name.hpp"
#include "unreal/sparse_containers.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <charconv>
#include <cmath>
#include <cstring>

namespace infinifusion::unreal {
namespace {
using Code = core::ErrorCode;

[[noreturn]] void fail(Code code, std::string message) {
    throw core::make_error(code, std::move(message));
}

const std::uint8_t* at(const void* base, std::size_t offset) {
    return static_cast<const std::uint8_t*>(base) + offset;
}
void* inner(ReflectionBindings& bindings, void* field, std::ptrdiff_t offset) {
    auto* found = bindings.read<void*>(field, offset).value_or(nullptr);
    if (!found)
        fail(Code::ReadFailed, "a reflected type is incomplete");
    return found;
}
std::size_t aligned(std::size_t size, std::size_t alignment) {
    return (size + alignment - 1) / alignment * alignment;
}

std::string_view entry_name(std::string_view name) {
    const auto prefix = name.rfind("::");
    return prefix == std::string_view::npos ? name : name.substr(prefix + 2);
}

std::string_view shown_entry(const core::FieldType& type, std::string_view name) {
    for (const auto& entry : type.enum_entries)
        if (entry.name == name && !entry.authored.empty())
            return entry.authored;
    return entry_name(name);
}

std::string text_or_null(std::string_view text) {
    return text.empty() || text == "None" || text == "(null).None" ? "null" : json::quote(text);
}

std::string bound_functions(std::string_view text) {
    if (!text.starts_with('(') || !text.ends_with(')'))
        return text_or_null(text);
    text = text.substr(1, text.size() - 2);
    std::string out = "[";
    while (!text.empty()) {
        const auto end = std::min(text.find(','), text.size());
        out += (out.size() > 1 ? "," : "") + json::quote(text.substr(0, end));
        text.remove_prefix(std::min(end + 1, text.size()));
    }
    return out + "]";
}
std::string scalar_text(const core::Value& value, const core::FieldType& type) {
    switch (value.kind()) {
    case core::ValueKind::Boolean:
        return value.as_bool() ? "true" : "false";
    case core::ValueKind::SignedInteger:
        return std::to_string(value.as_signed());
    case core::ValueKind::UnsignedInteger:
        return std::to_string(value.as_unsigned());
    case core::ValueKind::EnumSymbol:
        return json::quote(shown_entry(type, value.as_enum().symbol));
    default:
        fail(Code::Internal, "not a number, boolean or enum value");
    }
}
}

std::string type_words(ReflectionBindings& bindings, void* field) {
    const auto type = bindings.property(field).type;
    const auto& layout = bindings.reflection_layout();
    const auto part = [&](std::ptrdiff_t offset) {
        return bindings.read<void*>(field, offset).value_or(nullptr);
    };

    const auto named = [&](std::ptrdiff_t offset, std::string_view otherwise) {
        auto name = object_name(bindings, part(offset));
        return name.empty() ? std::string(otherwise) : name;
    };
    const auto words = [&](std::ptrdiff_t offset) {
        auto* item = part(offset);
        return item ? type_words(bindings, item) : std::string("value");
    };
    if (type == "BoolProperty")
        return "boolean";
    if (type == "FloatProperty" || type == "DoubleProperty")
        return "number";
    if (type == "NameProperty")
        return "name";
    if (type == "StrProperty")
        return "string";
    if (type == "TextProperty")
        return "text";
    if (type == "ByteProperty")
        return named(layout.property_inner, "integer");
    if (type == "EnumProperty")
        return named(layout.property_second, "enum");
    if (type != "InterfaceProperty" && (type.starts_with("Int") || type.starts_with("UInt")))
        return "integer";
    if (type == "ClassProperty" || type == "SoftClassProperty")
        return "class of " + named(layout.property_second, "Object");
    if (type == "ArrayProperty")
        return "list of " + words(layout.property_inner);
    if (type == "SetProperty")
        return "set of " + words(layout.property_inner);
    if (type == "MapProperty")
        return "map of " + words(layout.property_inner) + " to " + words(layout.property_second);
    if (type.ends_with("DelegateProperty"))
        return "function";

    return named(layout.property_inner, type.substr(0, type.rfind("Property")));
}

std::string read_string(ReflectionBindings& bindings, const void* address) {
    const auto header = bindings.read<StringHeader>(address);
    if (!header || header->num < 0 || header->max < header->num || (header->num && !header->data))
        fail(Code::ReadFailed, "a string's header is not valid");
    if (!header->num)
        return {};
    std::u16string text(static_cast<std::size_t>(header->num), u'\0');
    if (!bindings.read_memory(header->data, std::as_writable_bytes(std::span(text))))
        fail(Code::ReadFailed, "a string's text is unreadable");
    if (text.back() == u'\0')
        text.pop_back();
    try {
        return utf16_to_utf8(text);
    } catch (const std::exception& error) {
        fail(Code::ReadFailed, error.what());
    }
}

core::Result<core::Value> surface_scalar(std::span<const std::uint8_t> bytes, const core::FieldType& type) {
    auto value = core::decode_value(bytes, type);
    if (!value)
        return value;
    if (value->kind() == core::ValueKind::EnumSymbol)
        return core::Value::enum_symbol(value->as_enum().enum_type,
                                        std::string(shown_entry(type, value->as_enum().symbol)));
    if (value->kind() != core::ValueKind::Float)
        return value;
    const auto wide = value->as_float();
    const auto text = type.size == 4 ? json::real(static_cast<float>(wide)) : json::real(wide);
    if (text.starts_with('"'))
        return core::Value::string(text.substr(1, text.size() - 2));
    double decimal{};
    std::from_chars(text.data(), text.data() + text.size(), decimal);
    return core::Value::floating(decimal);
}

ValueReader::ValueReader(ReflectionBindings& bindings, ValueOperations& operations,
                         ManagedValueBridge& bridge, EngineLibraries& libraries)
    : ValueReader(bindings, operations, bridge, libraries, Page{}) {}
ValueReader::ValueReader(ReflectionBindings& bindings, ValueOperations& operations,
                         ManagedValueBridge& bridge, EngineLibraries& libraries, Page page)
    : bindings_(bindings), operations_(operations), bridge_(bridge), libraries_(libraries),
      page_(std::move(page)) {}

void ValueReader::step() const {
    if (page_.step)
        page_.step();
}

std::string ValueReader::unreadable(const PropertyMetadata& info, const void* address, std::string_view why) {
    if (page_.instead)
        return page_.instead(info.type, address, static_cast<std::size_t>(info.element_size), why);
    fail(Code::ReadFailed, info.name + ": " + std::string(why));
}

const PropertyMetadata& ValueReader::metadata(void* field) {
    if (const auto known = metadata_.find(field); known != metadata_.end())
        return known->second;
    auto info = bindings_.property(field);
    if (info.name.empty() || info.type.empty() || info.array_dim <= 0 || info.element_size <= 0 ||
        info.offset < 0)
        fail(Code::ReadFailed, "a reflected property is not valid");
    return metadata_.emplace(field, std::move(info)).first->second;
}

const std::vector<ValueReader::Member>& ValueReader::members(void* type) {
    if (const auto known = members_.find(type); known != members_.end())
        return known->second;
    std::vector<Member> found;
    const auto size = bindings_.read<std::int32_t>(type, bindings_.reflection_layout().structure_size);
    if (!visit_property_names(type, bindings_.reflection_layout().fields, [&](void* field, const Name&) {
            const auto& info = metadata(field);
            if (!size || std::int64_t{info.offset} + std::int64_t{info.element_size} * info.array_dim > *size)
                fail(Code::ReadFailed, info.name + " lies outside " + object_name(bindings_, type));
            found.push_back({field, info.name});
            return true;
        }))
        fail(Code::ReadFailed, "a struct's fields are unreadable");
    std::vector<std::string> authored;
    for (const auto& member : found)
        authored.emplace_back(core::authored_field_name(member.name));
    for (std::size_t i = 0; i < found.size(); ++i)
        if (std::count_if(authored.begin(), authored.end(),
                          [&](const auto& name) { return reflected_name_equal(name, authored[i]); }) == 1)
            found[i].name = authored[i];
    return members_.emplace(type, std::move(found)).first->second;
}

core::Result<core::FieldType> ValueReader::scalar_type(void* field) {
    const auto type = metadata(field).type;
    auto result = scalar_field_type(bindings_, field, type);
    const auto& layout = bindings_.reflection_layout();
    if (result && result->kind == core::ScalarKind::Enum)
        add_authored_names(
            result.value(),
            inner(bindings_, field, type == "EnumProperty" ? layout.property_second : layout.property_inner));
    return result;
}

void ValueReader::add_authored_names(core::FieldType& type, void* enumeration) {
    const auto& layout = bindings_.reflection_layout();
    void* map{};
    if (auto* klass = bindings_.read<void*>(enumeration, layout.object_class).value_or(nullptr))
        visit_property_names(klass, layout.fields, [&](void* field, const Name& name) {
            if (bindings_.name(name) == "DisplayNameMap")
                map = field;
            return !map;
        });
    if (!map)
        return;

    const auto names =
        json::parse(ValueReader(bindings_, operations_, bridge_, libraries_)
                        .property(map, at(enumeration, static_cast<std::size_t>(metadata(map).offset))));
    const auto* pairs = names.value ? names.value->array() : nullptr;
    if (!pairs)
        fail(Code::ReadFailed,
             object_name(bindings_, enumeration) + ": the names of its values are unreadable");
    const auto part = [](const json::Value& pair, std::size_t index) -> const std::string& {
        return *pair.array()->at(index).string();
    };
    std::unordered_map<std::string, int> uses;
    for (const auto& pair : *pairs)
        ++uses[part(pair, 1)];
    for (const auto& pair : *pairs)
        for (auto& entry : type.enum_entries)
            if (entry_name(entry.name) == part(pair, 0) && uses[part(pair, 1)] == 1)
                entry.authored = part(pair, 1);
}

const core::FieldType* ValueReader::scalar(void* field) {
    auto known = scalars_.find(field);
    if (known == scalars_.end()) {
        auto type = scalar_type(field);
        if (!type && type.error().code != Code::TypeMismatch)
            throw type.error();
        known = scalars_.emplace(field, type ? std::optional(std::move(type.value())) : std::nullopt).first;
    }
    return known->second ? &*known->second : nullptr;
}

std::optional<std::array<std::uint8_t, 8>> ValueReader::scalar_bytes(void* field, const core::FieldType& type,
                                                                     const void* address) {

    const auto first =
        type.kind == core::ScalarKind::Bool
            ? bindings_.read<std::uint8_t>(field, bindings_.reflection_layout().bool_byte).value_or(0)
            : std::uint8_t{};
    std::array<std::uint8_t, 8> bytes{};
    if (!bindings_.read_memory(at(address, first), std::as_writable_bytes(std::span(bytes).first(type.size))))
        return std::nullopt;
    return bytes;
}

std::size_t ValueReader::alignment(void* field) {
    const auto lifecycle = operations_.property_lifecycle(field);
    if (!lifecycle || !lifecycle->alignment || (lifecycle->alignment & (lifecycle->alignment - 1)))
        fail(Code::CapabilityUnavailable, "a container's element alignment is not known");
    return lifecycle->alignment;
}

std::string ValueReader::reference(void* object) {
    if (!object)
        return "null";
    const auto path = object_path(bindings_, object);
    if (path.empty())
        fail(Code::ReadFailed, "a referenced object is unreadable");
    return json::quote(path);
}

std::string ValueReader::weak_reference(const void* address) {
    struct Weak {
        std::int32_t index, serial;
    };
    const auto weak = bindings_.read<Weak>(address);
    if (!weak)
        fail(Code::ReadFailed, "a weak reference is unreadable");
    const auto registry = weak->serial ? bindings_.registry() : std::nullopt;
    if (!registry || weak->index < 0 || weak->index >= registry->header.num_elements)
        return "null";
    const auto slot = bindings_.slot(*registry, weak->index);
    constexpr auto gone = slot_flag::unreachable | slot_flag::pending_kill;
    return reference(slot && slot->serial == weak->serial && !(slot->flags & gone) ? slot->object : nullptr);
}

std::string ValueReader::soft_reference(const void* address) {
    const auto asset = bindings_.read<Name>(at(address, 16));
    if (!asset)
        fail(Code::ReadFailed, "a soft reference is unreadable");
    const auto& path = bindings_.name(*asset);
    if (path.empty() || path == "None")
        return "null";
    const auto inside = read_string(bindings_, at(address, 24));
    return json::quote(inside.empty() ? path : path + ":" + inside);
}

std::string ValueReader::engine_text(void* field, const void* address) {
    return bridge_.export_property(field, address, nullptr, true);
}

std::string ValueReader::property(void* field, const void* address, std::uint32_t depth) {
    const auto info = metadata(field);
    if (info.array_dim == 1)
        return element(field, address, depth);
    std::string out = "[";
    for (std::int32_t i = 0; i < info.array_dim; ++i) {
        step();
        out += (i ? "," : "") +
               element(field,
                       at(address, static_cast<std::size_t>(i) * static_cast<std::size_t>(info.element_size)),
                       depth);
    }
    return out + "]";
}

std::string ValueReader::element(void* field, const void* address, std::uint32_t depth) {
    const auto info = metadata(field);
    if (depth > page_.depth)
        return unreadable(info, address, "deeper than asked for");
    try {
        if (const auto* type = scalar(field)) {
            const auto stored = scalar_bytes(field, *type, address);
            if (!stored)
                return unreadable(info, address, "unreadable");
            const auto& bytes = *stored;
            if (type->kind == core::ScalarKind::Float)
                return type->size == 8 ? json::real(std::bit_cast<double>(bytes))
                                       : json::real(std::bit_cast<float>(
                                             std::array{bytes[0], bytes[1], bytes[2], bytes[3]}));
            const auto value = core::decode_value(std::span(bytes).first(type->size), *type);
            return value ? scalar_text(value.value(), *type)
                         : unreadable(info, address, value.error().message);
        }
        const auto& type = info.type;
        const auto& layout = bindings_.reflection_layout();
        if (type == "NameProperty") {
            const auto name = bindings_.read<Name>(address);
            return name ? json::quote(bindings_.name(*name)) : unreadable(info, address, "unreadable");
        }
        if (type == "StrProperty")
            return json::quote(read_string(bindings_, address));
        if (type == "TextProperty")
            return json::quote(libraries_.shown_text(address));

        if (type == "ObjectProperty" || type == "ObjectPtrProperty" || type == "ClassProperty" ||
            type == "InterfaceProperty") {
            const auto object = bindings_.read<void*>(address);
            return object ? reference(*object) : unreadable(info, address, "unreadable");
        }
        if (type == "WeakObjectProperty" || type == "LazyObjectProperty")
            return weak_reference(address);
        if ((type == "SoftObjectProperty" || type == "SoftClassProperty") && info.element_size == 40)
            return soft_reference(address);
        if (type == "ArrayProperty")
            return list(field, address, depth);
        if (type == "SetProperty" || type == "MapProperty")
            return sparse(field, address, type == "MapProperty", depth);
        if (type == "StructProperty") {
            auto* structure_type = inner(bindings_, field, layout.property_inner);
            if (bridge_.own_text(structure_type))
                if (const auto text = engine_text(field, address); !text.starts_with('('))
                    return text_or_null(text);
            return structure(structure_type, address, depth + 1);
        }
        const auto text = engine_text(field, address);
        return type.starts_with("Multicast") ? bound_functions(text) : text_or_null(text);
    } catch (const core::Error& error) {
        if (page_.instead && error.code != Code::LimitExceeded)
            return unreadable(info, address, error.message);
        throw;
    } catch (const std::runtime_error& error) {
        return unreadable(info, address, error.what());
    }
}

std::string ValueReader::structure(void* type, const void* address, std::uint32_t depth) {
    const auto& fields = members(type);
    if (fields.empty())
        fail(Code::CapabilityUnavailable, object_name(bindings_, type) + " has no fields to read");
    std::string out = "{";
    for (const auto& member : fields) {
        step();
        const auto& info = metadata(member.field);

        if (info.type == "StructProperty") {
            auto* type_of_member =
                inner(bindings_, member.field, bindings_.reflection_layout().property_inner);
            if (members(type_of_member).empty() && !bridge_.own_text(type_of_member))
                continue;
        }
        const auto* data = at(address, static_cast<std::size_t>(info.offset));
        out +=
            (out.size() > 1 ? "," : "") + json::quote(member.name) + ":" +
            (info.array_dim == 1 ? element(member.field, data, depth) : property(member.field, data, depth));
    }
    return out + "}";
}

std::string ValueReader::list(void* field, const void* address, std::uint32_t depth) {
    auto* item = inner(bindings_, field, bindings_.reflection_layout().property_inner);
    const auto stride = static_cast<std::size_t>(metadata(item).element_size);
    const auto header = bindings_.read<StringHeader>(address);
    if (!header || header->num < 0 || header->max < header->num || (header->num && !header->data))
        fail(Code::ReadFailed, metadata(field).name + ": the list is not valid");
    std::string out = "[";
    for (std::int32_t i = 0; i < header->num; ++i) {
        step();
        const auto* data = at(header->data, static_cast<std::size_t>(i) * stride);
        if (static_cast<std::uint32_t>(i) >= page_.elements) {
            out += (i ? "," : "") + page_.instead("ArrayProperty", data, 0,
                                                  "the rest of " + std::to_string(header->num) + " items");
            break;
        }
        out += (i ? "," : "") + element(item, data, depth + 1);
    }
    return out + "]";
}

std::string ValueReader::sparse(void* field, const void* address, bool map, std::uint32_t depth) {
    const auto& layout = bindings_.reflection_layout();
    auto* key = inner(bindings_, field, layout.property_inner);
    auto* second = map ? inner(bindings_, field, layout.property_second) : nullptr;
    const auto header = bindings_.read<SparseContainerHeader>(address);
    if (!header || !sparse_header_valid(*header))
        fail(Code::ReadFailed,
             metadata(field).name + (map ? ": the map is not valid" : ": the set is not valid"));

    const auto key_size = static_cast<std::size_t>(metadata(key).element_size);
    auto widest = std::max<std::size_t>(alignment(key), 4);
    std::size_t second_offset{}, size = key_size;
    if (map) {
        const auto second_alignment = alignment(second);
        widest = std::max(widest, second_alignment);
        second_offset = aligned(key_size, second_alignment);
        size = aligned(second_offset + static_cast<std::size_t>(metadata(second).element_size), widest);
    } else
        size = aligned(size, 4);
    const auto stride = aligned(size + 8, widest);
    std::string out = "[";
    std::uint32_t count{};
    const auto total = header->num_slots - header->num_free_indices;
    for (std::int32_t i = 0; i < header->num_slots; ++i) {
        if (!slot_allocated(*header, i))
            continue;
        step();
        const auto* data = at(header->data, static_cast<std::size_t>(i) * stride);
        if (count >= page_.elements) {
            out += (count ? "," : "") + page_.instead(map ? "MapProperty" : "SetProperty", data, 0,
                                                      "the rest of " + std::to_string(total) + " items");
            break;
        }
        out += count++ ? "," : "";
        out += map ? "[" + element(key, data, depth + 1) + "," +
                         element(second, at(data, second_offset), depth + 1) + "]"
                   : element(key, data, depth + 1);
    }
    return out + "]";
}

core::Value ValueReader::value(void* field, const void* address, bool single_element) {
    const auto info = metadata(field);
    single_element |= info.array_dim == 1;
    if (single_element) {
        if (const auto* type = scalar(field)) {
            const auto stored = scalar_bytes(field, *type, address);
            if (!stored)
                fail(Code::ReadFailed, info.name + " is unreadable");
            const auto value = surface_scalar(std::span(*stored).first(type->size), *type);
            if (!value)
                throw value.error();
            return value.value();
        }
    }
    auto text = single_element ? element(field, address) : property(field, address);
    if (text.starts_with('"')) {
        const auto parsed = json::parse(text);
        if (parsed.value && parsed.value->string())
            return core::Value::string(*parsed.value->string());
    }
    return core::Value::json(std::move(text));
}

}
