#include "game/demon_pairs.hpp"

namespace infinifusion::game {
namespace {
constexpr std::uint32_t base_table = 0, guest_offset = 17, no_compendium_offset = 115;
}

void DemonPairs::published(std::span<const core::TbcrPatchProvider::Definition> definitions,
                           const std::function<bool(std::uint32_t)>& is_free) {
    origins_.clear();
    for (const auto& definition : definitions) {
        if (!definition.named() || definition.table_index != base_table || !is_free(definition.first()))
            continue;
        const auto demon = static_cast<std::int32_t>(definition.first());
        if (const auto& from = definition.from; from && from->table == base_table && from->record)
            origins_[demon] = {static_cast<std::int32_t>(*from->record)};
        const auto found = origins_.find(demon);
        if (found == origins_.end())
            continue;
        const auto set = [&](std::uint32_t offset, bool& flag) {
            if (offset < definition.active_mask.size() && definition.active_mask[offset])
                flag = definition.bytes[offset] != 0;
        };
        set(guest_offset, found->second.guest);
        set(no_compendium_offset, found->second.no_compendium);
    }
}
std::int32_t DemonPairs::origin(std::int32_t demon) const {
    const auto found = origins_.find(demon);
    if (found == origins_.end())
        return demon;
    return found->second.guest || found->second.no_compendium ? 0 : found->second.demon;
}
std::int32_t DemonPairs::unite(std::int32_t demon, std::int32_t other, Unite original) const {
    if (const auto made = original(demon, other))
        return made;
    const auto first = origin(demon), second = origin(other);
    return first == demon && second == other ? 0 : original(first, second);
}
}
