#pragma once
#include "core/value.hpp"
#include "formats/json.hpp"
#include "unreal/property_text.hpp"
#include <string>
#include <string_view>

namespace infinifusion::host::values {

std::string property_text(const json::Value& value);

std::string runtime_text(const json::Value& value);

std::string field_text(const json::Value& value);

core::Value value(const json::Value& value);

std::string import_text(const core::Value& value);

std::string asset_path(std::string_view path);

void refuse_localized_path(std::string_view path);
}
