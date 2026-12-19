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
    bool api_enabled{};
    bool overlay_enabled{};
    std::filesystem::path mods_directory;
    bool hot_reload{};
    std::uint32_t poll_interval_ms{};
    std::string reload_key;
    std::filesystem::path plugins_directory;
    std::vector<std::string> native_plugins;
    std::filesystem::path lua_directory;
    std::vector<std::string> lua_mods;
    std::uint32_t callback_budget_us{};
    bool debug_logging{};
#if defined(INFINIFUSION_DEVELOPMENT)
    CaptureSettings capture;
#endif
};

struct ClientPaths {
    std::filesystem::path mods_directory;
    std::filesystem::path plugins_directory;
    std::filesystem::path lua_directory;
    std::filesystem::path capture_directory;

    std::filesystem::path ids_file;
};

core::Result<ClientSettings> decode_client_settings(std::string_view bytes, const ClientSettings& defaults);

core::Result<ClientSettings> read_client_settings(const std::filesystem::path& file,
                                                  const ClientSettings& defaults);

ClientPaths resolve_client_paths(const ClientSettings& settings,
                                 const std::filesystem::path& config_directory);

}
