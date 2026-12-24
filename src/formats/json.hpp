#pragma once

#include <charconv>
#include <cmath>
#include <cstddef>
#include <initializer_list>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

namespace infinifusion::json {
struct Number {
    std::string text;
};

class Value {
public:
    using Array = std::vector<Value>;
    using Object = std::vector<std::pair<std::string, Value>>;
    using Storage = std::variant<std::nullptr_t, bool, Number, std::string, Array, Object>;

    Value() noexcept = default;
    explicit Value(bool value) : storage_(value) {}
    explicit Value(Number value) : storage_(std::move(value)) {}
    explicit Value(std::string value) : storage_(std::move(value)) {}
    explicit Value(Array value) : storage_(std::move(value)) {}
    explicit Value(Object value) : storage_(std::move(value)) {}

    [[nodiscard]] bool is_null() const noexcept;
    [[nodiscard]] const bool* boolean() const noexcept;
    [[nodiscard]] const Number* number() const noexcept;
    [[nodiscard]] const std::string* string() const noexcept;
    [[nodiscard]] const Array* array() const noexcept;
    [[nodiscard]] const Object* object() const noexcept;
    [[nodiscard]] const Value* find(std::string_view key) const noexcept;

private:
    Storage storage_{nullptr};
};

struct Error {
    std::string message;
    std::size_t offset{};
    std::size_t line{1};
    std::size_t column{1};
};

inline constexpr unsigned max_depth = 128;

struct Result {
    std::optional<Value> value;
    std::optional<Error> error;
};

namespace detail {
inline const char* short_escape(unsigned char c) noexcept {
    switch (c) {
    case '"':
        return "\\\"";
    case '\\':
        return "\\\\";
    case '\b':
        return "\\b";
    case '\f':
        return "\\f";
    case '\n':
        return "\\n";
    case '\r':
        return "\\r";
    case '\t':
        return "\\t";
    default:
        return nullptr;
    }
}
}
[[nodiscard]] inline std::size_t quoted_size(std::string_view text) noexcept {
    std::size_t size = 2;
    for (const unsigned char c : text)
        size += detail::short_escape(c) ? 2 : c < 0x20 ? 6 : 1;
    return size;
}

inline char* write_quoted(char* out, std::string_view text) noexcept {
    constexpr char hex[] = "0123456789abcdef";
    *out++ = '"';
    for (const unsigned char c : text) {
        if (const auto* escape = detail::short_escape(c)) {
            *out++ = escape[0];
            *out++ = escape[1];
        } else if (c < 0x20) {
            for (const char ch : {'\\', 'u', '0', '0', hex[c >> 4], hex[c & 15]})
                *out++ = ch;
        } else
            *out++ = static_cast<char>(c);
    }
    *out++ = '"';
    return out;
}
[[nodiscard]] inline std::string quote(std::string_view text) {
    std::string out(quoted_size(text), '\0');
    write_quoted(out.data(), text);
    return out;
}

template <class T> [[nodiscard]] std::string real(T value) {
    if (!std::isfinite(value))
        return std::isnan(value) ? "\"nan\"" : value > 0 ? "\"inf\"" : "\"-inf\"";
    char buffer[32];
    std::string text(buffer, std::to_chars(buffer, buffer + sizeof(buffer), value).ptr);
    if (text.find_first_of(".e") == std::string::npos)
        text += ".0";
    return text;
}

[[nodiscard]] std::string stringify(const Value& value);
[[nodiscard]] Result parse(std::string_view input);
}
