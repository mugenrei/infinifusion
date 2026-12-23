#pragma once
#include <string_view>

namespace infinifusion::runtime {
#if defined(INFINIFUSION_DEVELOPMENT)
inline constexpr bool development_profile = true;
inline constexpr std::string_view profile_name = "Development";
#else
inline constexpr bool development_profile = false;
inline constexpr std::string_view profile_name = "Release";
#endif

constexpr bool log_enabled(std::string_view level, bool debug_logging) noexcept {
    return debug_logging || level != "DEBUG";
}
}
