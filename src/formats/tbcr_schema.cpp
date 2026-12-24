#include "formats/tbcr_schema.hpp"
#include "core/path_identity.hpp"
#include "core/suggest.hpp"

#include <algorithm>
#include <array>

namespace infinifusion::formats::tbcr {
namespace {
using core::ErrorCode;

constexpr std::array<FieldSchema, 3> fusion_fields{{
    {"sort_id", "u16", 0, 1, 1},
    {"ingredients", "u16", 2, 4, 1},
    {"result_id", "u16", 10, 1, 1},
}};

constexpr std::array<FieldSchema, 91> nkm_base_fields{{
    {"id", "i32", 0, 1, 1},
    {"name_id", "i32", 4, 1, 1},
    {"race", "u8", 8, 1, 1},
    {"alignment_light_dark", "u8", 15, 1, 1},
    {"alignment_law_chaos", "u8", 16, 1, 1},
    {"level", "i32", 20, 1, 1},
    {"is_recruitable", "u8", 24, 1, 1},
    {"description_demon_id", "i32", 44, 1, 1},
    {"hp", "i32", 48, 1, 1},
    {"mp", "i32", 52, 1, 1},
    {"hp_growth", "i32", 56, 1, 1},
    {"mp_growth", "i32", 60, 1, 1},
    {"stats.strength", "i32", 64, 1, 1},
    {"stats.vitality", "i32", 68, 1, 1},
    {"stats.magic", "i32", 72, 1, 1},
    {"stats.agility", "i32", 76, 1, 1},
    {"stats.luck", "i32", 80, 1, 1},
    {"stats.strength_growth", "i32", 84, 1, 1},
    {"stats.vitality_growth", "i32", 88, 1, 1},
    {"stats.magic_growth", "i32", 92, 1, 1},
    {"stats.agility_growth", "i32", 96, 1, 1},
    {"stats.luck_growth", "i32", 100, 1, 1},
    {"gift_event", "u8", 104, 1, 1},
    {"gift_type", "u8", 105, 1, 1},
    {"talk_type", "u8", 108, 1, 1},
    {"replacement_talk_type", "u8", 109, 1, 1},
    {"skills", "i32", 132, 8, 1},
    {"auto_skills", "i32", 164, 4, 1},
    {"learned_skills.1.level", "i32", 180, 1, 1},
    {"learned_skills.1.skill", "i32", 184, 1, 1},
    {"learned_skills.2.level", "i32", 188, 1, 1},
    {"learned_skills.2.skill", "i32", 192, 1, 1},
    {"learned_skills.3.level", "i32", 196, 1, 1},
    {"learned_skills.3.skill", "i32", 200, 1, 1},
    {"learned_skills.4.level", "i32", 204, 1, 1},
    {"learned_skills.4.skill", "i32", 208, 1, 1},
    {"learned_skills.5.level", "i32", 212, 1, 1},
    {"learned_skills.5.skill", "i32", 216, 1, 1},
    {"learned_skills.6.level", "i32", 220, 1, 1},
    {"learned_skills.6.skill", "i32", 224, 1, 1},
    {"learned_skills.7.level", "i32", 228, 1, 1},
    {"learned_skills.7.skill", "i32", 232, 1, 1},
    {"learned_skills.8.level", "i32", 236, 1, 1},
    {"learned_skills.8.skill", "i32", 240, 1, 1},
    {"learned_auto_skills.1.level", "i32", 244, 1, 1},
    {"learned_auto_skills.1.skill", "i32", 248, 1, 1},
    {"learned_auto_skills.2.level", "i32", 252, 1, 1},
    {"learned_auto_skills.2.skill", "i32", 256, 1, 1},
    {"learned_auto_skills.3.level", "i32", 260, 1, 1},
    {"learned_auto_skills.3.skill", "i32", 264, 1, 1},
    {"learned_auto_skills.4.level", "i32", 268, 1, 1},
    {"learned_auto_skills.4.skill", "i32", 272, 1, 1},
    {"unique_skill", "i32", 276, 1, 1},
    {"affinities.physical", "i32", 280, 1, 1},
    {"affinities.fire", "i32", 284, 1, 1},
    {"affinities.ice", "i32", 288, 1, 1},
    {"affinities.electric", "i32", 292, 1, 1},
    {"affinities.force", "i32", 296, 1, 1},
    {"affinities.light", "i32", 300, 1, 1},
    {"affinities.dark", "i32", 304, 1, 1},
    {"affinities.almighty", "i32", 308, 1, 1},
    {"affinities.poison", "i32", 312, 1, 1},
    {"affinities.vertigo", "i32", 316, 1, 1},
    {"affinities.confusion", "i32", 320, 1, 1},
    {"affinities.charm", "i32", 324, 1, 1},
    {"affinities.sleep", "i32", 328, 1, 1},
    {"affinities.mute", "i32", 332, 1, 1},
    {"affinities.stray", "i32", 336, 1, 1},
    {"affinities.burn", "i32", 340, 1, 1},
    {"affinities.freeze", "i32", 344, 1, 1},
    {"affinities.shock", "i32", 348, 1, 1},
    {"affinities.laceration", "i32", 352, 1, 1},
    {"affinities.stone", "i32", 356, 1, 1},
    {"affinities.mirage", "i32", 360, 1, 1},
    {"affinities.mud", "i32", 364, 1, 1},
    {"affinities.darkness", "i32", 368, 1, 1},
    {"skill_potential.physical", "i32", 392, 1, 1},
    {"skill_potential.fire", "i32", 396, 1, 1},
    {"skill_potential.ice", "i32", 400, 1, 1},
    {"skill_potential.electric", "i32", 404, 1, 1},
    {"skill_potential.force", "i32", 408, 1, 1},
    {"skill_potential.light", "i32", 412, 1, 1},
    {"skill_potential.dark", "i32", 416, 1, 1},
    {"skill_potential.almighty", "i32", 420, 1, 1},
    {"skill_potential.ailment", "i32", 424, 1, 1},
    {"skill_potential.support", "i32", 428, 1, 1},
    {"skill_potential.recovery", "i32", 432, 1, 1},
    {"location_label.old_route_1", "i32", 448, 1, 1},
    {"location_label.old_route_2", "i32", 452, 1, 1},
    {"location_label.new_route_1", "i32", 456, 1, 1},
    {"location_label.new_route_2", "i32", 460, 1, 1},
}};

constexpr std::array<FieldSchema, 63> nkm_enemy_fields{{
    {"id", "i32", 0, 1, 1},
    {"level", "i32", 4, 1, 1},
    {"hp", "i32", 8, 1, 1},
    {"mp", "i32", 12, 1, 1},
    {"stats.strength", "i32", 16, 1, 1},
    {"stats.vitality", "i32", 20, 1, 1},
    {"stats.magic", "i32", 24, 1, 1},
    {"stats.agility", "i32", 28, 1, 1},
    {"stats.luck", "i32", 32, 1, 1},
    {"is_recruitable", "u8", 38, 1, 1},
    {"is_boss", "u8", 44, 1, 1},
    {"turn_icons", "u8", 47, 1, 1},
    {"normal_attack_power", "i32", 56, 1, 1},
    {"exp", "i32", 72, 1, 1},
    {"macca", "i32", 76, 1, 1},
    {"ai", "i32", 84, 1, 1},
    {"critical_bonus", "u8", 102, 1, 1},
    {"item_drops.1.item_id", "i32", 104, 1, 1},
    {"item_drops.1.chance", "i32", 108, 1, 1},
    {"item_drops.1.event_flag", "i32", 112, 1, 1},
    {"item_drops.2.item_id", "i32", 116, 1, 1},
    {"item_drops.2.chance", "i32", 120, 1, 1},
    {"item_drops.2.event_flag", "i32", 124, 1, 1},
    {"item_drops.3.item_id", "i32", 128, 1, 1},
    {"item_drops.3.chance", "i32", 132, 1, 1},
    {"item_drops.3.event_flag", "i32", 136, 1, 1},
    {"skills", "i32", 140, 8, 1},
    {"auto_skills", "i32", 172, 4, 1},
    {"unique_skill", "i32", 188, 1, 1},
    {"affinities.physical", "i32", 192, 1, 1},
    {"affinities.fire", "i32", 196, 1, 1},
    {"affinities.ice", "i32", 200, 1, 1},
    {"affinities.electric", "i32", 204, 1, 1},
    {"affinities.force", "i32", 208, 1, 1},
    {"affinities.light", "i32", 212, 1, 1},
    {"affinities.dark", "i32", 216, 1, 1},
    {"affinities.almighty", "i32", 220, 1, 1},
    {"affinities.poison", "i32", 224, 1, 1},
    {"affinities.vertigo", "i32", 228, 1, 1},
    {"affinities.confusion", "i32", 232, 1, 1},
    {"affinities.charm", "i32", 236, 1, 1},
    {"affinities.sleep", "i32", 240, 1, 1},
    {"affinities.mute", "i32", 244, 1, 1},
    {"affinities.stray", "i32", 248, 1, 1},
    {"affinities.burn", "i32", 252, 1, 1},
    {"affinities.freeze", "i32", 256, 1, 1},
    {"affinities.shock", "i32", 260, 1, 1},
    {"affinities.laceration", "i32", 264, 1, 1},
    {"affinities.stone", "i32", 268, 1, 1},
    {"affinities.mirage", "i32", 272, 1, 1},
    {"affinities.mud", "i32", 276, 1, 1},
    {"affinities.darkness", "i32", 280, 1, 1},
    {"skill_potential.physical", "i32", 304, 1, 1},
    {"skill_potential.fire", "i32", 308, 1, 1},
    {"skill_potential.ice", "i32", 312, 1, 1},
    {"skill_potential.electric", "i32", 316, 1, 1},
    {"skill_potential.force", "i32", 320, 1, 1},
    {"skill_potential.light", "i32", 324, 1, 1},
    {"skill_potential.dark", "i32", 328, 1, 1},
    {"skill_potential.almighty", "i32", 332, 1, 1},
    {"skill_potential.ailment", "i32", 336, 1, 1},
    {"skill_potential.support", "i32", 340, 1, 1},
    {"skill_potential.recovery", "i32", 344, 1, 1},
}};

constexpr std::array<FieldSchema, 32> skill_fields{{
    {"action", "ascii", 0, 32, 1},
    {"id", "i32", 32, 1, 1},
    {"mp_cost", "u8", 40, 1, 1},
    {"skill_type", "u8", 42, 1, 1},
    {"icon", "u8", 60, 1, 1},
    {"target", "u8", 66, 1, 1},
    {"min_hits", "u8", 68, 1, 1},
    {"max_hits", "u8", 69, 1, 1},
    {"critical_rate", "u8", 70, 1, 1},
    {"power", "i32", 72, 1, 1},
    {"accuracy", "u8", 84, 1, 1},
    {"ailments.death", "u8", 85, 1, 1},
    {"ailments.poison", "u8", 86, 1, 1},
    {"ailments.stun", "u8", 87, 1, 1},
    {"ailments.confusion", "u8", 88, 1, 1},
    {"ailments.charm", "u8", 89, 1, 1},
    {"ailments.sleep", "u8", 90, 1, 1},
    {"ailments.mute", "u8", 91, 1, 1},
    {"ailments.stray", "u8", 92, 1, 1},
    {"ailments.stone", "u8", 93, 1, 1},
    {"ailments.mirage", "u8", 94, 1, 1},
    {"ailments.burn", "u8", 95, 1, 1},
    {"ailments.freeze", "u8", 96, 1, 1},
    {"ailments.shock", "u8", 97, 1, 1},
    {"ailments.laceration", "u8", 98, 1, 1},
    {"ailments.mud", "u8", 99, 1, 1},
    {"ailments.darkness", "u8", 100, 1, 1},
    {"ailment_chance", "u8", 104, 1, 1},
    {"recovery_value", "i32", 136, 1, 1},
    {"recovery_rate", "u8", 140, 1, 1},
    {"hp_drain_rate", "u8", 141, 1, 1},
    {"mp_drain_rate", "u8", 142, 1, 1},
}};

constexpr std::array<FieldSchema, 4> ui_fields{{
    {"face_id", "i32", 0, 1, 1},
    {"portrait", "ascii", 4, 32, 1},
    {"sort_id", "i32", 36, 1, 1},
    {"name_sort_id", "i32", 40, 1, 1},
}};

constexpr std::array<EnumSymbol, 6> god_parameter_types{{
    {"E_GODPARAMETER_TYPE::E_GODPARAMETER_TYPE_NONE", 0},
    {"E_GODPARAMETER_TYPE::E_GODPARAMETER_TYPE_HADOU", 1},
    {"E_GODPARAMETER_TYPE::E_GODPARAMETER_TYPE_HUKUIN", 2},
    {"E_GODPARAMETER_TYPE::E_GODPARAMETER_TYPE_KAKUSEI", 3},
    {"E_GODPARAMETER_TYPE::E_GODPARAMETER_TYPE_BANSYOU", 4},
    {"E_GODPARAMETER_TYPE::E_GODPARAMETER_TYPE_MAX", 5},
}};
constexpr std::array<FieldSchema, 10> god_parameter_fields{{
    {"id", "u16", 0, 1, 1},
    {"sort_id", "u16", 2, 1, 1},
    {"premise_god_skill", "u16", 4, 1, 1},
    {"type", "u8", 6, 1, 1, god_parameter_types},
    {"required_level", "u8", 7, 1, 1},
    {"premise_event_flag", "i32", 8, 1, 1},
    {"required_point", "u16", 12, 1, 1},
    {"enable_skill_off", "bool", 14, 1, 1},
    {"skill_id", "u8", 15, 1, 1},
    {"user_data", "i32", 16, 1, 1},
}};

constexpr std::array<FieldSchema, 2> extra_effect_fields{
    {{"effect", "u32", 0, 1, 1}, {"value", "i32", 4, 1, 1}}};

constexpr std::array<FieldSchema, 2> gauge_fields{{{"amount", "i32", 0, 1, 1}, {"random", "i32", 4, 1, 1}}};

constexpr std::array<FieldSchema, 1> single_value_fields{{{"value", "i32", 0, 1, 1}}};
constexpr std::array<FieldSchema, 6> reaction_fields{{
    {"none", "i32", 0, 1, 1},
    {"success", "i32", 4, 1, 1},
    {"ask_again", "i32", 8, 1, 1},
    {"end", "i32", 12, 1, 1},
    {"leave", "i32", 16, 1, 1},
    {"enemy_turn", "i32", 20, 1, 1},
}};
const std::array<TableSchema, 6> talk_tables{{{0, 4, "balance", single_value_fields},
                                              {3, 4, "macca", single_value_fields},
                                              {6, 24, "when_given", reaction_fields},
                                              {7, 24, "when_refused", reaction_fields},
                                              {8, 24, "when_missing", reaction_fields},
                                              {9, 24, "when_stopped", reaction_fields}}};
const std::array<TableSchema, 1> unite_tables{{{4, 12, "special_fusion", fusion_fields}}};
const std::array<TableSchema, 1> god_parameter_tables{{{0, 20, "god_parameters", god_parameter_fields}}};

constexpr std::array<FieldSchema, 10> enemy_level_fields{{
    {"recruitable.level", "i32", 0, 1, 1},
    {"recruitable.exp", "i32", 4, 1, 1},
    {"recruitable.macca", "i32", 8, 1, 1},
    {"recruitable.hp", "i32", 12, 1, 1},
    {"recruitable.stats", "i32", 16, 1, 1},
    {"other.level", "i32", 20, 1, 1},
    {"other.exp", "i32", 24, 1, 1},
    {"other.macca", "i32", 28, 1, 1},
    {"other.hp", "i32", 32, 1, 1},
    {"other.stats", "i32", 36, 1, 1},
}};

constexpr std::array<FieldSchema, 3> godborn_fields{{
    {"lowest_level", "i32", 0, 1, 1},
    {"highest_level", "i32", 4, 1, 1},
    {"item_drop_rate", "i32", 8, 1, 1},
}};
const std::array<TableSchema, 4> nkm_tables{{{0, 464, "base", nkm_base_fields},
                                             {1, 368, "enemy", nkm_enemy_fields},
                                             {3, 40, "enemy_levels", enemy_level_fields},
                                             {4, 12, "godborn", godborn_fields}}};

const std::array<TableSchema, 3> skill_tables{{{0, 196, "skills", skill_fields},
                                               {3, 8, "extra_effects", extra_effect_fields},
                                               {6, 196, "skills_801", skill_fields}}};
const std::array<TableSchema, 1> battle_calc_tables{{{0, 8, "magatsuhi_gauge", gauge_fields}}};
const std::array<TableSchema, 1> ui_tables{{{0, 44, "devils", ui_fields}}};

constexpr std::array<FieldSchema, 2> event_flag_fields{
    {{"name", "ascii", 0, 32, 1}, {"id", "u32", 32, 1, 1}}};
const std::array<TableSchema, 1> event_flag_tables{{{5, 36, "script", event_flag_fields}}};

constexpr std::array<EnumSymbol, 2> mission_major_types{{
    {"E_MISSION_MAJOR_TYPE::E_MISSION_MAJOR_MAIN", 0},
    {"E_MISSION_MAJOR_TYPE::E_MISSION_MAJOR_SUB", 1},
}};
constexpr std::array<EnumSymbol, 6> mission_types{{
    {"E_MISSION_TYPE::E_MISSION_TYPE_NONE", 0},
    {"E_MISSION_TYPE::E_MISSION_TYPE_HUNT", 1},
    {"E_MISSION_TYPE::E_MISSION_TYPE_DELIVERY", 2},
    {"E_MISSION_TYPE::E_MISSION_TYPE_NAKAMA", 3},
    {"E_MISSION_TYPE::E_MISSION_TYPE_TRAVEL", 4},
    {"E_MISSION_TYPE::E_MISSION_TYPE_RECORD", 5},
}};
constexpr std::array<EnumSymbol, 3> mission_repeat_types{{
    {"E_MISSION_REPEAT_TYPE::E_NONE", 0},
    {"E_MISSION_REPEAT_TYPE::E_DELIVERY", 1},
    {"E_MISSION_REPEAT_TYPE::E_TIME_ATTACK", 2},
}};
constexpr std::array<EnumSymbol, 12> mission_condition_types{{
    {"E_MISSION_COND_TYPE::E_MISSION_COND_NONE", 0},
    {"E_MISSION_COND_TYPE::E_MISSION_COND_HUNT", 1},
    {"E_MISSION_COND_TYPE::E_MISSION_COND_ITEM", 2},
    {"E_MISSION_COND_TYPE::E_MISSION_COND_FLAG", 3},
    {"E_MISSION_COND_TYPE::E_MISSION_COND_COUNT", 4},
    {"E_MISSION_COND_TYPE::E_MISSION_COND_NAKAMA", 5},
    {"E_MISSION_COND_TYPE::E_MISSION_COND_NAKAMA_LEVEL", 6},
    {"E_MISSION_COND_TYPE::E_MISSION_COND_NAKAMA_SKILL", 7},
    {"E_MISSION_COND_TYPE::E_MISSION_COND_PLAYER_SKILL", 8},
    {"E_MISSION_COND_TYPE::E_MISSION_COND_COUNT_ONLY", 9},
    {"E_MISSION_COND_TYPE::E_MISSION_COND_GROUP_HUNT", 10},
    {"E_MISSION_COND_TYPE::E_MISSION_COND_GOD", 11},
}};
constexpr std::array<EnumSymbol, 23> map_icon_types{{
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_NONE", 0},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_ENEMY", 1},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_MISSION", 2},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_ACTOR", 3},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_MAGATSUKA", 4},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_RYUKETSU", 5},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_GOD", 6},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_TREASURE", 7},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_DOOR", 8},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_DG_OBJ", 9},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_TIME_STOP", 10},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_TIME_MOVE", 11},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_MIMAN", 12},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_RELIC", 13},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_CHANGE_AREA", 14},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_CLIMB_POINT", 15},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_DEVIL_STATUE", 16},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_GARDEN_DEVIL", 17},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_ROTATE_SWITCH", 18},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_DOOR_SWITCH", 19},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_COASTER", 20},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_AOGAMI_DEBRIS", 21},
    {"E_MINIMAP_POI_TYPE::E_MINIMAP_POI_TYPE_LANDMARK", 22},
}};
constexpr std::array<FieldSchema, 111> mission_fields{{
    {"id", "u16", 0, 1, 1},
    {"sort_id", "u16", 2, 1, 1},
    {"options", "u8", 4, 1, 1},
    {"major_type", "u8", 5, 1, 1, mission_major_types},
    {"type", "u8", 6, 1, 1, mission_types},
    {"repeat_type", "u8", 7, 1, 1, mission_repeat_types},
    {"rewards.1.item_id", "u16", 8, 1, 1},
    {"rewards.1.count", "u16", 10, 1, 1},
    {"rewards.2.item_id", "u16", 12, 1, 1},
    {"rewards.2.count", "u16", 14, 1, 1},
    {"rewards.3.item_id", "u16", 16, 1, 1},
    {"rewards.3.count", "u16", 18, 1, 1},
    {"rewards.4.item_id", "u16", 20, 1, 1},
    {"rewards.4.count", "u16", 22, 1, 1},
    {"reward_macca", "i32", 24, 1, 1},
    {"reward_exp", "i32", 28, 1, 1},
    {"conditions.1.type", "u8", 32, 1, 1, mission_condition_types},
    {"conditions.1.id", "i32", 36, 1, 1},
    {"conditions.1.count", "i32", 40, 1, 1},
    {"conditions.1.event_flag", "i32", 44, 1, 1},
    {"conditions.2.type", "u8", 48, 1, 1, mission_condition_types},
    {"conditions.2.id", "i32", 52, 1, 1},
    {"conditions.2.count", "i32", 56, 1, 1},
    {"conditions.2.event_flag", "i32", 60, 1, 1},
    {"conditions.3.type", "u8", 64, 1, 1, mission_condition_types},
    {"conditions.3.id", "i32", 68, 1, 1},
    {"conditions.3.count", "i32", 72, 1, 1},
    {"conditions.3.event_flag", "i32", 76, 1, 1},
    {"conditions.4.type", "u8", 80, 1, 1, mission_condition_types},
    {"conditions.4.id", "i32", 84, 1, 1},
    {"conditions.4.count", "i32", 88, 1, 1},
    {"conditions.4.event_flag", "i32", 92, 1, 1},
    {"completion_flags", "i32", 96, 3, 1},
    {"cleared_flags", "i32", 108, 3, 1},
    {"conditions_flag", "i32", 120, 1, 1},
    {"entry_flag", "i32", 124, 1, 1},
    {"required_missions", "u16", 128, 3, 1},
    {"required_level", "u16", 134, 1, 1},
    {"required_flag", "i32", 136, 1, 1},
    {"required_flag_old_route", "i32", 140, 1, 1},
    {"required_flag_new_route", "i32", 144, 1, 1},
    {"time_limit", "i32", 148, 1, 1},
    {"time_limit_flag", "i32", 152, 1, 1},
    {"location_names", "i32", 156, 3, 1},
    {"map_icons.1.type", "u8", 168, 1, 1, map_icon_types},
    {"map_icons.1.map", "u16", 172, 1, 1},
    {"map_icons.1.area", "u16", 174, 1, 1},
    {"map_icons.1.data", "i32", 176, 1, 1},
    {"map_icons.2.type", "u8", 180, 1, 1, map_icon_types},
    {"map_icons.2.map", "u16", 184, 1, 1},
    {"map_icons.2.area", "u16", 186, 1, 1},
    {"map_icons.2.data", "i32", 188, 1, 1},
    {"map_icons.3.type", "u8", 192, 1, 1, map_icon_types},
    {"map_icons.3.map", "u16", 196, 1, 1},
    {"map_icons.3.area", "u16", 198, 1, 1},
    {"map_icons.3.data", "i32", 200, 1, 1},
    {"map_icons.4.type", "u8", 204, 1, 1, map_icon_types},
    {"map_icons.4.map", "u16", 208, 1, 1},
    {"map_icons.4.area", "u16", 210, 1, 1},
    {"map_icons.4.data", "i32", 212, 1, 1},
    {"map_icons.5.type", "u8", 216, 1, 1, map_icon_types},
    {"map_icons.5.map", "u16", 220, 1, 1},
    {"map_icons.5.area", "u16", 222, 1, 1},
    {"map_icons.5.data", "i32", 224, 1, 1},
    {"map_icons.6.type", "u8", 228, 1, 1, map_icon_types},
    {"map_icons.6.map", "u16", 232, 1, 1},
    {"map_icons.6.area", "u16", 234, 1, 1},
    {"map_icons.6.data", "i32", 236, 1, 1},
    {"map_icons.7.type", "u8", 240, 1, 1, map_icon_types},
    {"map_icons.7.map", "u16", 244, 1, 1},
    {"map_icons.7.area", "u16", 246, 1, 1},
    {"map_icons.7.data", "i32", 248, 1, 1},
    {"map_icons.8.type", "u8", 252, 1, 1, map_icon_types},
    {"map_icons.8.map", "u16", 256, 1, 1},
    {"map_icons.8.area", "u16", 258, 1, 1},
    {"map_icons.8.data", "i32", 260, 1, 1},
    {"map_icons.9.type", "u8", 264, 1, 1, map_icon_types},
    {"map_icons.9.map", "u16", 268, 1, 1},
    {"map_icons.9.area", "u16", 270, 1, 1},
    {"map_icons.9.data", "i32", 272, 1, 1},
    {"map_icons.10.type", "u8", 276, 1, 1, map_icon_types},
    {"map_icons.10.map", "u16", 280, 1, 1},
    {"map_icons.10.area", "u16", 282, 1, 1},
    {"map_icons.10.data", "i32", 284, 1, 1},
    {"map_icons.11.type", "u8", 288, 1, 1, map_icon_types},
    {"map_icons.11.map", "u16", 292, 1, 1},
    {"map_icons.11.area", "u16", 294, 1, 1},
    {"map_icons.11.data", "i32", 296, 1, 1},
    {"map_icons.12.type", "u8", 300, 1, 1, map_icon_types},
    {"map_icons.12.map", "u16", 304, 1, 1},
    {"map_icons.12.area", "u16", 306, 1, 1},
    {"map_icons.12.data", "i32", 308, 1, 1},
    {"map_icons.13.type", "u8", 312, 1, 1, map_icon_types},
    {"map_icons.13.map", "u16", 316, 1, 1},
    {"map_icons.13.area", "u16", 318, 1, 1},
    {"map_icons.13.data", "i32", 320, 1, 1},
    {"map_icons.14.type", "u8", 324, 1, 1, map_icon_types},
    {"map_icons.14.map", "u16", 328, 1, 1},
    {"map_icons.14.area", "u16", 330, 1, 1},
    {"map_icons.14.data", "i32", 332, 1, 1},
    {"map_icons.15.type", "u8", 336, 1, 1, map_icon_types},
    {"map_icons.15.map", "u16", 340, 1, 1},
    {"map_icons.15.area", "u16", 342, 1, 1},
    {"map_icons.15.data", "i32", 344, 1, 1},
    {"map_icons.16.type", "u8", 348, 1, 1, map_icon_types},
    {"map_icons.16.map", "u16", 352, 1, 1},
    {"map_icons.16.area", "u16", 354, 1, 1},
    {"map_icons.16.data", "i32", 356, 1, 1},
    {"report_map", "i32", 360, 1, 1},
    {"report_area", "i32", 364, 1, 1},
    {"recommended_level", "i32", 368, 1, 1},
}};
const std::array<TableSchema, 1> mission_tables{{{0, 372, "missions", mission_fields}}};
const std::array<AssetSchema, 9> assets{{
    {"/Game/Blueprints/Gamedata/BinTable/Unite/UniteTable.UniteTable", "unite", unite_tables},
    {"/Game/Blueprints/Gamedata/BinTable/Devil/NKMBaseTable.NKMBaseTable", "nkm_base", nkm_tables},
    {"/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillData.SkillData", "skill_data", skill_tables},
    {"/Game/Blueprints/Gamedata/BinTable/Battle/Calc/BattleCalcTable.BattleCalcTable", "battle_calc",
     battle_calc_tables},
    {"/Game/Blueprints/Gamedata/BinTable/Battle/Talk/Table/TalkBaseData.TalkBaseData", "talk_base",
     talk_tables},
    {"/Game/Blueprints/Gamedata/BinTable/UIGraphcis/DevilUIGraphicsTable.DevilUIGraphicsTable",
     "devil_ui_graphics", ui_tables},
    {"/Game/Blueprints/Gamedata/BinTable/GodParameter/Table/GodParameterDataTable.GodParameterDataTable",
     "god_parameter_data", god_parameter_tables},
    {"/Game/Blueprints/Gamedata/BinTable/Event/EventFlagTable.EventFlagTable", "event_flag",
     event_flag_tables},
    {"/Game/Blueprints/Gamedata/BinTable/Mission/MissionTable.MissionTable", "mission", mission_tables},
}};

