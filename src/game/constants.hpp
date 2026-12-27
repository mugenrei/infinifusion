#pragma once
#include "core/result.hpp"
#include <array>
#include <cstdint>
#include <functional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace infinifusion::game {

struct GameConstant {
    std::string_view name;
    std::uint32_t original, minimum, maximum;
};

struct CodeSite {
    enum class Encoding : std::uint8_t {
        X86Imm32,
        A64AddSubImm12,
        A64MoveWideImm16,
        A64LogicalByteMask
    };
    std::uintptr_t rva{};
    std::int16_t delta{};
    Encoding encoding{};
    std::uint8_t offset{};
    std::uint8_t size{};
    std::array<std::uint8_t, 8> original{};

    std::span<const std::uint8_t> original_bytes() const noexcept { return {original.data(), size}; }
};

struct Capacity {
    GameConstant constant;
    std::string_view asset;
    std::uint32_t table;
    std::uint32_t first{};

    std::uint32_t other_from{}, other_table{}, other_first{};

    std::uint32_t value(std::span<const std::uint32_t> records, bool others) const noexcept;
};

inline constexpr Capacity miracle_count{
    {"Miracle count", 146, 2, 255},
    "/Game/Blueprints/Gamedata/BinTable/GodParameter/Table/GodParameterDataTable.GodParameterDataTable",
    0};

inline constexpr Capacity highest_skill{{"Highest skill number", 950, 800, 4095},
                                        "/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillData.SkillData",
                                        6,
                                        800,
                                        3072,
                                        1,
                                        400};

struct Numbers {
    std::uint32_t first, last;
};
inline constexpr Numbers mod_passives{3072, 4095};

inline constexpr std::array<const Capacity*, 2> capacities{&miracle_count, &highest_skill};

struct CapacitySites {
    const Capacity* capacity;
    std::span<const CodeSite> sites;
};

namespace code_sites {

core::Result<std::vector<std::uint8_t>> encode(const GameConstant&, const CodeSite&, std::uint32_t value);

using Replace = std::function<bool(const CodeSite&, std::span<const std::uint8_t> expected,
                                   std::span<const std::uint8_t> replacement)>;
struct Change {
    bool changed{};
    bool uncertain{};
    std::string message;
};
struct Edit {
    const CodeSite* site;
    std::vector<std::uint8_t> before, after;
};

Change apply(std::span<const Edit>, const Replace&);

Change change(const GameConstant&, std::span<const CodeSite>, std::uint32_t from, std::uint32_t to,
              const Replace&);

struct SecondRange {
    std::vector<std::uint8_t> code;
    std::vector<Edit> edits;
};
inline constexpr std::size_t a64_second_range_bytes = 32;
core::Result<SecondRange> second_range(std::span<const CodeSite>, Numbers, std::uint64_t image,
                                       std::uint64_t at);
}
}
