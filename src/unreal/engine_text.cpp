#include "engine_text.hpp"
#include <cstdint>
#include <stdexcept>

namespace infinifusion::unreal {
namespace {
[[noreturn]] void invalid() {
    throw std::invalid_argument("invalid Unicode text");
}
}
std::u16string utf8_to_utf16(std::string_view text) {
    std::u16string output;
    output.reserve(text.size());
    for (std::size_t at = 0; at < text.size();) {
        const auto first = static_cast<std::uint8_t>(text[at++]);
        std::uint32_t scalar = first;
        unsigned trailing{};
        std::uint32_t minimum{};
        if (first < 0x80) {
        } else if (first >= 0xc2 && first <= 0xdf) {
            scalar = first & 0x1f;
            trailing = 1;
            minimum = 0x80;
        } else if (first >= 0xe0 && first <= 0xef) {
            scalar = first & 0x0f;
            trailing = 2;
            minimum = 0x800;
        } else if (first >= 0xf0 && first <= 0xf4) {
            scalar = first & 7;
            trailing = 3;
            minimum = 0x10000;
        } else
            invalid();
        if (trailing > text.size() - at)
            invalid();
        for (unsigned i = 0; i < trailing; ++i) {
            const auto next = static_cast<std::uint8_t>(text[at++]);
            if ((next & 0xc0) != 0x80)
                invalid();
            scalar = (scalar << 6) | (next & 0x3f);
        }
        if (scalar < minimum || scalar > 0x10ffff || (scalar >= 0xd800 && scalar <= 0xdfff))
            invalid();
        if (scalar <= 0xffff)
            output.push_back(static_cast<char16_t>(scalar));
        else {
            scalar -= 0x10000;
            output.push_back(static_cast<char16_t>(0xd800 + (scalar >> 10)));
            output.push_back(static_cast<char16_t>(0xdc00 + (scalar & 0x3ff)));
        }
    }
    return output;
}
std::string utf16_to_utf8(std::u16string_view text) {
    std::string output;
    output.reserve(text.size());
    for (std::size_t at = 0; at < text.size(); ++at) {
        std::uint32_t scalar = text[at];
        if (scalar >= 0xd800 && scalar <= 0xdbff) {
            if (++at == text.size() || text[at] < 0xdc00 || text[at] > 0xdfff)
                invalid();
            scalar = 0x10000 + ((scalar - 0xd800) << 10) + (text[at] - 0xdc00);
        } else if (scalar >= 0xdc00 && scalar <= 0xdfff)
            invalid();
        if (scalar < 0x80)
            output.push_back(static_cast<char>(scalar));
        else if (scalar < 0x800) {
            output.push_back(static_cast<char>(0xc0 | (scalar >> 6)));
            output.push_back(static_cast<char>(0x80 | (scalar & 0x3f)));
        } else if (scalar < 0x10000) {
            output.push_back(static_cast<char>(0xe0 | (scalar >> 12)));
            output.push_back(static_cast<char>(0x80 | ((scalar >> 6) & 0x3f)));
            output.push_back(static_cast<char>(0x80 | (scalar & 0x3f)));
        } else {
            output.push_back(static_cast<char>(0xf0 | (scalar >> 18)));
            output.push_back(static_cast<char>(0x80 | ((scalar >> 12) & 0x3f)));
            output.push_back(static_cast<char>(0x80 | ((scalar >> 6) & 0x3f)));
            output.push_back(static_cast<char>(0x80 | (scalar & 0x3f)));
        }
    }
    return output;
}
bool engine_text_whitespace(char16_t unit) noexcept {
    return unit == u' ' || (unit >= u'\t' && unit <= u'\r') || unit == 0x85 || unit == 0xa0 ||
           unit == 0x1680 || (unit >= 0x2000 && unit <= 0x200a) || unit == 0x2028 || unit == 0x2029 ||
           unit == 0x202f || unit == 0x205f || unit == 0x3000;
}
}
