#include "game/unit.hpp"

#include "core/suggest.hpp"
#include "formats/description.hpp"
#include <algorithm>
#include <array>
#include <charconv>
#include <cstring>
#include <optional>
#include <utility>

namespace infinifusion::game {
namespace {
using core::ErrorCode;
using core::make_error;
using Numbers = Engine::Numbers;

constexpr std::array<std::string_view, 3> players{"E_PLAYER_BOY", "E_PLAYER_AOGAMI", "E_PLAYER_NAHOBINO"};
constexpr std::int32_t boy = 0, nahobino = 2;

constexpr std::int64_t walks_as_nahobino = 2;

constexpr std::array<std::string_view, 9> record{"m_HP",
                                                 "m_FortifyParam.m_HPMax",
                                                 "m_MP",
                                                 "m_Level",
                                                 "m_FortifyParam.m_MPMax",
                                                 "m_BadStatus",
                                                 "m_Skill[].m_SkillId",
                                                 "m_FortifyDefenceAishou[]",
                                                 "m_Id"};
constexpr std::int64_t no_demon = 0xFFFF;
constexpr std::int64_t empty_place = 0, enemy = 3;

constexpr std::array<std::string_view, 23> elements{
    "physical", "fire",    "ice",        "electric", "force",  "light", "dark",    "almighty",
    "poison",   "vertigo", "confusion",  "charm",    "sleep",  "mute",  "stray",   "burn",
    "freeze",   "shock",   "laceration", "stone",    "mirage", "mud",   "darkness"};
constexpr std::array<std::string_view, 15> ailments{"poison", "stun",  "confusion",  "charm",  "sleep",
                                                    "mute",   "stray", "stone",      "mirage", "burn",
                                                    "freeze", "shock", "laceration", "mud",    "darkness"};
constexpr std::size_t first_ailment = 2;

template <class T> T taken(core::Result<T> result) {
    if (!result)
        throw result.error();
    return std::move(result).value();
}
std::int64_t number(void* object) {
    return static_cast<std::int64_t>(reinterpret_cast<std::intptr_t>(object));
}
void* pointer(std::int64_t number) {
    return reinterpret_cast<void*>(static_cast<std::intptr_t>(number));
}

struct Mark {
    std::int64_t number;
    std::string_view field;
};
constexpr std::array<Mark, 3> marks{{{0, "m_PartyDataArray[].m_PassiveBlock"},
                                     {999, "m_PartyDataArray[].m_PassiveReflex"},
                                     {1000, "m_PartyDataArray[].m_PassiveAbsorb"}}};
constexpr std::string_view affinity_field = "m_PartyDataArray[].m_CharData.m_SkillDefenceAishou[]",
                           counter_field = "m_PartyDataArray[].m_Count[]", counter_path = "counters.",
                           affinity_path = "affinities.";

template <class F> auto guarded(ErrorCode code, F&& work) -> decltype(work()) {
    try {
        return work();
    } catch (const core::Error& failure) {
        return failure;
    } catch (const std::exception& failure) {
        return make_error(code, failure.what());
    }
}

constexpr std::int64_t panels = 4;
constexpr std::string_view battle_screen =
    "/Game/Blueprints/UI/PartyPanel/WB_BattleCharaPanel.WB_BattleCharaPanel_C";

struct Unit {
    std::string name;
    std::int64_t demon{}, level{}, hp{}, max_hp{}, mp{}, max_mp{}, status{};
    std::optional<std::int64_t> place, stock, actions;
    bool enemy{}, in_battle{};
    std::string actor, counters;
    Numbers skills, affinities;

