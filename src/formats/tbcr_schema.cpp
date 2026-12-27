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

constexpr std::array<FieldSchema, 125> nkm_base_fields{{
    {"id", "i32", 0, 1, 1},
    {"name_id", "i32", 4, 1, 1},
    {"race", "u8", 8, 1, 1},
    {"attack_styles.weapon", "u8", 9, 1, 1},
    {"attack_styles.physical", "u8", 10, 1, 1},
    {"attack_styles.needle", "u8", 11, 1, 1},
    {"attack_styles.bite", "u8", 12, 1, 1},
    {"attack_styles.claw", "u8", 13, 1, 1},
    {"attack_styles.magic", "u8", 14, 1, 1},
    {"alignment_light_dark", "u8", 15, 1, 1},
    {"alignment_law_chaos", "u8", 16, 1, 1},
    {"guest", "u8", 17, 1, 1},
    {"guest_level", "u8", 18, 1, 1},
    {"level", "i32", 20, 1, 1},
    {"is_recruitable", "u8", 24, 1, 1},
    {"normal_attack_target", "u8", 25, 1, 1},
    {"normal_attack_min_hits", "u8", 26, 1, 1},
    {"normal_attack_max_hits", "u8", 27, 1, 1},
    {"normal_attack_element", "u8", 28, 1, 1},
    {"normal_attack_accuracy", "u8", 29, 1, 1},
    {"normal_attack_ailment", "u8", 30, 1, 1},
    {"normal_attack_add_hit_rate", "u8", 31, 1, 1},
    {"normal_attack_power", "i32", 32, 1, 1},
    {"stun_hp", "i32", 36, 1, 1},
    {"wait_recovery", "i32", 40, 1, 1},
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
    {"special_fusion_only", "u8", 106, 1, 1},
    {"no_fusion_accident", "u8", 107, 1, 1},
    {"talk_type", "u8", 108, 1, 1},
    {"replacement_talk_type", "u8", 109, 1, 1},
    {"non_talk_type", "u8", 110, 1, 1},
    {"norito_voice", "u8", 111, 1, 1},
    {"voice_type", "u8", 112, 1, 1},
    {"bad_voice", "u8", 113, 1, 1},
    {"critical_bonus", "u8", 114, 1, 1},
    {"no_compendium_summon", "u8", 115, 1, 1},
    {"fusion_event_flag", "i32", 116, 1, 1},
    {"compendium_price_rate", "i32", 120, 1, 1},
    {"skill_slots", "i32", 124, 1, 1},
    {"auto_skill_slots", "i32", 128, 1, 1},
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
    {"affinities.reserved", "i32", 372, 5, 5},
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
    {"skill_potential.ailment_recovery", "i32", 436, 1, 1},
    {"no_dismiss_event_flag", "i32", 440, 1, 1},
    {"dismiss_event_flag", "i32", 444, 1, 1},
    {"location_label.old_route_1", "i32", 448, 1, 1},
    {"location_label.old_route_2", "i32", 452, 1, 1},
    {"location_label.new_route_1", "i32", 456, 1, 1},
    {"location_label.new_route_2", "i32", 460, 1, 1},
}};

constexpr std::array<FieldSchema, 90> nkm_enemy_fields{{
    {"id", "i32", 0, 1, 1},
    {"level", "i32", 4, 1, 1},
    {"hp", "i32", 8, 1, 1},
    {"mp", "i32", 12, 1, 1},
    {"stats.strength", "i32", 16, 1, 1},
    {"stats.vitality", "i32", 20, 1, 1},
    {"stats.magic", "i32", 24, 1, 1},
    {"stats.agility", "i32", 28, 1, 1},
    {"stats.luck", "i32", 32, 1, 1},
    {"analysis_display", "u8", 36, 1, 1},
    {"never_begs", "u8", 37, 1, 1},
    {"is_recruitable", "u8", 38, 1, 1},
    {"never_spares", "u8", 39, 1, 1},
    {"talks_to_its_kind", "u8", 41, 1, 1},
    {"is_boss", "u8", 44, 1, 1},
    {"random_affinities", "u8", 46, 1, 1},
    {"turn_icons", "u8", 47, 1, 1},
    {"action_count", "u8", 48, 1, 1},
    {"normal_attack_target", "u8", 49, 1, 1},
    {"normal_attack_min_hits", "u8", 50, 1, 1},
    {"normal_attack_max_hits", "u8", 51, 1, 1},
    {"normal_attack_element", "u8", 52, 1, 1},
    {"normal_attack_accuracy", "u8", 53, 1, 1},
    {"normal_attack_ailment", "u8", 54, 1, 1},
    {"normal_attack_add_hit_rate", "u8", 55, 1, 1},
    {"normal_attack_power", "i32", 56, 1, 1},
    {"stun_hp", "i32", 60, 1, 1},
    {"magatsuhi_skill", "i32", 64, 1, 1},
    {"earlier_form_demon_id", "i32", 68, 1, 1},
    {"exp", "i32", 72, 1, 1},
    {"macca", "i32", 76, 1, 1},
    {"reichi", "i32", 80, 1, 1},
    {"ai", "i32", 84, 1, 1},
    {"model_id", "i32", 88, 1, 1},
    {"analysis_demon_id", "i32", 92, 1, 1},
    {"acquaintance_demon_id", "i32", 96, 1, 1},
    {"worship_heal_rate", "u8", 100, 1, 1},
    {"blackmail_rate", "u8", 101, 1, 1},
    {"critical_bonus", "u8", 102, 1, 1},
    {"instant_death_rate", "u8", 103, 1, 1},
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
    {"affinities.reserved", "i32", 284, 5, 5},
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
    {"skill_potential.ailment_recovery", "i32", 348, 1, 1},
    {"map_size", "u8", 352, 1, 1},
    {"quiz_demons", "i32", 356, 3, 3},
}};