template <class List, class Name> std::vector<std::string> names_of(const List& list, Name name) {
    std::vector<std::string> out;
    for (const auto& item : list)
        out.emplace_back(item.*name);
    return out;
}
core::Result<core::FieldType> primitive(std::string_view name) {
    core::FieldType result;
    if (name == "u8" || name == "bytes") {
        result.kind = core::ScalarKind::UnsignedInt;
        result.size = 1;
    } else if (name == "i8") {
        result.kind = core::ScalarKind::SignedInt;
        result.size = 1;
    } else if (name == "u16") {
        result.kind = core::ScalarKind::UnsignedInt;
        result.size = 2;
    } else if (name == "i16") {
        result.kind = core::ScalarKind::SignedInt;
        result.size = 2;
    } else if (name == "u32") {
        result.kind = core::ScalarKind::UnsignedInt;
        result.size = 4;
    } else if (name == "i32") {
        result.kind = core::ScalarKind::SignedInt;
        result.size = 4;
    } else if (name == "f32") {
        result.kind = core::ScalarKind::Float;
        result.size = 4;
    } else
        return core::make_error(ErrorCode::TypeMismatch, "Unknown TBCR raw codec: " + std::string(name));
    return result;
}
core::Result<core::FieldType> named_type(const FieldSchema& field) {
    if (field.type == "bool") {
        core::FieldType result;
        result.kind = core::ScalarKind::Bool;
        result.size = 1;
        return result;
    }
    auto result = primitive(field.type);
    if (!result || field.symbols.empty())
        return result;
    result->enum_signed = result->kind == core::ScalarKind::SignedInt;
    result->kind = core::ScalarKind::Enum;
    result->enum_numeric_allowed = true;
    result->enum_type = field.symbols[0].name.substr(0, field.symbols[0].name.find("::"));
    for (const auto& symbol : field.symbols)
        result->enum_entries.push_back({std::string(symbol.name), symbol.value});
    return result;
}
}

