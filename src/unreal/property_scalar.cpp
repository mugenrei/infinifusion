#include "unreal/property_scalar.hpp"

#include "platform/services.hpp"
#include "unreal/engine_types.hpp"
#include "unreal/object_discovery.hpp"

#include <algorithm>
#include <limits>

namespace infinifusion::unreal {
namespace {
using Code = core::ErrorCode;
core::Error error(Code code, std::string message) {
    return core::make_error(code, std::move(message));
}
}

core::Result<std::vector<core::EnumEntry>> enum_entries(ReflectionBindings& bindings, void* enumeration) {
    const auto names_offset = bindings.reflection_layout().enum_names;
    if (names_offset <= 0)
        return error(Code::ReadFailed, "enum name-array layout is unavailable");
    const auto array = platform::safe_read_at<StringHeader>(enumeration, names_offset);
    struct Entry {
        Name name;
        std::int64_t value;
    };
    if (!array || array->num < 0 || array->max < array->num || (array->num && !array->data))
        return error(Code::ReadFailed, "invalid enum metadata");
    const auto count = static_cast<std::size_t>(array->num);
    if (count > std::numeric_limits<std::size_t>::max() / sizeof(Entry) ||
        (count && !platform::is_readable_range(array->data, count * sizeof(Entry))))
        return error(Code::ReadFailed, "enum metadata storage unavailable");
    std::vector<core::EnumEntry> entries;
    entries.reserve(count);
    for (std::size_t i = 0; i < count; ++i) {
        const auto entry = platform::safe_read<Entry>(reinterpret_cast<const std::uint8_t*>(array->data) +
                                                      i * sizeof(Entry));
        if (!entry)
            return error(Code::ReadFailed, "unreadable enum entry");
        entries.push_back({bindings.name(entry->name), entry->value});
    }
    return entries;
}

core::Result<core::FieldType> scalar_field_type(ReflectionBindings& bindings, void* property,
                                           std::string_view property_type) {
    core::FieldType type;
    std::string name(property_type);
    void* numeric = property;
    void* enumeration{};
    const auto& layout = bindings.reflection_layout();
    if (name == "EnumProperty") {
        numeric = platform::safe_read_at<void*>(property, layout.property_inner).value_or(nullptr);
        enumeration =
            platform::safe_read_at<void*>(property, layout.property_second).value_or(nullptr);
        if (!numeric)
            return error(Code::ReadFailed, "enum underlying property unavailable");
        name = bindings.property(numeric).type;
    } else if (name == "ByteProperty") {
        enumeration =
            platform::safe_read_at<void*>(property, layout.property_inner).value_or(nullptr);
    }
    const auto numeric_info = bindings.property(numeric);
    type.size = static_cast<std::uint8_t>(std::clamp(numeric_info.element_size, 0, 255));
    if (name == "BoolProperty") {
        type.kind = core::ScalarKind::Bool;
        type.size = 1;
        const auto byte_offset = platform::safe_read_at<std::uint8_t>(property, layout.bool_byte);
        if (!byte_offset || *byte_offset >= bindings.property(property).element_size)
            return error(Code::ReadFailed, "bool byte offset exceeds reflected storage");
        const auto byte_mask =
            platform::safe_read_at<std::uint8_t>(property, layout.bool_byte_mask).value_or(0);
        const auto mask =
            platform::safe_read_at<std::uint8_t>(property, layout.bool_mask).value_or(0);
        type.bool_field_mask = mask == 0xFF ? 0xFF : (byte_mask ? byte_mask : mask);
        type.bool_true_bits = mask == 0xFF ? 1 : type.bool_field_mask;
        if (!type.bool_field_mask)
            return error(Code::ReadFailed, "bool field mask unavailable");
    } else if (name == "FloatProperty" || name == "DoubleProperty")
        type.kind = core::ScalarKind::Float;
    else if (name.starts_with("UInt") || name == "ByteProperty")
        type.kind = core::ScalarKind::UnsignedInt;
    else if (name == "IntProperty" || name == "Int8Property" || name == "Int16Property" ||
             name == "Int64Property")
        type.kind = core::ScalarKind::SignedInt;
    else
        return error(Code::TypeMismatch, "managed reflected value requires property text");
    if (type.size != 1 && type.size != 2 && type.size != 4 && type.size != 8)
        return error(Code::ReadFailed, "invalid scalar storage width");
    if (type.kind == core::ScalarKind::Float && type.size != 4 && type.size != 8)
        return error(Code::ReadFailed, "invalid floating storage width");
    if (enumeration) {
        if (type.kind != core::ScalarKind::SignedInt && type.kind != core::ScalarKind::UnsignedInt)
            return error(Code::ReadFailed, "enum underlying storage must be integer");
        type.enum_signed = type.kind == core::ScalarKind::SignedInt;
        type.kind = core::ScalarKind::Enum;
        type.enum_numeric_allowed = true;
        auto entries = enum_entries(bindings, enumeration);
        if (!entries)
            return entries.error();
        type.enumeration = core::EnumNames{object_path(bindings, enumeration), std::move(entries).value()};
    }
    return type;
}

}
