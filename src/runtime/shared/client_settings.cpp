#include "client_settings.hpp"
#include "unreal/engine_text.hpp"
#include <algorithm>
#include <charconv>
#include <fstream>
#include <iterator>
#include <string_view>
#include <utility>

namespace infinifusion::runtime {
namespace {
core::Error invalid(std::string message) {
    return core::make_error(core::ErrorCode::InvalidArgument, std::move(message));
}

char16_t lower_ascii(char16_t c) noexcept {
    return c >= u'A' && c <= u'Z' ? static_cast<char16_t>(c + (u'a' - u'A')) : c;
}
bool equal_ascii_ci(std::u16string_view a, std::u16string_view b) noexcept {
    if (a.size() != b.size())
        return false;
    for (std::size_t i = 0; i < a.size(); ++i)
        if (lower_ascii(a[i]) != lower_ascii(b[i]))
            return false;
    return true;
}
bool whitespace(char16_t c) noexcept {
    return unreal::engine_text_whitespace(c);
}
std::u16string_view trim(std::u16string_view s) noexcept {
    while (!s.empty() && whitespace(s.front()))
        s.remove_prefix(1);
    while (!s.empty() && whitespace(s.back()))
        s.remove_suffix(1);
    return s;
}
std::string utf8(std::u16string_view s) {
    return unreal::utf16_to_utf8(s);
}
std::filesystem::path path_from_utf8(std::string_view s) {
    return std::filesystem::path(std::u8string_view(reinterpret_cast<const char8_t*>(s.data()), s.size()));
}
std::string path_to_utf8(const std::filesystem::path& path) {
    const auto value = path.u8string();
    return {reinterpret_cast<const char*>(value.data()), value.size()};
}

core::Result<std::u16string> decode(std::string_view bytes) {
    try {
        if (bytes.size() >= 2 && static_cast<unsigned char>(bytes[0]) == 0xff &&
            static_cast<unsigned char>(bytes[1]) == 0xfe) {
            bytes.remove_prefix(2);
            if (bytes.size() % 2 != 0)
                return invalid("UTF-16LE settings have an odd byte count");
            std::u16string result;
            result.reserve(bytes.size() / 2);
            for (std::size_t i = 0; i < bytes.size(); i += 2) {
                const auto lo = static_cast<unsigned char>(bytes[i]);
                const auto hi = static_cast<unsigned char>(bytes[i + 1]);
                result.push_back(static_cast<char16_t>(lo | (static_cast<unsigned>(hi) << 8)));
            }
            (void)unreal::utf16_to_utf8(result);
            if (result.find(u'\0') != std::u16string::npos)
                return invalid("client settings contain NUL");
            return result;
        }
        if (bytes.size() >= 2 && static_cast<unsigned char>(bytes[0]) == 0xfe &&
            static_cast<unsigned char>(bytes[1]) == 0xff)
            return invalid("UTF-16BE settings are unsupported");
        if (bytes.size() >= 3 && static_cast<unsigned char>(bytes[0]) == 0xef &&
            static_cast<unsigned char>(bytes[1]) == 0xbb && static_cast<unsigned char>(bytes[2]) == 0xbf)
            bytes.remove_prefix(3);
        auto result = unreal::utf8_to_utf16(bytes);
        if (result.find(u'\0') != std::u16string::npos)
            return invalid("client settings contain NUL");
        return result;
    } catch (const std::invalid_argument&) {
        return invalid("client settings have invalid Unicode encoding");
    }
}

struct Entry {
    std::u16string section, key, value;
};
core::Result<std::vector<Entry>> parse(std::u16string_view text) {
    std::vector<Entry> entries;
    std::u16string section;
    std::size_t at{};
    while (at <= text.size()) {
        const auto end = text.find_first_of(u"\r\n", at);
        const auto stop = end == std::u16string_view::npos ? text.size() : end;
        auto line = trim(text.substr(at, stop - at));
        if (!line.empty() && line.front() != u';' && line.front() != u'#') {
            if (line.front() == u'[') {
                if (line.size() < 2 || line.back() != u']') {
                    section.clear();
                    if (end == std::u16string_view::npos)
                        break;
                    at = end + 1;
                    if (text[end] == u'\r' && at < text.size() && text[at] == u'\n')
                        ++at;
                    continue;
                }
                auto name = trim(line.substr(1, line.size() - 2));
                if (name.empty()) {
                    section.clear();
                } else
                    section.assign(name);
            } else {
                const auto eq = line.find(u'=');
                if (eq == std::u16string_view::npos) {
                    if (end == std::u16string_view::npos)
                        break;
                    at = end + 1;
                    if (text[end] == u'\r' && at < text.size() && text[at] == u'\n')
                        ++at;
                    continue;
                }
                auto key = trim(line.substr(0, eq));
                if (key.empty()) {
                    if (end == std::u16string_view::npos)
                        break;
                    at = end + 1;
                    if (text[end] == u'\r' && at < text.size() && text[at] == u'\n')
                        ++at;
                    continue;
                }
                auto value = trim(line.substr(eq + 1));
                if (value.size() >= 2 && ((value.front() == u'"' && value.back() == u'"') ||
                                          (value.front() == u'\'' && value.back() == u'\''))) {
                    value.remove_prefix(1);
                    value.remove_suffix(1);
                }
                entries.push_back({section, std::u16string(key), std::u16string(value)});
            }
        }
        if (end == std::u16string_view::npos)
            break;
        at = end + 1;
        if (text[end] == u'\r' && at < text.size() && text[at] == u'\n')
            ++at;
    }
    return entries;
}

std::u16string_view find(const std::vector<Entry>& entries, std::u16string_view section,
                         std::u16string_view key, std::u16string_view fallback) {
    for (auto it = entries.rbegin(); it != entries.rend(); ++it)
        if (equal_ascii_ci(it->section, section) && equal_ascii_ci(it->key, key))
            return it->value;
    return fallback;
}
bool parse_bool(std::u16string_view raw, bool fallback) {
    auto s = trim(raw);
    if (equal_ascii_ci(s, u"true") || equal_ascii_ci(s, u"yes") || equal_ascii_ci(s, u"on") || s == u"1")
        return true;
    if (equal_ascii_ci(s, u"false") || equal_ascii_ci(s, u"no") || equal_ascii_ci(s, u"off") || s == u"0")
        return false;
    return fallback;
}
std::uint32_t parse_u32(std::u16string_view raw, std::uint32_t fallback) {
    auto value = trim(raw);
    if (value.empty())
        return fallback;
    if (value.front() == u'+')
        value.remove_prefix(1);
    if (value.empty())
        return fallback;
    const auto bytes = utf8(value);
    std::uint32_t out{};
    const auto [ptr, ec] = std::from_chars(bytes.data(), bytes.data() + bytes.size(), out, 10);
    return ec == std::errc{} && ptr == bytes.data() + bytes.size() ? out : fallback;
}
std::vector<std::string> parse_list(std::u16string_view raw, bool trim_items) {
    std::vector<std::string> result;
    std::size_t at{};
    while (at <= raw.size()) {
        const auto end = raw.find(u';', at);
        const auto stop = end == std::u16string_view::npos ? raw.size() : end;
        auto item = raw.substr(at, stop - at);
        if (trim_items)
            item = trim(item);
        if (!item.empty())
            result.push_back(utf8(item));
        if (end == std::u16string_view::npos)
            break;
        at = end + 1;
    }
    return result;
}
bool switch_device_path(const std::filesystem::path& path) {
    const auto s = path.generic_string();
    const auto colon = s.find(":/");
    return colon != std::string::npos && colon > 0 && s.find('/') > colon;
}
std::filesystem::path resolve(const std::filesystem::path& path, const std::filesystem::path& base) {
    if (path.is_absolute() || switch_device_path(path))
        return path;
    return base / path;
}
}

core::Result<ClientSettings> decode_client_settings(std::string_view bytes, const ClientSettings& defaults) {
    auto text = decode(bytes);
    if (!text)
        return text.error();
    auto parsed = parse(text.value());
    if (!parsed)
        return parsed.error();
    const auto& entries = parsed.value();
    auto get = [&](std::u16string_view section, std::u16string_view key,
                   std::string_view fallback) -> std::u16string {
        const auto fb = unreal::utf8_to_utf16(fallback);
        return std::u16string(find(entries, section, key, fb));
    };
    ClientSettings out = defaults;
    out.api_enabled =
        parse_bool(get(u"API", u"Enabled", defaults.api_enabled ? "true" : "false"), defaults.api_enabled);
    out.overlay_enabled = parse_bool(get(u"Mods", u"Enabled", defaults.overlay_enabled ? "true" : "false"),
                                     defaults.overlay_enabled);
    out.hot_reload =
        parse_bool(get(u"Mods", u"HotReload", defaults.hot_reload ? "true" : "false"), defaults.hot_reload);
    out.debug_logging = parse_bool(get(u"Logging", u"DebugMode", defaults.debug_logging ? "true" : "false"),
                                   defaults.debug_logging);
    out.poll_interval_ms =
        parse_u32(get(u"Mods", u"PollIntervalMs", std::to_string(defaults.poll_interval_ms)),
                  defaults.poll_interval_ms);
    out.callback_budget_us =
        parse_u32(get(u"API", u"CallbackBudgetUs", std::to_string(defaults.callback_budget_us)),
                  defaults.callback_budget_us);
    out.reload_key = utf8(get(u"Mods", u"ReloadKey", defaults.reload_key));
    out.mods_directory =
        path_from_utf8(utf8(get(u"Mods", u"ModsDirectory", path_to_utf8(defaults.mods_directory))));
    out.plugins_directory =
        path_from_utf8(utf8(get(u"API", u"PluginsDirectory", path_to_utf8(defaults.plugins_directory))));
    out.lua_directory =
        path_from_utf8(utf8(get(u"API", u"LuaDirectory", path_to_utf8(defaults.lua_directory))));
    if (out.lua_directory.empty())
        out.lua_directory = out.mods_directory;

    const auto has_key = [&](std::u16string_view key) {
        return std::any_of(entries.begin(), entries.end(), [&](const Entry& entry) {
            return equal_ascii_ci(entry.section, u"API") && equal_ascii_ci(entry.key, key);
        });
    };
    if (has_key(u"NativePlugins"))
        out.native_plugins = parse_list(get(u"API", u"NativePlugins", ""), false);
    if (has_key(u"LuaMods"))
        out.lua_mods = parse_list(get(u"API", u"LuaMods", ""), true);
#ifdef INFINIFUSION_DEVELOPMENT
    auto& capture = out.capture;
    auto number = [&](std::u16string_view key, std::uint32_t value) {
        return parse_u32(get(u"Capture", key, std::to_string(value)), value);
    };
    auto boolean = [&](std::u16string_view key, bool value) {
        return parse_bool(get(u"Capture", key, value ? "true" : "false"), value);
    };
    capture.enabled = boolean(u"Enabled", capture.enabled);
    capture.initial_delay_ms = number(u"InitialDelayMs", capture.initial_delay_ms);
    capture.repeat_interval_ms = number(u"RepeatIntervalMs", capture.repeat_interval_ms);
    capture.repeat_count = std::max(1u, number(u"RepeatCount", capture.repeat_count));
    capture.output_directory =
        path_from_utf8(utf8(get(u"Capture", u"OutputDirectory", path_to_utf8(capture.output_directory))));
    capture.max_tables = number(u"MaxTables", capture.max_tables);
    capture.max_rows_per_table = number(u"MaxRowsPerTable", capture.max_rows_per_table);
    capture.max_array_elements = number(u"MaxArrayElements", capture.max_array_elements);
    capture.max_depth = number(u"MaxDepth", capture.max_depth);
    capture.include_empty_tables = boolean(u"IncludeEmptyTables", capture.include_empty_tables);
    capture.write_raw_fallback = boolean(u"WriteRawFallback", capture.write_raw_fallback);
    capture.export_script_message_assets =
        boolean(u"ExportScriptMessageAssets", capture.export_script_message_assets);
    capture.export_object_properties = boolean(u"ExportObjectProperties", capture.export_object_properties);
    capture.max_script_message_assets = number(u"MaxScriptMessageAssets", capture.max_script_message_assets);
    capture.max_object_exports = number(u"MaxObjectExports", capture.max_object_exports);
    capture.reflection_dump = boolean(u"ReflectionDump", capture.reflection_dump);
#endif
    return out;
}

ClientPaths resolve_client_paths(const ClientSettings& settings,
                                 const std::filesystem::path& config_directory) {
    return {resolve(settings.mods_directory, config_directory),
            resolve(settings.plugins_directory, config_directory),
            resolve(settings.lua_directory, config_directory),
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