std::string no_asset(std::string_view selector) {
    return "asset is a path such as /Game/Folder/Name.Name or a known name" +
           core::known_names(selector, names_of(assets, &AssetSchema::alias)) + ", not \"" +
           std::string(selector) + "\"";
}
std::string no_table(const AssetSchema* asset, std::string_view name) {
    return (asset ? std::string(asset->alias) : "this asset") + " has no table called \"" +
           std::string(name) + "\"" +
           (asset ? core::known_names(name, names_of(asset->tables, &TableSchema::alias)) : "") +
           "; the others go by their number";
}
const AssetSchema* asset(std::string_view selector) noexcept {
    for (const auto& item : assets)
        if (selector == item.alias || core::PathEqual{}(selector, item.path))
            return &item;
    return nullptr;
}
std::string canonical_asset(std::string_view selector) {
    const auto* item = asset(selector);
    return std::string(item ? item->path : selector);
}
const TableSchema* table(const AssetSchema& schema, std::string_view alias) noexcept {
    for (const auto& item : schema.tables)
        if (item.alias == alias)
            return &item;
    return nullptr;
}
const TableSchema* table(const AssetSchema& schema, std::uint32_t index) noexcept {
    for (const auto& item : schema.tables)
        if (item.index == index)
            return &item;
    return nullptr;
}