    std::string json() const {
        const auto optional = [](const std::optional<std::int64_t>& value) {
            return value ? std::to_string(*value) : std::string("null");
        };
        std::string out = "{\"name\":" + json::quote(name) + ",\"demon\":" + std::to_string(demon) +
                          ",\"level\":" + std::to_string(level) + ",\"place\":" + optional(place) +
                          ",\"stock\":" + optional(stock) + ",\"side\":\"" +
                          (enemy ? "E_BTL_SIDE_ENEMY" : "E_BTL_SIDE_PLAYER") +
                          "\",\"hp\":" + std::to_string(hp) + ",\"max_hp\":" + std::to_string(max_hp) +
                          ",\"mp\":" + std::to_string(mp) + ",\"max_mp\":" + std::to_string(max_mp) +
                          ",\"actions\":" + optional(actions) +
                          ",\"in_battle\":" + (in_battle ? "true" : "false") +
                          ",\"actor\":" + (actor.empty() ? "null" : json::quote(actor)) + ",\"panel\":" +
                          (place && !enemy && *place < panels
                               ? "{\"class\":" + json::quote(battle_screen) +
                                     ",\"inside\":\"WB_CharaPanel_0" + std::to_string(*place) + "\"}"
                               : std::string("null")) +
                          ",\"skills\":[";
        for (const char* between = ""; const auto skill : skills)
            if (skill > 0) {
                out += between + std::to_string(skill);
                between = ",";
            }
        out += "],\"affinities\":{";
        for (std::size_t i = 0; i < std::min(affinities.size(), elements.size()); ++i)
            out += (i ? "," : "") + json::quote(elements[i]) + ":" + std::to_string(affinities[i]);
        return out + "},\"ailments\":" + ailments_json(status) + ",\"counters\":{" + counters + "}}";
    }
};

Numbers entries(const Numbers& answers, std::size_t& at) {
    const auto count = static_cast<std::size_t>(answers.at(at++));
    const auto begin = answers.begin() + static_cast<std::ptrdiff_t>(at);
    at += count;
    return {begin, begin + static_cast<std::ptrdiff_t>(count)};
}
}

std::string ailments_json(std::int64_t bits) {
    std::string out = "{";
    for (std::size_t i = 0; i < ailments.size(); ++i)
        if (bits >> (first_ailment + i) & 1)
            out += (out.size() > 1 ? "," : "") + json::quote(ailments[i]) + ":true";
    return out + "}";
}

std::int64_t number_of(std::string_view name, bool ailment) {
    const auto among = [&](const auto& names, std::size_t first) -> std::int64_t {
        const auto found = std::find(names.begin(), names.end(), name);
        if (found == names.end())
            throw make_error(ErrorCode::InvalidArgument,
                             "there is no " + std::string(ailment ? "ailment " : "element ") +
                                 json::quote(name) + core::known_names(name, {names.begin(), names.end()}));
        return static_cast<std::int64_t>(first) + (found - names.begin());
    };
    return ailment ? among(ailments, first_ailment) : among(elements, 0);
}
std::string_view element_name(std::int64_t number) {
    return number >= 0 && number < std::ssize(elements) ? elements[static_cast<std::size_t>(number)]
                                                        : std::string_view{};
}

void* Units::object(const std::string& path) {
    auto* found = taken(engine_.find(path));
    if (!found)
        throw make_error(ErrorCode::NotReady, path + " is not there yet");
    return found;
}
Numbers Units::ask(void* object, std::string_view function, std::initializer_list<std::int64_t> inputs,
                   std::span<const std::string_view> fields) {
    return taken(engine_.ask(object, function, {inputs.begin(), inputs.size()}, fields));
}
Numbers Units::look(void* object, std::initializer_list<std::string_view> paths,
                    std::initializer_list<std::int32_t> at) {
    return taken(engine_.look(object, {paths.begin(), paths.size()}, {at.begin(), at.size()}));
}

Units::Who Units::who(const json::Value& value) {
    const auto refuse = [&](const std::string& wrong) {
        return make_error(ErrorCode::InvalidArgument,
                          "a unit is \"E_PLAYER_NAHOBINO\", \"E_PLAYER_BOY\", \"E_PLAYER_AOGAMI\", a demon's "
                          "NkmIndex or a table with its place, such as { place = 5 }, not " +
                              wrong);
    };
    const auto whole = [&](const json::Value& given) {
        std::int32_t result{};
        const auto* text = given.number() ? &given.number()->text : nullptr;
        const auto* end = text ? text->data() + text->size() : nullptr;
        const auto read = text ? std::from_chars(text->data(), end, result) : std::from_chars_result{};
        if (!text || read.ec != std::errc{} || read.ptr != end)
            throw refuse(json::stringify(value));
        return result;
    };
    Who who;
    if (const auto* name = value.string()) {
        const auto named = std::find(players.begin(), players.end(), *name);
        if (named == players.end())
            throw refuse(json::quote(*name));
        who.player = static_cast<std::int32_t>(named - players.begin());
    } else if (const auto* place = value.find("place"); place && !place->is_null()) {
        who.place = whole(*place);
        if (const auto* demon = value.find("demon"); demon && !demon->is_null())
            who.demon = whole(*demon);
    } else if (const auto* stock = value.find("stock"); stock && !stock->is_null())
        who.stock = whole(*stock);
    else
        who.stock = whole(value);
    return who;
}

Units::Who Units::who(const std::string& target) {
    const auto parsed = json::parse(target);
    const bool given = parsed.value && (parsed.value->number() || parsed.value->object());
    return who(given ? *parsed.value : json::Value(target));
}

void Units::battle_begins(void* battle) {
    names_.clear();
    meant_.clear();
    fought_ = battle;
    running_ = true;
    ++number_;
}
void* Units::fought(std::uint64_t number) {
    if (number != number_)
        return nullptr;
    if (seen_ && seen_->party)
        return *seen_->party;
    auto* now = battle();
    auto* found = now && now == fought_ ? party(now) : nullptr;
    if (seen_)
        seen_->party = found;
    return found;
}
Units::Fighter Units::fighter(void* party, std::int32_t place) {
    if (seen_)
        if (const auto known = seen_->fighters.find(place); known != seen_->fighters.end())
            return known->second;
    const auto found = look(party,
                            {"m_PartyDataArray[].m_CharData.m_CharType", "m_PartyDataArray[].m_CharData.m_Id",
                             "m_PartyDataArray[].m_NkmIndex"},
                            {place});
    const Fighter fighter{found.at(0), found.at(1), found.at(2)};
    if (seen_)
        seen_->fighters.emplace(place, fighter);
    return fighter;
}
bool Units::keeps(void* party, std::int32_t place) {
    const auto now = fighter(party, place);
    return meant_.emplace(place, now).first->second == now;
}
std::vector<std::int32_t> Units::left(void* party) {
    std::vector<std::int32_t> places;
    if (meant_.empty())
        return places;
    const auto fighting = on_field(party);
    std::erase_if(meant_, [&](const auto& item) {
        const auto& [place, who] = item;
        const bool stays = std::find(fighting.begin(), fighting.end(), place) != fighting.end() &&
                           fighter(party, place) == who;
        if (!stays)
            places.push_back(place);
        return !stays;
    });
    return places;
}
const std::vector<core::EnumEntry>& Units::counters() {
    if (counters_.empty()) {
        counters_ = taken(engine_.enumeration("/Script/Project.E_BTL_CNT"));
        for (auto& entry : counters_)
            entry.name.erase(0, entry.name.rfind(':') + 1);
    }
    return counters_;
}

void* Units::battle() {
    auto* world = taken(engine_.world());
    auto* instance = pointer(look(world, {"OwningGameInstance"}).at(0));
    return instance ? pointer(look(instance, {"m_BattleMain"}).at(0)) : nullptr;
}
void* Units::party(void* battle) {
    return battle ? pointer(look(battle, {"BattlePartySystem"}).at(0)) : nullptr;
}
std::vector<std::int32_t> Units::on_field(void* party) {
    if (seen_ && seen_->field)
        return *seen_->field;
    std::vector<std::int32_t> places;
    const auto found =
        look(party, {"m_InFieldPlayerList[]", "m_InFieldPartnerList[]", "m_InFieldEnemyList[]"});
    for (std::size_t at = 0; at < found.size();)
        for (const auto place : entries(found, at))
            places.push_back(static_cast<std::int32_t>(place));
    if (seen_)
        seen_->field = places;
    return places;
}
std::int32_t Units::place(void* party, const Who& who) {
    if (!party)
        return -1;
    if (who.place) {
        const auto places = look(party, {"m_PartyDataArray[].m_CharData.m_CharType"});
        return *who.place >= 0 && *who.place < places.at(0) &&
                       places.at(static_cast<std::size_t>(*who.place) + 1) != empty_place
                   ? *who.place
                   : -1;
    }
    const auto find = [&]() -> std::int64_t {
        if (who.player)
            return *who.player == nahobino && ask(party, "HeroIsNahobino", {}).at(0)
                       ? ask(party, "GetHeroIndex", {}).at(0)
                       : -1;

        for (const std::int64_t waits : {0, 1})
            if (const auto place = ask(party, "GetBattlePartyIndexByNkmIndex", {*who.stock, 0, waits}).at(0);
                place >= 0)
                return place;
        return -1;
    };
    if (!seen_)
        return static_cast<std::int32_t>(find());
    const std::pair key{who.player.has_value(), who.player ? *who.player : *who.stock};
    const auto known = seen_->places.find(key);
    return known != seen_->places.end()
               ? known->second
               : seen_->places.emplace(key, static_cast<std::int32_t>(find())).first->second;
}

std::string Units::describe(void* party, std::int32_t place) {
    const auto found =
        look(party,
             {"m_PartyDataArray[].m_CharData.m_CharType", "m_PartyDataArray[].m_CharData.m_Id",
              "m_PartyDataArray[].m_NkmIndex", "m_PartyDataArray[].m_CharData.m_Level",
              "m_PartyDataArray[].m_CharData.m_SkillParam.m_HP",
              "m_PartyDataArray[].m_CharData.m_SkillParam.m_HPMax",
              "m_PartyDataArray[].m_CharData.m_SkillParam.m_MP",
              "m_PartyDataArray[].m_CharData.m_SkillParam.m_MPMax", "m_PartyDataArray[].m_CharData.m_Status",
              "m_PartyDataArray[].m_ActCounter", "m_PartyDataArray[].m_CharData.m_Skill[]",
              "m_PartyDataArray[].m_CharData.m_ApplyBarrierDefenceAishou[]", counter_field},
             {place});
    const auto kind = found.at(0);
    if (kind == empty_place)
        return "null";
    Unit unit;
    unit.place = place;
    unit.enemy = kind == enemy;
    unit.demon = found.at(1);
    if (found.at(2) >= 0)
        unit.stock = found.at(2);
    unit.level = found.at(3);
    unit.hp = found.at(4);
    unit.max_hp = found.at(5);
    unit.mp = found.at(6);
    unit.max_mp = found.at(7);
    unit.status = found.at(8);
    unit.actions = found.at(9);
    std::size_t at = 10;
    unit.skills = entries(found, at);
    unit.affinities = entries(found, at);
    const auto counts = entries(found, at);
    for (const auto& [counter, number, authored] : counters())
        if (number >= 0 && number < std::ssize(counts) && counts[static_cast<std::size_t>(number)])
            unit.counters += (unit.counters.empty() ? "" : ",") + json::quote(counter) + ":" +
                             std::to_string(counts[static_cast<std::size_t>(number)]);
    auto& name = names_[{kind, unit.demon}];
    if (name.empty()) {
        const std::array<std::int32_t, 1> entry{place};
        name = taken(engine_.look_text(party, "m_PartyDataArray[].m_CharData.m_Name", entry));
    }
    unit.name = name;
    const auto fighting = on_field(party);
    unit.in_battle = std::find(fighting.begin(), fighting.end(), place) != fighting.end();
    if (unit.in_battle)
        if (auto* actor = pointer(ask(party, "GetUnit", {place}).at(0)))
            unit.actor = engine_.path(actor);
    return unit.json();
}

std::string Units::describe(const Who& who) {
    auto* data = object("/Script/Project.Default__BPL_PartyData");

    if (who.stock && !ask(data, "NkmIndexIsValid", {*who.stock}).at(0))
        return "null";
    auto* party = this->party(battle());
    if (const auto place = this->place(party, who); place >= 0)
        return describe(party, place);
    if (who.place)
        return "null";

    Unit unit;
    const auto subject = who.player ? *who.player : *who.stock;
    const auto found = ask(data, who.player ? "GetPlayerData" : "GetNkmData", {subject},
                           std::span(record).first(record.size() - (who.player ? 1 : 0)));
    unit.hp = found.at(0);
    unit.max_hp = found.at(1);
    unit.mp = found.at(2);
    unit.level = found.at(3);
    unit.max_mp = found.at(4);
    unit.status = found.at(5);
    std::size_t at = 6;
    unit.skills = entries(found, at);
    unit.affinities = entries(found, at);
    const std::array<std::int64_t, 1> input{subject};
    if (who.stock) {
        unit.demon = found.at(at);
        if (unit.demon == no_demon)
            return "null";
        unit.stock = subject;
        const std::array<std::int64_t, 1> demon{unit.demon};
        unit.name = taken(
            engine_.ask_text(object("/Script/Project.Default__BPL_DevilData"), "GetDevilName", demon, {}));
        return unit.json();
    }
    unit.name = taken(engine_.ask_text(data, "GetPlayerData", input, "m_Name"));

    if (auto* manager = taken(engine_.find(
            "/Game/Blueprints/Common/Character/BPL_PlayerManager.Default__BPL_PlayerManager_C"))) {
        const auto walking = ask(manager, "GetActivePlayer", {number(taken(engine_.world()))});
        if (subject == (walking.at(1) == walks_as_nahobino ? nahobino : boy) && walking.at(0))
            unit.actor = engine_.path(pointer(walking.at(0)));
    }
    return unit.json();
}

std::optional<core::Result<core::ReadResult>> UnitProvider::read_value(const core::ResourceLocator& locator,
                                                                       const core::PropertyPath& path,
                                                                       std::string_view) {
    if (!locator.row.empty() || !locator.class_guard.empty() || path.string() != "Value")
        return make_error(ErrorCode::InvalidArgument, "a unit has a name or a number and its Value");
    return guarded(ErrorCode::ReadFailed, [&]() -> core::Result<core::ReadResult> {
        core::ReadResult result;
        result.region.canonical_path = "Value";
        result.value = core::Value::json(units_->describe(Units::who(locator.target)));
        return result;
    });
}

UnitProvider::What UnitProvider::what(const std::string& path) {
    if (path.starts_with(affinity_path))
        return {false, static_cast<std::int32_t>(number_of(path.substr(affinity_path.size()), false))};
    if (!path.starts_with(counter_path))
        throw make_error(ErrorCode::InvalidArgument, "of a unit affinities and counters can be set");
    const auto name = path.substr(counter_path.size());
    std::vector<std::string> names;
    for (const auto& entry : units_->counters()) {
        if (entry.name == name)
            return {true, static_cast<std::int32_t>(entry.value)};
        names.push_back(entry.name);
    }
    throw make_error(ErrorCode::InvalidArgument,
                     "there is no counter " + json::quote(name) + core::known_names(name, names));
}

core::Result<core::Region> UnitProvider::bind(const core::ResourceLocator& locator,
                                              const core::PropertyPath& path) {
    return guarded(ErrorCode::ReadFailed, [&]() -> core::Result<core::Region> {
        const auto name = path.string();
        const auto what = this->what(name);
        const auto who = Units::who(locator.target);
        auto* party = units_->running() ? units_->fought(units_->battle_number()) : nullptr;
        const auto place = who.place ? *who.place : units_->place(party, who);
        const auto nobody = [&](const std::string& why) {
            return make_error(ErrorCode::InvalidArgument,
                              "nobody fights at place " + std::to_string(place) + why);
        };
        if (who.place) {
            if (!party)
                return nobody(": no battle runs");
            const auto fighting = units_->on_field(party);
            if (std::find(fighting.begin(), fighting.end(), place) == fighting.end())
                return nobody("");
            if (!units_->keeps(party, place) ||
                (who.demon && units_->fighter(party, place).demon != *who.demon))
                return make_error(ErrorCode::InvalidArgument,
                                  "whoever fought at place " + std::to_string(place) + " has left");
        } else if (place < 0)
            return make_error(ErrorCode::NotFound,
                              party ? "this unit is not in the battle" : "no battle runs");
        if (std::exchange(of_, units_->battle_number()) != units_->battle_number())
            changed_.clear();
        const auto fighter = units_->fighter(party, place);

        core::Region region;
        region.storage_key = (fighter.stock >= 0 ? "stock " + std::to_string(fighter.stock)
                                                 : "place " + std::to_string(place)) +
                             " demon " + std::to_string(fighter.demon) + " " + name;
        changed_.insert_or_assign(region.storage_key, Changed{what, fighter, place});
        region.identity.structural_epoch = units_->battle_number();
        region.identity_tracking = core::IdentityTracking::VerifiedStructuralEpoch;
        region.canonical_path = name;
        region.byte_mask = {0xFF};
        region.whole_value = true;
        region.restorable = true;
        return region;
    });
}
UnitProvider::Spot UnitProvider::spot(const core::Region& region) {
    auto* party = units_->fought(region.identity.structural_epoch);
    const auto found = changed_.find(region.storage_key);
    if (party && found != changed_.end()) {
        auto& [what, who, place] = found->second;
        if (units_->fighter(party, place) == who)
            return {party, place, what};
        if (who.stock >= 0)
            if (const auto now = units_->place(party, {{}, static_cast<std::int32_t>(who.stock), {}, {}});
                now >= 0 && units_->fighter(party, now) == who)
                return {party, place = now, what};
    }
    throw make_error(ErrorCode::TargetExpired, "this unit is no longer in the battle");
}
core::Error UnitProvider::validate(const core::Region& region) {
    return guarded(ErrorCode::ReadFailed, [&]() -> core::Error {
        (void)spot(region);
        return {};
    });
}

core::Result<core::EncodedValue> UnitProvider::prepare(const core::Region& region, const core::Value& value) {
    if (value.kind() != core::ValueKind::SignedInteger)
        return make_error(ErrorCode::TypeMismatch, region.canonical_path + " takes a whole number");
    const auto number = static_cast<std::int32_t>(value.as_signed());
    if (number != value.as_signed())
        return make_error(ErrorCode::OutOfRange, region.canonical_path + " is a whole number of 32 bits");
    core::EncodedValue encoded{std::vector<std::uint8_t>(sizeof(number)), region.byte_mask};
    std::memcpy(encoded.bytes.data(), &number, sizeof(number));
    if (region.canonical_path.str().starts_with(affinity_path)) {
        std::uint8_t set{};
        for (std::size_t i = 0; i < marks.size(); ++i)
            set |= static_cast<std::uint8_t>((marks[i].number == number) << i);
        encoded.bytes.push_back(set);
    }
    return encoded;
}
core::Result<core::Value> UnitProvider::decode(const core::Region&, std::span<const std::uint8_t> bytes) {
    std::int32_t number{};
    if (bytes.size() < sizeof(number))
        return make_error(ErrorCode::ReadFailed, "a number of a unit is cut short");
    std::memcpy(&number, bytes.data(), sizeof(number));
    return core::Value::signed_integer(number);
}
std::vector<std::uint8_t> UnitProvider::value(const Spot& at) {
    const auto [party, place, what] = at;
    const auto number = static_cast<std::int32_t>(
        units_->look(party, {what.counter ? counter_field : affinity_field}, {place, what.entry}).at(0));
    std::vector<std::uint8_t> bytes(sizeof(number));
    std::memcpy(bytes.data(), &number, sizeof(number));
    if (!what.counter) {
        const auto held = units_->look(party, {marks[0].field, marks[1].field, marks[2].field}, {place});
        std::uint8_t set{};
        for (std::size_t i = 0; i < marks.size(); ++i)
            set |= static_cast<std::uint8_t>((held.at(i) >> what.entry & 1) << i);
        bytes.push_back(set);
    }
    return bytes;
}
core::Result<std::vector<std::uint8_t>> UnitProvider::read(const core::Region& region) {
    return guarded(ErrorCode::ReadFailed,
                   [&]() -> core::Result<std::vector<std::uint8_t>> { return value(spot(region)); });
}
core::Error UnitProvider::write(const core::Region& region, std::span<const std::uint8_t> bytes) {
    return guarded(ErrorCode::WriteFailed, [&]() -> core::Error {
        const auto at = spot(region);
        const auto [party, place, what] = at;
        std::int32_t number{};
        std::memcpy(&number, bytes.data(), sizeof(number));
        const auto put = [&](std::string_view field, std::initializer_list<std::int32_t> entry,
                             std::int64_t value) {
            if (auto failure =
                    units_->engine().put(at.party, field, {entry.begin(), entry.size()}, {&value, 1});
                !failure.ok())
                throw failure;
        };
        if (what.counter) {
            const auto before = units_->look(party, {counter_field}, {place, what.entry}).at(0);
            units_->ask(party, "SetAidCounter", {place, what.entry, number});
            const auto now = units_->look(party, {counter_field}, {place, what.entry}).at(0);
            if (now == number)
                return {};
            units_->ask(party, "SetAidCounter", {place, what.entry, before});
            return make_error(ErrorCode::ExpectationFailed,
                              "the game lets this counter be at " +
                                  std::string(number > now ? "most " : "least ") + std::to_string(now) +
                                  ", not " + std::to_string(number));
        }
        put(affinity_field, {place, what.entry}, number);
        for (std::size_t i = 0; i < marks.size(); ++i) {
            const auto held = units_->look(party, {marks[i].field}, {place}).at(0);
            const auto bit = std::int64_t{1} << what.entry;
            const auto wanted = bytes.back() >> i & 1 ? held | bit : held & ~bit;
            if (wanted != held)
                put(marks[i].field, {place}, wanted);
        }
        units_->ask(party, "ApplyBarrierSkillIncludedDefenceAishou", {place});
        return {};
    });
}
}
