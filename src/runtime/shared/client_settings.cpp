#include "client_settings.hpp"

#include "platform/filesystem.hpp"
#include "unreal/engine_text.hpp"

#include <algorithm>
#include <charconv>
#include <fstream>
#include <iterator>
#include <map>
#include <stdexcept>
#include <string_view>
#include <type_traits>
#include <utility>

namespace infinifusion::runtime {
namespace {
core::Error invalid(std::string message) {
    return core::make_error(core::ErrorCode::InvalidArgument, std::move(message));
}
std::string lower(std::string_view text) {
    std::string out(text);
    for (auto& c : out)
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
    return out;
}
std::string_view trim(std::string_view text) {
    constexpr std::string_view blanks = " \t\r\n\v\f";
    const auto first = text.find_first_not_of(blanks);
    return first == text.npos ? std::string_view{}
                              : text.substr(first, text.find_last_not_of(blanks) - first + 1);
}

std::string decode(std::string_view bytes) {
    if (bytes.starts_with("\xff\xfe")) {
        bytes.remove_prefix(2);
        if (bytes.size() % 2)
            throw std::invalid_argument("odd byte count");
        std::u16string units;
        for (std::size_t i = 0; i < bytes.size(); i += 2)
            units.push_back(static_cast<char16_t>(static_cast<unsigned char>(bytes[i]) |
                                                  static_cast<unsigned char>(bytes[i + 1]) << 8));
        return unreal::utf16_to_utf8(units);
    }
    if (bytes.starts_with("\xef\xbb\xbf"))
        bytes.remove_prefix(3);
    (void)unreal::utf8_to_utf16(bytes);
    return std::string(bytes);
}

class Ini {
public:
    explicit Ini(std::string_view text) {
        std::string section;
        while (!text.empty()) {
            const auto end = std::min(text.find_first_of("\r\n"), text.size());
            const auto line = trim(text.substr(0, end));
            text.remove_prefix(std::min(end + 1, text.size()));
            if (line.empty() || line.front() == ';' || line.front() == '#')
                continue;
            if (line.front() == '[') {
                section = line.back() == ']' ? lower(trim(line.substr(1, line.size() - 2))) : "";
                continue;
            }
            const auto equals = line.find('=');
            if (equals == line.npos)
                continue;
            auto value = trim(line.substr(equals + 1));
            if (value.size() >= 2 && value.front() == value.back() &&
                (value.front() == '"' || value.front() == '\''))
                value = value.substr(1, value.size() - 2);
            values_[{section, lower(trim(line.substr(0, equals)))}] = value;
        }
    }

