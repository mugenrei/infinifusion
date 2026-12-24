#pragma once
#include "core/result.hpp"
#include "formats/json.hpp"
#include <algorithm>
#include <charconv>
#include <cstdint>
#include <initializer_list>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>

namespace infinifusion::host::definitions {

struct Refused : std::runtime_error {
    core::ErrorCode code;
    explicit Refused(const std::string& message, core::ErrorCode error = core::ErrorCode::InvalidArgument)
        : std::runtime_error(message), code(error) {}
};
inline std::string in_quotes(std::string_view text) {
    return "\"" + std::string(text) + "\"";
}

template <class F> auto within(const std::string& part, F&& f) -> decltype(f()) {
    try {
        return f();
    } catch (const Refused& e) {
        throw Refused(part + ": " + e.what(), e.code);
    } catch (const std::runtime_error& e) {
        throw Refused(part + ": " + e.what());
    }
}
inline int64_t integer(const json::Value& value, std::string_view field) {
    const auto* n = value.number();
    int64_t result{};
    if (!n)
        throw Refused(std::string(field) + " must be a whole number");
    const auto r = std::from_chars(n->text.data(), n->text.data() + n->text.size(), result);
    if (r.ec != std::errc{} || r.ptr != n->text.data() + n->text.size())
        throw Refused(std::string(field) + " must be a whole number in range, not " + n->text);
    return result;
}
inline int64_t integer(const json::Value& value, std::string_view field, int64_t low, int64_t high) {
    const auto n = integer(value, field);
    if (n < low || n > high)
        throw Refused(std::string(field) + " must be between " + std::to_string(low) + " and " +
                      std::to_string(high));
    return n;
}
inline uint32_t u32(const json::Value& value, std::string_view field) {
    return static_cast<uint32_t>(integer(value, field, 0, UINT32_MAX));
}
inline bool decimal(std::string_view text, uint64_t& out) {
    const auto read = std::from_chars(text.data(), text.data() + text.size(), out);
    return !text.empty() &&
           std::all_of(text.begin(), text.end(), [](char c) { return c >= '0' && c <= '9'; }) &&
           read.ec == std::errc{} && read.ptr == text.data() + text.size();
}
inline std::string text_of(const json::Value& value, std::string_view field) {
    const auto* s = value.string();
    if (!s || s->empty())
        throw Refused(std::string(field) + " must be a nonempty string");
    if (s->find('\0') != std::string::npos)
        throw Refused(std::string(field) + " contains NUL");
    return *s;
}

class Fields {
public:
    Fields(const json::Value& value, std::string_view service, std::initializer_list<std::string_view> known)
        : Fields(value, service, std::span(known.begin(), known.size())) {}
    Fields(const json::Value& value, std::string_view service, std::span<const std::string_view> known)
        : value_(value) {
        if (!value.object())
            throw Refused(std::string(service) + " takes an object of fields (a table in Lua)");
        std::set<std::string_view> seen;
        for (const auto& [key, ignored] : *value.object()) {
            if (!seen.insert(key).second)
                throw Refused("field " + in_quotes(key) + " appears twice");
            if (std::find(known.begin(), known.end(), key) == known.end()) {
                std::string names;
                for (const auto name : known)
                    names += (names.empty() ? "" : ", ") + std::string(name);
                throw Refused("unknown field " + in_quotes(key) + "; " + std::string(service) + " takes " + names);
            }
        }
    }
    const json::Value* find(std::string_view key) const { return value_.find(key); }
    std::string text(std::string_view key) const {
        const auto* member = find(key);
        if (!member)
            throw Refused(std::string(key) + " is required");
        return text_of(*member, key);
    }
    std::string optional_text(std::string_view key) const {
        const auto* member = find(key);
        return member ? text_of(*member, key) : std::string{};
    }
    std::optional<bool> flag(std::string_view key) const {
        const auto* member = find(key);
        if (!member)
            return {};
        if (!member->boolean())
            throw Refused(std::string(key) + " must be true or false");
        return *member->boolean();
    }

private:
    const json::Value& value_;
};

}
