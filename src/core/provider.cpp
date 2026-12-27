#include "core/provider.hpp"
#include <algorithm>
#include <limits>
#include <optional>

namespace infinifusion::core {
namespace {

bool in_name(char c) {
    return static_cast<unsigned char>(c) >= ' ' && c != '.' && c != '[' && c != ']';
}

bool plain_key(std::string_view key) {
    return !key.empty() && key.front() != ' ' && key.back() != ' ' && key.front() != '"' &&
           !std::all_of(key.begin(), key.end(), [](char c) { return c >= '0' && c <= '9'; }) &&
           std::none_of(key.begin(), key.end(),
                        [](char c) { return static_cast<unsigned char>(c) < ' ' || c == ']'; });
}

std::optional<std::string> read_key(std::string_view text, std::size_t& pos) {
    if (pos < text.size() && text[pos] == '"') {
        std::string key;
        for (++pos; pos < text.size() && text[pos] != '"'; ++pos) {
            if (text[pos] == '\\' && ++pos == text.size())
                return {};
            key += text[pos];
        }
        return pos++ < text.size() && !key.empty() ? std::optional(std::move(key)) : std::nullopt;
    }
    const auto end = std::min(text.find(']', pos), text.size());
    const auto key = text.substr(pos, end - pos);
    pos = end;
    return plain_key(key) ? std::optional(std::string(key)) : std::nullopt;
}
}

Result<PropertyPath> PropertyPath::parse(std::string_view text) {
    if (text.empty())
        return make_error(ErrorCode::InvalidArgument, "Path must not be empty");
    PropertyPath path;
    std::size_t pos = 0;
    while (pos < text.size()) {
        const auto start = pos;
        while (pos < text.size() && in_name(text[pos]))
            ++pos;
        if (pos == start || text[start] == ' ' || text[pos - 1] == ' ')
            return make_error(ErrorCode::InvalidArgument, "Expected property name");
        path.segments.push_back({PathSegment::Kind::Field, std::string(text.substr(start, pos - start)), 0});
        while (pos < text.size() && text[pos] == '[') {
            const auto close = text.find(']', ++pos);
            if (close == text.npos || close == pos ||
                !std::all_of(text.begin() + pos, text.begin() + close,
                             [](char c) { return c >= '0' && c <= '9'; })) {
                auto key = read_key(text, pos);
                if (!key || pos == text.size() || text[pos++] != ']')
                    return make_error(ErrorCode::InvalidArgument,
                                      "Expected the position in a list or the key in a map, in brackets");
                path.segments.push_back({PathSegment::Kind::Key, std::move(*key), 0});
                continue;
            }
            std::uint32_t index = 0;
            while (text[pos] != ']') {
                const unsigned digit = static_cast<unsigned>(text[pos++] - '0');
                if (index > (std::numeric_limits<std::uint32_t>::max() - digit) / 10)
                    return make_error(ErrorCode::OutOfRange, "Array index overflow");
                index = index * 10 + digit;
            }
            ++pos;
            path.segments.push_back({PathSegment::Kind::Index, {}, index});
        }
        if (pos == text.size())
            break;
        if (text[pos++] != '.' || pos == text.size())
            return make_error(ErrorCode::InvalidArgument, "Expected field separator");
    }
    return path;
}

std::string PropertyPath::string() const {
    std::string output;
    for (const auto& segment : segments) {
        if (segment.kind == PathSegment::Kind::Field) {
            if (!output.empty())
                output += '.';
            output += segment.field;
        } else if (segment.kind == PathSegment::Kind::Key) {
            output += '[';
            if (plain_key(segment.field))
                output += segment.field;
            else {
                output += '"';
                for (const auto c : segment.field.str())
                    output += (c == '"' || c == '\\' ? "\\" : "") + std::string(1, c);
                output += '"';
            }
            output += ']';
        } else
            output += '[' + std::to_string(segment.index) + ']';
    }
    return output;
}
}