    template <class T> void read(std::string_view section, std::string_view key, T& out) const {
        const auto found = values_.find({lower(section), lower(key)});
        if (found == values_.end())
            return;
        const std::string& value = found->second;
        if constexpr (std::is_same_v<T, bool>) {
            const auto word = lower(trim(value));
            if (word == "true" || word == "yes" || word == "on" || word == "1")
                out = true;
            else if (word == "false" || word == "no" || word == "off" || word == "0")
                out = false;
        } else if constexpr (std::is_same_v<T, std::uint32_t>) {
            const auto digits = trim(value);
            T number{};
            const auto [end, error] = std::from_chars(digits.data(), digits.data() + digits.size(), number);
            if (error == std::errc{} && end == digits.data() + digits.size())
                out = number;
        } else if constexpr (std::is_same_v<T, std::filesystem::path>)
            out = std::u8string(value.begin(), value.end());
        else if constexpr (std::is_same_v<T, std::vector<std::string>>) {
            out.clear();
            for (std::string_view rest = value; !rest.empty();) {
                const auto end = std::min(rest.find(';'), rest.size());
                if (end)
                    out.emplace_back(rest.substr(0, end));
                rest.remove_prefix(std::min(end + 1, rest.size()));
            }
        } else
            out = value;
    }

private:
    std::map<std::pair<std::string, std::string>, std::string> values_;
};

std::filesystem::path resolve(const std::filesystem::path& path, const std::filesystem::path& base) {
    const auto device = platform::path_text(path).find(":/");
    return path.is_absolute() || (device != std::string::npos && device > 0) ? path : base / path;
}
}

core::Result<ClientSettings> decode_client_settings(std::string_view bytes, const ClientSettings& defaults) {
    std::string text;
    try {
        text = decode(bytes);
    } catch (const std::invalid_argument&) {
        return invalid("the settings are neither UTF-8 nor UTF-16LE text");
    }
    if (text.find('\0') != text.npos)
        return invalid("the settings contain a NUL");
    const Ini ini(text);
    ClientSettings out = defaults;
    ini.read("API", "Enabled", out.api_enabled);
    ini.read("API", "CallbackBudgetUs", out.callback_budget_us);
    ini.read("API", "PluginsDirectory", out.plugins_directory);
    ini.read("API", "NativePlugins", out.native_plugins);
    ini.read("Mods", "Enabled", out.mods_enabled);
    ini.read("Mods", "ModsDirectory", out.mods_directory);
    ini.read("Mods", "HotReload", out.hot_reload);
    ini.read("Mods", "PollIntervalMs", out.poll_interval_ms);
    ini.read("Mods", "ReloadKey", out.reload_key);
    ini.read("Logging", "DebugMode", out.debug_logging);
#ifdef INFINIFUSION_DEVELOPMENT
    auto& capture = out.capture;
    ini.read("Capture", "Enabled", capture.enabled);
    ini.read("Capture", "InitialDelayMs", capture.initial_delay_ms);
    ini.read("Capture", "RepeatIntervalMs", capture.repeat_interval_ms);
    ini.read("Capture", "RepeatCount", capture.repeat_count);
    capture.repeat_count = std::max(1u, capture.repeat_count);
    ini.read("Capture", "OutputDirectory", capture.output_directory);
    ini.read("Capture", "MaxTables", capture.max_tables);
    ini.read("Capture", "MaxRowsPerTable", capture.max_rows_per_table);
    ini.read("Capture", "MaxArrayElements", capture.max_array_elements);
    ini.read("Capture", "MaxDepth", capture.max_depth);
    ini.read("Capture", "IncludeEmptyTables", capture.include_empty_tables);
    ini.read("Capture", "WriteRawFallback", capture.write_raw_fallback);
    ini.read("Capture", "ExportScriptMessageAssets", capture.export_script_message_assets);
    ini.read("Capture", "ExportObjectProperties", capture.export_object_properties);
    ini.read("Capture", "MaxScriptMessageAssets", capture.max_script_message_assets);
    ini.read("Capture", "MaxObjectExports", capture.max_object_exports);
    ini.read("Capture", "ReflectionDump", capture.reflection_dump);
#endif
    return out;
}

ClientPaths resolve_client_paths(const ClientSettings& settings,
                                 const std::filesystem::path& config_directory) {
    return {resolve(settings.mods_directory, config_directory),
            resolve(settings.plugins_directory, config_directory),
#ifdef INFINIFUSION_DEVELOPMENT
            resolve(settings.capture.output_directory, config_directory),
#else
            {},
#endif
            config_directory / "infinifusion-ids.json"};
}

core::Result<ClientSettings> read_client_settings(const std::filesystem::path& file,
                                                  const ClientSettings& defaults) {
    std::error_code error;
    const bool exists = std::filesystem::exists(file, error);
    if (error)
        return core::make_error(core::ErrorCode::ReadFailed,
                                "client configuration query failed: " + error.message());
    if (!exists)
        return defaults;
    std::ifstream input(file, std::ios::binary);
    if (!input)
        return core::make_error(core::ErrorCode::ReadFailed, "client configuration cannot be opened");
    std::string bytes{std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
    if (input.bad())
        return core::make_error(core::ErrorCode::ReadFailed, "client configuration read failed");
    return decode_client_settings(bytes, defaults);
}

}
