#pragma once
#include <filesystem>
#include <system_error>

namespace infinifusion::runtime {

inline std::filesystem::path next_log(const std::filesystem::path& folder) {
    const auto current = folder / "infinifusion.log", previous = folder / "infinifusion.previous.log";
    std::error_code error;
    if (std::filesystem::exists(current, error)) {
        std::filesystem::remove(previous, error);
        std::filesystem::rename(current, previous, error);
        if (error)
            std::filesystem::remove(current, error);
    }
    return current;
}
}
