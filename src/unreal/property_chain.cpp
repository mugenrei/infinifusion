#include "property_chain.hpp"
#include "platform/services.hpp"
#include <algorithm>
#include <array>
#include <cstring>
#include <unordered_set>
#include <vector>

namespace infinifusion::unreal {
bool visit_property_names(const void* structure, const FieldChainLayout& layout,
                          const std::function<bool(void*, const Name&)>& visitor) {
    if (!visitor)
        return false;
    constexpr std::size_t maximum_header = 80;
    if (layout.next_property > maximum_header - sizeof(void*) ||
        layout.property_name > maximum_header - sizeof(Name) ||
        layout.super > static_cast<std::size_t>(PTRDIFF_MAX) ||
        layout.first_property > static_cast<std::size_t>(PTRDIFF_MAX))
        return false;
    const auto extent = std::max(layout.next_property + sizeof(void*), layout.property_name + sizeof(Name));
    std::vector<const void*> hierarchy;
    std::unordered_set<const void*> types;
    for (auto* current = structure; current;) {
        if (!types.insert(current).second)
            return false;
        hierarchy.push_back(current);
        const auto next = platform::safe_read_at<void*>(current, static_cast<std::ptrdiff_t>(layout.super));
        if (!next)
            return false;
        current = *next;
    }
    std::unordered_set<void*> fields;
    for (auto type = hierarchy.rbegin(); type != hierarchy.rend(); ++type) {
        const auto first =
            platform::safe_read_at<void*>(*type, static_cast<std::ptrdiff_t>(layout.first_property));
        if (!first)
            return false;
        for (auto* field = *first; field;) {
            if (!fields.insert(field).second)
                return false;
            std::array<std::uint8_t, maximum_header> header{};
            if (!platform::safe_copy(field, header.data(), extent))
                return false;
            void* next{};
            Name name{};
            std::memcpy(&next, header.data() + layout.next_property, sizeof(next));
            std::memcpy(&name, header.data() + layout.property_name, sizeof(name));
            if (!visitor(field, name))
                return true;
            field = next;
        }
    }
    return true;
}
}
