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

struct EnumNameValuePair {
    Name name{};
    std::int64_t value{};
};
static_assert(sizeof(EnumNameValuePair) == 16 && offsetof(EnumNameValuePair, value) == 8);

struct StringHeader {
    char16_t* data{};
    std::int32_t num{}, max{};
};
static_assert(sizeof(char16_t) == 2 && sizeof(StringHeader) == 16);
}
