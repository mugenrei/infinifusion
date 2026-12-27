#include "game/battle.hpp"

#include "formats/description.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
#include <limits>
#include <utility>

namespace infinifusion::game {
namespace {
using core::ErrorCode;
using core::make_error;
using core::Value;
using description::Refused;

#define MAIN "/Game/Blueprints/Battle/FrameWork/Actors/BattleMain.BattleMain_C:"
#define ACTION "/Game/Blueprints/Battle/FrameWork/Actors/BattleCharAction.BattleCharAction_C:"

constexpr std::array<std::string_view, 8> kinds{"E_BTL_ACT_TYPE_NORMAL",     "E_BTL_ACT_TYPE_CONFUSE",
                                                "E_BTL_ACT_TYPE_CHARM",      "E_BTL_ACT_TYPE_BUDDY",
                                                "E_BTL_ACT_TYPE_COUNTER",    "E_BTL_ACT_TYPE_PARTNER",
                                                "E_BTL_ACT_TYPE_DEADSCRIPT", "E_BTL_ACT_TYPE_WEAKDMG_AID"};
constexpr std::int64_t kind_normal = 0, kind_counter = 4;

constexpr std::array<std::string_view, 26> commands{
    "E_BTL_COMM_NONE",         "E_BTL_COMM_ATTACK",        "E_BTL_COMM_SKILL",
    "E_BTL_COMM_LEGIONSKILL",  "E_BTL_COMM_ESCAPE",        "E_BTL_COMM_DEFENCE",
    "E_BTL_COMM_WAIT",         "E_BTL_COMM_TALK",          "E_BTL_COMM_ITEM",
    "E_BTL_COMM_SUMMON",       "E_BTL_COMM_SUMMON2",       "E_BTL_COMM_RETURN",
    "E_BTL_COMM_CALL",         "E_BTL_COMM_UNITE",         "E_BTL_COMM_ANALYZE",
    "E_BTL_COMM_BADWAIT",      "E_BTL_COMM_SKIP",          "E_BTL_COMM_DAMAGE",
    "E_BTL_COMM_UNION",        "E_BTL_COMM_PARTNER_WAIT",  "E_BTL_COMM_PARTNER_SUMMON_FAILED",
    "E_BTL_COMM_CHANGE_ACTOR", "E_BTL_COMM_EXCHANGE_HERO", "E_BTL_COMM_AUTO_ON",
    "E_BTL_COMM_UNION_BREAK",  "E_BTL_COMM_UPLIFTING"};
constexpr std::int64_t command_attack = 1, command_skill = 2, command_guard = 5, command_wait = 6,
                       command_call = 12;
constexpr std::int32_t shown_calling = 152;
constexpr std::int64_t step_ai = 2;

constexpr std::string_view aim_prefix = "E_BTL_AI_TAR_";
constexpr std::array<std::string_view, 49> aims{"NON",           "AI",
                                                "RND",           "HPMIN",
                                                "HPMAX",         "BAD",
                                                "NOTBAD",        "ID",
                                                "NOTID",         "MINE",
                                                "MYAI",          "HPRATE",
                                                "PARTY_INDEX",   "NOT_PARTY_INDEX",
                                                "AISHOU_PLUS",   "AISHOU_NOTPLUS",
                                                "AISHOU_FLAT",   "AISHOU_NOTFLAT",
                                                "AISHOU_MINUS",  "AISHOU_NOTMINUS",
                                                "REC_COUNTER",   "REC_CRITICAL",
                                                "NOT_CRITICAL",  "HOJO_MIN",
                                                "HOJO_MAX",      "NOTBAD2",
                                                "REFLEX",        "ABSORB",
                                                "BLOCK",         "NOTREFLEX",
                                                "NOTABSORB",     "NOTBLOCK",
                                                "GUARD",         "NOTGUARD",
                                                "TETORA",        "NOTTETORA",
                                                "MAKARA",        "NOTMAKARA",
                                                "AUTOBATTLE",    "HOJO_AI",
                                                "SMART",         "HP_RATIO_MIN",
                                                "HP_RATIO_MAX",  "EN_ANALYZE",
                                                "WEAK",          "VALID_SKILL",
                                                "RENZOKU_SKILL", "PROVOKE",
                                                "EN_ANALYZE2"};
constexpr std::int32_t aim_fewer_times = 25;
constexpr std::array<std::int32_t, 25> aims_by_value{
    5,  6,  7,  8,  11, 12, 13, 14, 15, 16, 17, 18, 19, 23, 24, aim_fewer_times,
    26, 27, 28, 29, 30, 31, 39, 45, 46};

constexpr std::array<std::string_view, 19> outcomes{
    "E_BTL_REFLECT_RES_HIT",     "E_BTL_REFLECT_RES_REFLEX",     "E_BTL_REFLECT_RES_ABSORB",
    "E_BTL_REFLECT_RES_BLOCK",   "E_BTL_REFLECT_RES_AVOID",      "E_BTL_REFLECT_RES_MISS",
    "E_BTL_REFLECT_RES_SUMMON",  "E_BTL_REFLECT_RES_RETURN",     "E_BTL_REFLECT_RES_ANALYZE",
    "E_BTL_REFLECT_RES_ESCAPE",  "E_BTL_REFLECT_RES_MAKA",       "E_BTL_REFLECT_RES_ENE_ESC",
    "E_BTL_REFLECT_RES_PRESS",   "E_BTL_REFLECT_RES_PRESS_ITEM", "E_BTL_REFLECT_RES_MAKABEAM",
    "E_BTL_REFLECT_RES_NOTACT",  "E_BTL_REFLECT_RES_NOTKOUKA",   "E_BTL_REFLECT_RES_FLAG_MISS",
    "E_BTL_REFLECT_RES_BSTBLOCK"};
constexpr std::int64_t hit_critical = 1, hit_weak = 2;

constexpr std::array<std::string_view, 17> endings{"E_BTL_END_NONE",          "E_BTL_END_ENEMY_0",
                                                   "E_BTL_END_GAMEOVER",      "E_BTL_END_GUEST_DEAD",
                                                   "E_BTL_END_ESCAPE_PLAYER", "E_BTL_END_ESCAPE_ENEMY",
                                                   "E_BTL_END_RENZOKU",       "E_BTL_END_STONE",
                                                   "E_BTL_END_EVENT",         "E_BTL_END_ENDING",
                                                   "E_BTL_END_TALK",          "E_BTL_END_SCR_RESULT",
                                                   "E_BTL_END_SCR_NORESULT",  "E_BTL_END_WIN_FAILD",
                                                   "E_BTL_END_WIN_SUCCESS",   "E_BTL_END_TALK_PLAYER_ESCAPE",
                                                   "E_BTL_END_GOTO_TITLE"};
constexpr std::int64_t enemy_kind = 3;
constexpr int enemies_turn = 3;
constexpr std::int64_t scene_hits = 1;

constexpr std::array<std::int64_t, 3> idle{1, 2, 4};

constexpr std::array<std::int64_t, 6> movements{22,
                                                26,
                                                27,
                                                39,
                                                46,
                                                47};
constexpr std::int64_t camera_shot = 44;

enum class Reach { one_other, others, one_own, own, itself, everybody };
Reach reach_of(std::int32_t target) {
    switch (target) {
    case 1:
    case 6:
    case 10:
        return Reach::others;
    case 2:
    case 7:
        return Reach::one_own;
    case 3:
    case 8:
        return Reach::own;
    case 4:
        return Reach::itself;
    case 5:
        return Reach::everybody;
    default:
        return Reach::one_other;
    }
}
bool raises(std::int32_t target) {
    return target == 7 || target == 8;
}

template <std::size_t N> Value symbol(const std::array<std::string_view, N>& names, std::int64_t number) {
    return number >= 0 && number < static_cast<std::int64_t>(N)
               ? Value::string(std::string(names[static_cast<std::size_t>(number)]))
               : Value::signed_integer(number);
}
Value nothing() {
    return Value::json("null");
}
std::int32_t whole(std::int64_t number) {
    return static_cast<std::int32_t>(number);
}
void* pointer(std::int64_t number) {
    return reinterpret_cast<void*>(static_cast<std::intptr_t>(number));
}

json::Value given(const Value& value) {
    switch (value.kind()) {
    case core::ValueKind::Json:
        return *json::parse(value.as_json()).value;
    case core::ValueKind::String:
        return json::Value(value.as_string());
    case core::ValueKind::SignedInteger:
        return *json::parse(std::to_string(value.as_signed())).value;
    case core::ValueKind::UnsignedInteger:
        return *json::parse(std::to_string(value.as_unsigned())).value;
    default:
        return {};
    }
}
}

static bool by_place(const core::Assignment& change) {
    return change.locator.target.str().starts_with('{');
}

std::span<const Battle::Step> Battle::steps() {
    static constexpr Step all[] = {
        {MAIN "SetStepStartEventFunc", &Battle::starts, nullptr},
        {MAIN "SetStepTurnStartEventFunc", &Battle::turn_starts, nullptr},
        {MAIN "SetStepActionPreFunc", &Battle::before_action, &Battle::action_chosen},
        {"/Script/Project.BattleCharaActionBase:SetReadyFunc", &Battle::action_ready, nullptr},
        {ACTION "SetSkillFuncNew", nullptr, &Battle::action_done},
        {MAIN "SetStepActionAfterFunc", &Battle::look_around, &Battle::look_around},
        {MAIN "SetCheckTurnFunc", &Battle::before_next, nullptr},

        {MAIN "SetStepRenzokuFunc", &Battle::ends, nullptr},
        {MAIN "SetStepEndEventFunc", &Battle::ends, nullptr},
        {MAIN "SetStepResultFunc", &Battle::ends, nullptr},
        {MAIN "SetStepEscapeFunc", &Battle::ends, nullptr},
        {MAIN "SetStepGameOverFunc", &Battle::ends, nullptr},
        {MAIN "SetStepExitFunc", &Battle::ends, nullptr},

        {"/Game/Blueprints/Battle/Blueprint/SkillAction/Common/BattleSkillActionBase.BattleSkillActionBase_C:"
         "CheckAnimNotify",
         &Battle::hit_due, nullptr, true},
    };
    return all;
}

void Battle::at(void (Battle::*step)(void*), void* self) noexcept {
    guarded([&] { (this->*step)(self); });
}
void Battle::guarded(const std::function<void()>& work) noexcept {
    try {
        std::string wrong;
        try {
            work();
        } catch (const core::Error& error) {
            wrong = error.message;
        } catch (const std::exception& error) {
            wrong = error.what();
        }
        if (!wrong.empty() && wrong != said_)
            mods_.log({}, std::string(service) + ": " + wrong);
        if (!wrong.empty())
            said_ = std::move(wrong);
    } catch (...) {
    }
}
bool Battle::wanted() const {
    const auto listened = [&](auto point) {
        return mods_.listen(point);
    };
    return ordered_ || mods_.changes() || std::ranges::any_of(points, listened) ||
           std::ranges::any_of(hit_points, listened);
}

void Battle::use(void* battle) {
    if (battle == battle_ && running_)
        return;
    battle_ = battle;
    party_ = units_->party(battle);
    running_ = true;
    last_ = -1;
    turn_.reset();
    unit_turn_.reset();
    field_.reset();
    orders_.clear();
    given_.reset();
    under_way_.reset();
    action_ = nullptr;
    acting_ = false;
    units_->battle_begins(battle);
}
void Battle::settle(bool all) {
    const Units::Still still(*units_);
    mods_.settle(all);
}
void Battle::over(std::string_view span) {
    mods_.end([span](const core::Assignment& change) { return change.lasts == span; });
}

void Battle::starts(void* self) {
    running_ = false;
    use(self);
    mods_.end(by_place);
    settle(true);
    compare(-1);
    tell("smtvv.battle.start", {});
}
void Battle::turn_starts(void* self) {
    use(self);
    if (turn_)
        over("turn");
    settle(true);
    compare(-1);
    turn_ = units_->look(self, {"m_BtlFlag"}).at(0) >> enemies_turn & 1;
    tell("smtvv.battle.turn.pre", {side(*turn_)});
}
void Battle::before_action(void* self) {
    use(self);
    compare(-1);

    if (units_->look(self, {"m_ActionStackCnt"}).at(0) == 0) {
        const auto place = whole(units_->look(party_, {"m_NowActorPartyIndex"}).at(0));
        unit_turn_ = {place, seen(place)};
        tell("smtvv.battle.unit_turn.pre", {unit("unit", place)});
    }
}
void Battle::action_chosen(void*) {
    give_next();
}
void Battle::action_ready(void* self) {
    if (!running_)
        use(units_->battle());
    action_ = self;
    acting_ = true;
    under_way_.reset();
    const auto found =
        units_->look(self, {"m_ActorIndex", "m_Desc.m_ActionType", "m_Desc.m_From", "m_Desc.m_To"});
    last_ = whole(found.at(0));

    if (given_ && found.at(1) == kind_counter && found.at(2) == given_->who && found.at(3) == given_->who) {
        under_way_ = std::exchange(given_, {});
        auto& order = *under_way_;
        if (order.aim) {
            set_order(self, order.who, order.skill.id ? command_skill : command_attack, order.skill.id,
                      {order.who});
            order.targets = aimed(*order.aim, order.who);
        }
        strike(self, order.who, order.skill.id, order.targets);
    }

    if (mods_.listen("smtvv.battle.enemy_ai") && units_->look(self, {"m_PrevSeq"}).at(0) == step_ai &&
        is_enemy(last_))
        tell("smtvv.battle.enemy_ai", of_choice(self));
    if (mods_.listen("smtvv.battle.action.pre"))
        tell("smtvv.battle.action.pre", of_choice(self));
}

std::vector<Fact> Battle::of_choice(void* self) {
    auto facts = of_action(self);
    const auto who = last_;
    for (auto& fact : facts) {
        if (fact.name == "skill") {
            fact.check = [this](const Value& value) {
                const auto kind = value.kind();
                if (kind != core::ValueKind::SignedInteger && kind != core::ValueKind::UnsignedInteger)
                    throw make_error(ErrorCode::TypeMismatch,
                                     "skill takes a skill's number, 0 for a normal attack");
                return Value::signed_integer(skill(kind == core::ValueKind::SignedInteger
                                                       ? value.as_signed()
                                                       : static_cast<std::int64_t>(value.as_unsigned()))
                                                 .id);
            };
            fact.write = [this, self, who](const Value& value) {
                const auto other = skill(value.as_signed());
                strike(self, who, other.id, fitting(other, who, chosen(self)));
            };
        }
        if (fact.name == "command") {
            fact.check = [](const Value& value) {
                for (const auto command : {command_guard, command_wait})
                    if (value.kind() == core::ValueKind::String &&
                        value.as_string() == commands[static_cast<std::size_t>(command)])
                        return value;
                throw make_error(ErrorCode::InvalidArgument,
                                 "command takes \"E_BTL_COMM_WAIT\" or \"E_BTL_COMM_DEFENCE\"; an attack is "
                                 "skill = 0, a skill its number, and others are called with summon");
            };
            fact.write = [this, self, who](const Value& value) {
                set_order(self, who,
                          value.as_string() == commands[static_cast<std::size_t>(command_wait)]
                              ? command_wait
                              : command_guard,
                          0, {who});
            };
        }
    }
    facts.push_back({"targets", [this, self] { return Value::json(units(chosen(self))); },
                     [this](const Value& value) {
                         const auto wanted = given(value);
                         if (aim_of(wanted))
                             return value;
                         if (!wanted.array() && !wanted.object())
                             throw make_error(
                                 ErrorCode::TypeMismatch,
                                 "targets takes a list of units, such as { { place = 5 } }, or a way to aim, "
                                 "such as \"E_BTL_AI_TAR_WEAK\"");
                         const auto hit = places(wanted);
                         if (hit.empty())
                             throw make_error(ErrorCode::InvalidArgument, "targets needs at least one unit");
                         return Value::json(units(hit));
                     },
                     [this, self, who](const Value& value) {
                         const auto now = units_->look(party_,
                                                       {"m_PartyDataArray[].m_CharData.m_NowCmd.m_Command",
                                                        "m_PartyDataArray[].m_CharData.m_NowCmd.m_SkillId"},
                                                       {who});
                         if (now.at(0) != command_attack && now.at(0) != command_skill)
                             throw make_error(ErrorCode::InvalidArgument,
                                              "only an attack and a skill have targets that can be changed");
                         const auto wanted = given(value);
                         const auto way = aim_of(wanted);
                         const auto hit = way ? aimed(*way, who) : places(wanted);
                         if (!hit.empty())
                             strike(self, who, now.at(0) == command_skill ? whole(now.at(1)) : 0, hit);
                     }});
    if (!is_enemy(who))
        return facts;
    facts.push_back({"summon",
                     [this, who] {
                         const auto now = units_->look(party_,
                                                       {"m_PartyDataArray[].m_CharData.m_NowCmd.m_Command",
                                                        "m_PartyDataArray[].m_CharData.m_NowCmd.m_SkillId"},
                                                       {who});
                         if (now.at(0) != command_call)
                             return nothing();
                         std::string demons;
                         const auto listed = units_->look(battle_, {"m_SummonInfo[].m_DevilID"});
                         for (std::size_t i = 1; i < listed.size(); ++i)
                             if (listed[i] > 0)
                                 demons += (demons.empty() ? "" : ",") + std::to_string(listed[i]);
                         return Value::json("{\"demons\":[" + demons +
                                            "],\"skill\":" + std::to_string(now.at(1)) + "}");
                     },
                     [this](const Value& value) {
                         const auto wanted = call_of(value);
                         std::string demons;
                         for (const auto demon : wanted.demons)
                             demons += (demons.empty() ? "" : ",") + std::to_string(demon);
                         return Value::json("{\"demons\":[" + demons +
                                            "],\"skill\":" + std::to_string(wanted.skill) + "}");
                     },
                     [this, self, who](const Value& value) {
                         call_others(self, who, call_of(value));
                     }});
    return facts;
}
void Battle::action_done(void* self) {
    if (!running_)
        use(units_->battle());
    last_ = whole(units_->look(self, {"m_ActorIndex"}).at(0));
    acting_ = false;
    over("action");
    if (mods_.listen("smtvv.battle.action.post")) {
        auto facts = of_action(self);
        facts.push_back(
            {"results",
             [this, self] { return Value::json(results(self, "m_SkillActionDesc.m_TargetInfo[]")); },
             {},
             {}});
        facts.push_back(
            {"reflected",
             [this, self] { return Value::json(results(self, "m_SkillActionDesc.m_ReflexInfo[]")); },
             {},
             {}});
        tell("smtvv.battle.action.post", std::move(facts));
    }
    settle(false);
    compare(last_);
}

namespace {

enum HitField : std::ptrdiff_t {
    Attacker = 184,
    Target = 188,
    Element = 2460,
    Accuracy = 2468,
    CriticalRate = 2480,
    AilmentChance = 2496,
    SkillId = 2508,
    ItemId = 2512,
    Weak = 2951
};
template <class T> T& in_hit(void* hit, HitField field) {
    return *reinterpret_cast<T*>(static_cast<std::byte*>(hit) + field);
}
constexpr std::int64_t result_hit = 0, result_repelled = 1, result_absorbed = 2, result_blocked = 3;
constexpr std::int64_t most_damage = 99999;

template <class T> std::int64_t number_given(std::string_view name, const Value& value, T least = 0) {
    constexpr auto most = std::numeric_limits<T>::max();
    double number{};
    switch (value.kind()) {
    case core::ValueKind::SignedInteger:
        number = static_cast<double>(value.as_signed());
        break;
    case core::ValueKind::UnsignedInteger:
        number = static_cast<double>(value.as_unsigned());
        break;
    case core::ValueKind::Float:
        number = value.as_float();
        break;
    default:
        throw make_error(ErrorCode::TypeMismatch, std::string(name) + " takes a number");
    }
    if (!(number >= least && number <= most))
        throw make_error(ErrorCode::OutOfRange,
                         std::string(name) + " is " + std::to_string(least) + " to " + std::to_string(most));
    return static_cast<std::int64_t>(number);
}
}

std::vector<Fact> Battle::of_hit(void* hit) {
    return {unit("unit", in_hit<std::int32_t>(hit, Attacker)),
            unit("target", in_hit<std::int32_t>(hit, Target)),
            {"skill",
             [hit] {
                 const auto skill = in_hit<std::int32_t>(hit, SkillId);
                 return skill || in_hit<std::int32_t>(hit, ItemId) <= 0 ? Value::signed_integer(skill)
                                                                        : nothing();
             },
             {},
             {}},
            {"item",
             [hit] {
                 const auto item = in_hit<std::int32_t>(hit, ItemId);
                 return item > 0 ? Value::signed_integer(item) : nothing();
             },
             {},
             {}},
            {"element",
             [hit] {
                 const auto name = element_name(in_hit<std::int32_t>(hit, Element));
                 return name.empty() ? nothing() : Value::string(std::string(name));
             },
             {},
             {}}};
}
std::uint8_t Battle::hit_check(void* hit, bool forecast, HitCheck original) {
    const bool pre = mods_.listen(hit_points[0]), post = mods_.listen(hit_points[1]);
    if (forecast || hit_.telling || (!pre && !post))
        return original(hit, forecast);
    hit_ = {hit};
    hit_.telling = true;
    if (pre)
        guarded([&] {
            if (!running_)
                use(units_->battle());
            auto facts = of_hit(hit);

            const auto input = [&]<class T>(std::string name, T* field) {
                facts.push_back({name, [field] { return Value::signed_integer(*field); },
                                 [name](const Value& value) {
                                     return Value::signed_integer(
                                         number_given<T>(name, value, std::numeric_limits<T>::min()));
                                 },
                                 [field](const Value& value) {
                                     *field = static_cast<T>(value.as_signed());
                                 }});
            };
            input("accuracy", &in_hit<std::int32_t>(hit, Accuracy));
            input("critical_rate", &in_hit<std::int32_t>(hit, CriticalRate));
            input("ailment_chance", &in_hit<std::uint8_t>(hit, AilmentChance));
            tell(hit_points[0], std::move(facts));
        });
    const auto result = original(hit, false);
    hit_.result = result;
    if (post)
        guarded([&] {
            if (!running_)
                use(units_->battle());

            if ((result == result_repelled || result == result_absorbed) && action_ &&
                units_->look(action_, {"m_Desc.m_ActionType"}).at(0) == kind_counter)
                hit_.result = result_blocked;
            if (hit_.result != result_hit && hit_.result != result_absorbed)
                tell_hit(hit, hit_.result, 0, false, false);
        });
    hit_.telling = false;
    return result;
}
void Battle::tell_hit(void* hit, std::int64_t result, std::int64_t kind, bool reflected, bool numbers) {
    auto facts = of_hit(hit);
    const auto is = [&](std::string name, bool value) {
        facts.push_back({std::move(name), [value] { return Value::boolean(value); }, {}, {}});
    };
    const auto place = in_hit<std::int32_t>(hit, Target);
    facts.push_back({"result", [result] { return symbol(outcomes, result); }, {}, {}});
    is("critical", kind == hit_critical);
    is("weak", kind == hit_weak || in_hit<std::uint8_t>(hit, Weak));
    is("reflected", reflected);
    facts.push_back({"hp",
                     [this, place] {
                         return action_ ? Value::signed_integer(
                                              units_->ask(action_, "GetHPRefListHP", {place}).at(0))
                                        : nothing();
                     },
                     {},
                     {}});
    constexpr std::array<std::string_view, 4> names{"damage", "healing", "mp_damage", "mp_healing"};
    for (std::size_t i = 0; i < names.size(); ++i) {
        const auto check = [=, this](const Value& value) {
            auto number = number_given<std::int32_t>(names[i], value);
            if (i % 2 == 0)
                number = std::min(number, most_damage);
            if (number && !numbers)
                throw make_error(ErrorCode::ExpectationFailed,
                                 "nobody is hit here (" +
                                     std::string(outcomes.at(static_cast<std::size_t>(result))) + "), so " +
                                     std::string(names[i]) + " stays 0");
            if (number && i % 2 == 0 && result == result_absorbed)
                throw make_error(ErrorCode::ExpectationFailed,
                                 "the target absorbs this hit: set what it gets, " +
                                     std::string(names[i + 1]));
            return Value::signed_integer(number);
        };
        facts.push_back({std::string(names[i]),
                         [this, i, numbers] { return Value::signed_integer(numbers ? hit_.numbers[i] : 0); },
                         check,
                         [this, i, numbers](const Value& value) {
                             if (!numbers)
                                 return;
                             auto& all = hit_.numbers;
                             all[i] = whole(value.as_signed());

                             if (all[i] && !hit_.both)
                                 all[1 - i % 2] = all[3 - i % 2] = 0;
                         }});
    }
    tell(hit_points[1], std::move(facts));
}
std::int32_t Battle::hit_hp(void* hit, bool damage, float critical, float scale, std::uint8_t kind,
                            bool reflected, HitHp hp, HitMp mp) {
    if (hit_.telling)
        return hp(hit, damage, critical, scale, kind, reflected);
    if (!damage && hit == hit_.self && hit_.next == 1)
        return hit_.numbers[hit_.next++];
    hit_.next = 0;
    if (!damage || !mods_.listen(hit_points[1]))
        return hp(hit, damage, critical, scale, kind, reflected);
    if (hit != hit_.self)
        hit_ = {hit};
    auto& numbers = hit_.numbers;

    numbers[0] = hp(hit, true, critical, scale, kind, reflected);
    numbers[1] = hp(hit, false, critical, scale, kind, reflected);
    numbers[2] = mp(hit, true, critical, scale, kind);
    numbers[3] = mp(hit, false, critical, scale, kind);
    const auto result = reflected ? result_hit : hit_.result;
    if (result == result_absorbed)
        for (const std::size_t taken : {0, 2})
            if (numbers[taken] >= 0) {
                numbers[taken + 1] = std::max(numbers[taken + 1], 0) + numbers[taken];
                numbers[taken] = -1;
            }

    const auto before = numbers;
    hit_.both = std::max(before[0], before[2]) >= 0 && std::max(before[1], before[3]) >= 0;
    for (auto& number : numbers)
        number = std::max(number, 0);
    hit_.telling = true;
    guarded([&] {
        if (!running_)
            use(units_->battle());
        tell_hit(hit, result, kind, reflected, true);
    });
    hit_.telling = false;
    const bool gives = !hit_.both && (numbers[1] > 0 || numbers[3] > 0);
    for (std::size_t i = 0; i < numbers.size(); ++i)
        if (!numbers[i] && (before[i] < 0 || (gives && i % 2 == 0)))
            numbers[i] = -1;
    hit_.next = 1;
    return numbers[0];
}
std::int32_t Battle::hit_mp(void* hit, bool damage, float critical, float scale, std::uint8_t kind,
                            HitMp mp) {
    if (!hit_.telling && hit == hit_.self && hit_.next == (damage ? 2u : 3u))
        return hit_.numbers[hit_.next++];
    if (!hit_.telling)
        hit_.next = 0;
    return mp(hit, damage, critical, scale, kind);
}

void Battle::look_around(void* self) {
    use(self);
    compare(-1);
}
void Battle::before_next(void* self) {
    use(self);
    compare(-1);
    if (given_ && units_->look(self, {"m_ActionStackCnt"}).at(0) == 0) {
        mods_.log(given_->mod.name, "smtvv.battle.act: the game did not carry out an action it was given");
        given_.reset();
    }
    if (std::exchange(acting_, false)) {
        over("action");
        settle(false);
    }
    turn_ends();
}
void Battle::turn_ends() {

    const auto done = [&] {
        give_next();
        return units_->look(battle_, {"m_ActionStackCnt"}).at(0) == 0;
    };
    if (!done())
        return;
    if (const auto was = std::exchange(unit_turn_, {})) {
        const auto [place, who] = *was;
        tell("smtvv.battle.unit_turn.post", {unit("unit", seen(place).same(who) ? place : -1)});
        if (!done())
            return;
    }
    if (turn_ && !units_->ask(battle_, "IsPressIcon", {}).at(0)) {
        over("turn");
        tell("smtvv.battle.turn.post", {side(*std::exchange(turn_, {}))});
        give_next();
    }
}
void Battle::ends(void* self) {
    if (!running_ || self != battle_)
        return;
    compare(-1);
    const auto how = units_->look(self, {"m_EndType"}).at(0);
    mods_.end([](const core::Assignment& change) { return !change.lasts.empty() || by_place(change); });
    tell("smtvv.battle.finish", {{"result", [how] { return symbol(endings, how); }, {}, {}}});
    running_ = false;
    units_->battle_ends();
    settle(true);
    for (const auto& order : orders_)
        mods_.log(order.mod.name, "smtvv.battle.act: the battle ended before an action it was asked for");
    orders_.clear();
    given_.reset();
    under_way_.reset();
    field_.reset();
}

void Battle::hit_due(void* self) {
    const auto at = units_->look(self, {"m_PrevStep", "m_IsDoneApplyHitDefault", "m_SpendSec"});
    if (at.at(0) != scene_hits || at.at(1))
        return;
    const auto seconds = std::bit_cast<float>(whole(at.at(2)));
    if (scene_.self != self || seconds < scene_.seconds)
        scene_ = {self};
    scene_.seconds = seconds;
    const auto place = units_->ask(self, "GetActorPartyIndex", {}).at(0);
    auto* battle = units_->battle();
    auto* actor = battle && place >= 0 ? pointer(units_->ask(units_->party(battle), "GetUnit", {place}).at(0))
                                       : nullptr;
    if (!actor)
        return;
    auto* tasks = pointer(units_->look(battle, {"BattleActionTaskFactory"}).at(0));
    const auto left = [&](std::int64_t kind) {
        return units_->ask(tasks, "GetTaskTypeTaskCnt", {kind}).at(0);
    };
    const auto shots = left(camera_shot);
    scene_.shots = std::max(scene_.shots, shots);
    if (shots > (scene_.shots > 1 ? 1 : 0))
        return;
    const auto body = units_->look(actor, {"Motion", "m_DefaultIdleMotion"});
    const auto motion = units_->ask(pointer(body.at(0)), "GetCurrentMotionID", {}).at(0);
    const bool rests = motion == body.at(1) || std::find(idle.begin(), idle.end(), motion) != idle.end();
    if (!rests || std::any_of(movements.begin(), movements.end(), [&](auto kind) { return left(kind) > 0; }))
        return;
    units_->ask(actor, "SetNotifyApplyHit", {1, 0});
}

Battle::Skill Battle::skill(std::int64_t id) {
    if (id == 0)
        return {};
    auto* data = units_->object("/Script/Project.Default__BPL_SkillData");
    const auto most = units_->ask(data, "GetSkillIdMax", {}).at(0);
    if (id < 0 || id > most)
        throw make_error(ErrorCode::OutOfRange,
                         "there is no skill " + std::to_string(id) + "; they go to " + std::to_string(most));
    static constexpr std::array<std::string_view, 2> fields{"m_Id", "m_Target"};
    const auto found = units_->ask(data, "GetSkillBaseData", {id}, fields);
    if (found.at(0) != id)
        throw make_error(ErrorCode::InvalidArgument,
                         "skill " + std::to_string(id) + " is none that somebody can use");
    return {whole(id), whole(found.at(1))};
}
std::vector<std::int32_t> Battle::places(const json::Value& units) {
    std::vector<std::int32_t> found;
    const auto add = [&](const json::Value& unit) {
        const auto place = units_->place(party_, Units::who(unit));
        if (place < 0)
            throw make_error(ErrorCode::NotFound, json::stringify(unit) + " is no unit of this battle");
        if (std::find(found.begin(), found.end(), place) == found.end())
            found.push_back(place);
    };
    if (const auto* list = units.array())
        for (const auto& unit : *list)
            add(unit);
    else
        add(units);
    return found;
}
Battle::Seen Battle::seen(std::int32_t place) {
    const auto found = units_->look(
        party_,
        {"m_PartyDataArray[].m_CharData.m_CharType", "m_PartyDataArray[].m_CharData.m_Id",
         "m_PartyDataArray[].m_NkmIndex", "m_PartyDataArray[].m_CharData.m_SkillParam.m_HP"},
        {place});
    return {found.at(0), found.at(1), found.at(2), found.at(3)};
}
bool Battle::is_enemy(std::int32_t place) {
    return seen(place).kind == enemy_kind;
}
bool Battle::can_act(std::int32_t place) {
    const auto fighting = units_->on_field(party_);
    return std::find(fighting.begin(), fighting.end(), place) != fighting.end() && seen(place).hp > 0;
}
std::vector<std::int32_t> Battle::reach(const Skill& skill, std::int32_t who) {
    const auto how = reach_of(skill.target);
    if (how == Reach::itself)
        return {who};
    if (how == Reach::one_other || how == Reach::one_own)
        return {};
    const bool enemy = is_enemy(who);
    std::vector<std::int32_t> found;
    for (const auto place : units_->on_field(party_)) {
        const auto one = seen(place);
        if (one.hp > 0 &&
            (how == Reach::everybody || (one.kind == enemy_kind) == (enemy == (how == Reach::own))))
            found.push_back(place);
    }
    return found;
}
std::vector<std::int32_t> Battle::fitting(const Skill& skill, std::int32_t who,
                                          std::vector<std::int32_t> before) {
    if (auto all = reach(skill, who); !all.empty())
        return all;
    const bool own = reach_of(skill.target) == Reach::one_own;
    const bool enemy = is_enemy(who) == own;
    if (before.size() == 1 && is_enemy(before[0]) == enemy)
        return before;
    if (own)
        return {who};
    for (const auto& candidates : {before, units_->on_field(party_)})
        for (const auto place : candidates)
            if (const auto one = seen(place); one.hp > 0 && (one.kind == enemy_kind) == enemy)
                return {place};
    return before;
}

void Battle::act(Mod mod, const json::Value& description) {
    const description::Fields fields(description, act_service, {"unit", "skill", "targets"});
    auto* battle = units_->battle();
    if (!battle)
        throw make_error(ErrorCode::NotReady, "no battle runs");
    if (battle == battle_ && !running_)
        throw make_error(ErrorCode::NotReady, "the battle is over");
    use(battle);
    Order order;
    order.mod = std::move(mod);
    const auto* who = fields.find("unit");
    if (!who)
        throw Refused("unit is required: who acts");
    order.who = places(*who).at(0);
    if (who->array())
        throw Refused("unit is one unit; order an action for each");
    if (!can_act(order.who))
        throw make_error(ErrorCode::ExpectationFailed,
                         json::stringify(*who) + " has fallen or does not fight");
    const auto there = seen(order.who);
    order.demon = there.demon;
    order.stock = there.stock;
    if (const auto* skill = fields.find("skill"); skill && !skill->is_null())
        order.skill = this->skill(description::integer(*skill, "skill"));
    if (const auto* targets = fields.find("targets"); targets && !targets->is_null()) {
        order.aim = aim_of(*targets);
        if (!order.aim)
            order.targets = places(*targets);
        if (!order.aim && order.targets.empty())
            throw Refused("targets is empty; leave it out for everybody the skill reaches");
    } else if (reach_of(order.skill.target) == Reach::one_other ||
               reach_of(order.skill.target) == Reach::one_own)
        throw Refused(
            (order.skill.id ? "skill " + std::to_string(order.skill.id) : std::string("a normal attack")) +
            " is for one: say for whom with targets");
    orders_.push_back(std::move(order));
    ordered_ = true;
}

void Battle::give_next() {
    while (!given_ && !orders_.empty()) {
        const auto waiting = whole(units_->look(battle_, {"m_ActionStackCnt"}).at(0));

        if (waiting > 0 &&
            units_->look(battle_, {"m_ActionStack[].m_ActionType"}, {waiting - 1}).at(0) != kind_normal)
            return;
        auto order = std::move(orders_.front());
        orders_.pop_front();
        if (!mods_.runs(order.mod.id))
            continue;
        const auto there = seen(order.who);
        if (there.demon != order.demon || there.stock != order.stock || !can_act(order.who)) {
            mods_.log(order.mod.name, "smtvv.battle.act: whoever was to act at place " +
                                          std::to_string(order.who) +
                                          " is gone or has fallen; the action is dropped");
            continue;
        }
        if (order.targets.empty() && !order.aim)
            order.targets = reach(order.skill, order.who);
        else if (!raises(order.skill.target))
            std::erase_if(order.targets, [&](std::int32_t place) { return !can_act(place); });
        if (order.targets.empty() && !order.aim) {
            mods_.log(order.mod.name, "smtvv.battle.act: nobody the action was for is left; it is dropped");
            continue;
        }

        units_->ask(battle_, "PushAction", {kind_counter, order.who, order.who, 0, 1});
        const auto pushed = units_->look(
            battle_, {"m_ActionStack[].m_ActionType", "m_ActionStack[].m_From", "m_ActionStack[].m_To"},
            {waiting});
        if (pushed.at(0) != kind_counter || pushed.at(1) != order.who || pushed.at(2) != order.who)
            throw make_error(ErrorCode::WriteFailed, "the battle did not take an action as it was given");
        given_ = std::move(order);
    }
}
void Battle::strike(void* action, std::int32_t who, std::int32_t skill,
                    const std::vector<std::int32_t>& targets) {
    set_order(action, who, skill ? command_skill : command_attack, skill, targets);
}
void Battle::set_order(void* action, std::int32_t who, std::int64_t command, std::int32_t skill,
                       const std::vector<std::int32_t>& targets) {

    const auto weapon = units_->look(party_, {"m_PartyDataArray[].m_CharData.m_NowCmd.m_Index"}, {who}).at(0);
    const bool strikes = command == command_attack || command == command_skill;
    units_->ask(party_, "SetNowCommand",
                {who, command, weapon, strikes && targets.size() > 1, strikes ? targets.at(0) : 0, skill, 0});
    const auto now = units_->look(party_,
                                  {"m_PartyDataArray[].m_CharData.m_NowCmd.m_Command",
                                   "m_PartyDataArray[].m_CharData.m_NowCmd.m_SkillId"},
                                  {who});
    if (now.at(0) != command || now.at(1) != skill)
        throw make_error(ErrorCode::WriteFailed, "the battle did not take a command as it was given");
    std::vector<std::int64_t> list(static_cast<std::size_t>(units_->look(action, {"m_SelectList[]"}).at(0)));
    for (const auto place : targets)
        list.at(static_cast<std::size_t>(place)) = 1;
    if (const auto error = units_->engine().put(action, "m_SelectList[]", {}, list); !error.ok())
        throw error;
}

std::optional<Battle::Aim> Battle::aim_of(const json::Value& value) {
    const auto* named = value.find("aim");
    const auto* name = named ? named->string() : value.string();
    if (!name || (!named && !name->starts_with(aim_prefix)))
        return std::nullopt;
    const auto short_name =
        std::string_view(*name).substr(name->starts_with(aim_prefix) ? aim_prefix.size() : 0);
    const auto found = std::find(aims.begin(), aims.end(), short_name);
    if (!name->starts_with(aim_prefix) || found == aims.end())
        throw make_error(ErrorCode::InvalidArgument, "there is no way to aim called " + json::quote(*name) +
                                                         "; they are the names of E_BTL_AI_TAR");
    Aim aim{whole(found - aims.begin())};
    bool valued{}, counted{};
    if (named) {
        const description::Fields fields(value, "targets", {"aim", "value", "times"});
        if (const auto* needs = fields.find("value"); needs && !needs->is_null()) {
            const auto* word = needs->string();
            aim.value = whole(word ? number_of(*word, short_name.find("BAD") != std::string_view::npos)
                                   : description::integer(*needs, "value"));
            valued = true;
        }
        if (const auto* needs = fields.find("times"); needs && !needs->is_null()) {
            aim.times = whole(description::integer(*needs, "times"));
            counted = true;
        }
    }
    if (std::ranges::find(aims_by_value, aim.way) != aims_by_value.end() && !valued)
        throw make_error(ErrorCode::InvalidArgument,
                         *name + " needs a value: { aim = " + json::quote(*name) + ", value = ... }");
    if (aim.way == aim_fewer_times && !counted)
        throw make_error(ErrorCode::InvalidArgument, *name + " needs times, how often is too often");
    return aim;
}
std::vector<std::int32_t> Battle::aimed(const Aim& aim, std::int32_t who) {
    auto* mind = pointer(units_->look(battle_, {"BattleAICommand"}).at(0));

    const auto list = units_->ask(mind, "AIBaseTar_Common", {who, aim.way, aim.value, aim.times});
    std::vector<std::int32_t> found;
    for (std::size_t i = 0; i < list.size(); ++i)
        if (list[i])
            found.push_back(whole(static_cast<std::int64_t>(i)));
    return found;
}

Battle::Call Battle::call_of(const Value& value) {
    const auto wanted = given(value);
    Call call{{}, shown_calling};
    const auto* demons = wanted.find("demons");
    if (demons) {
        const description::Fields fields(wanted, "summon", {"demons", "skill"});
        if (const auto* shown = fields.find("skill"); shown && !shown->is_null())
            call.skill = skill(description::integer(*shown, "skill")).id;
    } else
        demons = &wanted;
    auto* data = units_->object("/Script/Project.Default__BPL_DevilData");
    static constexpr std::array<std::string_view, 1> fields{"m_Id"};
    const auto add = [&](const json::Value& one) {
        const auto demon = description::integer(one, "a demon to summon");
        if (demon <= 0 || units_->ask(data, "GetEnemyBaseData", {demon}, fields).at(0) != demon)
            throw make_error(ErrorCode::NotFound,
                             "there is no demon " + std::to_string(demon) + " among the enemies");
        call.demons.push_back(whole(demon));
    };
    if (const auto* list = demons->array())
        for (const auto& one : *list)
            add(one);
    else
        add(*demons);
    if (call.demons.empty())
        throw make_error(ErrorCode::InvalidArgument, "summon needs at least one demon");
    if (const auto most = marks().size(); call.demons.size() > most)
        throw make_error(ErrorCode::ExpectationFailed, "this battlefield has room for " +
                                                           std::to_string(most) + " in one call, not " +
                                                           std::to_string(call.demons.size()));
    return call;
}
void Battle::call_others(void* action, std::int32_t who, const Call& call) {
    const auto last = units_->ask(party_, "const_GetEnemyLoopMax", {}).at(0);
    std::vector<std::int32_t> free;
    for (auto place = units_->ask(party_, "const_GetEnemyStart", {}).at(0);
         place <= last && free.size() < call.demons.size(); ++place)
        if (!units_->ask(party_, "IsExist", {place}).at(0))
            free.push_back(whole(place));
    if (free.size() < call.demons.size())
        throw make_error(ErrorCode::ExpectationFailed, "the battle has no place left for more enemies");
    const auto at = marks();
    units_->ask(battle_, "ClearSummonList", {});
    for (std::size_t i = 0; i < call.demons.size(); ++i)
        units_->ask(battle_, "SetSummonDevilID", {call.demons[i], at.at(i)});
    set_order(action, who, command_call, call.skill, free);
}
std::vector<std::int32_t> Battle::marks() {
    static constexpr std::array<std::string_view, 2> ground{"X", "Y"};
    const auto spot = [&](void* object, std::string_view function) {
        const auto at = units_->ask(object, function, {}, ground);
        return std::array{std::bit_cast<float>(whole(at.at(0))), std::bit_cast<float>(whole(at.at(1)))};
    };
    std::vector<std::array<float, 2>> enemies;
    for (const auto place : units_->on_field(party_))
        if (is_enemy(place))
            if (auto* actor = pointer(units_->ask(party_, "GetUnit", {place}).at(0)))
                enemies.push_back(spot(actor, "K2_GetActorLocation"));
    std::vector<std::pair<float, std::int32_t>> found;
    auto* field = pointer(units_->look(battle_, {"m_pBattleField"}).at(0));
    const auto listed = whole(units_->look(battle_, {"m_SummonInfo[].m_DevilID"}).at(0));
    for (std::int32_t i = 0; field && i < listed; ++i)

        if (auto* mark = pointer(units_->ask(field, "BI_GetAddPost", {i}).at(0))) {
            const auto at = spot(mark, "K2_GetComponentLocation");
            auto nearest = std::numeric_limits<float>::max();
            for (const auto& enemy : enemies)
                nearest = std::min(nearest, std::hypot(at[0] - enemy[0], at[1] - enemy[1]));
            found.emplace_back(nearest, i);
        }
    std::ranges::stable_sort(found, std::greater{}, &std::pair<float, std::int32_t>::first);
    std::vector<std::int32_t> out;
    for (const auto& [nearest, i] : found)
        out.push_back(i);
    return out;
}
std::vector<std::int32_t> Battle::chosen(void* action) {
    const auto list = units_->look(action, {"m_SelectList[]"});
    std::vector<std::int32_t> found;
    for (std::size_t i = 1; i < list.size(); ++i)
        if (list[i])
            found.push_back(whole(static_cast<std::int64_t>(i) - 1));
    return found;
}

Battle::Field Battle::field() {
    Field now;
    for (const auto place : units_->on_field(party_))
        now.emplace(place, seen(place));
    return now;
}
void Battle::compare(std::int32_t by) {
    if (const auto places = units_->left(party_); !places.empty()) {
        mods_.end([&](const core::Assignment& change) {
            return by_place(change) && std::find(places.begin(), places.end(),
                                                 Units::who(change.locator.target).place) != places.end();
        });
        settle(false);
    }
    const bool falls = mods_.listen("smtvv.battle.fall"), places = mods_.listen("smtvv.battle.place");
    if (!falls && !places) {
        field_.reset();
        return;
    }
    auto now = field();
    const auto before = std::exchange(field_, now);
    if (!before)
        return;
    std::vector<std::int32_t> fallen;
    struct Change {
        std::int32_t place, went;
    };
    std::vector<Change> changed;
    std::vector<std::int64_t> everybody;
    for (const auto& [place, was] : *before) {
        const auto found = now.find(place);
        if (found != now.end() && found->second.same(was)) {
            if (was.hp > 0 && found->second.hp <= 0)
                fallen.push_back(place);
            continue;
        }

        std::int32_t went = seen(place).same(was) ? place : -1;
        if (went < 0 && was.stock >= 0) {
            if (everybody.empty())
                everybody = units_->look(party_, {"m_PartyDataArray[].m_NkmIndex"});
            for (std::size_t i = 1; went < 0 && i < everybody.size(); ++i)
                if (everybody[i] == was.stock && seen(whole(static_cast<std::int64_t>(i) - 1)).same(was))
                    went = whole(static_cast<std::int64_t>(i) - 1);
        }
        if (was.hp > 0 && went >= 0 && seen(went).hp <= 0)
            fallen.push_back(went);
        changed.push_back({place, went});
    }
    for (const auto& [place, is] : now)
        if (!before->contains(place))
            changed.push_back({place, -1});
    for (const auto place : fallen)
        tell("smtvv.battle.fall", {unit("unit", place), unit("by", by)});
    for (const auto& change : changed)
        tell("smtvv.battle.place",
             {{"place", [change] { return Value::signed_integer(change.place); }, {}, {}},
              unit("unit", now.contains(change.place) ? change.place : -1),
              unit("left", change.went)});
}

void Battle::tell(std::string_view point, std::vector<Fact> own) {
    if (!mods_.listen(point))
        return settle(false);
    own.push_back({"turn",
                   [this] { return Value::signed_integer(units_->look(battle_, {"m_Turn"}).at(0) / 2 + 1); },
                   {},
                   {}});
    own.push_back({"icons",
                   [this] {
                       const auto found = units_->look(
                           battle_, {"m_PressIcon.m_PressPoint", "m_PressIcon.m_PressPointHalf"});
                       return Value::json("{\"solid\":" + std::to_string(found.at(0)) +
                                          ",\"blinking\":" + std::to_string(found.at(1) - found.at(0)) + "}");
                   },
                   {},
                   {}});
    own.push_back({"units", [this] { return Value::json(units(units_->on_field(party_))); }, {}, {}});
    mods_.tell(point, std::move(own));
    settle(false);
}
Fact Battle::unit(std::string name, std::int32_t place) {
    return {std::move(name), [this, place] { return Value::json(unit_at(place)); }, {}, {}};
}
Fact Battle::side(bool enemies) {
    return {"side",
            [enemies] { return Value::string(enemies ? "E_BTL_SIDE_ENEMY" : "E_BTL_SIDE_PLAYER"); },
            {},
            {}};
}
std::string Battle::unit_at(std::int32_t place) {
    return place < 0 ? "null" : units_->describe(party_, place);
}
std::string Battle::units(const std::vector<std::int32_t>& places) {
    std::string out = "[";
    for (const auto place : places)
        if (const auto unit = unit_at(place); unit != "null")
            out += (out.size() > 1 ? "," : "") + unit;
    return out + "]";
}
std::vector<Fact> Battle::of_action(void* action) {
    const auto who = last_;
    const auto command = [this, who] {
        return units_->look(party_,
                            {"m_PartyDataArray[].m_CharData.m_NowCmd.m_Command",
                             "m_PartyDataArray[].m_CharData.m_NowCmd.m_SkillId"},
                            {who});
    };
    return {unit("unit", who),
            {"command", [command] { return symbol(commands, command().at(0)); }, {}, {}},
            {"skill",
             [command] {
                 const auto now = command();
                 return now.at(0) == command_skill    ? Value::signed_integer(now.at(1))
                        : now.at(0) == command_attack ? Value::signed_integer(0)
                                                      : nothing();
             },
             {},
             {}},
            {"kind",
             [this, action] { return symbol(kinds, units_->look(action, {"m_Desc.m_ActionType"}).at(0)); },
             {},
             {}},
            {"ordered_by",
             [this] { return under_way_ ? Value::string(under_way_->mod.name) : nothing(); },
             {},
             {}}};
}
std::string Battle::results(void* action, const std::string& list) {
    const auto look = [&](std::string_view field, std::int32_t entry) {
        const std::array<std::string, 1> path{list + "." + std::string(field)};
        return units_->look(action, {path[0]}, {entry});
    };

    const auto sum = [](const auto& hits) {
        std::int64_t all{};
        for (std::size_t i = 1; i < hits.size(); ++i)
            all += std::max<std::int64_t>(hits[i], 0);
        return std::to_string(all);
    };
    const auto flag = [](bool value) {
        return std::string(value ? "true" : "false");
    };
    const auto count = whole(units_->look(action, {list + ".m_TargetIndex"}).at(0));
    std::string out = "[";
    for (std::int32_t entry = 0; entry < count; ++entry) {
        const auto became = look("m_Value[]", entry), how = look("m_DamageHit[]", entry);
        const auto any = [&](std::int64_t kind) {
            return std::find(how.begin() + 1, how.end(), kind) != how.end();
        };
        const auto result = symbol(outcomes, became.size() > 1 ? became[1] : 0);

        std::size_t hit_count = became.size() - 1;
        const std::array numbers{look("m_Damage[]", entry), look("m_Rec[]", entry),
                                 look("m_DamageMP[]", entry), look("m_RecMP[]", entry)};
        while (hit_count > 1 && std::ranges::all_of(numbers, [&](const auto& of) {
                   return hit_count >= of.size() || of[hit_count] < 0;
               }))
            --hit_count;
        out += (entry ? ",{" : "{") + std::string("\"place\":") +
               std::to_string(look("m_TargetIndex", entry).at(0)) + ",\"result\":" +
               (result.kind() == core::ValueKind::String ? json::quote(result.as_string())
                                                         : std::to_string(result.as_signed())) +
               ",\"hits\":" + std::to_string(hit_count) + ",\"damage\":" + sum(numbers[0]) +
               ",\"healing\":" + sum(numbers[1]) + ",\"mp_damage\":" + sum(numbers[2]) +
               ",\"mp_healing\":" + sum(numbers[3]) + ",\"critical\":" + flag(any(hit_critical)) +
               ",\"weak\":" + flag(any(hit_weak) || look("m_IsWeak", entry).at(0)) +
               ",\"fell\":" + flag(look("m_IsDead", entry).at(0)) +
               ",\"ailments\":" + ailments_json(look("m_Bst", entry).at(0)) +
               ",\"cured\":" + ailments_json(look("m_RecBst", entry).at(0)) + "}";
    }
    return out + "]";
}
}
