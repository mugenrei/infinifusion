#pragma once
#include <string_view>

namespace infinifusion::core {

constexpr std::string_view authored_field_name(std::string_view name) noexcept {
    constexpr std::size_t guid = 32;
    const auto hex = [](char c) {
        return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f');
    };
    if (name.size() < guid + 4 || name[name.size() - guid - 1] != '_')
        return name;
    for (auto c : name.substr(name.size() - guid))
        if (!hex(c))
            return name;
    const auto number_end = name.size() - guid - 1;
    const auto separator = name.rfind('_', number_end - 1);
    if (separator == std::string_view::npos || separator == 0 || separator + 1 == number_end)
        return name;
    for (auto c : name.substr(separator + 1, number_end - separator - 1))
        if (c < '0' || c > '9')
            return name;
    return name.substr(0, separator);
}
}
