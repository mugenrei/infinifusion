#pragma once
#include <string>
#include <string_view>

namespace infinifusion::unreal {

std::u16string utf8_to_utf16(std::string_view text);
std::string utf16_to_utf8(std::u16string_view text);
bool engine_text_whitespace(char16_t unit) noexcept;
}
