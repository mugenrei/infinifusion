#pragma once
#include "core/result.hpp"
#include "core/value.hpp"
#include "unreal/engine_bindings.hpp"
#include <string_view>

namespace infinifusion::unreal {

core::Result<core::FieldType> scalar_field_type(ReflectionBindings&, void* property,
                                               std::string_view property_type);
}
