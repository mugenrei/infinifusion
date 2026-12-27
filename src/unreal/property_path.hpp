#pragma once
#include "core/provider.hpp"
#include "unreal/engine_bindings.hpp"
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace infinifusion::unreal {

struct ResolvedLeaf {
    void* property{};
    void* address{};
    std::string type;
    std::string canonical_path;
    std::vector<std::uintptr_t> layout_trace;
    bool dynamic_storage{};
};

bool is_asset_class(ReflectionBindings&, const void* object, std::string_view qualified_class);
bool is_script_message_asset(ReflectionBindings&, const void* object);

void* find_field(ReflectionBindings&, const void* struct_type, std::string_view requested);

std::string no_field(ReflectionBindings&, const void* struct_type, std::string_view requested);

void* match_property(ReflectionBindings&, const void* struct_type, std::string_view requested,
                     std::string& error);

using MapEntries = std::function<void*(void* map_property, void* map, core::PathSegment& key)>;
std::optional<ResolvedLeaf> resolve_leaf(ReflectionBindings&, void* root_structure, void* root_data,
                                         std::string_view requested_path, std::string& error,
                                         bool capture_trace = false, bool allow_complete = false,
                                         void* standalone_root = nullptr, const MapEntries& entries = {});

}
