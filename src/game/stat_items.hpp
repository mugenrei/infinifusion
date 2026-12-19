#pragma once
#include "game/constants.hpp"
#include <cstdint>
#include <string_view>

namespace infinifusion::game {

struct StatItemLimit {
    static constexpr std::string_view point = "smtvv.stat_item_limit";

    static constexpr GameConstant hp{"Stat item HP limit", 999, 0, 0x7FFFFFFF};
    static constexpr GameConstant mp{"Stat item MP limit", 999, 0, 0x7FFFFFFF};
    enum class Unit : std::uint8_t { Nahobino, Demon };
    struct Limits {
        std::uint32_t hp = StatItemLimit::hp.original, mp = StatItemLimit::mp.original;
    };
};
}