core::Result<Write> encode_raw(std::uint32_t offset, std::string_view type,
                               std::span<const core::Value> values) {
    auto descriptor = primitive(type);
    if (!descriptor)
        return descriptor.error();
    if (values.empty() || (type != "bytes" && values.size() != 1))
        return core::make_error(ErrorCode::InvalidArgument, "TBCR raw codec has invalid value count");
    if (values.size() > UINT32_MAX / descriptor->size)
        return core::make_error(ErrorCode::LimitExceeded, "TBCR encoded write exceeds record offset range");
    Write output{{}, offset, std::string(type), {}};
    output.bytes.reserve(values.size() * descriptor->size);
    for (const auto& value : values) {
        auto encoded = core::encode_value(value, descriptor.value());
        if (!encoded)
            return encoded.error();
        output.bytes.insert(output.bytes.end(), encoded->bytes.begin(), encoded->bytes.end());
    }
    return output;
}
core::Result<Write> encode_named(const TableSchema& schema, std::string_view property,
                                 std::span<const core::Value> values) {
    const auto field = std::find_if(schema.fields.begin(), schema.fields.end(),
                                    [&](const FieldSchema& item) { return item.property == property; });
    if (field == schema.fields.end())
        return core::make_error(
            ErrorCode::PathNotFound,
            std::string(schema.alias) + " has no " + std::string(property) +
                core::known_names(property, names_of(schema.fields, &FieldSchema::property)));
    Write output{std::string(property), field->offset, std::string(field->type), {}};
    if (field->type == "ascii") {
        if (values.size() != 1 || values[0].kind() != core::ValueKind::String)
            return core::make_error(ErrorCode::TypeMismatch, "TBCR text field takes one string");
        const auto& text = values[0].as_string();

        if (text.size() >= field->count)
            return core::make_error(ErrorCode::OutOfRange, "TBCR text does not fit its field");
        if (!std::all_of(text.begin(), text.end(), [](char c) { return c >= 0x20 && c < 0x7F; }))
            return core::make_error(ErrorCode::InvalidArgument, "TBCR text field takes printable ASCII");
        output.bytes.assign(text.begin(), text.end());
        output.bytes.resize(field->count, 0);
    } else {
        if (values.size() < field->min_count || values.size() > field->count)
            return core::make_error(ErrorCode::InvalidArgument, "TBCR named field has invalid value count");
        auto descriptor = named_type(*field);
        if (!descriptor)
            return descriptor.error();
        for (const auto& value : values) {
            auto encoded = core::encode_value(value, descriptor.value());
            if (!encoded)
                return encoded.error();
            output.bytes.insert(output.bytes.end(), encoded->bytes.begin(), encoded->bytes.end());
        }

        output.bytes.resize(static_cast<std::size_t>(field->count) * descriptor->size, 0);
    }
    if (output.offset > schema.stride || output.bytes.size() > schema.stride - output.offset)
        return core::make_error(ErrorCode::OutOfRange, "TBCR schema field exceeds record stride");
    return output;
}

