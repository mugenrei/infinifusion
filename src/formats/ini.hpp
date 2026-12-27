#pragma once
#include <algorithm>
#include <string>
#include <string_view>

namespace infinifusion::ini {
inline std::string lower(std::string_view text) {
    std::string out(text);
    for (auto& c : out)
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
    return out;
}
inline std::string_view trim(std::string_view text) {
    constexpr std::string_view blanks = " \t\r\n\v\f";
    const auto first = text.find_first_not_of(blanks);
    return first == text.npos ? std::string_view{}
                              : text.substr(first, text.find_last_not_of(blanks) - first + 1);
}

inline std::string_view unquoted(std::string_view value) {
    return value.size() >= 2 && value.front() == value.back() &&
                   (value.front() == '"' || value.front() == '\'')
               ? value.substr(1, value.size() - 2)
               : value;
}

template <class Use> void read(std::string_view text, Use&& use) {
    std::string_view section;
    while (!text.empty()) {
        const auto end = std::min(text.find_first_of("\r\n"), text.size());
        const auto line = trim(text.substr(0, end));
        text.remove_prefix(std::min(end + 1, text.size()));
        if (line.empty() || line.front() == ';' || line.front() == '#')
            continue;
        if (line.front() == '[') {
            section = line.back() == ']' ? trim(line.substr(1, line.size() - 2)) : std::string_view{};
            continue;
        }
        if (const auto equals = line.find('='); equals != line.npos)
            use(section, trim(line.substr(0, equals)), trim(line.substr(equals + 1)));
    }
}
}
