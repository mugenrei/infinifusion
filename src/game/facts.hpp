#pragma once
#include <cstdint>
#include <span>

namespace infinifusion::game {

class Facts {
public:
    virtual ~Facts() = default;

    virtual const std::uint8_t* passive_record(std::int32_t skill) = 0;
};

struct PassivePercent {
    std::int32_t hp{}, mp{};
};

inline PassivePercent passive_percent(Facts& game, std::span<const std::int32_t> skills) {
    PassivePercent sum;
    for (const auto skill : skills)
        if (skill) {
            const auto* record = game.passive_record(skill);
            sum.hp += record[0x10];
            sum.mp += record[0x11];
        }
    return sum;
}
}
