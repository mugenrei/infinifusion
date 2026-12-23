#include "core/provider.hpp"
#include <limits>

namespace infinifusion::core {
namespace {

bool in_name(char c) {
    return static_cast<unsigned char>(c) >= ' ' && c != '.' && c != '[' && c != ']';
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
            ++pos;
            if (pos == text.size() || text[pos] < '0' || text[pos] > '9')
                return make_error(ErrorCode::InvalidArgument, "Expected unsigned array index");
            std::uint32_t index = 0;
            while (pos < text.size() && text[pos] >= '0' && text[pos] <= '9') {
                const unsigned digit = static_cast<unsigned>(text[pos++] - '0');
                if (index > (std::numeric_limits<std::uint32_t>::max() - digit) / 10)
                    return make_error(ErrorCode::OutOfRange, "Array index overflow");
                index = index * 10 + digit;
            }
            if (pos == text.size() || text[pos++] != ']')
                return make_error(ErrorCode::InvalidArgument, "Expected closing index bracket");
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
        } else
            output += '[' + std::to_string(segment.index) + ']';
    }
    return output;
}
}
