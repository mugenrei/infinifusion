#include "unreal/property_path.hpp"
#include "unreal/object_discovery.hpp"
#include "unreal/reflected_name.hpp"
#include "unreal/property_chain.hpp"
#include "platform/services.hpp"
#include <charconv>
#include <cctype>
#include <limits>
#include <unordered_set>

namespace infinifusion::unreal {
using namespace platform;
namespace {
struct PathSegment {
    std::string name;
    std::optional<std::size_t> index;
};
std::uint8_t* byte_offset(const void* base, std::size_t delta) noexcept {
    const auto address = reinterpret_cast<std::uintptr_t>(base);
    if (!address || delta > std::numeric_limits<std::uintptr_t>::max() - address)
        return nullptr;
    return reinterpret_cast<std::uint8_t*>(address + delta);
}
}

bool is_asset_class(ReflectionBindings& runtime, const void* object, std::string_view qualified_class) {
    void* current = safe_read_at<void*>(object, runtime.reflection_layout().object_class).value_or(nullptr);
    std::unordered_set<void*> visited;
    while (current && visited.insert(current).second) {
        if (object_path(runtime, current) == qualified_class)
            return true;
        current = safe_read_at<void*>(current, runtime.reflection_layout().fields.super).value_or(nullptr);
    }
    return false;
}

bool is_script_message_asset(ReflectionBindings& runtime, const void* object) {
    return is_asset_class(runtime, object, "/Script/Project.ScriptMessageAsset");
}

std::string friendly_property_name(std::string_view runtime_name) {
    const auto last = runtime_name.rfind('_');
    if (last == std::string_view::npos || runtime_name.size() - last - 1 != 32)
        return std::string(runtime_name);
    for (std::size_t index = last + 1; index < runtime_name.size(); ++index) {
        if (!std::isxdigit(static_cast<unsigned char>(runtime_name[index])))
            return std::string(runtime_name);
    }
    const auto prior = runtime_name.rfind('_', last - 1);
    if (prior == std::string_view::npos || prior + 1 == last)
        return std::string(runtime_name);
    for (std::size_t index = prior + 1; index < last; ++index) {
        if (!std::isdigit(static_cast<unsigned char>(runtime_name[index])))
            return std::string(runtime_name);
    }
    return std::string(runtime_name.substr(0, prior));
}

std::optional<std::vector<PathSegment>> parse_property_path(std::string_view path, std::string& error) {
    std::vector<PathSegment> segments;
    std::size_t cursor{};
    while (cursor < path.size()) {
        const auto name_begin = cursor;
        while (cursor < path.size() && path[cursor] != '.' && path[cursor] != '[')
            ++cursor;
        if (cursor == name_begin) {
            error = "empty property path segment";
            return std::nullopt;
        }
        PathSegment segment;
        segment.name = std::string(path.substr(name_begin, cursor - name_begin));
        if (cursor < path.size() && path[cursor] == '[') {
            ++cursor;
            const auto index_begin = cursor;
            while (cursor < path.size() && std::isdigit(static_cast<unsigned char>(path[cursor])))
                ++cursor;
            if (index_begin == cursor || cursor >= path.size() || path[cursor] != ']') {
                error = "array index must be an unsigned integer in brackets";
                return std::nullopt;
            }
            std::size_t index{};
            const auto conversion = std::from_chars(path.data() + index_begin, path.data() + cursor, index);
            if (conversion.ec != std::errc{}) {
                error = "array index is out of range";
                return std::nullopt;
            }
            segment.index = index;
            ++cursor;
        }
        segments.emplace_back(std::move(segment));
        if (cursor == path.size())
            break;
        if (path[cursor] != '.') {
            error = "expected '.' between property path segments";
            return std::nullopt;
        }
        ++cursor;
        if (cursor == path.size()) {
            error = "property path cannot end with '.'";
            return std::nullopt;
        }
    }
    if (segments.empty()) {
        error = "property path is empty";
        return std::nullopt;
    }
    return segments;
}

void* match_property(ReflectionBindings& runtime, const void* struct_type, std::string_view requested,
                     std::string& error) {
    void* friendly_match{};
    void* exact_match{};
    std::string friendly_runtime_name;
    const auto walked = visit_property_names(
        struct_type, runtime.reflection_layout().fields, [&](void* property, const Name& name) {

            const auto runtime_name = runtime.name(name);
            if (infinifusion::unreal::reflected_name_equal(runtime_name, requested)) {
                exact_match = property;
                return false;
            }
            if (infinifusion::unreal::reflected_name_equal(friendly_property_name(runtime_name), requested)) {
                if (friendly_match) {
                    error = "friendly property name '" + std::string(requested) + "' is ambiguous between '" +
                            friendly_runtime_name + "' and '" + runtime_name + "'";
                    return false;
                }
                friendly_match = property;
                friendly_runtime_name = runtime_name;
            }
            return true;
        });
    if (!walked) {
        error = "reflected property chain unreadable or cyclic";
        return nullptr;
    }
    if (exact_match)
        return exact_match;
    if (!error.empty())
        return nullptr;
    if (!friendly_match && error.empty())
        error = "property '" + std::string(requested) + "' was not found";
    return friendly_match;
}

std::optional<ResolvedLeaf> resolve_leaf(ReflectionBindings& runtime, void* row_struct, void* row_data,
                                         std::string_view requested_path, std::string& error,
                                         bool capture_trace, bool allow_complete, void* standalone_root) {
    auto segments = parse_property_path(requested_path, error);
    if (!segments)
        return std::nullopt;
    void* current_struct = row_struct;
    auto* current_data = reinterpret_cast<std::uint8_t*>(row_data);
    std::string canonical;
    std::vector<std::uintptr_t> trace;
    bool dynamic_storage = false;
    if (!row_struct || !row_data) {
        error = "missing root structure/storage";
        return std::nullopt;
    }
    for (std::size_t segment_index = 0; segment_index < segments->size(); ++segment_index) {
        const auto& segment = (*segments)[segment_index];
        void* property = match_property(runtime, current_struct, segment.name, error);
        if (!property)
            return std::nullopt;
        auto info = runtime.property(property);
        if (info.offset < 0 || info.element_size <= 0 || info.array_dim <= 0) {
            error = "property '" + info.name + "' has invalid runtime layout";
            return std::nullopt;
        }
        const auto structure_size =
            safe_read_at<std::int32_t>(current_struct, runtime.reflection_layout().structure_size);
        const auto property_size = static_cast<std::uint64_t>(info.element_size) * info.array_dim;
        if (!structure_size || *structure_size <= 0 || info.offset > *structure_size ||
            property_size > static_cast<std::uint64_t>(*structure_size - info.offset)) {
            error = "property '" + info.name + "' exceeds its reflected owner storage";
            return std::nullopt;
        }
        if (capture_trace)
            trace.insert(trace.end(), {reinterpret_cast<std::uintptr_t>(current_struct),
                                       reinterpret_cast<std::uintptr_t>(current_data),
                                       reinterpret_cast<std::uintptr_t>(property),
                                       static_cast<std::uintptr_t>(info.offset),
                                       static_cast<std::uintptr_t>(info.element_size),
                                       static_cast<std::uintptr_t>(info.array_dim)});
        if (!canonical.empty())
            canonical.push_back('.');
        canonical += info.name;
        const bool last = segment_index + 1 == segments->size();
        const bool complete = allow_complete && last && !segment.index;
        if (segment_index == 0 && standalone_root && property != standalone_root) {
            error = "standalone storage does not match the requested root property";
            return std::nullopt;
        }
        auto* value_address = segment_index == 0 && standalone_root
                                  ? current_data
                                  : byte_offset(current_data, static_cast<std::size_t>(info.offset));
        if (!value_address) {
            error = "property address overflow";
            return std::nullopt;
        }

        if (info.array_dim > 1 && !complete) {
            if (!segment.index) {
                error = "static array property '" + info.name + "' requires an index";
                return std::nullopt;
            }
            if (*segment.index >= static_cast<std::size_t>(info.array_dim)) {
                error = "static array index is outside '" + info.name + "'";
                return std::nullopt;
            }
            value_address =
                byte_offset(value_address, *segment.index * static_cast<std::size_t>(info.element_size));
            if (!value_address) {
                error = "static array address overflow";
                return std::nullopt;
            }
            canonical += '[' + std::to_string(*segment.index) + ']';
        } else if (segment.index && info.type != "ArrayProperty") {
            error = "non-array property '" + info.name + "' cannot have an index";
            return std::nullopt;
        }

        if (info.type == "ArrayProperty" && !complete) {
            if (!segment.index) {
                error = "dynamic array property '" + info.name + "' requires an existing element index";
                return std::nullopt;
            }
            const auto header = safe_read<StringHeader>(value_address);
            void* inner =
                safe_read_at<void*>(property, runtime.reflection_layout().property_inner).value_or(nullptr);
            if (!header || !inner || header->num < 0 || header->max < header->num ||
                *segment.index >= static_cast<std::size_t>(header->num) || !header->data) {
                error = "dynamic array index is outside '" + info.name + "'";
                return std::nullopt;
            }
            const auto inner_info = runtime.property(inner);
            if (inner_info.element_size <= 0) {
                error = "dynamic array '" + info.name + "' has an invalid inner property";
                return std::nullopt;
            }
            dynamic_storage = true;
            if (capture_trace)
                trace.insert(trace.end(), {reinterpret_cast<std::uintptr_t>(value_address),
                                           reinterpret_cast<std::uintptr_t>(header->data),
                                           static_cast<std::uintptr_t>(header->num),
                                           static_cast<std::uintptr_t>(header->max),
                                           reinterpret_cast<std::uintptr_t>(inner),
                                           static_cast<std::uintptr_t>(inner_info.element_size)});
            const auto stride = static_cast<std::size_t>(inner_info.element_size);
            if (static_cast<std::size_t>(header->max) > std::numeric_limits<std::size_t>::max() / stride) {
                error = "dynamic array byte size overflow";
                return std::nullopt;
            }
            value_address = byte_offset(header->data, *segment.index * stride);
            if (!value_address) {
                error = "dynamic array address overflow";
                return std::nullopt;
            }
            canonical += '[' + std::to_string(*segment.index) + ']';
            property = inner;
            info = inner_info;
        }

        if (last) {
            if (!allow_complete && (info.type == "StructProperty" || info.type == "ArrayProperty" ||
                                    info.type == "MapProperty" || info.type == "SetProperty")) {
                error =
                    "property path resolves to container type '" + info.type + "'; select a supported leaf";
                return std::nullopt;
            }
            return ResolvedLeaf{.property = property,
                                .address = value_address,
                                .type = info.type,
                                .canonical_path = std::move(canonical),
                                .layout_trace = std::move(trace),
                                .dynamic_storage = dynamic_storage};
        }

        if (info.type != "StructProperty") {
            error = "property '" + info.name + "' is not a struct and cannot contain another segment";
            return std::nullopt;
        }
        current_struct =
            safe_read_at<void*>(property, runtime.reflection_layout().property_inner).value_or(nullptr);
        if (!current_struct) {
            error = "struct property '" + info.name + "' has no runtime struct type";
            return std::nullopt;
        }
        current_data = value_address;
    }
    error = "property path did not resolve";
    return std::nullopt;
}

}
