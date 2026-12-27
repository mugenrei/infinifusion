#include "game/battle.hpp"
#include "game/constants.hpp"
#include "game/demon_pairs.hpp"
#include "game/facts.hpp"
#include "game/unit_cap.hpp"
#include "platform/services.hpp"
#include "runtime/windows/api_runtime.hpp"
#include "runtime/windows/entry_hook.hpp"
#include "runtime/windows/game_hooks.hpp"
#include "runtime/windows/log.hpp"

#include <Windows.h>

#include <algorithm>
#include <array>
#include <cstring>
#include <optional>
#include <span>
#include <string>
#include <type_traits>
#include <vector>

namespace infinifusion::runtime::windows {
namespace {
using Site = game::CodeSite;

std::uintptr_t address(const std::uint8_t* image) noexcept {
    return reinterpret_cast<std::uintptr_t>(image);
}

game::code_sites::Replace writer(std::uint8_t* image) {
    return [image](const Site& site, std::span<const std::uint8_t> expected,
                   std::span<const std::uint8_t> replacement) {
        auto* at = image + site.rva;
        DWORD protection{};
        if (expected.size() != replacement.size() || !platform::code_matches(address(at), expected) ||
            !VirtualProtect(at, replacement.size(), PAGE_EXECUTE_READWRITE, &protection))
            return false;
        std::memcpy(at, replacement.data(), replacement.size());
        VirtualProtect(at, replacement.size(), protection, &protection);
        FlushInstructionCache(GetCurrentProcess(), at, replacement.size());
        return platform::code_matches(address(at), replacement);
    };
}

struct SkillArray {
    const std::int32_t* data;
    std::int32_t count, capacity;
};
std::atomic<void (*)(std::int32_t*, SkillArray*, bool)> g_finalize{};
using PassiveRecord = const std::uint8_t*(std::int32_t);
PassiveRecord* g_passive_record{};

class GameFacts final : public game::Facts {
public:
    const std::uint8_t* passive_record(std::int32_t skill) override { return g_passive_record(skill); }
};

void finalize(std::int32_t* stats, SkillArray* skills, bool big_cap) {
    std::optional<game::UnitCapProvider::Caps> caps;
    with_api("a unit's HP and MP cap", [&](ApiRuntime& api) {
        std::span<const std::int32_t> list;
        if (skills && skills->data && skills->count > 0)
            list = {skills->data, static_cast<std::size_t>(skills->count)};
        GameFacts facts;
        caps = api.engine().party_caps(big_cap, list, facts);
    });

    g_finalize.load(std::memory_order_relaxed)(stats, skills, caps ? true : big_cap);
    if (caps)
        game::UnitCapProvider::apply(stats, *caps);
}

bool hook_unit_cap(EntryHooks& hooks) {
    auto* const image = hooks.image();
    const auto address = reinterpret_cast<std::uintptr_t>(image);
    if (!platform::code_matches(address + build::Facts::passive_record_rva, build::Facts::passive_record) ||
        !platform::code_matches(address + build::Facts::passive_record_body_rva,
                                build::Facts::passive_record_body))
        return false;
    g_passive_record = reinterpret_cast<PassiveRecord*>(image + build::Facts::passive_record_rva);
    return hooks.install("Unit stats", build::UnitCap::entry, finalize, g_finalize);
}

using Items = build::StatItems;
using Limit = game::StatItemLimit;
using Word = std::uint64_t;

struct ItemFunction {
    const char* name;
    std::span<const Site> hp, mp;
    std::uint32_t hp_value = Limit::hp.original, mp_value = Limit::mp.original;
    bool broken{};
    std::atomic<void*> original{};
};
enum : std::size_t { NahobinoAdd, DemonAdd, NahobinoPreview, DemonPreview, DemonUse, NahobinoUse };
ItemFunction g_items[]{
    {"Stat item add (Nahobino)", Items::nahobino_add_hp, Items::nahobino_add_mp},
    {"Stat item add (demon)", Items::demon_add_hp, Items::demon_add_mp},
    {"Stat item preview (Nahobino)", Items::nahobino_preview_hp, Items::nahobino_preview_mp},
    {"Stat item preview (demon)", Items::demon_preview_hp, Items::demon_preview_mp},
    {"Stat item use (demon)", {}, Items::demon_use_mp},
    {"Stat item use (Nahobino)", {}, Items::nahobino_use_mp},
};
game::code_sites::Replace g_write_item_site;

void move(ItemFunction& function, const game::GameConstant& constant, std::span<const Site> sites,
          std::uint32_t& current, std::uint32_t to) {
    if (function.broken || sites.empty() || current == to)
        return;
    const auto result = game::code_sites::change(constant, sites, current, to, g_write_item_site);
    if (result.changed) {
        current = to;
        return;
    }
    function.broken = true;
    log_line("ERROR", std::string(function.name) + ": " + std::string(constant.name) + " " +
                          std::to_string(current) + " -> " + std::to_string(to) + " failed (" +
                          result.message + (result.uncertain ? "; sites disagree" : "") +
                          "); this function keeps its limit");
}

template <class... Words> Word call_item(std::size_t index, Limit::Unit unit, Word demon, Words... words) {
    auto& function = g_items[index];
    with_api("the stat item limit", [&](ApiRuntime& api) {
        const auto limits = api.engine().stat_item_limits(unit, static_cast<std::int32_t>(demon));
        move(function, Limit::hp, function.hp, function.hp_value, limits.hp);
        move(function, Limit::mp, function.mp, function.mp_value, limits.mp);
    });
    return reinterpret_cast<Word (*)(Words...)>(function.original.load(std::memory_order_relaxed))(words...);
}
Word nahobino_add(Word stat, Word gain, Word dry_run) {
    return call_item(NahobinoAdd, Limit::Unit::Nahobino, 0, stat, gain, dry_run);
}
Word demon_add(Word stat, Word index, Word gain, Word dry_run) {
    return call_item(DemonAdd, Limit::Unit::Demon, index, stat, index, gain, dry_run);
}
Word nahobino_preview(Word out, Word item) {
    return call_item(NahobinoPreview, Limit::Unit::Nahobino, 0, out, item);
}
Word demon_preview(Word out, Word item, Word index) {
    return call_item(DemonPreview, Limit::Unit::Demon, index, out, item, index);
}
Word demon_use(Word out, Word item, Word unit, Word index, Word dry_run) {
    return call_item(DemonUse, Limit::Unit::Demon, index, out, item, unit, index, dry_run);
}
Word nahobino_use(Word out, Word item, Word unit, Word dry_run) {
    return call_item(NahobinoUse, Limit::Unit::Nahobino, 0, out, item, unit, dry_run);
}

bool hook_stat_items(EntryHooks& hooks) {
    auto* const image = hooks.image();
    for (const auto& function : g_items)
        if (!certified(address(image), function.hp) || !certified(address(image), function.mp)) {
            log_line("WARN", std::string(function.name) + ": a limit site does not match this build");
            return false;
        }
    g_write_item_site = writer(image);
    const struct {
        const Items::Entry& entry;
        void* wrapper;
    } entries[]{{Items::nahobino_add, reinterpret_cast<void*>(&nahobino_add)},
                {Items::demon_add, reinterpret_cast<void*>(&demon_add)},
                {Items::nahobino_preview, reinterpret_cast<void*>(&nahobino_preview)},
                {Items::demon_preview, reinterpret_cast<void*>(&demon_preview)},
                {Items::demon_use, reinterpret_cast<void*>(&demon_use)},
                {Items::nahobino_use, reinterpret_cast<void*>(&nahobino_use)}};
    static_assert(std::size(entries) == std::size(g_items));
    for (std::size_t i = 0; i < std::size(entries); ++i) {
        const auto& entry = entries[i].entry;
        if (!hooks.install(g_items[i].name, {entry.rva, entry.prologue, entry.following}, entries[i].wrapper,
                           g_items[i].original))
            return false;
    }
    return true;
}

bool hook_passive_numbers(std::uint8_t* image) {
    const auto& sites = build::Capacity::passive_skills;
    if (!certified(address(image), sites))
        return false;
    std::vector<game::code_sites::Edit> edits;
    auto* const memory = near_code(image + sites.front().rva, [&](std::uint64_t at) {
        auto range = game::code_sites::second_range(sites, game::mod_passives, address(image), at);
        if (!range)
            return std::vector<std::uint8_t>{};
        edits = std::move(range.value().edits);
        return std::move(range.value().code);
    });
    if (!memory)
        return false;
    const auto result = game::code_sites::apply(edits, writer(image));
    if (!result.changed) {
        log_line("ERROR", "Passive skill numbers: " + result.message);
        if (!result.uncertain)
            VirtualFree(memory, 0, MEM_RELEASE);
    }
    return result.changed;
}

using HitCheck = std::remove_pointer_t<game::Battle::HitCheck>;
using HitHp = std::remove_pointer_t<game::Battle::HitHp>;
using HitMp = std::remove_pointer_t<game::Battle::HitMp>;
std::atomic<HitCheck*> g_hit_check{};
std::atomic<HitHp*> g_hit_hp{};
std::atomic<HitMp*> g_hit_mp{};

std::uint8_t hit_check(void* hit, bool forecast) {
    auto* const original = g_hit_check.load(std::memory_order_relaxed);
    std::optional<std::uint8_t> answer;
    with_api("whether a hit lands",
             [&](ApiRuntime& api) { answer = api.engine().hit_check(hit, forecast, original); });
    return answer ? *answer : original(hit, forecast);
}
std::int32_t hit_hp(void* hit, bool damage, float critical, float scale, std::uint8_t kind, bool reflected) {
    auto* const original = g_hit_hp.load(std::memory_order_relaxed);
    std::optional<std::int32_t> answer;
    with_api("the HP of a hit", [&](ApiRuntime& api) {
        answer = api.engine().hit_hp(hit, damage, critical, scale, kind, reflected, original,
                                     g_hit_mp.load(std::memory_order_relaxed));
    });
    return answer ? *answer : original(hit, damage, critical, scale, kind, reflected);
}
std::int32_t hit_mp(void* hit, bool damage, float critical, float scale, std::uint8_t kind) {
    auto* const original = g_hit_mp.load(std::memory_order_relaxed);
    std::optional<std::int32_t> answer;
    with_api("the MP of a hit", [&](ApiRuntime& api) {
        answer = api.engine().hit_mp(hit, damage, critical, scale, kind, original);
    });
    return answer ? *answer : original(hit, damage, critical, scale, kind);
}

bool hook_hits(EntryHooks& hooks) {
    return hooks.install("Hit check", build::Hits::check, hit_check, g_hit_check) &&
           hooks.install("Hit MP", build::Hits::mp, hit_mp, g_hit_mp) &&
           hooks.install("Hit HP", build::Hits::hp, hit_hp, g_hit_hp);
}

std::atomic<std::remove_pointer_t<game::DemonPairs::Unite>*> g_unite{};

std::int32_t unite(std::int32_t demon, std::int32_t other) {
    auto* const original = g_unite.load(std::memory_order_relaxed);
    std::optional<std::int32_t> answer;
    with_api("what two demons make",
             [&](ApiRuntime& api) { answer = api.engine().unite(demon, other, original); });
    return answer ? *answer : original(demon, other);
}

std::atomic<std::uint64_t (*)(void*, void*)> g_save_body{};
std::atomic<std::uint64_t (*)(void*, void*, std::uint8_t)> g_save_state{};

std::uint64_t save_body(void* body, void* archive) {
    const auto result = g_save_body.load(std::memory_order_relaxed)(body, archive);
    with_api("what mods keep in a save", [&](ApiRuntime& api) { api.engine().save_file(body, archive); });
    return result;
}
std::uint64_t save_state(void* state, void* body, std::uint8_t saving) {
    const auto result = g_save_state.load(std::memory_order_relaxed)(state, body, saving);
    with_api("a game that is saved or loaded",
             [&](ApiRuntime& api) { api.engine().save_state(body, saving != 0); });
    return result;
}

}

void offer_rules(EntryHooks& hooks, ApiRuntime& api) {
    auto* const image = hooks.image();
    const std::span<const Site> big_cap{build::UnitCap::big_cap};
    if (hook_unit_cap(hooks))
        api.engine().enable_unit_caps(certified(address(image), big_cap) ? big_cap : std::span<const Site>{},
                                      writer(image));
    else
        log_line("WARN", "Unit stat finalization hook unavailable; smtvv.unit_cap is not offered");
    if (hook_stat_items(hooks))
        api.engine().enable_stat_item_limits();
    else
        log_line("WARN", "Stat item functions unavailable; smtvv.stat_item_limit is not offered");
    if (hook_hits(hooks))
        api.engine().enable_hits();
    else
        log_line("WARN", "Hit functions unavailable; smtvv.battle.hit is not offered");
    if (!hooks.install("Demon pairs", build::DemonPairs::unite, unite, g_unite))
        log_line("WARN", "The function that says what two demons make is not as expected; mods' demons make "
                         "nothing with others");
    if (hooks.install("Save body", build::Saves::body, save_body, g_save_body) &&
        hooks.install("Save state", build::Saves::state, save_state, g_save_state))
        api.engine().enable_saves(build::Saves::layout);
    else
        log_line("WARN", "Save functions unavailable; infinifusion.save is not offered");
    api.engine().enable_capacities(address(image), build::Capacity::bindings, writer(image));
    if (hook_passive_numbers(image))
        api.engine().enable_passive_numbers();
    else
        log_line(
            "WARN",
            "The places that tell passive skills by their number are not as expected; mods can add none");
}

}
