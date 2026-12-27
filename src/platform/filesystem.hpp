#pragma once
#include <filesystem>
#include <string>
#include <string_view>
#ifdef __SWITCH__
#include <cerrno>
#include <cstdlib>
#include <memory>
#endif

namespace infinifusion::platform {
inline std::filesystem::path canonical_path(const std::filesystem::path& path) {
#ifdef __SWITCH__

    std::unique_ptr<char, decltype(&std::free)> resolved(::realpath(path.c_str(), nullptr), &std::free);
    if (!resolved)
        throw std::filesystem::filesystem_error("cannot resolve device path", path,
                                                std::error_code(errno, std::generic_category()));
    return std::filesystem::path(resolved.get());
#else
    return std::filesystem::canonical(path);
#endif
}

inline std::string path_text(const std::filesystem::path& path) {
    const auto text = path.generic_u8string();
    return {reinterpret_cast<const char*>(text.data()), text.size()};
}
inline std::filesystem::path path_from(std::string_view text) {
    return std::u8string_view(reinterpret_cast<const char8_t*>(text.data()), text.size());
}
}
