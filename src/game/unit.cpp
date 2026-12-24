#include "game/unit.hpp"

#include "formats/json.hpp"
#include <algorithm>
#include <array>
#include <charconv>
#include <optional>
#include <utility>

namespace infinifusion::game {
namespace {
using core::ErrorCode;
using core::make_error;

constexpr std::array<std::string_view, 3> players{"E_PLAYER_BOY", "E_PLAYER_AOGAMI", "E_PLAYER_NAHOBINO"};
constexpr std::int64_t boy = 0, nahobino = 2;

constexpr std::int64_t walks_as_nahobino = 2;

constexpr std::array<std::string_view, 5> numbers{"m_HP", "m_FortifyParam.m_HPMax", "m_MP",
                                                  "m_FortifyParam.m_MPMax", "m_Id"};
constexpr std::int64_t no_demon = 0xFFFF;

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
core::Error only_read() {
    return make_error(ErrorCode::InvalidArgument, "smtvv.unit is only read");
}
}

void* UnitProvider::object(const std::string& path) {
    auto* found = taken(game_.find(path));
    if (!found)
        throw make_error(ErrorCode::NotReady, path + " is not there yet");
    return found;
}
std::int64_t UnitProvider::one(void* object, std::string_view function,
                               std::initializer_list<std::int64_t> inputs) {
    return taken(game_.ask(object, function, {inputs.begin(), inputs.size()}, {})).at(0);
}

std::string UnitProvider::describe(std::string_view who) {
    const auto named = std::find(players.begin(), players.end(), who);
    const bool is_player = named != players.end();
    std::int32_t unit = static_cast<std::int32_t>(named - players.begin());
    if (!is_player) {
        const auto [end, error] = std::from_chars(who.data(), who.data() + who.size(), unit);
        if (error != std::errc{} || end != who.data() + who.size())
            throw make_error(ErrorCode::InvalidArgument,
                             "a unit is \"E_PLAYER_NAHOBINO\", \"E_PLAYER_BOY\", \"E_PLAYER_AOGAMI\" or a "
                             "demon's NkmIndex, not " +
                                 json::quote(who));
    }
    auto* data = object("/Script/Project.Default__BPL_PartyData");

    if (!is_player && !one(data, "NkmIndexIsValid", {unit}))
        return "null";
    const auto world = number(taken(game_.world()));
    auto* instance =
        pointer(one(object("/Script/Engine.Default__GameplayStatics"), "GetGameInstance", {world}));
    auto* battle = pointer(one(instance, "GetBattleMain"));

    std::vector<std::int64_t> now;
    std::int64_t actor{};
    bool fights{};
    if (battle) {
        const auto type = number(object("/Script/Project.BattlePartySystemComponentBase"));
        auto* party = pointer(one(battle, "GetComponentByClass", {type}));
        std::int64_t index = -1;
        if (party && is_player) {
            if (unit == nahobino && one(party, "HeroIsNahobino"))
                index = one(party, "GetHeroIndex");
            fights = index >= 0;
        } else if (party) {

            index = one(party, "GetBattlePartyIndexByNkmIndex", {unit, 0, 0});
            fights = index >= 0;
            if (!fights)
                index = one(party, "GetBattlePartyIndexByNkmIndex", {unit, 0, 1});
        }
        if (index >= 0)
            for (const auto* function : {"GetNowHP", "GetMaxHP", "GetNowMP", "GetMaxMP"})
                now.push_back(one(party, function, {index}));
        if (fights)
            actor = one(party, "GetUnit", {index});
    }
    if (now.empty()) {
        const std::array<std::int64_t, 1> input{unit};

        now = taken(is_player ? game_.ask(data, "GetPlayerData", input, std::span(numbers).first(4))
                              : game_.ask(data, "GetNkmData", input, numbers));
        if (!is_player && now.at(4) == no_demon)
            return "null";
    }
    if (is_player && !actor)

        if (auto* manager = taken(game_.find(
                "/Game/Blueprints/Common/Character/BPL_PlayerManager.Default__BPL_PlayerManager_C"))) {
            const std::array<std::int64_t, 1> input{world};
            const auto walking = taken(game_.ask(manager, "GetActivePlayer", input, {}));
            if (unit == (walking.at(1) == walks_as_nahobino ? nahobino : boy))
                actor = walking.at(0);
        }
    std::string text = "{\"hp\":" + std::to_string(now[0]) + ",\"max_hp\":" + std::to_string(now[1]) +
                       ",\"mp\":" + std::to_string(now[2]) + ",\"max_mp\":" + std::to_string(now[3]) +
                       ",\"in_battle\":" + (fights ? "true" : "false") + ",\"actor\":";
    return text + (actor ? json::quote(game_.path(pointer(actor))) : "null") + "}";
}

std::optional<core::Result<core::ReadResult>> UnitProvider::read_value(const core::ResourceLocator& locator,
                                                                       const core::PropertyPath& path) {
    if (!locator.row.empty() || !locator.class_guard.empty() || path.string() != "Value")
        return make_error(ErrorCode::InvalidArgument, "a unit has a name or a number and its Value");
    try {
        core::ReadResult result;
        result.region.canonical_path = "Value";
        result.value = core::Value::json(describe(locator.target));
        return result;
    } catch (const core::Error& failure) {
        return failure;
    } catch (const std::exception& failure) {
        return make_error(ErrorCode::ReadFailed, failure.what());
    }
}
core::Result<core::Region> UnitProvider::bind(const core::ResourceLocator&, const core::PropertyPath&) {
    return only_read();
}
core::Error UnitProvider::validate(const core::Region&) {
    return only_read();
}
core::Result<std::vector<std::uint8_t>> UnitProvider::read(const core::Region&) {
    return only_read();
}
core::Error UnitProvider::write(const core::Region&, std::span<const std::uint8_t>) {
    return only_read();
}
}
