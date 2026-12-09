#pragma once
#include "engine_types.hpp"
#include <cstddef>
#include <functional>

namespace infinifusion::unreal {
struct FieldChainLayout {
    std::size_t super, first_property, next_property, property_name;
};

bool visit_property_names(const void* structure, const FieldChainLayout& layout,
                          const std::function<bool(void*, const Name&)>& visitor);
}
