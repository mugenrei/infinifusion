#pragma once

#include "core/result.hpp"
#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

namespace infinifusion::runtime {

struct CaptureSettings {
    bool enabled{};
    std::uint32_t initial_delay_ms{15000}, repeat_interval_ms{10000}, repeat_count{6};
    std::filesystem::path output_directory{"infinifusion_exports"};
    std::uint32_t max_tables{}, max_rows_per_table{}, max_array_elements{1024}, max_depth{8};
    bool include_empty_tables{}, write_raw_fallback{true}, export_script_message_assets{true},
        export_object_properties{true};
    std::uint32_t max_script_message_assets{}, max_object_exports{};

    bool reflection_dump{};
};

struct ClientSettings {
    bool api_enabled{true};
    bool mods_enabled{true};
    std::filesystem::path mods_directory;
    bool hot_reload{true};
    std::uint32_t poll_interval_ms{1000};
    std::string reload_key{"F6"};
    std::filesystem::path plugins_directory;
    std::vector<std::string> native_plugins{"*"};
    std::uint32_t callback_budget_us{1500};
    bool debug_logging{};
#if defined(INFINIFUSION_DEVELOPMENT)
    CaptureSettings capture;
#endif
};

struct ClientPaths {
    std::filesystem::path mods_directory;
    std::filesystem::path plugins_directory;
    std::filesystem::path capture_directory;

    std::filesystem::path ids_file;
    std::filesystem::path settings_file;
};

std::string decode_text(std::string_view bytes);

core::Result<ClientSettings> decode_client_settings(std::string_view bytes, const ClientSettings& defaults);

core::Result<ClientSettings> read_client_settings(const std::filesystem::path& file,
                                                  const ClientSettings& defaults);

ClientPaths resolve_client_paths(const ClientSettings& settings,
                                 const std::filesystem::path& config_directory);

}
