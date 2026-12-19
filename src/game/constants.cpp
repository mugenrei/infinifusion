#include "game/constants.hpp"
#include <cstring>

namespace infinifusion::game::code_sites {
using core::ErrorCode;
using core::make_error;
namespace {
std::uint32_t word(const CodeSite& site) {
    std::uint32_t value{};
    std::memcpy(&value, site.original.data(), sizeof(value));
    return value;
}
std::vector<std::uint8_t> bytes(std::uint32_t value) {
    std::vector<std::uint8_t> out(4);
    std::memcpy(out.data(), &value, sizeof(value));
    return out;
}
std::string where(const CodeSite& site) {
    return "Code site " + std::to_string(site.rva);
}
}

core::Result<std::vector<std::uint8_t>> encode(const GameConstant& constant, const CodeSite& site,
                                               std::uint32_t value) {
    if (value < constant.minimum || value > constant.maximum)
        return make_error(ErrorCode::OutOfRange, std::string(constant.name) + " " + std::to_string(value) +
                                                     " is outside " + std::to_string(constant.minimum) + "-" +
                                                     std::to_string(constant.maximum));
    const auto original = site.original_bytes();
    if (value == constant.original)
        return std::vector<std::uint8_t>(original.begin(), original.end());
    const auto held = static_cast<std::int64_t>(value) + site.delta;
    const auto fits = [&](std::int64_t largest) { return held >= 0 && held <= largest; };
    const auto malformed = [&] {
        return make_error(ErrorCode::InvalidArgument, where(site) + " is not its expected instruction");
    };
    const auto too_large = [&] {
        return make_error(ErrorCode::OutOfRange, where(site) + " cannot hold " + std::to_string(held));
    };
    switch (site.encoding) {
    case CodeSite::Encoding::X86Imm32: {
        if (site.offset + 4u > site.size)
            return malformed();
        if (!fits(0x7FFFFFFF))
            return too_large();
        const auto field = static_cast<std::uint32_t>(held);
        std::vector<std::uint8_t> out(original.begin(), original.end());
        std::memcpy(out.data() + site.offset, &field, sizeof(field));
        return out;
    }
    case CodeSite::Encoding::A64AddSubImm12: {
        const auto original_word = word(site);

        if (site.size != 4 || ((original_word >> 24) & 0x1F) != 0x11 || (original_word >> 22) & 1)
            return malformed();
        if (!fits(0xFFF))
            return too_large();
        return bytes((original_word & ~(0xFFFu << 10)) | static_cast<std::uint32_t>(held) << 10);
    }
    case CodeSite::Encoding::A64MoveWideImm16: {
        const auto original_word = word(site);

        if (site.size != 4 || (original_word & 0x7FE00000u) != 0x52800000u)
            return malformed();
        if (!fits(0xFFFF))
            return too_large();
        return bytes((original_word & ~(0xFFFFu << 5)) | static_cast<std::uint32_t>(held) << 5);
    }
    case CodeSite::Encoding::A64LogicalByteMask: {
        const auto original_word = word(site);

        if (site.size != 4 || (original_word & 0xFFFFFC00u) != 0x121F1800u)
            return malformed();
        return bytes((original_word & 0x3FFu) | 0x12001C00u);
    }
    }
    return malformed();
}

Change change(const GameConstant& constant, std::span<const CodeSite> sites, std::uint32_t from, std::uint32_t to,
              const Replace& replace) {
    std::vector<std::pair<std::vector<std::uint8_t>, std::vector<std::uint8_t>>> plan;
    for (const auto& site : sites) {
        auto before = encode(constant, site, from);
        if (!before)
            return {false, false, before.error().message};
        auto after = encode(constant, site, to);
        if (!after)
            return {false, false, after.error().message};
        plan.emplace_back(std::move(before.value()), std::move(after.value()));
    }
    if (from == to)
        return {true, false, {}};
    for (std::size_t i = 0; i < sites.size(); ++i) {
        if (replace(sites[i], plan[i].first, plan[i].second))
            continue;
        bool restored = true;
        for (std::size_t j = i; j > 0; --j)
            restored = replace(sites[j - 1], plan[j - 1].second, plan[j - 1].first) && restored;
        const auto failed = where(sites[i]) + " could not be written";
        return {false, !restored, restored ? failed + "; earlier sites restored" : failed + "; rollback failed"};
    }
    return {true, false, {}};
}
}
