#include "game/constants.hpp"
#include <algorithm>
#include <array>
#include <cstdlib>
#include <cstring>

namespace infinifusion::game {
std::uint32_t Capacity::value(std::span<const std::uint32_t> records, bool others) const noexcept {
    const auto count = first + records[table];
    if (!other_from || count < other_from)
        return count;
    const auto reached = others && other_table < records.size() ? other_first + records[other_table] : 0;
    return std::min(count, std::max(reached, other_from - 1));
}
}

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

Change apply(std::span<const Edit> edits, const Replace& replace) {
    for (std::size_t i = 0; i < edits.size(); ++i) {
        if (replace(*edits[i].site, edits[i].before, edits[i].after))
            continue;
        bool restored = true;
        for (std::size_t j = i; j > 0; --j)
            restored = replace(*edits[j - 1].site, edits[j - 1].after, edits[j - 1].before) && restored;
        const auto failed = where(*edits[i].site) + " could not be written";
        return {false, !restored,
                restored ? failed + "; earlier sites restored" : failed + "; rollback failed"};
    }
    return {true, false, {}};
}

Change change(const GameConstant& constant, std::span<const CodeSite> sites, std::uint32_t from, std::uint32_t to,
              const Replace& replace) {
    std::vector<Edit> plan;
    for (const auto& site : sites) {
        auto before = encode(constant, site, from);
        if (!before)
            return {false, false, before.error().message};
        auto after = encode(constant, site, to);
        if (!after)
            return {false, false, after.error().message};
        plan.push_back({&site, std::move(before.value()), std::move(after.value())});
    }
    return from == to ? Change{true, false, {}} : code_sites::apply(plan, replace);
}

core::Result<SecondRange> second_range(std::span<const CodeSite> sites, Numbers numbers, std::uint64_t image,
                                       std::uint64_t at) {
    SecondRange out;
    const auto put = [](std::vector<std::uint8_t>& to, std::span<const std::uint8_t> code) {
        to.insert(to.end(), code.begin(), code.end());
    };
    for (const auto& site : sites) {
        const auto original = site.original_bytes();
        const auto place = image + site.rva;
        const auto here = [&] {
            return at + out.code.size();
        };
        const auto away = [&](std::uint64_t from, std::uint64_t to) {
            return static_cast<std::int64_t>(to - from);
        };
        const auto far = [&] {
            return make_error(ErrorCode::OutOfRange, where(site) + " is too far from its code for a jump");
        };

        const auto first = static_cast<std::int64_t>(numbers.first) + site.delta;
        const auto last = static_cast<std::int64_t>(numbers.last) + site.delta;
        const auto start = here();
        Edit edit{&site, {original.begin(), original.end()}, {}};
        if (site.encoding == CodeSite::Encoding::A64AddSubImm12) {
            const auto compare = word(site);
            if (site.size != 4 || (compare & 0xFFC0001Fu) != 0x7100001Fu)
                return make_error(ErrorCode::InvalidArgument,
                                  where(site) + " is not its expected instruction");
            if (first < 0 || last > 0xFFF)
                return make_error(ErrorCode::OutOfRange, where(site) + " cannot hold the second range");
            const auto with = [&](std::int64_t value) {
                return (compare & ~(0xFFFu << 10)) | static_cast<std::uint32_t>(value) << 10;
            };
            constexpr std::int64_t reach = std::int64_t{1} << 27;
            const auto jump = [&](std::uint64_t from, std::uint64_t to) {
                return 0x14000000u | (static_cast<std::uint32_t>(away(from, to) >> 2) & 0x3FFFFFFu);
            };
            const auto back = place + 4;
            if (std::abs(away(start, place)) >= reach - 64)
                return far();
            for (const auto code : {with(first), 0x540000A3u,
                                    with(last), 0x54000068u,
                                    0x7A41EBE0u, jump(start + 20, back),
                                    compare, jump(start + 28, back)})
                put(out.code, bytes(code));
            edit.after = bytes(jump(place, start));
        } else if (site.encoding == CodeSite::Encoding::X86Imm32 && site.offset + 4u == site.size &&
                   site.size >= 5) {
            if (first < 0)
                return make_error(ErrorCode::OutOfRange, where(site) + " cannot hold the second range");
            const auto with = [&](std::int64_t value) {
                std::vector<std::uint8_t> compare(original.begin(), original.end());
                const auto field = static_cast<std::uint32_t>(value);
                std::memcpy(compare.data() + site.offset, &field, sizeof(field));
                return compare;
            };
            bool reached = true;
            const auto jump = [&](std::uint64_t from, std::uint64_t to) {
                const auto distance = away(from + 5, to);
                reached &= distance == static_cast<std::int32_t>(distance);
                std::vector<std::uint8_t> code{0xE9, 0, 0, 0, 0};
                const auto field = static_cast<std::uint32_t>(distance);
                std::memcpy(code.data() + 1, &field, sizeof(field));
                return code;
            };
            const auto back = place + site.size;
            const auto own =
                static_cast<std::uint8_t>(site.size + 2 + 2 + 5);
            put(out.code, with(first));
            put(out.code, std::array<std::uint8_t, 2>{0x72, own});
            put(out.code, with(last));
            put(out.code, std::array<std::uint8_t, 2>{0x77, 7});
            put(out.code, std::array<std::uint8_t, 2>{0x39, 0xC0});
            put(out.code, jump(here(), back));
            put(out.code, original);
            put(out.code, jump(here(), back));
            edit.after = jump(place, start);
            edit.after.resize(site.size, 0x90);
            if (!reached)
                return far();
        } else
            return make_error(ErrorCode::InvalidArgument, where(site) + " is not its expected instruction");
        out.edits.push_back(std::move(edit));
    }
    return out;
}
}
