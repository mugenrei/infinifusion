#pragma once
#include "core/value.hpp"
#include <string>
#include <string_view>
#include <vector>

namespace infinifusion::core {

std::string known_names(std::string_view wrong, const std::vector<std::string>& names);

std::string no_enum_value(std::string_view wrong, std::string_view enumeration,
                          const std::vector<EnumEntry>& entries);
}
