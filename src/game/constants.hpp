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
    std::int8_t delta{};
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
};

inline constexpr Capacity miracle_count{
    {"Miracle count", 146, 2, 255},
    "/Game/Blueprints/Gamedata/BinTable/GodParameter/Table/GodParameterDataTable.GodParameterDataTable",
    0};

inline constexpr std::array<const Capacity*, 1> capacities{&miracle_count};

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

Change change(const GameConstant&, std::span<const CodeSite>, std::uint32_t from, std::uint32_t to,
              const Replace&);
}
}
