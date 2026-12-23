#pragma once
#include <algorithm>
#include <cstdint>
#include <string>
#include <string_view>

namespace infinifusion::core {

inline std::string name_key(std::string_view name) {
    std::string key(name);
    for (auto& c : key)
        if (c >= 'A' && c <= 'Z')
            c = static_cast<char>(c + ('a' - 'A'));
    return key;
}

constexpr char path_letter(char c) noexcept {
    return c >= 'A' && c <= 'Z' ? static_cast<char>(c + ('a' - 'A')) : c == ':' ? '.' : c;
}

inline std::string path_key(std::string_view path) {
    std::string key(path);
    std::transform(key.begin(), key.end(), key.begin(), path_letter);
    return key;
}
struct PathHash {
    std::size_t operator()(std::string_view path) const noexcept {
        std::uint64_t hash = 14695981039346656037ull;
        for (const char c : path)
            hash = (hash ^ static_cast<unsigned char>(path_letter(c))) * 1099511628211ull;
        return static_cast<std::size_t>(hash);
    }
};
struct PathEqual {
    bool operator()(std::string_view first, std::string_view second) const noexcept {
        return std::equal(first.begin(), first.end(), second.begin(), second.end(),
                          [](char a, char b) { return path_letter(a) == path_letter(b); });
    }
};

}