constexpr std::array<FieldSchema, 79> skill_fields{{
    {"action", "ascii", 0, 32, 1},
    {"id", "i32", 32, 1, 1},
    {"mp_cost", "u8", 40, 1, 1},
    {"skill_type", "u8", 42, 1, 1},
    {"hit_stamp", "u8", 43, 1, 1},
    {"elements", "u8", 44, 4, 1, {}, 32},
    {"name_sort_id", "i32", 48, 1, 1},
    {"list_sort_id", "i32", 52, 1, 1},
    {"unique_type", "i32", 56, 1, 1},
    {"icon", "u8", 60, 1, 1},
    {"potentials", "u8", 61, 2, 1, {}, 13},
    {"potential_effects", "u8", 63, 3, 1},
    {"target", "u8", 66, 1, 1},
    {"use_scene", "u8", 67, 1, 1},
    {"min_hits", "u8", 68, 1, 1},
    {"max_hits", "u8", 69, 1, 1},
    {"critical_rate", "u8", 70, 1, 1},
    {"nahobino_motion", "u8", 71, 1, 1},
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
    {"hp_up_rate", "u8", 101, 1, 1},
    {"pierce", "u8", 102, 1, 1},
    {"ailment_chance", "u8", 104, 1, 1},
    {"cures", "u8", 105, 1, 1},
    {"buff_turns", "u8", 107, 1, 1},
    {"buffs.magic_attack", "i32", 108, 1, 1},
    {"buffs.physical_attack", "i32", 112, 1, 1},
    {"buffs.defense", "i32", 116, 1, 1},
    {"buffs.accuracy_evasion", "i32", 120, 1, 1},
    {"barrier.turns", "u8", 128, 1, 1},
    {"barrier.physical", "u8", 129, 1, 1},
    {"barrier.fire", "u8", 130, 1, 1},
    {"barrier.ice", "u8", 131, 1, 1},
    {"barrier.electric", "u8", 132, 1, 1},
    {"barrier.force", "u8", 133, 1, 1},
    {"barrier.dark", "u8", 134, 1, 1},
    {"barrier.light", "u8", 135, 1, 1},
    {"recovery_value", "i32", 136, 1, 1},
    {"recovery_rate", "u8", 140, 1, 1},
    {"hp_drain_rate", "u8", 141, 1, 1},
    {"mp_drain_rate", "u8", 142, 1, 1},
    {"defeat_effect", "u8", 143, 1, 1},
    {"rank", "u8", 144, 1, 1},
    {"inheritable", "u8", 145, 1, 1},
    {"learnable", "u8", 146, 1, 1},
    {"magatsuhi", "u8", 147, 1, 1},
    {"magatsuhi_races", "i32", 148, 2, 1},
    {"master_cost", "i32", 156, 1, 1},
    {"follow_up_skill", "i32", 160, 1, 1},
    {"extra_effects", "u8", 168, 4, 1},
    {"overwrites.1.condition", "u8", 172, 1, 1},
    {"overwrites.1.sub_condition", "u8", 173, 1, 1},
    {"overwrites.1.formula", "u8", 174, 1, 1},
    {"overwrites.1.value", "i32", 176, 1, 1},
    {"overwrites.2.condition", "u8", 180, 1, 1},
    {"overwrites.2.sub_condition", "u8", 181, 1, 1},
    {"overwrites.2.formula", "u8", 182, 1, 1},
    {"overwrites.2.value", "i32", 184, 1, 1},
    {"unskippable", "u8", 188, 1, 1},
    {"hide_name", "u8", 189, 1, 1},
    {"usable_sealed", "u8", 190, 1, 1},
    {"usable_confused", "u8", 191, 1, 1},
    {"item_scene", "u8", 192, 1, 1},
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

constexpr std::array<FieldSchema, 55> passive_fields{{
    {"action", "ascii", 0, 32, 1},
    {"id", "i32", 32, 1, 1},
    {"name_sort_id", "i32", 36, 1, 1},
    {"list_sort_id", "i32", 40, 1, 1},
    {"unique_type", "i32", 44, 1, 1},
    {"max_hp_rate", "u8", 48, 1, 1},
    {"max_mp_rate", "u8", 49, 1, 1},
    {"counter_chance", "u8", 50, 1, 1},
    {"ally_counter_chance", "u8", 51, 1, 1},
    {"stats.strength", "u8", 52, 1, 1},
    {"stats.vitality", "u8", 53, 1, 1},
    {"stats.magic", "u8", 54, 1, 1},
    {"stats.agility", "u8", 55, 1, 1},
    {"stats.luck", "u8", 56, 1, 1},
    {"counter_rate", "u8", 57, 1, 1},
    {"ailment_rate", "u8", 58, 1, 1},
    {"exp_rate", "u8", 59, 1, 1},
    {"critical_rate", "u8", 60, 1, 1},
    {"pierce", "u8", 61, 1, 1},
    {"victory_recovery", "u8", 62, 1, 1},
    {"endure", "u8", 63, 1, 1},
    {"skill_type", "u8", 64, 1, 1},
    {"element", "u8", 65, 1, 1},
    {"element_effect", "u8", 66, 1, 1},
    {"ailments.death", "u8", 67, 1, 1},
    {"ailments.poison", "u8", 68, 1, 1},
    {"ailments.stun", "u8", 69, 1, 1},
    {"ailments.confusion", "u8", 70, 1, 1},
    {"ailments.charm", "u8", 71, 1, 1},
    {"ailments.sleep", "u8", 72, 1, 1},
    {"ailments.mute", "u8", 73, 1, 1},
    {"ailments.stray", "u8", 74, 1, 1},
    {"ailments.stone", "u8", 75, 1, 1},
    {"ailments.mirage", "u8", 76, 1, 1},
    {"ailments.burn", "u8", 77, 1, 1},
    {"ailments.freeze", "u8", 78, 1, 1},
    {"ailments.shock", "u8", 79, 1, 1},
    {"ailments.laceration", "u8", 80, 1, 1},
    {"ailments.mud", "u8", 81, 1, 1},
    {"resists.physical", "u8", 82, 1, 1},
    {"resists.fire", "u8", 83, 1, 1},
    {"resists.ice", "u8", 84, 1, 1},
    {"resists.electric", "u8", 85, 1, 1},
    {"resists.force", "u8", 86, 1, 1},
    {"resists.dark", "u8", 87, 1, 1},
    {"resists.light", "u8", 88, 1, 1},
    {"rank", "u8", 89, 1, 1},
    {"inheritable", "u8", 90, 1, 1},
    {"learnable", "u8", 91, 1, 1},
    {"skill_source", "i32", 92, 1, 1},
    {"is_innate", "i32", 96, 1, 1},
    {"extra_effects.1.effect", "u8", 100, 1, 1},
    {"extra_effects.1.value", "u16", 102, 1, 1},
    {"extra_effects.2.effect", "u8", 104, 1, 1},
    {"extra_effects.2.value", "u16", 106, 1, 1},
}};

constexpr std::array<FieldSchema, 19> potential_bonus_fields{{
    {"minus_9", "i32", 4, 1, 1},
    {"minus_8", "i32", 12, 1, 1},
    {"minus_7", "i32", 20, 1, 1},
    {"minus_6", "i32", 28, 1, 1},
    {"minus_5", "i32", 36, 1, 1},
    {"minus_4", "i32", 44, 1, 1},
    {"minus_3", "i32", 52, 1, 1},
    {"minus_2", "i32", 60, 1, 1},
    {"minus_1", "i32", 68, 1, 1},
    {"zero", "i32", 76, 1, 1},
    {"plus_1", "i32", 84, 1, 1},
    {"plus_2", "i32", 92, 1, 1},
    {"plus_3", "i32", 100, 1, 1},
    {"plus_4", "i32", 108, 1, 1},
    {"plus_5", "i32", 116, 1, 1},
    {"plus_6", "i32", 124, 1, 1},
    {"plus_7", "i32", 132, 1, 1},
    {"plus_8", "i32", 140, 1, 1},
    {"plus_9", "i32", 148, 1, 1},
}};

const std::array<TableSchema, 5> skill_tables{{{0, 196, "skills", skill_fields},
                                               {1, 108, "passives", passive_fields},
                                               {2, 152, "potential_bonuses", potential_bonus_fields},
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

constexpr std::array<FieldSchema, 10> skill_message_fields{{
    {"id", "i32", 0, 1, 1},
    {"message_id", "i32", 4, 1, 1},
    {"second_message_id", "i32", 8, 1, 1},
    {"seconds", "f32", 12, 1, 1},
    {"moment", "u8", 16, 1, 1},
    {"shows_user", "u8", 17, 1, 1},
    {"shows_target", "u8", 18, 1, 1},
    {"other_message_condition", "u8", 19, 1, 1},
    {"other_message_id", "i32", 20, 1, 1},
    {"sound", "u8", 24, 1, 1},
}};
const std::array<TableSchema, 2> skill_info_tables{{{0, 28, "messages", skill_message_fields},
                                                    {1, 28, "innate_messages", skill_message_fields}}};

constexpr std::array<FieldSchema, 48> encounter_pack_fields{{
    {"map_id", "u16", 0, 1, 1},
    {"place", "u16", 2, 1, 1},
    {"shown_demon_id", "u16", 4, 1, 1},
    {"next_battle_chance", "u8", 6, 1, 1},
    {"options", "u8", 7, 1, 1},
    {"start_event_flag", "i32", 8, 1, 1},
    {"end_event_flag", "i32", 12, 1, 1},
    {"mitama_places.saki", "u16", 16, 1, 1},
    {"mitama_places.kushi", "u16", 18, 1, 1},
    {"mitama_places.ara", "u16", 20, 1, 1},
    {"mitama_places.nigi", "u16", 22, 1, 1},
    {"mitama_extra_chance", "u16", 24, 1, 1},
    {"mitama_chance", "u16", 26, 1, 1},
    {"mitama_shares.saki", "u16", 28, 1, 1},
    {"mitama_shares.kushi", "u16", 30, 1, 1},
    {"mitama_shares.ara", "u16", 32, 1, 1},
    {"mitama_shares.nigi", "u16", 34, 1, 1},
    {"magatsuhi_chance", "i32", 36, 1, 1},
    {"battles.1.id", "u16", 40, 1, 1},
    {"battles.1.share", "u16", 42, 1, 1},
    {"battles.2.id", "u16", 44, 1, 1},
    {"battles.2.share", "u16", 46, 1, 1},
    {"battles.3.id", "u16", 48, 1, 1},
    {"battles.3.share", "u16", 50, 1, 1},
    {"battles.4.id", "u16", 52, 1, 1},
    {"battles.4.share", "u16", 54, 1, 1},
    {"battles.5.id", "u16", 56, 1, 1},
    {"battles.5.share", "u16", 58, 1, 1},
    {"battles.6.id", "u16", 60, 1, 1},
    {"battles.6.share", "u16", 62, 1, 1},
    {"battles.7.id", "u16", 64, 1, 1},
    {"battles.7.share", "u16", 66, 1, 1},
    {"battles.8.id", "u16", 68, 1, 1},
    {"battles.8.share", "u16", 70, 1, 1},
    {"battles.9.id", "u16", 72, 1, 1},
    {"battles.9.share", "u16", 74, 1, 1},
    {"battles.10.id", "u16", 76, 1, 1},
    {"battles.10.share", "u16", 78, 1, 1},
    {"battles.11.id", "u16", 80, 1, 1},
    {"battles.11.share", "u16", 82, 1, 1},
    {"battles.12.id", "u16", 84, 1, 1},
    {"battles.12.share", "u16", 86, 1, 1},
    {"battles.13.id", "u16", 88, 1, 1},
    {"battles.13.share", "u16", 90, 1, 1},
    {"battles.14.id", "u16", 92, 1, 1},
    {"battles.14.share", "u16", 94, 1, 1},
    {"battles.15.id", "u16", 96, 1, 1},
    {"battles.15.share", "u16", 98, 1, 1},
}};
constexpr std::array<FieldSchema, 9> encounter_battle_fields{{
    {"surprise", "u8", 0, 1, 1},
    {"music", "u8", 1, 1, 1},
    {"override_music", "u8", 2, 1, 1},
    {"enemy_not_auto_uplifting", "u8", 3, 1, 1},
    {"enemies", "u16", 4, 8, 1},
    {"next_battles.1.chance", "u16", 20, 1, 1},
    {"next_battles.1.id", "u16", 22, 1, 1},
    {"next_battles.2.chance", "u16", 24, 1, 1},
    {"next_battles.2.id", "u16", 26, 1, 1},
}};
const std::array<TableSchema, 2> encounter_tables{{{0, 100, "packs", encounter_pack_fields},
                                                   {1, 28, "battles", encounter_battle_fields}}};

constexpr std::array<FieldSchema, 33> event_battle_fields{{
    {"sub_level", "ascii", 0, 32, 1},
    {"id", "u8", 32, 1, 1},
    {"next_battle_id", "u8", 33, 1, 1},
    {"end_enemy_hp_rate", "u8", 34, 1, 1},
    {"type", "u8", 35, 1, 1},
    {"battlefield_id", "u16", 36, 1, 1},
    {"no_dead_effect", "u8", 38, 1, 1},
    {"keep_models", "u8", 39, 1, 1},
    {"enemy_hp_rate", "u8", 40, 1, 1},
    {"skip_result", "u8", 41, 1, 1},
    {"no_escape", "u8", 42, 1, 1},
    {"enemy_not_auto_uplifting", "u8", 43, 1, 1},
    {"music", "u8", 46, 1, 1},
    {"override_music", "u8", 47, 1, 1},
    {"first_turn", "i32", 48, 1, 1},
    {"formation", "i32", 52, 1, 1},
    {"shown_demon_id", "u16", 56, 1, 1},
    {"ends_with_leader", "u16", 58, 1, 1},
    {"win_conditions.1.condition", "u8", 60, 1, 1},
    {"win_conditions.1.value", "u8", 61, 1, 1},
    {"win_conditions.1.type", "u8", 62, 1, 1},
    {"win_conditions.2.condition", "u8", 64, 1, 1},
    {"win_conditions.2.value", "u8", 65, 1, 1},
    {"win_conditions.2.type", "u8", 66, 1, 1},
    {"win_conditions.3.condition", "u8", 68, 1, 1},
    {"win_conditions.3.value", "u8", 69, 1, 1},
    {"win_conditions.3.type", "u8", 70, 1, 1},
    {"enemies", "u16", 72, 8, 1},
    {"after_event_id", "i32", 88, 1, 1},
    {"demon_haunt_type", "u8", 92, 1, 1},
    {"is_virtual_trainer", "u8", 93, 1, 1},
    {"virtual_trainer_exp_rate", "u8", 94, 1, 1},
    {"virtual_trainer_macca_rate", "u8", 95, 1, 1},
}};
const std::array<TableSchema, 1> event_encounter_tables{{{0, 96, "battles", event_battle_fields}}};

constexpr std::array<FieldSchema, 4> shop_item_fields{{
    {"item_id", "u16", 0, 1, 1},
    {"shop_list_id", "i8", 2, 1, 1},
    {"start_event_flags", "i32", 4, 2, 1},
    {"end_event_flag", "i32", 12, 1, 1},
}};
constexpr std::array<FieldSchema, 34> miman_reward_fields{{
    {"miman_count", "i32", 0, 1, 1},
    {"text_id", "i32", 4, 1, 1},
    {"items.1.item_id", "u16", 8, 1, 1},
    {"items.1.count", "u16", 10, 1, 1},
    {"items.2.item_id", "u16", 12, 1, 1},
    {"items.2.count", "u16", 14, 1, 1},
    {"items.3.item_id", "u16", 16, 1, 1},
    {"items.3.count", "u16", 18, 1, 1},
    {"items.4.item_id", "u16", 20, 1, 1},
    {"items.4.count", "u16", 22, 1, 1},
    {"items.5.item_id", "u16", 24, 1, 1},
    {"items.5.count", "u16", 26, 1, 1},
    {"items.6.item_id", "u16", 28, 1, 1},
    {"items.6.count", "u16", 30, 1, 1},
    {"items.7.item_id", "u16", 32, 1, 1},
    {"items.7.count", "u16", 34, 1, 1},
    {"items.8.item_id", "u16", 36, 1, 1},
    {"items.8.count", "u16", 38, 1, 1},
    {"items.9.item_id", "u16", 40, 1, 1},
    {"items.9.count", "u16", 42, 1, 1},
    {"items.10.item_id", "u16", 44, 1, 1},
    {"items.10.count", "u16", 46, 1, 1},
    {"items.11.item_id", "u16", 48, 1, 1},
    {"items.11.count", "u16", 50, 1, 1},
    {"items.12.item_id", "u16", 52, 1, 1},
    {"items.12.count", "u16", 54, 1, 1},
    {"items.13.item_id", "u16", 56, 1, 1},
    {"items.13.count", "u16", 58, 1, 1},
    {"items.14.item_id", "u16", 60, 1, 1},
    {"items.14.count", "u16", 62, 1, 1},
    {"items.15.item_id", "u16", 64, 1, 1},
    {"items.15.count", "u16", 66, 1, 1},
    {"items.16.item_id", "u16", 68, 1, 1},
    {"items.16.count", "u16", 70, 1, 1},
}};
const std::array<TableSchema, 2> shop_tables{{{0, 16, "items", shop_item_fields},
                                              {1, 72, "miman_rewards", miman_reward_fields}}};

constexpr std::array<FieldSchema, 51> usable_item_fields{{
    {"action", "ascii", 0, 16, 1},
    {"id", "i32", 16, 1, 1},
    {"skill_id", "i32", 20, 1, 1},
    {"sort_id", "i32", 24, 1, 1},
    {"name_sort_id", "i32", 28, 1, 1},
    {"hp_recovery", "i32", 32, 1, 1},
    {"mp_recovery", "i32", 36, 1, 1},
    {"hp_recovery_rate", "u8", 40, 1, 1},
    {"mp_recovery_rate", "u8", 41, 1, 1},
    {"cures", "u8", 42, 1, 1},
    {"targets_all", "u8", 43, 1, 1},
    {"kind", "u8", 44, 1, 1},
    {"icon", "u8", 45, 1, 1},
    {"use_scene", "u8", 46, 1, 1},
    {"is_infinite", "u8", 47, 1, 1},
    {"max_hp", "u8", 48, 1, 1},
    {"max_mp", "u8", 49, 1, 1},
    {"stats.strength", "u8", 50, 1, 1},
    {"stats.vitality", "u8", 51, 1, 1},
    {"stats.magic", "u8", 52, 1, 1},
    {"stats.agility", "u8", 53, 1, 1},
    {"stats.luck", "u8", 54, 1, 1},
    {"not_buyable", "u8", 55, 1, 1},
    {"not_sellable", "u8", 56, 1, 1},
    {"demon_use_type", "u8", 57, 1, 1},
    {"max_count", "u8", 58, 1, 1},
    {"exp_rate", "u8", 59, 1, 1},
    {"moon_time", "u8", 60, 1, 1},
    {"nahobino_motion", "u8", 61, 1, 1},
    {"usable_by", "u8", 62, 1, 1},
    {"skill_potential.physical", "u8", 63, 1, 1},
    {"skill_potential.fire", "u8", 64, 1, 1},
    {"skill_potential.ice", "u8", 65, 1, 1},
    {"skill_potential.electric", "u8", 66, 1, 1},
    {"skill_potential.force", "u8", 67, 1, 1},
    {"skill_potential.light", "u8", 68, 1, 1},
    {"skill_potential.dark", "u8", 69, 1, 1},
    {"skill_potential.almighty", "u8", 70, 1, 1},
    {"skill_potential.ailment", "u8", 71, 1, 1},
    {"skill_potential.support", "u8", 72, 1, 1},
    {"skill_potential.recovery", "u8", 73, 1, 1},
    {"skill_potential.ailment_recovery", "u8", 74, 1, 1},
    {"glory", "u8", 75, 1, 1},
    {"use_condition", "u8", 76, 1, 1},
    {"shop_list_id", "i8", 77, 1, 1},
    {"battle_sort_type", "u8", 78, 1, 1},
    {"valid_turns", "i32", 80, 1, 1},
    {"valid_time", "i32", 84, 1, 1},
    {"skill_source", "i32", 88, 1, 1},
    {"buying_price", "i32", 92, 1, 1},
    {"selling_price", "i32", 96, 1, 1},
}};
constexpr std::array<FieldSchema, 18> skill_item_fields{{
    {"id", "i32", 0, 1, 1},
    {"skill_id", "i32", 4, 1, 1},
    {"sort_id", "i32", 8, 1, 1},
    {"name_sort_id", "i32", 12, 1, 1},
    {"kind", "u8", 16, 1, 1},
    {"max_count", "u8", 17, 1, 1},
    {"needed_items.1.item_id", "i32", 20, 1, 1},
    {"needed_items.1.count", "i32", 24, 1, 1},
    {"needed_items.2.item_id", "i32", 28, 1, 1},
    {"needed_items.2.count", "i32", 32, 1, 1},
    {"needed_items.3.item_id", "i32", 36, 1, 1},
    {"needed_items.3.count", "i32", 40, 1, 1},
    {"needed_items.4.item_id", "i32", 44, 1, 1},
    {"needed_items.4.count", "i32", 48, 1, 1},
    {"needed_items.5.item_id", "i32", 52, 1, 1},
    {"needed_items.5.count", "i32", 56, 1, 1},
    {"buying_price", "i32", 60, 1, 1},
    {"selling_price", "i32", 64, 1, 1},
}};
constexpr std::array<FieldSchema, 6> essence_fields{{
    {"id", "i32", 0, 1, 1},
    {"demon_id", "i32", 4, 1, 1},
    {"sort_id", "i32", 8, 1, 1},
    {"name_sort_id", "i32", 12, 1, 1},
    {"buying_price", "i32", 16, 1, 1},
    {"shop_list_id", "i8", 20, 1, 1},
}};
constexpr std::array<FieldSchema, 6> key_item_fields{{
    {"id", "i32", 0, 1, 1},
    {"kind", "u8", 4, 1, 1},
    {"max_count", "u8", 5, 1, 1},
    {"magatsuhi_race", "u8", 6, 1, 1},
    {"sort_id", "i32", 8, 1, 1},
    {"name_sort_id", "i32", 12, 1, 1},
}};
const std::array<TableSchema, 4> item_tables{{{0, 100, "usable", usable_item_fields},
                                              {1, 68, "skill_items", skill_item_fields},
                                              {2, 24, "essences", essence_fields},
                                              {3, 16, "key_items", key_item_fields}}};

constexpr std::array<FieldSchema, 15> battle_scene_fields{{
    {"sub_level", "ascii", 0, 32, 1},
    {"event_battle_id", "i32", 32, 1, 1},
    {"type", "u8", 36, 1, 1},
    {"end_type", "u8", 37, 1, 1},
    {"moment", "u8", 38, 1, 1},
    {"sub_level_id", "u8", 39, 1, 1},
    {"next_event_battle_id", "i32", 44, 1, 1},
    {"conditions.1.type", "u8", 48, 1, 1},
    {"conditions.1.value", "i32", 52, 1, 1},
    {"conditions.2.type", "u8", 56, 1, 1},
    {"conditions.2.value", "i32", 60, 1, 1},
    {"conditions.3.type", "u8", 64, 1, 1},
    {"conditions.3.value", "i32", 68, 1, 1},
    {"conditions.4.type", "u8", 72, 1, 1},
    {"conditions.4.value", "i32", 76, 1, 1},
}};
const std::array<TableSchema, 1> battle_event_tables{{{0, 80, "scenes", battle_scene_fields}}};

constexpr std::array<FieldSchema, 8> abscess_fields{{
    {"start_event_flag", "i32", 0, 1, 1},
    {"end_event_flag", "i32", 4, 1, 1},
    {"after_event_flag", "i32", 8, 1, 1},
    {"battle_id", "u16", 12, 1, 1},
    {"event_battle_id", "u16", 14, 1, 1},
    {"radius", "u16", 16, 1, 1},
    {"type", "u16", 18, 1, 1},
    {"miracles", "u8", 20, 12, 1},
}};
const std::array<TableSchema, 1> abscess_tables{{{0, 32, "abscesses", abscess_fields}}};

constexpr std::array<FieldSchema, 2> boss_rule_fields{{
    {"demon_id", "i32", 0, 1, 1},
    {"rules", "i32", 4, 8, 1},
}};
const std::array<TableSchema, 1> boss_flag_tables{{{0, 36, "bosses", boss_rule_fields}}};

constexpr std::array<FieldSchema, 28> hidden_place_fields{{
    {"map_id", "u16", 0, 1, 1},
    {"place", "u16", 2, 1, 1},
    {"kind", "i32", 4, 1, 1},
    {"start_event_flag", "i32", 8, 1, 1},
    {"end_event_flag", "i32", 12, 1, 1},
    {"navigators", "u16", 16, 4, 1},
    {"item_chance", "i16", 24, 1, 1},
    {"pack_place", "i16", 26, 1, 1},
    {"battle_event_flag", "i32", 28, 1, 1},
    {"next_battle_chance", "u8", 32, 1, 1},
    {"options", "u8", 33, 1, 1},
    {"next_battle_pack_place", "i16", 34, 1, 1},
    {"finds.1.count", "u16", 38, 1, 1},
    {"finds.1.random_count", "u16", 40, 1, 1},
    {"finds.1.share", "u16", 42, 1, 1},
    {"finds.1.event_flag", "i32", 44, 1, 1},
    {"finds.2.count", "u16", 50, 1, 1},
    {"finds.2.random_count", "u16", 52, 1, 1},
    {"finds.2.share", "u16", 54, 1, 1},
    {"finds.2.event_flag", "i32", 56, 1, 1},
    {"finds.3.count", "u16", 62, 1, 1},
    {"finds.3.random_count", "u16", 64, 1, 1},
    {"finds.3.share", "u16", 66, 1, 1},
    {"finds.3.event_flag", "i32", 68, 1, 1},
    {"finds.4.count", "u16", 74, 1, 1},
    {"finds.4.random_count", "u16", 76, 1, 1},
    {"finds.4.share", "u16", 78, 1, 1},
    {"finds.4.event_flag", "i32", 80, 1, 1},
}};
constexpr std::array<FieldSchema, 4> navigator_fields{{
    {"demon_id", "u16", 0, 1, 1},
    {"item_chance_bonus", "i16", 2, 1, 1},
    {"kind", "i32", 4, 1, 1},
    {"event_flag", "i32", 8, 1, 1},
}};
const std::array<TableSchema, 2> navigator_tables{{{0, 84, "hidden_places", hidden_place_fields},
                                                   {1, 12, "navigators", navigator_fields}}};

constexpr std::array<EnumSymbol, 7> camera_map_types{{
    {"E_CAMERA_MAP_TYPE::E_DEFAULT", 0},
    {"E_CAMERA_MAP_TYPE::E_DAATH", 1},
    {"E_CAMERA_MAP_TYPE::E_DUNGEON", 2},
    {"E_CAMERA_MAP_TYPE::E_TOKYO", 3},
    {"E_CAMERA_MAP_TYPE::E_SP_AREA1", 4},
    {"E_CAMERA_MAP_TYPE::E_SP_AREA2", 5},
    {"E_CAMERA_MAP_TYPE::E_SP_AREA3", 6},
}};
constexpr std::array<EnumSymbol, 2> camera_player_types{{
    {"E_CAMERA_PLAYER_TYPE::E_NAHOBINO", 0},
    {"E_CAMERA_PLAYER_TYPE::E_SYONEN", 1},
}};
constexpr std::array<FieldSchema, 13> camera_map_preset_fields{{
    {"map_type", "u8", 0, 1, 1, camera_map_types},
    {"height", "i32", 4, 1, 1},
    {"radius", "i32", 8, 1, 1},
    {"trace_speed", "i32", 12, 1, 1},
    {"narrow.distance", "i32", 16, 1, 1},
    {"narrow.fov", "i32", 20, 1, 1},
    {"narrow.root_height", "i32", 24, 1, 1},
    {"standard.distance", "i32", 28, 1, 1},
    {"standard.fov", "i32", 32, 1, 1},
    {"standard.root_height", "i32", 36, 1, 1},
    {"wide.distance", "i32", 40, 1, 1},
    {"wide.fov", "i32", 44, 1, 1},
    {"wide.root_height", "i32", 48, 1, 1},
}};
constexpr std::array<FieldSchema, 3> camera_player_preset_fields{{
    {"player_type", "u8", 0, 1, 1, camera_player_types},
    {"min_pitch", "i32", 4, 1, 1},
    {"max_pitch", "i32", 8, 1, 1},
}};
constexpr std::array<FieldSchema, 3> camera_map_fields{{
    {"map_id", "i32", 0, 1, 1},
    {"map_type", "u8", 4, 1, 1, camera_map_types},
    {"player_type", "u8", 5, 1, 1, camera_player_types},
}};
const std::array<TableSchema, 3> camera_tables{{{0, 52, "map_presets", camera_map_preset_fields},
                                                {1, 12, "player_presets", camera_player_preset_fields},
                                                {2, 8, "maps", camera_map_fields}}};

const std::array<AssetSchema, 19> assets{{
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
    {"/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillInfoData.SkillInfoData", "skill_info_data",
     skill_info_tables},
    {"/Game/Blueprints/Gamedata/BinTable/Map/EncountData.EncountData", "encount_data", encounter_tables},
    {"/Game/Blueprints/Gamedata/BinTable/Map/EventEncountData.EventEncountData", "event_encount_data",
     event_encounter_tables},
    {"/Game/Blueprints/Gamedata/BinTable/Facility/Table/ShopTable.ShopTable", "shop", shop_tables},
    {"/Game/Blueprints/Gamedata/BinTable/Item/ItemTable.ItemTable", "item", item_tables},
    {"/Game/Blueprints/Gamedata/BinTable/Battle/Event/BattleEventTable.BattleEventTable", "battle_event",
     battle_event_tables},
    {"/Game/Blueprints/Gamedata/BinTable/Map/D_BaseTable.D_BaseTable", "d_base", abscess_tables},
    {"/Game/Blueprints/Gamedata/BinTable/Battle/Boss/BossFlag.BossFlag", "boss_flag", boss_flag_tables},
    {"/Game/Blueprints/Gamedata/BinTable/Map/NaviDevilData.NaviDevilData", "navi_devil_data",
     navigator_tables},
    {"/Game/Blueprints/Gamedata/BinTable/Map/CameraSettingsTable.CameraSettingsTable", "camera_settings",
     camera_tables},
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
    core::EnumNames names{std::string(field.symbols[0].name.substr(0, field.symbols[0].name.find("::"))), {}};
    for (const auto& symbol : field.symbols)
        names.entries.push_back({std::string(symbol.name), symbol.value});
    result->enumeration = std::move(names);
    return result;
}
core::Result<const FieldSchema*> field_of(const TableSchema& schema, std::string_view property) {
    const auto field = std::ranges::find(schema.fields, property, &FieldSchema::property);
    if (field != schema.fields.end())
        return &*field;
    return core::make_error(ErrorCode::PathNotFound,
                            std::string(schema.alias) + " has no " + std::string(property) +
                                core::known_names(property, names_of(schema.fields, &FieldSchema::property)));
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
std::span<const AssetSchema> named_assets() noexcept {
    return assets;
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
    const auto found = field_of(schema, property);
    if (!found)
        return found.error();
    const auto* field = found.value();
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
        if (values.size() > field->count ||
            (field->min_count == field->count && values.size() != field->count))
            return core::make_error(
                ErrorCode::InvalidArgument,
                "this takes " + std::string(field->min_count == field->count ? "" : "up to ") +
                    std::to_string(field->count) + (field->count == 1 ? " value" : " values") + ", not " +
                    std::to_string(values.size()));
        auto descriptor = named_type(*field);
        if (!descriptor)
            return descriptor.error();
        for (const auto& value : values) {
            auto encoded = core::encode_value(value, descriptor.value());
            if (!encoded)
                return encoded.error();
            output.bytes.insert(output.bytes.end(), encoded->bytes.begin(), encoded->bytes.end());
        }

        for (auto element = values.size(); element < field->count; ++element) {
            output.bytes.push_back(field->none);
            output.bytes.resize((element + 1) * descriptor->size, 0);
        }
    }
    if (output.offset > schema.stride || output.bytes.size() > schema.stride - output.offset)
        return core::make_error(ErrorCode::OutOfRange, "TBCR schema field exceeds record stride");
    return output;
}

core::Result<json::Value> decode_named(const TableSchema& schema, std::string_view property,
                                       std::span<const std::uint8_t> record) {
    const auto found = field_of(schema, property);
    if (!found)
        return found.error();
    const auto& field = *found.value();
    if (record.size() != schema.stride)
        return core::make_error(ErrorCode::InvalidArgument, "TBCR record size differs from stride");
    const auto bytes = record.subspan(field.offset);
    if (field.type == "ascii") {
        const auto text = bytes.first(field.count);
        return json::Value(std::string(text.begin(), std::ranges::find(text, std::uint8_t{0})));
    }
    const auto type = named_type(field);
    if (!type)
        return type.error();
    const std::size_t size = type->size;
    json::Value::Array values;
    for (std::size_t i = 0; i < field.count; ++i) {
        const auto element = bytes.subspan(i * size, size);
        const auto value = core::decode_value(element, type.value());
        if (!value)
            return value.error();
        switch (value->kind()) {
        case core::ValueKind::Boolean:
            values.emplace_back(value->as_bool());
            break;
        case core::ValueKind::SignedInteger:
            values.emplace_back(json::Number{std::to_string(value->as_signed())});
            break;
        case core::ValueKind::UnsignedInteger:
            values.emplace_back(json::Number{std::to_string(value->as_unsigned())});
            break;
        case core::ValueKind::Float:
            values.emplace_back(json::Number{json::real(static_cast<float>(value->as_float()))});
            break;
        default:
            const auto& symbol = value->as_enum().symbol;
            const auto colon = symbol.rfind("::");
            values.emplace_back(colon == symbol.npos ? symbol : symbol.substr(colon + 2));
        }
    }
    if (field.count == 1)
        return std::move(values.front());
    if (field.min_count != field.count)
        for (auto last = bytes.subspan((values.size() - 1) * size, size);
             last[0] == field.none &&
             std::ranges::all_of(last.subspan(1), [](auto byte) { return !byte; });) {
            values.pop_back();
            if (values.empty())
                break;
            last = bytes.subspan((values.size() - 1) * size, size);
        }
    return json::Value(std::move(values));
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
        return core::make_error(ErrorCode::InvalidArgument,
                                "a new record needs every byte: say with from which record it starts as a copy "
                                "of, or write them all");
    std::vector<std::uint8_t> output(stride);
    if (!base.empty())
        std::copy(base.begin(), base.end(), output.begin());
    for (const auto& write : writes)
        std::copy(write.bytes.begin(), write.bytes.end(), output.begin() + write.offset);
    return output;
}
}
