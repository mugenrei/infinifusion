#pragma once
#include "formats/json.hpp"
#include "unreal/property_text.hpp"
namespace infinifusion::json_mods {

unreal::PropertyValue property_value(const infinifusion::json::Value& value, unsigned depth = 0);
std::string property_text(const infinifusion::json::Value& value);

std::string field_text(const infinifusion::json::Value& value);

void refuse_localized_path(std::string_view path);
}
