#pragma once
#include "core/engine.hpp"
#include "core/value.hpp"
#include "formats/json.hpp"
#include "game/unit.hpp"
#include <array>
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace infinifusion::game {

struct Fact {
    std::string name;
    std::function<core::Value()> read;

    std::function<core::Value(const core::Value&)> check;
    std::function<void(const core::Value&)> write;
};

class Battle {
public:
    static constexpr std::string_view service = "smtvv.battle", act_service = "smtvv.battle.act";
    static constexpr std::array<std::string_view, 11> points{
        "smtvv.battle.start",         "smtvv.battle.turn.pre",       "smtvv.battle.turn.post",
        "smtvv.battle.unit_turn.pre", "smtvv.battle.unit_turn.post", "smtvv.battle.action.pre",
        "smtvv.battle.action.post",   "smtvv.battle.fall",           "smtvv.battle.place",
        "smtvv.battle.finish",        "smtvv.battle.enemy_ai"};

    static constexpr std::string_view hit_service = "smtvv.battle.hit";
    static constexpr std::array<std::string_view, 2> hit_points{"smtvv.battle.hit.pre",
                                                                "smtvv.battle.hit.post"};
    struct Mod {
        std::uint64_t id{};
        std::string name;
    };

    struct Mods {
        std::function<bool(std::string_view point)> listen;
        std::function<void(std::string_view point, std::vector<Fact>)> tell;
        std::function<bool(std::uint64_t mod)> runs;
        std::function<void(const std::string& mod, const std::string& line)> log;

        std::function<bool()> changes;
        std::function<void(const std::function<bool(const core::Assignment&)>& over)> end;
        std::function<void(bool all)> settle;
    };
    Battle(std::shared_ptr<Units> units, Mods mods) : units_(std::move(units)), mods_(std::move(mods)) {}

    struct Step {
        std::string_view function;
        void (Battle::*pre)(void* self);
        void (Battle::*post)(void* self);
        bool always{};
    };
    static std::span<const Step> steps();
    void at(void (Battle::*step)(void*), void* self) noexcept;
    bool wanted() const;

    using HitCheck = std::uint8_t (*)(void* hit, bool forecast);
    using HitHp = std::int32_t (*)(void* hit, bool damage, float critical, float scale, std::uint8_t kind,
                                   bool reflected);
    using HitMp = std::int32_t (*)(void* hit, bool damage, float critical, float scale, std::uint8_t kind);
    std::uint8_t hit_check(void* hit, bool forecast, HitCheck);
    std::int32_t hit_hp(void* hit, bool damage, float critical, float scale, std::uint8_t kind,
                        bool reflected, HitHp, HitMp);
    std::int32_t hit_mp(void* hit, bool damage, float critical, float scale, std::uint8_t kind, HitMp);

    void act(Mod mod, const json::Value& description);

private:
    struct Skill {
        std::int32_t id{}, target{};
    };
    struct Aim {
        std::int32_t way{}, value{}, times{};
    };
    struct Call {
        std::vector<std::int32_t> demons;
        std::int32_t skill{};
    };
    struct Order {
        Mod mod;
        std::int32_t who{};
        std::int64_t demon{}, stock{};
        Skill skill;
        std::vector<std::int32_t> targets;
        std::optional<Aim> aim;
    };
    struct Seen {
        std::int64_t kind{}, demon{}, stock{}, hp{};
        bool same(const Seen& other) const {
            return kind == other.kind && demon == other.demon && stock == other.stock;
        }
    };
    using Field = std::map<std::int32_t, Seen>;

    void starts(void*);
    void turn_starts(void*);
    void before_action(void*);
    void action_chosen(void*);
    void action_ready(void*);
    void action_done(void*);
    void look_around(void*);
    void before_next(void*);
    void ends(void*);
    void hit_due(void*);

    void guarded(const std::function<void()>& work) noexcept;
    std::vector<Fact> of_hit(void* hit);
    void tell_hit(void* hit, std::int64_t result, std::int64_t kind, bool reflected, bool numbers);

    void use(void* battle);
    void settle(bool all);
    void over(std::string_view span);
    void turn_ends();
    void give_next();
    bool can_act(std::int32_t place);
    Skill skill(std::int64_t id);
    std::vector<std::int32_t> reach(const Skill&, std::int32_t who);
    std::vector<std::int32_t> places(const json::Value& units);

    std::vector<std::int32_t> fitting(const Skill&, std::int32_t who, std::vector<std::int32_t> before);
    bool is_enemy(std::int32_t place);
    std::string results(void* action, const std::string& list);
    void set_order(void* action, std::int32_t who, std::int64_t command, std::int32_t skill,
                   const std::vector<std::int32_t>& targets);
    void strike(void* action, std::int32_t who, std::int32_t skill, const std::vector<std::int32_t>& targets);
    static std::optional<Aim> aim_of(const json::Value&);

    std::vector<std::int32_t> aimed(const Aim&, std::int32_t who);
    Call call_of(const core::Value&);
    void call_others(void* action, std::int32_t who, const Call&);

    std::vector<std::int32_t> marks();
    std::vector<Fact> of_choice(void* action);
    std::vector<std::int32_t> chosen(void* action);
    std::vector<Fact> of_action(void* action);
    Seen seen(std::int32_t place);
    Field field();
    void compare(std::int32_t by);

    void tell(std::string_view point, std::vector<Fact> own);
    Fact unit(std::string name, std::int32_t place);
    static Fact side(bool enemies);
    std::string units(const std::vector<std::int32_t>& places);
    std::string unit_at(std::int32_t place);

    std::shared_ptr<Units> units_;
    Mods mods_;
    void* battle_{};
    void* party_{};
    bool running_{};
    std::int32_t last_{-1};
    std::optional<bool> turn_;
    bool acting_{};
    std::optional<std::pair<std::int32_t, Seen>> unit_turn_;
    std::optional<Field> field_;
    std::deque<Order> orders_;
    std::optional<Order> given_;
    std::optional<Order> under_way_;
    bool ordered_{};
    struct Scene {
        void* self{};
        float seconds{};
        std::int64_t shots{};
    } scene_;
    void* action_{};
    struct Hit {
        void* self{};
        std::int64_t result{};
        std::array<std::int32_t, 4> numbers{};
        std::size_t next{};
        bool both{};
        bool telling{};
    } hit_;
    std::string said_;
};
}
