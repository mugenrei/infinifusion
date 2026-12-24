#pragma once

#include "unreal/engine_bindings.hpp"

#include <cstddef>
#include <cstdint>

namespace infinifusion::runtime {

struct RegistryHeader {
    void** chunks;
    void* preallocated;
    std::int32_t max_elements, num_elements, max_chunks, num_chunks;
};
static_assert(sizeof(RegistryHeader) == 0x20 && offsetof(RegistryHeader, num_elements) == 0x14);

struct RegistryItem {
    void* object;
    std::uint32_t flags, cluster;
    std::int32_t serial, padding;
};
static_assert(sizeof(RegistryItem) == 0x18 && offsetof(RegistryItem, serial) == 0x10);
constexpr std::int32_t items_per_chunk = 0x10000;

struct ObjectHeader {
    void* vtable;
    std::uint32_t flags;
    std::int32_t index;
    void* klass;
    unreal::Name name;
    void* outer;
};
static_assert(sizeof(ObjectHeader) == 0x28 && offsetof(ObjectHeader, outer) == 0x20);

constexpr unreal::ReflectionLayout reflection_layout(const unreal::PropertyHeaderLayout& property,
                                                     std::ptrdiff_t class_interfaces) {
    return {.property = property,
            .fields = {0x40, 0x50, 0x20, 0x28},
            .object_flags = offsetof(ObjectHeader, flags),
            .object_class = offsetof(ObjectHeader, klass),
            .object_outer = offsetof(ObjectHeader, outer),
            .structure_children = 0x48,
            .ufield_next = 0x28,
            .structure_size = 0x58,
            .structure_alignment = 0x5c,
            .structure_script = 0x60,
            .structure_flags = 0xb0,
            .field_class_name = 0,
            .property_inner = 0x78,
            .property_second = 0x80,
            .bool_byte = 0x79,
            .bool_mask = 0x7b,
            .class_default_object = 0x118,
            .class_interfaces = class_interfaces,
            .bool_byte_mask = 0x7a,
            .enum_names = 0x40,
            .array_data = 0,
            .array_num = 8,
            .array_max = 12,
            .function_flags = 0xb0,
            .function_parameter_bytes = 0xb6,
            .function_num_parameters = 0xb4,
            .function_return_offset = 0xb8,
            .function_native = 0xd8,
            .table_row_struct = 0x28,
            .table_row_map = 0x30,
            .table_pair_name = 0,
            .table_pair_value = 8,
            .table_pair_stride = 24};
}

}
