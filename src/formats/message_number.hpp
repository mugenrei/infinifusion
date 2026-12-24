#pragma once
#include "core/path_identity.hpp"
#include <cstdint>
#include <string_view>

namespace infinifusion::formats {

inline std::int32_t message_number(std::string_view label) {
    std::uint64_t hash = 14695981039346656037ull;
    for (const char c : core::name_key(label))
        hash = (hash ^ static_cast<unsigned char>(c)) * 1099511628211ull;
    return static_cast<std::int32_t>(1'000'000'000 + hash % 1'000'000'000);
}

}
