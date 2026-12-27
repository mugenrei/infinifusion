#pragma once
#include "core/tbcr_patch.hpp"
#include <cstdint>
#include <functional>
#include <map>
#include <span>
#include <string_view>

namespace infinifusion::game {

class DemonPairs {
public:
    using Unite = std::int32_t (*)(std::int32_t demon, std::int32_t other);
    static constexpr std::string_view asset =
        "/Game/Blueprints/Gamedata/BinTable/Devil/NKMBaseTable.NKMBaseTable";

    void published(std::span<const core::TbcrPatchProvider::Definition>,
                   const std::function<bool(std::uint32_t)>& is_free);
    std::int32_t unite(std::int32_t demon, std::int32_t other, Unite) const;
    std::size_t size() const noexcept { return origins_.size(); }

private:
    struct Origin {
        std::int32_t demon{};
        bool guest{}, no_compendium{};
    };
    std::map<std::int32_t, Origin> origins_;
    std::int32_t origin(std::int32_t demon) const;
};
}
