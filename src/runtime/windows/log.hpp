#pragma once

#include <filesystem>
#include <string_view>

namespace infinifusion::runtime::windows {

void start_log(const std::filesystem::path& folder, bool debug);
bool debug_logging() noexcept;
void log_line(std::string_view level, std::string_view message) noexcept;

}
