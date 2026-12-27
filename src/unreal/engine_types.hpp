#pragma once
#include <cstddef>
#include <cstdint>

namespace infinifusion::unreal {
struct Name {
    std::int32_t comparison_index{};
    std::uint32_t number{};
    friend bool operator==(const Name&, const Name&) = default;
};
static_assert(sizeof(Name) == 8);
struct NameHash {
    std::size_t operator()(const Name& name) const noexcept {
        return static_cast<std::size_t>((static_cast<std::uint64_t>(name.number) << 32 |
                                         static_cast<std::uint32_t>(name.comparison_index)) *
                                        0x9E3779B97F4A7C15ull);
    }
};

struct EnumNameValuePair {
    Name name{};
    std::int64_t value{};
};
static_assert(sizeof(EnumNameValuePair) == 16 && offsetof(EnumNameValuePair, value) == 8);

namespace object_flag {
constexpr std::uint32_t class_default = 0x10, archetype = 0x20, need_initialization = 0x200,
                        need_load = 0x400, need_postload = 0x1000, need_postload_subobjects = 0x2000,
                        newer_version_exists = 0x4000, begin_destroyed = 0x8000, finish_destroyed = 0x10000,
                        being_regenerated = 0x20000, default_subobject = 0x40000, was_loaded = 0x80000,
                        will_be_loaded = 0x8000000;

constexpr std::uint32_t loading = need_load | need_postload | need_postload_subobjects | will_be_loaded;

constexpr std::uint32_t made_from = class_default | archetype;
}
namespace slot_flag {
constexpr std::uint32_t async =
                            1u << 26,
    async_loading = 1u << 27,
    unreachable = 1u << 28, pending_kill = 1u << 29, pending_construction = 1u << 31;
}

struct StringHeader {
    char16_t* data{};
    std::int32_t num{}, max{};
    bool operator==(const StringHeader&) const = default;
};
static_assert(sizeof(char16_t) == 2 && sizeof(StringHeader) == 16);
}
