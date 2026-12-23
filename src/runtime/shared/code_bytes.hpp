#pragma once

#include "game/constants.hpp"
#include "platform/services.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace infinifusion::runtime {

template <std::size_t Length>
consteval std::array<std::uint8_t, (Length - 1) / 2> code(const char (&digits)[Length]) {
    static_assert(Length % 2 == 1);
    const auto value = [](char digit) {
        return digit <= '9' ? digit - '0' : digit - 'a' + 10;
    };
    std::array<std::uint8_t, (Length - 1) / 2> bytes{};
    for (std::size_t i = 0; i < bytes.size(); ++i)
        bytes[i] = static_cast<std::uint8_t>(value(digits[2 * i]) * 16 + value(digits[2 * i + 1]));
    return bytes;
}

inline bool certified(std::uintptr_t image, std::span<const game::CodeSite> sites) noexcept {
    return std::all_of(sites.begin(), sites.end(), [&](const auto& site) {
        return platform::code_matches(image + site.rva, site.original_bytes());
    });
}

}
