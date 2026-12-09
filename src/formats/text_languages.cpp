#include "formats/text_languages.hpp"
#include "formats/json.hpp"

#include <algorithm>
#include <stdexcept>

namespace infinifusion::formats::languages {
namespace {
constexpr std::string_view prefix = "{\"languages\"";
bool same(std::string_view a, std::string_view b) noexcept {
    return a.size() == b.size() && std::equal(a.begin(), a.end(), b.begin(), [](char x, char y) {
               const auto lower = [](char c) { return c >= 'A' && c <= 'Z' ? static_cast<char>(c + 32) : c; };
               return lower(x) == lower(y);
           });
}
}

bool culture_code(std::string_view code) noexcept {
    return !code.empty() && std::all_of(code.begin(), code.end(), [](char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || c == '_';
    });
}

bool is_envelope(std::string_view text) noexcept {
    return text.starts_with(prefix);
}

std::string envelope(const std::map<std::string, std::string>& by_culture,
                     const std::optional<std::string>& fallback) {
    std::string out(prefix);
    out += ":{";
    bool first = true;
    for (const auto& [culture, text] : by_culture) {
        out += (first ? "" : ",") + json::quote(culture) + ":" + json::quote(text);
        first = false;
    }
    out += "}";
    if (fallback)
        out += ",\"default\":" + json::quote(*fallback);
    return out + "}";
}

Choice choose(std::string_view text, std::string_view culture) {
    if (!is_envelope(text))
        return {std::string(text), {}};
    const auto parsed = json::parse(text);
    const auto* root = parsed.value ? &*parsed.value : nullptr;
    const auto* variants = root ? root->find("languages") : nullptr;
    if (!root || !root->object() || !variants || !variants->object())
        throw std::runtime_error("language text is not {\"languages\": {...}, \"default\": ...}");
    for (const auto& [key, value] : *root->object())
        if ((key != "languages" && key != "default") || (key == "default" && !value.string()))
            throw std::runtime_error("language text has an unknown or invalid member: " + key);
    for (const auto& [key, value] : *variants->object())
        if (!culture_code(key) || !value.string())
            throw std::runtime_error("language text needs culture names with import text: " + key);
    for (auto wanted = culture; !wanted.empty();) {
        for (const auto& [key, value] : *variants->object())
            if (same(key, wanted))
                return {*value.string(), key};
        const auto cut = wanted.find_last_of("-_");
        wanted = cut == std::string_view::npos ? std::string_view{} : wanted.substr(0, cut);
    }
    if (const auto* fallback = root->find("default"))
        return {*fallback->string(), "default"};
    return {};
}

}
