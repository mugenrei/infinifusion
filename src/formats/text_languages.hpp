#pragma once

#include <map>
#include <optional>
#include <string>
#include <string_view>

namespace infinifusion::formats::languages {

bool culture_code(std::string_view) noexcept;
bool is_envelope(std::string_view text) noexcept;
std::string envelope(const std::map<std::string, std::string>& by_culture,
                     const std::optional<std::string>& fallback);

struct Choice {
    std::optional<std::string> text;
    std::string used;
};

Choice choose(std::string_view text, std::string_view culture);

}
