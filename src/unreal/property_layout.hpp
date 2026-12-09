#pragma once

#include <bit>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <type_traits>

namespace infinifusion::unreal {

struct PropertyHeaderLayout {
    std::size_t extent;
    std::size_t field_class;
    std::size_t name;
    std::size_t array_dim;
    std::size_t element_size;
    std::size_t flags;
    std::size_t offset;
};

struct PropertyHeader {
    std::uint64_t field_class{};
    std::int32_t name_index{};
    std::uint32_t name_number{};
    std::int32_t array_dim{};
    std::int32_t element_size{};
    std::uint64_t flags{};
    std::int32_t offset{};
};

namespace property_layout_detail {
inline bool fits(std::size_t offset, std::size_t size, std::size_t extent) {
    return offset <= extent && size <= extent - offset;
}

template <class T> T integer(std::span<const std::uint8_t> bytes, std::size_t offset) {
    using Unsigned = std::make_unsigned_t<T>;
    Unsigned value{};
    for (std::size_t i = 0; i < sizeof(T); ++i)
        value |= static_cast<Unsigned>(bytes[offset + i]) << (i * 8);
    return std::bit_cast<T>(value);
}
}

inline std::optional<PropertyHeader> decode_property_header(std::span<const std::uint8_t> bytes,
                                                            const PropertyHeaderLayout& layout) {
    using namespace property_layout_detail;
    if (!layout.extent || bytes.size() < layout.extent ||
        !fits(layout.field_class, sizeof(std::uint64_t), layout.extent) ||
        !fits(layout.name, sizeof(std::int32_t) + sizeof(std::uint32_t), layout.extent) ||
        !fits(layout.array_dim, sizeof(std::int32_t), layout.extent) ||
        !fits(layout.element_size, sizeof(std::int32_t), layout.extent) ||
        !fits(layout.flags, sizeof(std::uint64_t), layout.extent) ||
        !fits(layout.offset, sizeof(std::int32_t), layout.extent))
        return std::nullopt;

    return PropertyHeader{integer<std::uint64_t>(bytes, layout.field_class),
                          integer<std::int32_t>(bytes, layout.name),
                          integer<std::uint32_t>(bytes, layout.name + sizeof(std::int32_t)),
                          integer<std::int32_t>(bytes, layout.array_dim),
                          integer<std::int32_t>(bytes, layout.element_size),
                          integer<std::uint64_t>(bytes, layout.flags),
                          integer<std::int32_t>(bytes, layout.offset)};
}

}