core::Result<std::vector<std::uint8_t>> assemble_record(std::uint32_t stride, std::span<const Write> writes,
                                                        std::span<const std::uint8_t> base) {
    if (!stride || writes.empty())
        return core::make_error(ErrorCode::InvalidArgument, "TBCR record requires nonzero stride and writes");
    if (!base.empty() && base.size() != stride)
        return core::make_error(ErrorCode::InvalidArgument, "TBCR base record size differs from stride");
    std::vector<std::pair<std::uint32_t, std::uint32_t>> ranges;
    ranges.reserve(writes.size());
    for (const auto& write : writes) {
        if (write.bytes.empty())
            return core::make_error(ErrorCode::InvalidArgument, "TBCR write is empty");
        if (write.offset > stride || write.bytes.size() > stride - write.offset)
            return core::make_error(ErrorCode::OutOfRange, "TBCR write exceeds record stride");
        ranges.emplace_back(write.offset, write.offset + static_cast<std::uint32_t>(write.bytes.size()));
    }
    std::sort(ranges.begin(), ranges.end());
    std::uint32_t previous_end = 0;
    bool gap = false;
    for (const auto& range : ranges) {
        if (range.first < previous_end)
            return core::make_error(ErrorCode::InvalidArgument, "TBCR writes overlap");
        if (range.first != previous_end)
            gap = true;
        previous_end = range.second;
    }
    if (base.empty() && (gap || previous_end != stride))
        return core::make_error(ErrorCode::InvalidArgument, "TBCR append leaves uninitialized record bytes");
    std::vector<std::uint8_t> output(stride);
    if (!base.empty())
        std::copy(base.begin(), base.end(), output.begin());
    for (const auto& write : writes)
        std::copy(write.bytes.begin(), write.bytes.end(), output.begin() + write.offset);
    return output;
}
}
