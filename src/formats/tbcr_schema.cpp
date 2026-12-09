#include "formats/tbcr_schema.hpp"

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
constexpr std::array<FieldSchema, 54> nkm_enemy_fields{{
    {"id", "i32", 0, 1, 1},
    {"level", "i32", 4, 1, 1},
    {"hp", "i32", 8, 1, 1},
    {"mp", "i32", 12, 1, 1},
    {"stats.strength", "i32", 16, 1, 1},
    {"stats.vitality", "i32", 20, 1, 1},
    {"stats.magic", "i32", 24, 1, 1},
    {"stats.agility", "i32", 28, 1, 1},
    {"stats.luck", "i32", 32, 1, 1},
    {"exp", "i32", 72, 1, 1},
    {"macca", "i32", 76, 1, 1},
    {"item_drops.1.item_id", "i32", 104, 1, 1},
    {"item_drops.1.chance", "i32", 108, 1, 1},
    {"item_drops.2.item_id", "i32", 116, 1, 1},
    {"item_drops.2.chance", "i32", 120, 1, 1},
    {"item_drops.3.item_id", "i32", 128, 1, 1},
    {"item_drops.3.chance", "i32", 132, 1, 1},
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
const std::array<TableSchema, 1> unite_tables{{{4, 12, "special_fusion", fusion_fields}}};
const std::array<TableSchema, 2> nkm_tables{{{0, 464, "base", nkm_base_fields}, {1, 368, "enemy", nkm_enemy_fields}}};

const std::array<TableSchema, 2> skill_tables{{{0, 196, "skills", skill_fields}, {6, 196, "skills_801", skill_fields}}};
const std::array<TableSchema, 1> ui_tables{{{0, 44, "devils", ui_fields}}};
const std::array<AssetSchema, 4> assets{{
    {"/Game/Blueprints/Gamedata/BinTable/Unite/UniteTable.UniteTable", "unite", unite_tables},
    {"/Game/Blueprints/Gamedata/BinTable/Devil/NKMBaseTable.NKMBaseTable", "nkm_base", nkm_tables},
    {"/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillData.SkillData", "skill_data", skill_tables},
    {"/Game/Blueprints/Gamedata/BinTable/UIGraphcis/DevilUIGraphicsTable.DevilUIGraphicsTable", "devil_ui_graphics",
     ui_tables},
}};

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
}

const AssetSchema* asset(std::string_view selector) noexcept {
    for (const auto& item : assets)
        if (selector == item.path || selector == item.alias)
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
core::Result<Write> raw_bytes(std::uint32_t offset, std::span<const std::uint8_t> bytes) {
    if (bytes.empty())
        return core::make_error(ErrorCode::InvalidArgument, "TBCR byte write is empty");
    if (bytes.size() > UINT32_MAX)
        return core::make_error(ErrorCode::LimitExceeded, "TBCR byte write exceeds record offset range");
    return Write{{}, offset, "bytes", {bytes.begin(), bytes.end()}};
}
core::Result<Write> encode_named(const TableSchema& schema, std::string_view property,
                                 std::span<const core::Value> values) {
    const auto field = std::find_if(schema.fields.begin(), schema.fields.end(),
                                    [&](const FieldSchema& item) { return item.property == property; });
    if (field == schema.fields.end())
        return core::make_error(ErrorCode::PathNotFound, "Unknown TBCR field: " + std::string(property));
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
        auto descriptor = primitive(field->type);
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
