#include "formats/id_spaces.hpp"
#include "core/path_identity.hpp"
#include "formats/json.hpp"

#include <algorithm>
#include <array>
#include <charconv>
#include <map>
#include <set>
#include <stdexcept>
#include <tuple>

namespace infinifusion::formats::ids {
namespace {
using Kind = Site::Kind;
constexpr std::string_view devil_messages = "/Game/Blueprints/Event/Common/DevilMsgTable.DevilMsgTable";
constexpr std::string_view garden_speech =
    "/Game/Blueprints/Map/Garden/Tables/GardenDevilSpeechTypeMsgTable.GardenDevilSpeechTypeMsgTable";
constexpr std::string_view nkm = "/Game/Blueprints/Gamedata/BinTable/Devil/NKMBaseTable.NKMBaseTable";
constexpr std::string_view unite = "/Game/Blueprints/Gamedata/BinTable/Unite/UniteTable.UniteTable";
constexpr std::string_view skills = "/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillData.SkillData";
constexpr std::string_view skill_info =
    "/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillInfoData.SkillInfoData";
constexpr std::string_view encounters = "/Game/Blueprints/Gamedata/BinTable/Map/EncountData.EncountData";
constexpr std::string_view event_encounters =
    "/Game/Blueprints/Gamedata/BinTable/Map/EventEncountData.EventEncountData";
constexpr std::string_view shops = "/Game/Blueprints/Gamedata/BinTable/Facility/Table/ShopTable.ShopTable";
constexpr std::string_view items = "/Game/Blueprints/Gamedata/BinTable/Item/ItemTable.ItemTable";
constexpr std::string_view boss_flags = "/Game/Blueprints/Gamedata/BinTable/Battle/Boss/BossFlag.BossFlag";
constexpr std::string_view navigators = "/Game/Blueprints/Gamedata/BinTable/Map/NaviDevilData.NaviDevilData";
constexpr std::string_view abscesses = "/Game/Blueprints/Gamedata/BinTable/Map/D_BaseTable.D_BaseTable";
constexpr std::string_view miracles =
    "/Game/Blueprints/Gamedata/BinTable/GodParameter/Table/GodParameterDataTable.GodParameterDataTable";
constexpr std::string_view missions = "/Game/Blueprints/Gamedata/BinTable/Mission/MissionTable.MissionTable";
constexpr std::string_view ui_graphics =
    "/Game/Blueprints/Gamedata/BinTable/UIGraphcis/DevilUIGraphicsTable.DevilUIGraphicsTable";

constexpr std::array<Range, 5> talk_free{{{4, 4}, {17, 18}, {20, 21}, {23, 31}, {96, 96}}};
constexpr std::array<Site, 3> talk_references{{
    {Kind::TbcrField, nkm, 0, "talk_type"},
    {Kind::TbcrField, nkm, 0, "replacement_talk_type"},
    {Kind::TableRow, garden_speech, 0, {}},
}};
constexpr std::array<FreeValue, 1> talk_free_entry{
    {{"MsgAsset_2_BE129CF040410E30C604E1A9FAB1549C", R"({"$type": "soft_object", "value": null})"}}};

constexpr std::array<Range, 1> recipe_free{{{62, 65535}}};

constexpr std::array<Range, 18> demon_free{{{541, 549},
                                            {599, 600},
                                            {631, 640},
                                            {642, 642},
                                            {644, 649},
                                            {651, 680},
                                            {694, 699},
                                            {702, 704},
                                            {787, 789},
                                            {791, 800},
                                            {894, 895},
                                            {900, 909},
                                            {914, 920},
                                            {949, 957},
                                            {981, 1000},
                                            {1003, 1100},
                                            {1149, 1149},
                                            {1163, 1200}}};
constexpr std::array<Site, 17> demon_references{{
    {Kind::TbcrRecord, nkm, 1, {}},
    {Kind::TbcrRecord, ui_graphics, 0, {}},
    {Kind::TbcrField, nkm, 0, "id"},
    {Kind::TbcrField, nkm, 0, "description_demon_id"},
    {Kind::TbcrField, unite, 4, "ingredients"},
    {Kind::TbcrField, unite, 4, "result_id"},
    {Kind::TbcrField, nkm, 1, "earlier_form_demon_id"},
    {Kind::TbcrField, nkm, 1, "analysis_demon_id"},
    {Kind::TbcrField, nkm, 1, "acquaintance_demon_id"},
    {Kind::TbcrField, nkm, 1, "quiz_demons"},
    {Kind::TbcrField, encounters, 0, "shown_demon_id"},
    {Kind::TbcrField, encounters, 1, "enemies"},
    {Kind::TbcrField, event_encounters, 0, "shown_demon_id"},
    {Kind::TbcrField, event_encounters, 0, "enemies"},
    {Kind::TbcrField, items, 2, "demon_id"},
    {Kind::TbcrField, boss_flags, 0, "demon_id"},
    {Kind::TbcrField, navigators, 1, "demon_id"},
}};
constexpr std::array<FreeValue, 2> demon_free_entry{{{"name_id", "58"}, {"level", "1"}}};

constexpr std::string_view event_flags =
    "/Game/Blueprints/Gamedata/BinTable/Event/EventFlagTable.EventFlagTable";
constexpr std::array<Range, 1> flag_free{{{1702, 4095}}};
constexpr std::array<Site, 34> flag_references{{
    {Kind::TbcrField, nkm, 0, "fusion_event_flag"},
    {Kind::TbcrField, nkm, 0, "no_dismiss_event_flag"},
    {Kind::TbcrField, nkm, 0, "dismiss_event_flag"},
    {Kind::TbcrField, nkm, 1, "item_drops.1.event_flag"},
    {Kind::TbcrField, nkm, 1, "item_drops.2.event_flag"},
    {Kind::TbcrField, nkm, 1, "item_drops.3.event_flag"},
    {Kind::TbcrField, miracles, 0, "premise_event_flag"},
    {Kind::TbcrField, missions, 0, "conditions.1.event_flag"},
    {Kind::TbcrField, missions, 0, "conditions.2.event_flag"},
    {Kind::TbcrField, missions, 0, "conditions.3.event_flag"},
    {Kind::TbcrField, missions, 0, "conditions.4.event_flag"},
    {Kind::TbcrField, missions, 0, "completion_flags"},
    {Kind::TbcrField, missions, 0, "cleared_flags"},
    {Kind::TbcrField, missions, 0, "conditions_flag"},
    {Kind::TbcrField, missions, 0, "entry_flag"},
    {Kind::TbcrField, missions, 0, "required_flag"},
    {Kind::TbcrField, missions, 0, "required_flag_old_route"},
    {Kind::TbcrField, missions, 0, "required_flag_new_route"},
    {Kind::TbcrField, missions, 0, "time_limit_flag"},
    {Kind::TbcrField, encounters, 0, "start_event_flag"},
    {Kind::TbcrField, encounters, 0, "end_event_flag"},
    {Kind::TbcrField, shops, 0, "start_event_flags"},
    {Kind::TbcrField, shops, 0, "end_event_flag"},
    {Kind::TbcrField, abscesses, 0, "start_event_flag"},
    {Kind::TbcrField, abscesses, 0, "end_event_flag"},
    {Kind::TbcrField, abscesses, 0, "after_event_flag"},
    {Kind::TbcrField, navigators, 0, "start_event_flag"},
    {Kind::TbcrField, navigators, 0, "end_event_flag"},
    {Kind::TbcrField, navigators, 0, "battle_event_flag"},
    {Kind::TbcrField, navigators, 0, "finds.1.event_flag"},
    {Kind::TbcrField, navigators, 0, "finds.2.event_flag"},
    {Kind::TbcrField, navigators, 0, "finds.3.event_flag"},
    {Kind::TbcrField, navigators, 0, "finds.4.event_flag"},
    {Kind::TbcrField, navigators, 1, "event_flag"},
}};

constexpr std::array<Range, 12> mission_free{{{118, 118},
                                              {149, 149},
                                              {158, 158},
                                              {168, 168},
                                              {182, 182},
                                              {195, 195},
                                              {199, 199},
                                              {207, 207},
                                              {213, 213},
                                              {215, 217},
                                              {220, 220},
                                              {223, 223}}};
constexpr std::array<Site, 1> mission_references{{{Kind::TbcrField, missions, 0, "required_missions"}}};
constexpr std::array<FreeValue, 3> mission_free_entry{
    {{"major_type", "0"}, {"conditions.1.type", "0"}, {"entry_flag", "0"}}};

constexpr std::array<Range, 1> skill_free{{{951, 3071}}};
constexpr std::array<Range, 1> passive_free{{{3072, 4095}}};
constexpr std::array<Site, 19> skill_references{{
    {Kind::TbcrField, nkm, 0, "skills"},
    {Kind::TbcrField, nkm, 0, "unique_skill"},
    {Kind::TbcrField, nkm, 0, "learned_skills.1.skill"},
    {Kind::TbcrField, nkm, 0, "learned_skills.2.skill"},
    {Kind::TbcrField, nkm, 0, "learned_skills.3.skill"},
    {Kind::TbcrField, nkm, 0, "learned_skills.4.skill"},
    {Kind::TbcrField, nkm, 0, "learned_skills.5.skill"},
    {Kind::TbcrField, nkm, 0, "learned_skills.6.skill"},
    {Kind::TbcrField, nkm, 0, "learned_skills.7.skill"},
    {Kind::TbcrField, nkm, 0, "learned_skills.8.skill"},
    {Kind::TbcrField, nkm, 1, "skills"},
    {Kind::TbcrField, nkm, 1, "unique_skill"},
    {Kind::TbcrField, skills, 0, "follow_up_skill"},
    {Kind::TbcrField, skills, 6, "follow_up_skill"},
    {Kind::TbcrField, nkm, 1, "magatsuhi_skill"},
    {Kind::TbcrField, items, 0, "skill_id"},
    {Kind::TbcrField, items, 1, "skill_id"},
    {Kind::TbcrField, skill_info, 0, "id"},
    {Kind::TbcrField, skill_info, 1, "id"},
}};

const std::array<Table, 1> talk_tables{
    {{{Kind::TableRow, devil_messages, 0, {}}, talk_free, talk_free_entry}}};
const std::array<Table, 1> recipe_tables{{{{Kind::TbcrField, unite, 4, "sort_id"}, recipe_free, {}}}};
const std::array<Table, 1> demon_tables{{{{Kind::TbcrRecord, nkm, 0, {}}, demon_free, demon_free_entry}}};
const std::array<Table, 1> flag_tables{{{{Kind::TbcrField, event_flags, 5, "id"}, flag_free, {}}}};
const std::array<Table, 1> mission_tables{
    {{{Kind::TbcrRecord, missions, 0, {}}, mission_free, mission_free_entry}}};
const std::array<Table, 2> skill_tables{{{{Kind::TbcrField, skills, 6, "id"}, skill_free, {}, 2001, 801},
                                         {{Kind::TbcrField, skills, 1, "id"}, passive_free, {}, {}, 401}}};

const std::array<Space, 6> all{{
    {"talk_type", 0, 111, 112, talk_tables, talk_references, false},
    {"special_fusion_order", 0, 65535, 62, recipe_tables, {}, false},
    {"demon_id", 0, 1200, 1201, demon_tables, demon_references, true},
    {"event_flag", 1, 8191, 8192, flag_tables, flag_references, true},
    {"mission_id", 0, 223, 224, mission_tables, mission_references, true},
    {"skill_id", 1, 4095, 951, skill_tables, skill_references, true},
}};

bool same(const Site& a, const Site& b) {
    return a.kind == b.kind && core::PathEqual{}(a.asset, b.asset) &&
           (a.kind == Kind::TableRow || a.table == b.table) && a.field == b.field;
}
std::uint64_t number(const json::Value& value, const char* what) {
    const auto* n = value.number();
    std::uint64_t result{};
    const auto end = n ? n->text.data() + n->text.size() : nullptr;
    const auto read = n ? std::from_chars(n->text.data(), end, result) : std::from_chars_result{};
    if (!n || read.ec != std::errc{} || read.ptr != end)
        throw std::runtime_error(std::string(what) + " must be a whole number");
    return result;
}
std::uint64_t hash(std::string_view text) {
    std::uint64_t value = 14695981039346656037u;
    for (const unsigned char c : text)
        value = (value ^ c) * 1099511628211u;
    return value;
}
std::string text(const json::Value& value, const char* key) {
    const auto* member = value.find(key);
    if (!member || !member->string() || member->string()->empty())
        throw std::runtime_error(std::string("assignment needs a nonempty string ") + key);
    return *member->string();
}
}

const Space* space(std::string_view name) noexcept {
    for (const auto& item : all)
        if (item.name == name)
            return &item;
    return nullptr;
}
Defined defined_at(const Site& site) noexcept {
    for (const auto& item : all)
        for (const auto& table : item.tables)
            if (same(table.defined_by, site))
                return {&item, &table};
    return {};
}
const Space* referenced_at(const Site& site) noexcept {
    for (const auto& item : all)
        for (const auto& reference : item.references)
            if (same(reference, site))
                return &item;
    return nullptr;
}
bool Table::is_free(std::uint64_t value) const noexcept {
    return std::any_of(free.begin(), free.end(),
                       [&](const Range& range) { return value >= range.first && value <= range.last; });
}
bool is_free(const Space& space, std::uint64_t value) noexcept {
    return std::any_of(space.tables.begin(), space.tables.end(),
                       [&](const Table& table) { return table.is_free(value); });
}
SkillEntry skill_entry(std::uint64_t skill) noexcept {
    const auto entry = [&](std::uint64_t first) {
        return static_cast<std::uint32_t>(skill - first);
    };
    if (skill <= 400)
        return {"skills", entry(1)};
    if (skill <= 800 || skill >= passive_free.front().first)
        return {"passives", entry(401)};
    return {"skills_801", entry(801)};
}
bool is_claim(const Space& space, std::uint64_t value) noexcept {
    return value >= space.base_entries || is_free(space, value);
}

Ledger read_ledger(std::string_view input) {
    auto parsed = json::parse(input);
    if (!parsed.value)
        throw std::runtime_error(parsed.error ? parsed.error->message + " at line " +
                                                    std::to_string(parsed.error->line)
                                              : "invalid JSON");
    const auto& root = *parsed.value;
    const auto* version = root.find("schema_version");
    if (!root.object() || !version || number(*version, "schema_version") != 1)
        throw std::runtime_error("schema_version must be 1");
    const auto* list = root.find("assignments");
    if (!list || !list->array())
        throw std::runtime_error("assignments must be an array");
    Ledger ledger;
    std::set<std::tuple<std::string, std::string, std::string>> keys;
    std::set<std::pair<std::string, std::uint64_t>> values;
    for (const auto& item : *list->array()) {
        if (!item.object())
            throw std::runtime_error("each assignment must be an object");
        Entry entry{text(item, "mod"), text(item, "space"), text(item, "name"), 0};
        const auto* value = item.find("value");
        if (!value)
            throw std::runtime_error("assignment needs a value");
        entry.value = number(*value, "value");
        if (!keys.emplace(entry.mod, entry.space, entry.name).second)
            throw std::runtime_error("assignment listed twice: " + entry.mod + " " + entry.space + " " +
                                     entry.name);
        if (!values.emplace(entry.space, entry.value).second)
            throw std::runtime_error("value " + std::to_string(entry.value) + " of " + entry.space +
                                     " is assigned twice");
        ledger.entries.push_back(std::move(entry));
    }
    return ledger;
}

std::string write_ledger(const Ledger& ledger) {
    auto entries = ledger.entries;
    std::sort(entries.begin(), entries.end(), [](const Entry& a, const Entry& b) {
        return std::tie(a.mod, a.space, a.name) < std::tie(b.mod, b.space, b.name);
    });
    std::string out = "{\n  \"schema_version\": 1,\n  \"about\": " +
                      json::quote("Numbers Infinifusion assigned to new entries that JSON mods create with "
                                  "$id. Keep this file: an assignment is never given to another mod.") +
                      ",\n  \"assignments\": [";
    for (std::size_t i = 0; i < entries.size(); ++i) {
        const auto& entry = entries[i];
        out += (i ? ",\n    " : "\n    ");
        out += "{\"mod\": " + json::quote(entry.mod) + ", \"space\": " + json::quote(entry.space) +
               ", \"name\": " + json::quote(entry.name) + ", \"value\": " + std::to_string(entry.value) + "}";
    }
    out += entries.empty() ? "]\n}\n" : "\n  ]\n}\n";
    return out;
}

Ledger adopt(Ledger ledger, std::span<const Entry> saved) {
    for (const auto& name : saved) {
        const auto* of = space(name.space);
        if (!of || !of->in_saves || !is_free(*of, name.value))
            continue;
        std::erase_if(ledger.entries, [&](const Entry& entry) {
            return entry.space == name.space &&
                   (entry.value == name.value || (entry.mod == name.mod && entry.name == name.name));
        });
        ledger.entries.push_back(name);
    }
    return ledger;
}

Allocation allocate(std::span<const Declaration> declarations, std::span<const Claim> claims, Ledger& ledger) {
    Allocation result;
    result.values.resize(declarations.size());

    std::map<std::string, std::map<std::uint64_t, std::string>, std::less<>> held;
    for (const auto& entry : ledger.entries)
        held[entry.space].emplace(entry.value, entry.mod + " ($id \"" + entry.name + "\")");
    for (const auto& claim : claims)
        held[std::string(claim.space->name)].emplace(claim.value, claim.mod + " (" + claim.where + ")");

    std::vector<std::size_t> order(declarations.size());
    for (std::size_t i = 0; i < order.size(); ++i)
        order[i] = i;
    std::sort(order.begin(), order.end(), [&](std::size_t a, std::size_t b) {
        return std::tie(declarations[a].mod, declarations[a].name) <
               std::tie(declarations[b].mod, declarations[b].name);
    });
    std::set<std::string> failed;

    for (std::size_t first = 0; first < order.size();) {
        const auto& mod = declarations[order[first]].mod;
        auto end = first;
        while (end < order.size() && declarations[order[end]].mod == mod)
            ++end;
        const auto before = ledger.entries;
        std::vector<std::pair<std::string, std::uint64_t>> taken_now;
        std::vector<std::string> notes;
        std::optional<std::string> failure;
        for (auto at = first; at < end && !failure; ++at) {
            const auto index = order[at];
            const auto& declaration = declarations[index];
            const auto& space = *declaration.space;
            const auto& table = *declaration.table;
            auto found = std::find_if(ledger.entries.begin(), ledger.entries.end(), [&](const Entry& entry) {
                return entry.mod == mod && entry.space == space.name && entry.name == declaration.name;
            });
            if (found != ledger.entries.end() && !table.is_free(found->value) &&
                is_free(space, found->value)) {
                notes.push_back(mod + ": $id \"" + declaration.name + "\" was " + std::string(space.name) +
                                " " + std::to_string(found->value) + ", a number for another kind of entry");
                ledger.entries.erase(found);
                found = ledger.entries.end();
            }
            if (found != ledger.entries.end()) {
                if (found->value < space.minimum || found->value > space.maximum)
                    failure = declaration.where + ": the recorded " + std::string(space.name) + " " +
                              std::to_string(found->value) + " for $id \"" + declaration.name +
                              "\" is outside the valid range " + std::to_string(space.minimum) + ".." +
                              std::to_string(space.maximum);
                else {
                    result.values[index] = found->value;
                    notes.push_back(mod + ": $id \"" + declaration.name + "\" is " + std::string(space.name) +
                                    " " + std::to_string(found->value) + " (recorded)");
                }
                continue;
            }
            auto& taken = held[std::string(space.name)];
            std::optional<std::uint64_t> chosen;
            if (declaration.prefer) {
                const auto holder = taken.find(*declaration.prefer);
                if (table.is_free(*declaration.prefer) && holder == taken.end())
                    chosen = declaration.prefer;
                else
                    notes.push_back(mod + ": prefer " + std::to_string(*declaration.prefer) + " for $id \"" +
                                    declaration.name + "\" is not available (" +
                                    (holder != taken.end()
                                         ? "held by " + holder->second
                                         : "not a free " + std::string(space.name) + " in this game") +
                                    "); using another free value instead");
            }
            if (!chosen) {
                std::vector<std::uint64_t> free;
                for (const auto& range : table.free)
                    for (auto value = std::max({range.first, space.minimum, table.first_given});
                         value <= range.last && value <= space.maximum; ++value)
                        if (space.in_saves || !taken.contains(value)) {
                            free.push_back(value);
                            if (!space.in_saves)
                                break;
                        }

                const auto start =
                    space.in_saves && !free.empty() ? hash(mod + '\n' + declaration.name) % free.size() : 0;
                for (std::size_t step = 0; step < free.size() && !chosen; ++step)
                    if (const auto value = free[(start + step) % free.size()]; !taken.contains(value))
                        chosen = value;
            }
            if (!chosen) {
                failure = declaration.where + ": no free " + std::string(space.name) + " is left for $id \"" +
                          declaration.name + "\"";
                continue;
            }
            taken.emplace(*chosen, mod + " ($id \"" + declaration.name + "\")");
            taken_now.emplace_back(space.name, *chosen);
            ledger.entries.push_back({mod, std::string(space.name), declaration.name, *chosen});
            result.values[index] = chosen;
            notes.push_back(mod + ": $id \"" + declaration.name + "\" is " + std::string(space.name) + " " +
                            std::to_string(*chosen) + " (new assignment)");
        }
        if (failure) {
            for (const auto& [space, value] : taken_now)
                held[space].erase(value);
            ledger.entries = before;
            result.failures.emplace_back(mod, *failure);
            failed.insert(mod);
        } else {
            result.ledger_changed |= ledger.entries != before;
            result.notes.insert(result.notes.end(), notes.begin(), notes.end());
        }
        first = end;
    }
    for (std::size_t i = 0; i < declarations.size(); ++i)
        if (failed.contains(declarations[i].mod))
            result.values[i].reset();

    std::map<std::pair<std::string_view, std::uint64_t>, std::vector<const Claim*>> by_value;
    for (const auto& claim : claims)
        by_value[{claim.space->name, claim.value}].push_back(&claim);
    for (const auto& [key, list] : by_value) {
        std::vector<const Claim*> mods;
        for (const auto* claim : list)
            if (std::none_of(mods.begin(), mods.end(), [&](const Claim* seen) { return seen->mod == claim->mod; }))
                mods.push_back(claim);
        if (mods.size() > 1) {
            std::string names;
            for (std::size_t i = 0; i < mods.size(); ++i)
                names += (i ? " and " : "") + mods[i]->mod + " (" + mods[i]->where + ")";
            result.notes.push_back("collision: " + std::string(key.first) + " " + std::to_string(key.second) +
                                   " is added explicitly by " + names +
                                   "; the higher priority wins. Use {\"$id\": \"<label>\"} so each mod gets "
                                   "its own entry");
        }
        for (const auto& entry : ledger.entries)
            if (entry.space == key.first && entry.value == key.second)
                for (const auto* claim : mods)
                    if (claim->mod != entry.mod)
                        result.notes.push_back("collision: " + std::string(key.first) + " " +
                                               std::to_string(key.second) + " is assigned to " + entry.mod +
                                               " ($id \"" + entry.name + "\") but " + claim->mod +
                                               " adds it explicitly (" + claim->where +
                                               "). Use {\"$id\": \"<label>\"} instead of the number");
    }
    return result;
}
}
