#include "host/definitions.hpp"
#include "core/path_identity.hpp"
#include "core/table_patch.hpp"
#include "formats/tbcr_schema.hpp"
#include "formats/description.hpp"
#include "host/event_script.hpp"
#include "host/values.hpp"
#include "unreal/property_text.hpp"
#include <algorithm>
#include <array>
#include <charconv>
#include <limits>
#include <map>
#include <set>
#include <stdexcept>
#include <utility>

namespace infinifusion::host::definitions {
namespace {
using namespace description;
namespace ids = formats::ids;
using J = json::Value;
using core::ErrorCode;

constexpr std::array<Service, 15> all_services{{
    {"infinifusion.setting"},
    {"unreal.object"},
    {"unreal.data_table"},
    {"unreal.console_variable"},
    {"unreal.material"},
    {"unreal.widget"},
    {"smtvv.script_message"},
    {"smtvv.tbcr"},
    {"smtvv.unit"},
    {"smtvv.unit_cap"},
    {"smtvv.event_flag", "smtvv.tbcr"},
    {"smtvv.event_script", "unreal.data_table", "smtvv.script_message"},
    {"smtvv.mission_data", "smtvv.tbcr", "smtvv.script_message"},
    {"smtvv.skill_data", "smtvv.tbcr", "smtvv.script_message"},
    {"smtvv.devil_data", "smtvv.tbcr", "smtvv.script_message", "unreal.data_table", "unreal.object"},
}};

std::optional<Set::Symbol> label(const J& value, std::optional<uint64_t>& prefer) {
    if (!value.object() || !value.find("$id"))
        return {};
    for (const auto& [member, ignored] : *value.object())
        if (member != "$id" && member != "prefer")
            throw Refused("unknown field " + in_quotes(member) + " in $id; it takes $id and prefer");
    Set::Symbol out{text_of(*value.find("$id"), "$id")};
    if (const auto* wanted = value.find("prefer")) {
        const auto n = integer(*wanted, "prefer");
        if (n < 0)
            throw Refused("prefer must be a whole number");
        prefer = static_cast<uint64_t>(n);
    }
    return out;
}
std::string described(const Set::Symbol& s) {
    return "{$id " + s.name + "}";
}

std::string filled(std::string text, std::string_view mark, std::string_view with) {
    for (auto at = text.find(mark); at != text.npos; at = text.find(mark, at + with.size()))
        text.replace(at, mark.size(), with);
    return text;
}

struct RewardWords {
    std::string_view language, item, macca, none, next;
};
constexpr std::array<RewardWords, 13> reward_words{{
    {"ja", "{item} × {count}", "{count}マッカ", "なし", "、"},
    {"en", "{item} x{count}", "{count} Macca", "None", ", "},
    {"de", "{item} x{count}", "{count} Macca", "Nichts", ", "},
    {"es", "{item} x{count}", "{count} macca", "Ninguna", ", "},
    {"fr", "{item} x{count}", "{count} macca", "Aucune", ", "},
    {"it", "{item} x{count}", "{count} Macca", "Nessuna", ", "},
    {"ko", "{item} ｘ {count}", "{count}마카", "없음", ", "},
    {"pl", "{item} x {count}", "{count} szt. makki", "Brak", ", "},
    {"pt", "{item} x{count}", "{count} Macca", "Nenhuma", ", "},
    {"ru", "{item} ({count})", "{count} макки", "Отсутствует", ", "},
    {"tr", "{count} {item}", "{count} Makka", "Yok", ", "},
    {"zh-Hans", "{item} × {count}", "{count}魔货", "无", "、"},
    {"zh-Hant", "{item}x{count}", "{count}魔貨", "無", "、"},
}};

struct DemonTable {
    enum class Row {
        Place,
        Number,
        Field,
        FieldShared,
        Figure,
    };
    std::string_view path, field;
    Row row;
    unsigned digits{};
    std::string_view name() const { return path.substr(path.rfind('/') + 1); }
};
constexpr std::array<DemonTable, 18> demon_tables{{
    {"Common/AssetTable/DevilAssetTable", "DevilID", DemonTable::Row::Place, 3},
    {"Map/Garden/Tables/GardenDevilUniqueMsgTable", "", DemonTable::Row::Place, 4},
    {"Camp/Status/PartyStatusCameraOffsetTable", "DevilId", DemonTable::Row::Number},
    {"Camp/Status/TalkCameraOffsetTable", "DevilId", DemonTable::Row::Number},
    {"Battle/FrameWork/Talk/Blueprints/TalkQuizCameraTable", "DevilId", DemonTable::Row::Number},
    {"Gamedata/BinTable/Event/EventUnitePosition", "", DemonTable::Row::Number},
    {"Gamedata/BinTable/UIGraphcis/DevilUIGraphicsLocalizedNameSortIdTable", "SortId",
     DemonTable::Row::Number},
    {"Map/Garden/Tables/GardenDevilParamTable", "DevilID", DemonTable::Row::Field},
    {"Map/Garden/Tables/Garden_DevilCollisionTable", "m_DevilID", DemonTable::Row::Field},
    {"Map/Garden/Tables/Garden_DevilTalkAreaSizeTable", "m_DevilID", DemonTable::Row::Field},
    {"Map/Garden/Tables/GardenTalkHeightOverrideTable", "m_DevilID", DemonTable::Row::Field},
    {"Map/Garden/Tables/GardenSitHeightAdjustTable", "DevilID", DemonTable::Row::Field},
    {"Map/Garden/Tables/Garden_FCCollisionAdjustDevilTable", "DevilID", DemonTable::Row::Field},
    {"Map/Garden/Tables/GardenFCCollisionAdjustLLTable", "m_DevilID", DemonTable::Row::Field},
    {"Map/Encount/Mover/ParamTable/MapSymbolParamTable", "DevilId", DemonTable::Row::Field},
    {"Map/Garden/Tables/GardenDevilReplacementIDTable", "m_DevilID", DemonTable::Row::FieldShared},
    {"Camp/Status/StatusCameraSetUpTable", "DevilID", DemonTable::Row::Figure},
    {"Camp/Status/StatusBattleCameraSetUpTable", "DevilId", DemonTable::Row::Figure},
}};

std::string site_text(const ids::Space& space) {
    if (space.name == "mission_id")
        return "smtvv.mission_data";
    if (space.name == "event_flag")
        return "smtvv.event_flag";
    if (space.name == "skill_id")
        return "smtvv.skill_data";
    if (space.name == "demon_id")
        return "smtvv.devil_data";
    const auto& site = space.tables.front().defined_by;
    const std::string asset(site.asset.substr(site.asset.rfind('.') + 1));
    switch (site.kind) {
    case ids::Site::Kind::TableRow:
        return "a row name of " + asset;
    case ids::Site::Kind::TbcrRecord:
        return "entry of " + asset + " table " + std::to_string(site.table);
    default:
        return "field " + std::string(site.field) + " of a record appended to " + asset + " table " +
               std::to_string(site.table);
    }
}
const ids::Space* site_space(const ids::Site& site) {
    const auto defined = ids::defined_at(site);
    return defined ? defined.space : ids::referenced_at(site);
}
}

std::span<const Service> services() noexcept {
    return all_services;
}

struct Parser {
    Set& set;
    std::size_t definition{};
    struct Use {
        std::string name;
        const ids::Space* space{};
        std::string where;
        std::size_t definition{};
    };
    std::vector<Use> uses;
    std::set<std::pair<std::string, std::string>> contributions;
    std::set<std::string> append_ids;
    std::map<std::string, bool> rows_removed;

    void declare(const Set::Symbol& s, const ids::Defined& at, std::optional<uint64_t> prefer,
                 const std::string& where) {
        const auto* space = at.space;
        if (prefer && (*prefer < space->minimum || *prefer > space->maximum))
            throw Refused(where + ": prefer " + std::to_string(*prefer) + " is outside the valid " +
                          std::string(space->name) + " range " + std::to_string(space->minimum) + ".." +
                          std::to_string(space->maximum));
        for (auto& declaration : set.declarations_)
            if (declaration.name == s.name) {
                if (declaration.space != space)
                    throw Refused(where + ": $id " + in_quotes(s.name) + " creates a " + std::string(space->name) +
                                  " here but a " + std::string(declaration.space->name) + " at " +
                                  declaration.where);
                if (declaration.table != at.table)
                    throw Refused(where + ": $id " + in_quotes(s.name) + " creates another kind of " +
                                  std::string(space->name) + " at " + declaration.where);
                if (prefer && declaration.prefer && *prefer != *declaration.prefer)
                    throw Refused(where + ": $id " + in_quotes(s.name) + " prefers " + std::to_string(*prefer) +
                                  " here but " + std::to_string(*declaration.prefer) + " at " + declaration.where);
                if (prefer)
                    declaration.prefer = prefer;
                return;
            }
        set.declarations_.push_back({set.mod_, s.name, space, at.table, prefer, where});
        set.declared_in_.push_back(definition);
    }
    void use(const Set::Symbol& s, const ids::Space* space, const std::string& where, bool prefer) {
        if (prefer)
            throw Refused(where + ": prefer belongs where the entry is created");
        uses.push_back({s.name, space, where, definition});
    }
    void claim(const ids::Space* space, uint64_t value, const std::string& where) {
        if (space && ids::is_claim(*space, value))
            set.claims_.push_back({set.mod_, space, value, where});
    }

    void rows(const J& description, bool table, const std::string& needs = {},
              const std::optional<Set::Numbered>& numbered = {}, const ids::Space* holds = {},
              core::TablePatchProvider::Missing missing = {}, bool if_new = false) {
        const std::string_view service = table ? "unreal.data_table" : "smtvv.script_message";
        const Fields fields(description, service,
                            table ? std::initializer_list<std::string_view>{"asset", "row_struct", "row",
                                                                            "from", "set", "expect", "remove",
                                                                            "before", "after"}
                                  : std::initializer_list<std::string_view>{"asset", "label", "from", "set",
                                                                            "expect", "remove"});
        const auto path = [&](std::string_view key) {
            auto out = values::asset_path(fields.text(key));
            if (!core::TablePatchProvider::valid_asset(out))
                throw Refused(std::string(key) + " must be a path such as /Game/Folder/Name, not " +
                              in_quotes(fields.text(key)));
            return out;
        };
        const auto object = path("asset");
        const auto guard = table && fields.find("row_struct") ? path("row_struct") : std::string{};
        const std::string key = table ? "row" : "label";
        const auto entry_name = [&](const std::string& field, std::string name) {
            if (!core::TablePatchProvider::valid_row(name))
                throw Refused(field + " " + in_quotes(name) + " is not a name the game can hold: a " + key +
                              " is not None and has no . / \\ : \" ' [ or ]");
            return name;
        };
        const auto* named = fields.find(key);
        if (!named)
            throw Refused(key + " is required");
        std::optional<uint64_t> prefer;
        auto row_label = label(*named, prefer);
        const auto row_name = row_label ? described(*row_label) : entry_name(key, text_of(*named, key));
        const auto where = key + " " + (row_label ? row_name : in_quotes(row_name));

        std::string operation = "upsert", source;
        if (const auto remove = fields.flag("remove")) {
            if (!*remove)
                throw Refused(where + ": remove takes only true; leave it out to keep the " + key);
            for (const auto* field : {"from", "set", "before", "after"})
                if (fields.find(field))
                    throw Refused(where + ": a removed " + key + " takes no " + field);
            operation = "remove";
        } else if (const auto* from = fields.find("from")) {
            if (!table || !from->object())
                source = core::TablePatchProvider::copy(entry_name("from", fields.text("from")), {}, missing,
                                                        if_new);
            else
                within(where + ": from", [&] {
                    const Fields given(*from, "from", {"where"});
                    const auto* asked = given.find("where");
                    if (!asked || !asked->object() || asked->object()->empty())
                        throw Refused(
                            "it is a row's name, or where with what the row holds: field names and values");
                    std::map<std::string, std::string> held;
                    for (const auto& [field, input] : *asked->object())
                        held[field] = within("where." + field, [&] { return values::property_text(input); });
                    source = core::TablePatchProvider::copy({}, held, missing, if_new);
                    return 0;
                });
        } else if (numbered && numbered->copy)
            source = "line:" + std::to_string(*numbered->copy);
        const bool removed = operation == "remove";
        if (const auto [seen, first] = rows_removed.try_emplace(
                core::name_key(std::string(service) + ' ' + object + ' ' + row_name), removed);
            !first && seen->second != removed)
            throw Refused(where + ": this mod both sets and removes it");
        const ids::Site row_site{ids::Site::Kind::TableRow, object, 0, {}};
        ids::Defined declared;
        if (row_label) {
            declared = ids::defined_at(row_site);
            if (declared && operation == "remove")
                throw Refused(where + ": a " + key + " created with $id cannot be removed");
            if (declared)
                declare(*row_label, declared, prefer, where);
            else
                use(*row_label, ids::referenced_at(row_site), where, prefer.has_value());
        } else if (uint64_t number{}; table && operation != "remove" && decimal(row_name, number))
            claim(ids::defined_at(row_site).space, number, where);
        const auto add = [&](std::string property, std::string text, std::string part) {
            Set::Change change;
            change.definition = definition;
            change.where = where;
            change.part = std::move(part);
            change.locator = {table ? "unreal.data_table" : "smtvv.script_message", object,
                              row_label ? std::string{} : row_name, guard};
            change.row_label = row_label;
            change.numbered = numbered;
            change.property = std::move(property);
            change.value = core::Value::string(std::move(text));
            set.changes_.push_back(std::move(change));
        };
        add("Operation", operation, {});
        if (!source.empty())
            add("From", source, "from");
        if (fields.find("before") && fields.find("after"))
            throw Refused(where + ": give before or after, not both");
        for (const std::string side : {"before", "after"})
            if (fields.find(side)) {
                const auto neighbour = entry_name(side, fields.text(side));
                if (core::name_key(neighbour) == core::name_key(row_name))
                    throw Refused(where + ": " + side + " names the row itself");
                add("Place", side + ":" + neighbour, side);
            }
        if (numbered && numbered->first)
            add("Place", std::string(numbered->mark), {});
        if (!needs.empty())
            add("Needs", needs, {});

        if (declared)
            for (const auto& free : declared.table->free_entry)
                add("ExpectedFields." + std::string(free.field),
                    values::property_text(*json::parse(free.json).value), {});

        const auto field_values = [&](const std::string& name, const std::string& property, auto&& text) {
            const auto* given = fields.find(name);
            if (!given)
                return;
            if (!given->object())
                throw Refused(where + ": " + name + " must be an object of field names and values");
            std::map<std::string, std::string> names;
            for (const auto& [field, input] : *given->object()) {
                const auto part = where + ": " + name + "." + field;
                if (field.empty() || field.find_first_of(".[]") != field.npos)
                    throw Refused(part + ": " + name + " takes the row's own field names, without . or []");
                if (const auto [seen, first] =
                        names.try_emplace(core::TablePatchProvider::field_key(field), field);
                    !first)
                    throw Refused(part + (seen->second == field
                                              ? " appears twice"
                                              : " is the same field as " + in_quotes(seen->second)));
                std::optional<uint64_t> prefer;
                if (auto s = label(input, prefer)) {
                    if (!table || name != "set")
                        throw Refused(part + ": $id is not supported here");
                    use(*s, holds, part, prefer.has_value());
                    add(property + field, "0", name + "." + field);
                    set.changes_.back().value_label = std::move(s);
                } else
                    add(property + field, within(part, [&] { return text(input); }), name + "." + field);
            }
        };
        if (declared && fields.find("expect"))
            throw Refused(where + ": a " + key + " created with $id is new; it has no values to expect");
        field_values("expect", "ExpectedFields.", [](const J& input) { return values::property_text(input); });
        field_values("set", "Fields.", [](const J& input) { return values::field_text(input); });
    }

    void script(const J& description) {
        for (const auto& part : event_script::parts(description, set.mod_)) {
            const auto first = set.changes_.size();
            within(part.command, [&] {
                rows(part.description, part.row, part.needs, {}, ids::space("mission_id"));
                return 0;
            });
            for (auto i = first; i < set.changes_.size(); ++i)
                set.changes_[i].part = part.command;
        }
    }

    void flag(const J& description) {
        const Fields fields(description, "smtvv.event_flag", {"name"});
        Set::Change change;
        change.definition = definition;
        change.drift = core::DriftPolicy::PersistentOverlay;
        change.kind = Set::Change::Kind::TbcrAppend;
        change.table.asset = "event_flag";
        change.table.alias = "script";
        change.append_id = fields.text("name");
        change.where = "flag " + in_quotes(change.append_id);
        if (change.append_id.size() > 31 || !core::TablePatchProvider::valid_row(change.append_id) ||
            !std::all_of(change.append_id.begin(), change.append_id.end(),
                         [](char c) { return c >= ' ' && c <= '~'; }))
            throw Refused(
                "name " + in_quotes(change.append_id) +
                " is not a name the game can hold: it has up to 31 characters without accents, is not "
                "None and has no . / \\ : \" ' [ or ]");
        if (!append_ids.insert("event_flag " + core::name_key(change.append_id)).second)
            throw Refused(change.where + " is defined twice");
        const Set::Symbol own{change.append_id};
        const auto* const flags = ids::space("event_flag");
        declare(own, {flags, &flags->tables.front()}, {}, change.where);
        change.writes.push_back(
            {{"name", {}, 0, tbcr::write_unique_name, {core::Value::string(change.append_id)}}, {}, {{}}});
        change.writes.push_back(
            {{"id", {}, 0, tbcr::write_unique_in_asset, {core::Value::unsigned_integer(0)}}, {}, {own}});
        set.changes_.push_back(std::move(change));
    }

    void line(const std::string& asset, std::string label, J value, const Set::Numbered& own) {
        J::Object description{{"asset", J("/Game/Blueprints/Gamedata/BinTable/" + asset)}, {"label", J(std::move(label))}};
        if (!own.copy)
            description.emplace_back(
                "set", J(J::Object{{"MessageTextPages",
                                    J(J::Array{J(J::Object{{"$type", J(std::string("text"))},
                                                           {"value", std::move(value)}})})}}));
        rows(J(std::move(description)), false, {}, own);
    }

    static J text(std::string value) { return J(std::move(value)); }
    static J number(int64_t n) { return J(json::Number{std::to_string(n)}); }
    static J own_id(const std::string& name) {
        return J(J::Object{{"$id", text(name)}});
    }

    static const J* words(const Fields& fields, std::string_view field) {
        const auto* given = fields.find(field);
        if (given && !given->string() && !given->object())
            throw Refused(std::string(field) + " is a string, or one for each language");
        return given;
    }

    static J::Object own_values(const Fields& fields, std::string_view field, std::string_view what) {
        const auto* given = fields.find(field);
        if (!given)
            return {};
        if (!given->object())
            throw Refused(std::string(field) + " must be an object of field names and values");
        if (given->find("id"))
            throw Refused(std::string(field) + ".id: the " + std::string(what) +
                          " gets its number from its name; to ask for one, give prefer");
        return *given->object();
    }

    void skill(const J& description) {
        const Fields fields(description, "smtvv.skill_data", {"name", "prefer", "from", "title", "help", "set"});
        const auto name = fields.text("name");
        const auto* given = fields.find("from");
        if (!given)
            throw Refused("from is required: the number of the skill it starts from. What set leaves out is as there");
        const auto* const space = ids::space("skill_id");
        const auto from = integer(*given, "from", 1, static_cast<int64_t>(space->maximum));
        const auto source = ids::skill_entry(static_cast<uint64_t>(from));
        const bool passive = source.table == "passives";
        const auto *title = words(fields, "title"), *help = words(fields, "help");
        if (!title)
            throw Refused("title is required: the skill's name in the game");
        auto values = own_values(fields, "set", "skill");
        J::Object own{{"$id", text(name)}};
        if (const auto* prefer = fields.find("prefer"))
            own.emplace_back("prefer", *prefer);
        values.emplace_back("id", J(std::move(own)));
        record(J(J::Object{{"asset", text("skill_data")},
                           {"table", text(passive ? "passives" : "skills_801")},
                           {"id", text(name)},
                           {"from", J(J::Object{{"table", text(std::string(source.table))},
                                                {"entry", number(source.entry)}})},
                           {"set", J(std::move(values))}}));
        if (passive) {

            const auto& list = *formats::tbcr::table(*formats::tbcr::asset("skill_data"), "skills_801");
            auto reach = set.changes_.back();
            reach.table.alias = list.alias;
            reach.table.record_size = list.stride;
            reach.append_id = name + " (number)";
            reach.where = "the place of " + in_quotes(name) + " among the active skills";
            reach.from.reset();
            reach.place_from = &space->tables.front();
            reach.place_last = space->maximum;
            reach.writes.assign({reach.writes[reach.place_write]});
            reach.place_write = 0;
            const auto zeros = [&](uint32_t begin, uint32_t end) {
                Set::Write write;
                write.write.type = "bytes";
                write.write.offset = begin;
                write.write.values.assign(end - begin, core::Value::unsigned_integer(0));
                write.labels.resize(end - begin);
                reach.writes.push_back(std::move(write));
            };
            const auto id =
                std::ranges::find(list.fields, "id", &formats::tbcr::FieldSchema::property)->offset;
            zeros(0, id);
            zeros(id + 4, list.stride);
            set.changes_.push_back(std::move(reach));
        }
        Set::Numbered lines{{name}, "{skill}", 3, 1, {}};
        line("Battle/Skill/SkillName", "SKILL_NAME_SKILL_ID_{skill}", *title, lines);
        if (!help)
            lines.copy = static_cast<uint32_t>(from - 1);
        line("Battle/Skill/SkillHelpMess", "SKILL_ID_{skill}_HELP", help ? *help : J{}, lines);
    }

    void mission(const J& description) {
        const Fields fields(description, "smtvv.mission_data",
                            {"name", "title", "client", "description", "help", "items", "rewards", "macca",
                             "exp", "level", "map"});
        const auto name = fields.text("name");
        J::Object record_values{{"major_type", text("E_MISSION_MAJOR_SUB")}};
        std::vector<std::pair<int64_t, int64_t>> rewards;
        for (const auto* what : {"items", "rewards"}) {
            const auto* list = fields.find(what);
            if (!list)
                continue;
            if (!list->array() || list->array()->empty() || list->array()->size() > 4)
                throw Refused(std::string(what) +
                              " is a list of one to four, such as { item = 1, count = 3 }");
            std::size_t at{};
            for (const auto& given : *list->array())
                within(std::string(what) + " " + std::to_string(++at), [&] {
                    const Fields one(given, "an item", {"item", "count"});
                    const auto* item = one.find("item");
                    if (!item)
                        throw Refused("item is required: its number");
                    const auto* count = one.find("count");
                    const bool asked = what == std::string_view("items");
                    const auto place = (asked ? "conditions." : "rewards.") + std::to_string(at) + ".";
                    if (asked)
                        record_values.emplace_back(place + "type", text("E_MISSION_COND_ITEM"));
                    const auto id = integer(*item, "item", 1, UINT16_MAX);
                    const auto many = count ? integer(*count, "count", 1, UINT16_MAX) : 1;
                    record_values.emplace_back(place + (asked ? "id" : "item_id"), number(id));
                    record_values.emplace_back(place + "count", number(many));
                    if (!asked)
                        rewards.emplace_back(id, many);
                    return 0;
                });
        }
        if (fields.find("items"))
            record_values.emplace_back("type", text("E_MISSION_TYPE_DELIVERY"));
        for (const auto& [field, column] :
             {std::pair{"macca", "reward_macca"}, std::pair{"exp", "reward_exp"},
              std::pair{"level", "recommended_level"}, std::pair{"map", "report_map"}})
            if (const auto* given = fields.find(field))
                record_values.emplace_back(column, number(integer(*given, field, 0, INT32_MAX)));
        for (const auto& [end, column] :
             {std::pair{"_accepted", "entry_flag"}, std::pair{"_ready", "conditions_flag"},
              std::pair{"_completed", "completion_flags"}}) {
            if (column == std::string_view("conditions_flag") && !fields.find("items"))
                continue;
            flag(J(J::Object{{"name", text(name + end)}}));
            record_values.emplace_back(column, own_id(name + end));
        }
        record(J(J::Object{{"asset", text("mission")},
                           {"table", text("missions")},
                           {"entry", own_id(name)},
                           {"set", J(std::move(record_values))}}));

        const Set::Numbered own{{name}, "{mission}", 4, {}, {}};
        const auto say = [&](std::string_view kind, J value) {
            line("Mission/MissionInfo", "NotUsed_mis_info_{mission}_" + std::string(kind), std::move(value), own);
        };
        const auto three_digits = [](int64_t n) {
            const auto digits = std::to_string(n);
            return std::string(digits.size() < 3 ? 3 - digits.size() : 0, '0') + digits;
        };
        if (!fields.find("title"))
            throw Refused("title is required: the quest's name in the log");
        for (const auto& [field, kind] : {std::pair{"title", "name"}, std::pair{"client", "client"},
                                          std::pair{"description", "explain"}, std::pair{"help", "help"}}) {
            const auto* given = fields.find(field);
            if (given && given->number()) {
                if (field != std::string_view("client"))
                    throw Refused(std::string(field) + " is a string, or one for each language");

                say(kind, text("<enemy " + three_digits(integer(*given, field, 1, 9999)) + ">"));
            } else
                say(kind, given ? *given : text(""));
        }

        const auto* macca = fields.find("macca");
        const auto pay = macca ? integer(*macca, "macca") : 0;
        J::Object reward;
        for (const auto& words : reward_words) {
            std::string line;
            const auto add = [&](std::string_view pattern, int64_t item, int64_t count) {
                line += (line.empty() ? "" : std::string(words.next)) +
                        filled(filled(std::string(pattern), "{item}", "<item " + three_digits(item) + ">"),
                               "{count}", std::to_string(count));
            };
            for (const auto& [item, count] : rewards)
                add(words.item, item, count);
            if (pay > 0)
                add(words.macca, 0, pay);
            reward.emplace_back(std::string(words.language),
                                text(line.empty() ? std::string(words.none) : line));
        }
        say("reward", J(std::move(reward)));
    }

    void demon(const J& description) {
        using Missing = core::TablePatchProvider::Missing;
        using Row = DemonTable::Row;
        const Fields fields(description, "smtvv.devil_data",
                            {"name", "prefer", "from", "title", "profile", "set", "enemy", "figure",
                             "portrait", "fusion", "tables"});
        const auto name = fields.text("name");
        const auto own = own_id(name);
        const auto* given = fields.find("from");
        if (!given)
            throw Refused(
                "from is required: the number of the demon it comes from. What you leave out is as there");
        const auto* const space = ids::space("demon_id");
        const auto from = integer(*given, "from", 1, static_cast<int64_t>(space->maximum));
        if (ids::is_free(*space, static_cast<uint64_t>(from)))
            throw Refused("from: the game has no demon " + std::to_string(from));
        const auto *title = words(fields, "title"), *profile = words(fields, "profile");

        std::map<std::string, J::Object> tables;
        if (const auto* all = fields.find("tables")) {
            if (!all->object())
                throw Refused("tables must be an object: a table's name, and its fields with their values");
            for (const auto& [table, values] : *all->object()) {
                if (!values.object())
                    throw Refused("tables." + table + " must be an object of field names and values");
                if (!tables.emplace(table, *values.object()).second)
                    throw Refused("tables." + table + " appears twice");
            }
        }
        const auto take = [&](std::string_view table) -> std::optional<J::Object> {
            auto found = tables.extract(std::string(table));
            return found ? std::optional(std::move(found.mapped())) : std::nullopt;
        };

        const auto copy = [&](J asset, J table, J entry, J::Object changes) {
            changes.insert(changes.end(), {{"asset", std::move(asset)},
                                           {"table", std::move(table)},
                                           {"entry", std::move(entry)},
                                           {"from", number(from)}});
            record(J(std::move(changes)));
        };
        const auto put_own = [&](uint32_t offset) {
            return J(
                J::Array{J(J::Object{{"offset", number(offset)}, {"type", text("i32")}, {"value", own}})});
        };
        J::Object first{{"$id", text(name)}};
        if (const auto* prefer = fields.find("prefer"))
            first.emplace_back("prefer", *prefer);
        auto values = own_values(fields, "set", "demon");
        values.emplace_back("id", own);
        if (title)
            values.emplace_back("name_id", own);
        if (profile)
            values.emplace_back("description_demon_id", number(0));
        copy(text("nkm_base"), text("base"), J(std::move(first)), {{"set", J(std::move(values))}});
        values = own_values(fields, "enemy", "demon");
        values.emplace_back("id", own);
        const bool asks = J(values).find("quiz_demons");
        J::Object enemy{{"set", J(std::move(values))}};
        if (!asks) {
            const auto& schema = *formats::tbcr::table(*formats::tbcr::asset("nkm_base"), "enemy");
            enemy.emplace_back("record_size", number(schema.stride));
            enemy.emplace_back("raw", put_own(std::ranges::find(schema.fields, "quiz_demons",
                                                                &formats::tbcr::FieldSchema::property)
                                                  ->offset));
        }
        copy(text("nkm_base"), text("enemy"), own, std::move(enemy));
        values = take("DevilUIGraphicsTable").value_or(J::Object{});
        values.emplace_back("sort_id", own);
        if (fields.find("portrait"))
            values.emplace_back("portrait", text(fields.text("portrait")));
        copy(text("devil_ui_graphics"), text("devils"), own, {{"set", J(std::move(values))}});
        copy(text("/Game/Blueprints/Gamedata/BinTable/Garden/GardenMessageTable"), number(0), own,
             {{"record_size", number(56)}, {"raw", put_own(0)}});

        record(J(J::Object{{"asset", text("boss_flag")},
                           {"table", text("bosses")},
                           {"id", text(name + " (boss)")},
                           {"from", J(J::Object{{"where", J(J::Object{{"demon_id", number(from)}})}})},
                           {"set", J(J::Object{{"demon_id", own}})}}),
               true);
        if (const auto* fusion = fields.find("fusion")) {
            if (!fusion->array())
                throw Refused("fusion is the list of the demons that make it, such as [59, 45]");
            const auto recipe = name + " (recipe)";
            record(J(J::Object{
                {"asset", text("unite")},
                {"table", text("special_fusion")},
                {"id", text(recipe)},
                {"set",
                 J(J::Object{{"sort_id", own_id(recipe)}, {"ingredients", *fusion}, {"result_id", own}})}}));
        }

        Set::Numbered lines{{name}, "{demon}", 3, 0, {}};
        if (title) {
            auto named = lines;
            named.before = [](uint64_t demon) -> std::string_view {
                return demon > 600 && demon < 787 ? "" : "NotUsed_";
            };
            line("Common/CharacterName", "CHR_NAME_{demon}", *title, named);
        }
        if (!profile)
            lines.copy = static_cast<uint32_t>(from);
        line("Camp/Status/DevilProfile", "NotUsed_DEVIL_ID_{demon}", profile ? *profile : J{}, lines);

        std::string figure;
        if (fields.find("figure")) {
            figure = values::asset_path(fields.text("figure"));
            values::refuse_localized_path(figure);
            if (!figure.ends_with("_C"))
                figure += "_C";
        }
        for (const auto& table : demon_tables) {
            auto different = take(table.name());
            const bool asked = different.has_value();
            if (table.row == Row::Figure && figure.empty()) {
                if (asked)
                    throw Refused(
                        "tables." + std::string(table.name()) +
                        " has its rows by figure, and without a figure of its own the demon shares that "
                        "of " +
                        std::to_string(from));
                continue;
            }
            if (table.row == Row::FieldShared && !figure.empty() && !asked)
                continue;
            auto row_values = std::move(different).value_or(J::Object{});
            if (!table.field.empty()) {
                if (J(row_values).find(table.field))
                    throw Refused("tables." + std::string(table.name()) + "." + std::string(table.field) +
                                  " is the demon's own number; leave it out");
                if (table.row != Row::Figure)
                    row_values.emplace_back(std::string(table.field), own);
            }
            if (table.name() == "DevilAssetTable" && !figure.empty())
                row_values.emplace_back("ClassAssetID", text(figure));
            J::Object row{{"asset", text("/Game/Blueprints/" + std::string(table.path))}};
            std::optional<Set::Numbered> numbered;
            if (table.row == Row::Place) {
                numbered = {{name}, "{demon}", table.digits, {}, static_cast<uint32_t>(from)};
                row.emplace_back("row", text("{demon}_リザーブ"));
            } else {
                row.emplace_back("row",
                                 table.row == Row::Figure ? text(figure.substr(figure.rfind('.') + 1)) : own);
                row.emplace_back(
                    "from",
                    table.row == Row::Number
                        ? text(std::to_string(from))
                        : J(J::Object{{"where", J(J::Object{{std::string(table.field), number(from)}})}}));
            }
            if (!row_values.empty())
                row.emplace_back("set", J(std::move(row_values)));
            within("tables." + std::string(table.name()), [&] {
                rows(J(std::move(row)), true, {}, numbered, space, asked ? Missing::New : Missing::LeftOut,
                     table.row == Row::Figure);
                return 0;
            });
        }
        if (!tables.empty()) {
            std::string names = "DevilUIGraphicsTable";
            for (const auto& table : demon_tables)
                names += ", " + std::string(table.name());
            throw Refused("tables." + tables.begin()->first +
                          " is none of the tables that know a demon; they are " + names);
        }

        if (!figure.empty())
            object(J(J::Object{{"object",
                                text("/Game/Sound/DevilVoice/BP_DevilVoiceAssetMap.BP_DevilVoiceAssetMap_C")},
                               {"defaults", J(true)},
                               {"map", text("DevilMap")},
                               {"entry", own},
                               {"from", number(from)}}),
                   true);
    }

    void object(const J& description, bool optional = false) {
        const Fields fields(description, "unreal.object",
                            {"object", "class", "defaults", "component", "map", "entry", "from", "remove",
                             "set", "persistent", "restore"});
        const auto path = unreal::engine_path(fields.text("object"));
        values::refuse_localized_path(path);
        std::string part;
        const auto defaults = fields.flag("defaults");
        if (defaults && !*defaults)
            throw Refused("defaults takes only true; leave it out to change the object itself");
        if (fields.find("component")) {
            if (defaults)
                throw Refused("defaults and component select different objects; give one");
            part = "component:" + fields.text("component");
        } else if (defaults)
            part = "defaults";
        const core::ResourceLocator locator{"unreal.object", path, part, fields.optional_text("class")};
        for (const auto* field : {"entry", "from", "remove"})
            if (fields.find(field) && !fields.find("map"))
                throw Refused(std::string(field) +
                              " belongs to an entry of a map; give the map's property as map");
        if (!fields.find("map"))
            return changes(fields, "property paths such as Speed or RelativeScale3D.X",
                           [&](auto& change, const auto& name, const J& input) {
                               change.locator = locator;
                               change.property = name;
                               change.value = values::value(input);
                           });

        const auto key = [&](std::string_view field) {
            const auto* given = fields.find(field);
            if (!given)
                throw Refused(std::string(field) + " is required: the key of the entry");
            if (given->number())
                return '[' + std::to_string(integer(*given, field)) + ']';
            return core::PropertyPath{{{core::PathSegment::Kind::Key, text_of(*given, field), 0}}}.string();
        };
        const auto map = fields.text("map");
        std::optional<uint64_t> prefer;
        const auto* const named = fields.find("entry");
        const auto own = named ? label(*named, prefer) : std::nullopt;
        const auto entry = map + (own ? "[{entry}]" : key("entry"));
        const auto where = own ? map + '[' + described(*own) + ']' : entry;
        if (own)
            use(*own, nullptr, where, prefer.has_value());
        const auto in_entry = [&](Set::Change& change) {
            change.locator = locator;
            change.path_label = own;
        };
        const auto whole = [&](J orders) {
            Set::Change change;
            change.definition = definition;
            change.where = where;
            in_entry(change);
            change.property = entry;
            change.value = core::Value::json(json::stringify(orders));
            keep(fields, change);
            set.changes_.push_back(std::move(change));
        };
        if (const auto remove = fields.flag("remove")) {
            if (!*remove)
                throw Refused(where + ": remove takes only true; leave it out to keep the entry");
            for (const auto* field : {"from", "set"})
                if (fields.find(field))
                    throw Refused(where + ": a removed entry takes no " + field);
            whole(J(J::Object{{"remove", J(true)}}));
        } else if (fields.find("from")) {
            J::Object orders{{"from", J(key("from"))}};
            if (const auto* given = fields.find("set")) {
                if (!given->object())
                    throw Refused(where + ": set must be an object of property paths and values");
                for (const auto& [name, input] : *given->object())
                    within(where + ": set." + name, [&] {
                        if (const auto parsed = core::PropertyPath::parse(name); !parsed)
                            throw Refused(parsed.error().message);
                        return values::value(input);
                    });
                orders.emplace_back("set", *given);
            }
            if (optional)
                orders.emplace_back("optional", J(true));
            whole(J(std::move(orders)));
        } else
            changes(fields, "property paths in the entry",
                    [&](auto& change, const auto& name, const J& input) {
                        in_entry(change);
                        change.property = entry + '.' + name;
                        change.value = values::value(input);
                    });
    }

    void material(const J& description) {
        const Fields fields(description, "unreal.material", {"object", "set", "persistent", "restore"});
        const auto actor = unreal::engine_path(fields.text("object"));
        values::refuse_localized_path(actor);
        changes(fields, "the names of a material's parameters",
                [&](auto& change, const auto& name, const J& input) {
                    change.locator = {"unreal.material", actor, name, {}};
                    change.property = "Value";
                    if (input.number()) {
                        change.value = values::value(input);
                        return;
                    }
                    if (!input.object() || input.object()->empty())
                        throw Refused("a parameter takes a number, or a colour as {R, G, B, A}");
                    std::string colour;
                    for (const auto& [part, number] : *input.object()) {
                        if (part != "R" && part != "G" && part != "B" && part != "A")
                            throw Refused("a colour has R, G, B and A, not " + in_quotes(part));
                        if (!number.number())
                            throw Refused(part + " must be a number");
                        colour +=
                            (colour.empty() ? "" : ",") + json::quote(part) + ":" + number.number()->text;
                    }
                    change.value = core::Value::json("{" + colour + "}");
                });
    }

    void widget(const J& description) {
        const Fields fields(description, "unreal.widget", {"class", "parent", "inside", "set", "slot"});

        const auto class_path = [](const std::string& given) {
            const auto spelled = values::asset_path(given);
            return spelled == unreal::engine_path(given) ? spelled : spelled + "_C";
        };
        const auto klass = class_path(fields.text("class"));
        const auto* parent = fields.find("parent");
        if (!parent)
            throw Refused(
                "parent is required: the path of a window or panel of the game, or {class} for every "
                "window of a class; a unit has its panel only while it fights on the player's side");
        Set::Change change;
        std::string inside;
        if (parent->object()) {
            const Fields every(*parent, "parent", {"class", "inside"});
            change.locator.target = class_path(every.text("class"));
            change.property = "Each";
            inside = every.optional_text("inside");
        } else {
            change.locator.target = unreal::engine_path(text_of(*parent, "parent"));
            change.property = "Value";
        }
        if (const auto deeper = fields.optional_text("inside"); !deeper.empty())
            inside += (inside.empty() ? "" : ".") + deeper;
        auto made = "{\"class\":" + json::quote(klass) + ",\"inside\":" + json::quote(inside);
        for (const std::string field : {"set", "slot"}) {
            const auto* given = fields.find(field);
            if (!given)
                continue;
            if (!given->object())
                throw Refused(field + " takes an object of names and values");
            std::string texts;
            for (const auto& [name, value] : *given->object()) {
                if (name.empty())
                    throw Refused(field + " takes names and values");
                texts +=
                    (texts.empty() ? "" : ",") + json::quote(name) + ":" +
                    json::quote(within(field + "." + name, [&] { return values::property_text(value); }));
            }
            made += "," + json::quote(field) + ":{" + texts + "}";
        }
        change.definition = definition;
        change.where = "the widget";
        change.locator.provider = "unreal.widget";
        change.locator.row = set.mod_ + "/" + set.id_ + "#" + std::to_string(definition);
        change.value = core::Value::json(made + "}");
        change.drift = core::DriftPolicy::PersistentOverlay;
        set.changes_.push_back(std::move(change));
    }

    void unit(const J& description) {
        const Fields fields(description, "smtvv.unit", {"unit", "set", "lasts", "persistent", "restore"});
        const auto* unit = fields.find("unit");
        const auto member = [&](std::string_view name) {
            const auto* value = unit->object() ? unit->find(name) : nullptr;
            return value && !value->is_null() ? value : nullptr;
        };
        std::string target;
        if (unit && unit->string())
            target = fields.text("unit");
        else if (unit && unit->number())
            target = std::to_string(integer(*unit, "unit", 0, INT32_MAX));
        else if (const auto* stock = unit ? member("stock") : nullptr)
            target = std::to_string(integer(*stock, "unit.stock", 0, INT32_MAX));
        else if (const auto* place = unit ? member("place") : nullptr) {
            target = "{\"place\":" + std::to_string(integer(*place, "unit.place", 0, INT32_MAX));
            if (const auto* demon = member("demon"))
                target += ",\"demon\":" + std::to_string(integer(*demon, "unit.demon", 0, INT32_MAX));
            target += "}";
        } else
            throw Refused(
                "unit is required: \"E_PLAYER_NAHOBINO\", a demon's NkmIndex, or a unit of the battle as "
                "a moment gives it");
        const auto lasts = fields.optional_text("lasts");
        if (!lasts.empty() && lasts != "action" && lasts != "turn" && lasts != "battle")
            throw Refused("lasts is \"action\", \"turn\" or \"battle\", not " + in_quotes(lasts) +
                          "; without it the change stays until it is removed");
        const auto* groups = fields.find("set");
        if (!groups || !groups->object() || groups->object()->empty())
            throw Refused("set is required: affinities, counters or both");
        (void)Fields(*groups, "set", {"affinities", "counters"});
        for (const auto& [group, given] : *groups->object())
            changes(fields, given, "set." + group,
                    group == "counters" ? "the battle's counters, such as E_BTL_CNT_KANTUU"
                                        : "elements and ailments, such as fire",
                    [&](auto& change, const auto& name, const J& input) {
                        change.locator = {"smtvv.unit", target, {}, {}};
                        change.property = group + "." + name;
                        change.value =
                            core::Value::signed_integer(integer(input, "it", INT32_MIN, INT32_MAX));
                        change.lasts = lasts;
                    });
    }

    static void keep(const Fields& fields, Set::Change& change) {
        change.drift = fields.flag("persistent").value_or(false) ? core::DriftPolicy::PersistentOverlay
                                                                 : core::DriftPolicy::PreserveExternalChange;
        change.restore = fields.flag("restore").value_or(true) ? core::RestorePolicy::Required
                                                               : core::RestorePolicy::NoRestore;
    }

    template <class F> void changes(const Fields& fields, const std::string& takes, F&& fill) {
        const auto* given = fields.find("set");
        changes(fields, given ? *given : J{}, "set", takes, fill);
    }
    template <class F>
    void changes(const Fields& fields, const J& given, const std::string& field, const std::string& takes,
                 F&& fill) {
        if (!given.object() || given.object()->empty())
            throw Refused(field + " is required: an object of " + takes + ", and values");
        std::set<std::string_view> names;
        for (const auto& [name, input] : *given.object()) {
            const auto where = field + "." + name;
            if (name.empty())
                throw Refused(field + " takes " + takes);
            if (!names.insert(name).second)
                throw Refused(where + " appears twice");
            Set::Change change;
            change.definition = definition;
            change.where = where;
            change.part = where;
            within(where, [&] {
                fill(change, name, input);
                return 0;
            });
            keep(fields, change);
            set.changes_.push_back(std::move(change));
        }
    }

    void record(const J& description, bool optional = false) {
        const Fields fields(
            description, "smtvv.tbcr",
            {"asset", "table", "entry", "where", "id", "from", "record_size", "set", "expect", "raw"});
        Set::Change change;
        change.definition = definition;
        change.drift = core::DriftPolicy::PersistentOverlay;
        auto& table = change.table;
        table.asset = values::asset_path(fields.text("asset"));
        const auto asset_path = formats::tbcr::canonical_asset(table.asset);
        const auto* asset_schema = formats::tbcr::asset(table.asset);
        const auto* selector = fields.find("table");
        if (!selector)
            throw Refused("table is required: its name, or its position in the asset");
        if (selector->string())
            table.alias = fields.text("table");
        else
            table.index = u32(*selector, "table");
        if (const auto* size = fields.find("record_size"))
            table.record_size = u32(*size, "record_size");
        if (const auto error = tbcr::check(table); !error.ok())
            throw Refused(error.message, error.code);

        const auto* table_schema =
            asset_schema && !table.alias.empty() ? formats::tbcr::table(*asset_schema, table.alias) : nullptr;
        const bool known_table = table.alias.empty() || table_schema;
        const uint32_t table_index = table_schema ? table_schema->index : table.index;
        const auto field_site = [&](const std::string& field) {
            return ids::Site{ids::Site::Kind::TbcrField, asset_path, table_index, field};
        };
        const auto defines = [&](const std::string& field) {
            return known_table && !field.empty() ? ids::defined_at(field_site(field)) : ids::Defined{};
        };
        const ids::Site record_site{ids::Site::Kind::TbcrRecord, asset_path, table_index, {}};
        ids::Defined declared_record;
        const auto* entry = fields.find("entry");
        if (entry) {
            change.kind = Set::Change::Kind::TbcrUpdate;
            if (fields.find("id"))
                throw Refused("id names a new record; a change to an existing record is named by entry");
            const auto name = [&](const J& one, bool alone) {
                std::optional<uint64_t> prefer;
                if (auto s = label(one, prefer)) {
                    const auto where = "entry " + described(*s);
                    if (alone && known_table)
                        declared_record = ids::defined_at(record_site);
                    if (declared_record)
                        declare(*s, declared_record, prefer, where);
                    else
                        use(*s, known_table ? site_space(record_site) : nullptr, where, prefer.has_value());
                    change.record_labels.push_back(std::move(*s));
                    return where;
                }
                change.records.push_back(u32(one, "entry"));
                auto where = "entry " + std::to_string(change.records.back());
                if (known_table)
                    claim(ids::defined_at(record_site).space, change.records.back(), where);
                return where;
            };
            if (const auto* list = entry->array()) {
                if (list->empty())
                    throw Refused("entry: the list is empty; \"all\" is every entry of the table");
                for (const auto& one : *list)
                    name(one, false);
                change.where = "a list of " + std::to_string(list->size()) + " entries";
            } else if (const auto* word = entry->string()) {
                if (*word != "all")
                    throw Refused("entry is a number, a list of numbers or \"all\", not " + in_quotes(*word));
                change.where = "all entries";
            } else
                change.where = name(*entry, true);
        } else {
            change.kind = Set::Change::Kind::TbcrAppend;
            if (!fields.find("id"))
                throw Refused("id is required for a new record (give entry to change an existing one)");
            change.append_id = fields.text("id");
            change.where = "new record " + in_quotes(change.append_id);
            if (!append_ids.insert(change.append_id).second)
                throw Refused(change.where + ": another new record of this mod has the same id");
        }
        const bool update = change.kind == Set::Change::Kind::TbcrUpdate;
        if (const auto* from = fields.find("from")) {
            auto& source = change.from.emplace(tbcr::Source{table.alias, table.index, {}, {}, optional});
            if (from->object())
                within(change.where + ": from", [&] {
                    const Fields given(*from, "from", {"table", "entry", "where"});
                    if (const auto* of = given.find("table")) {
                        source.alias = of->string() ? given.text("table") : std::string{};
                        source.index = of->string() ? 0 : u32(*of, "table");
                    }
                    const auto *at = given.find("entry"), *holds = given.find("where");
                    if (!at == !holds)
                        throw Refused("it takes the number of an entry, or where with what the entry holds");
                    if (at)
                        source.record = u32(*at, "entry");
                    else if (!holds->object() || holds->object()->empty())
                        throw Refused("where must be an object of field names and values");
                    else
                        for (const auto& [name, input] : *holds->object()) {
                            auto& check = source.where.emplace_back();
                            check.field = name;
                            check.flags = tbcr::write_where;
                            within("where." + name, [&] {
                                if (const auto* list = input.array())
                                    for (const auto& value : *list)
                                        check.values.push_back(values::value(value));
                                else
                                    check.values.push_back(values::value(input));
                                return 0;
                            });
                        }
                    return 0;
                });
            else
                source.record = u32(*from, "from");
        }
        const auto add_values = [&](Set::Write& write, const J& input, const std::string& where) {
            const auto add = [&](const J& value, bool single) {
                if (const auto* own = update || !single ? nullptr : defines(write.write.field).table;
                    own && own->first_record) {
                    change.place_from = own;
                    change.place_last = own->free.back().last;
                    change.place_write = change.writes.size();
                }
                std::optional<uint64_t> prefer;
                auto s = label(value, prefer);
                if (!s) {
                    write.write.values.push_back(within(where, [&] { return values::value(value); }));
                    write.labels.emplace_back();
                    const auto& added = write.write.values.back();
                    if (single && !update && added.kind() == core::ValueKind::UnsignedInteger)
                        claim(defines(write.write.field).space, added.as_unsigned(), where);
                    return;
                }

                if (const auto creates = update ? ids::Defined{} : defines(write.write.field)) {
                    declare(*s, creates, prefer, where);
                    write.write.flags |= tbcr::write_unique;
                } else
                    use(*s,
                        known_table && !write.write.field.empty() ? site_space(field_site(write.write.field))
                                                                  : nullptr,
                        where, prefer.has_value());
                write.write.values.push_back(core::Value::unsigned_integer(0));
                write.labels.push_back(std::move(s));
            };
            if (const auto* list = input.array()) {
                for (const auto& value : *list)
                    add(value, list->size() == 1);
            } else
                add(input, true);
        };
        if (const auto* named = fields.find("set"); named && named->find("$function")) {

            if (!update)
                throw Refused(change.where +
                              ": set is a function, which changes entries that are there; a new "
                              "record takes values");
            const auto handle = values::value(*named->find("$function"));
            if (handle.kind() != core::ValueKind::UnsignedInteger || !handle.as_unsigned() ||
                named->object()->size() != 1)
                throw Refused(change.where +
                              ": set.$function takes the number of a callback, and nothing beside it");
            change.function = handle.as_unsigned();
        } else if (named) {
            if (!named->object())
                throw Refused(change.where + ": set must be an object of field names and values");
            std::set<std::string_view> names;
            for (const auto& [name, input] : *named->object()) {
                const auto where = change.where + ": set." + name;
                if (name.empty())
                    throw Refused(change.where + ": set takes the table's field names");
                if (!names.insert(name).second)
                    throw Refused(where + " appears twice");
                Set::Write write;
                write.write.field = name;
                write.part = "set." + name;
                add_values(write, input, where);
                change.writes.push_back(std::move(write));
            }
        }
        if (const auto* raw = fields.find("raw")) {
            if (!raw->array())
                throw Refused(change.where + ": raw must be a list of {offset, type, value}");
            std::size_t index{};
            for (const auto& input : *raw->array()) {
                const auto part = "raw[" + std::to_string(index++) + "]";
                const auto where = change.where + ": " + part;
                Set::Write write;
                write.part = part;
                const auto* value = within(where, [&] {
                    const Fields raw_fields(input, "a raw write", {"offset", "type", "value"});
                    if (!table.record_size)
                        throw Refused("raw writes need record_size");
                    write.write.type = raw_fields.text("type");
                    const auto* offset = raw_fields.find("offset");
                    if (!offset)
                        throw Refused("offset is required");
                    write.write.offset = u32(*offset, "offset");
                    const auto* given = raw_fields.find("value");
                    if (!given)
                        throw Refused("value is required");
                    return given;
                });
                add_values(write, *value, where);
                if (write.write.values.empty())
                    throw Refused(where + ": give at least one value");
                change.writes.push_back(std::move(write));
            }
        }
        if (change.writes.empty() && !change.function && !(update && change.from))
            throw Refused(change.where + ": give set or raw with at least one field");

        for (const auto& [key, flag] : {std::pair{std::string("expect"), tbcr::write_expect},
                                        std::pair{std::string("where"), tbcr::write_where}}) {
            const auto* asked = fields.find(key);
            if (!asked)
                continue;
            if (!update || declared_record)
                throw Refused(change.where + ": a new record has no values to " +
                              (flag == tbcr::write_expect ? "expect" : "look for"));
            if (!asked->object())
                throw Refused(change.where + ": " + key + " must be an object of field names and values");
            std::set<std::string_view> names;
            for (const auto& [name, input] : *asked->object()) {
                const auto where = change.where + ": " + key + "." + name;
                if (name.empty())
                    throw Refused(change.where + ": " + key + " takes the table's field names");
                if (!names.insert(name).second)
                    throw Refused(where + " appears twice");
                Set::Write check;
                check.write.field = name;
                check.part = key + "." + name;
                check.write.flags = flag;
                add_values(check, input, where);
                change.writes.push_back(std::move(check));
            }
        }

        if (declared_record)
            for (const auto& expected : declared_record.table->free_entry) {
                Set::Write check;
                check.write.field = std::string(expected.field);
                check.write.flags = tbcr::write_expect;
                check.write.values.push_back(values::value(*json::parse(expected.json).value));
                check.labels.emplace_back();
                change.writes.push_back(std::move(check));
            }
        set.changes_.push_back(std::move(change));
    }

    void console_variable(const J& description) {
        const Fields fields(description, "unreal.console_variable", {"name", "value", "persistent"});
        const auto name = fields.text("name");

        if (std::any_of(name.begin(), name.end(),
                        [](unsigned char c) { return c <= ' ' || c == '|' || c == '?'; }))
            throw Refused("name is one variable, such as r.BloomQuality, not " + in_quotes(name));
        const auto* value = fields.find("value");
        if (!value || (!value->number() && !value->boolean()))
            throw Refused("value is required: a number, true or false");
        Set::Change change;
        change.definition = definition;
        change.where = name;
        change.part = "value";
        change.locator = {"unreal.console_variable", name, {}, {}};
        change.property = "Value";
        change.value = within("value", [&] { return values::value(*value); });
        if (fields.flag("persistent").value_or(false))
            change.drift = core::DriftPolicy::PersistentOverlay;
        set.changes_.push_back(std::move(change));
    }

    void contribution(const J& description) {
        const Fields fields(description, "smtvv.unit_cap", {"stat", "name", "amount", "percent"});
        const auto stat = fields.text("stat");
        if (stat != "hp" && stat != "mp")
            throw Refused("stat must be hp or mp, not " + in_quotes(stat));
        auto name = fields.optional_text("name");
        if (name.empty())
            name = stat;
        const auto where = "contribution " + in_quotes(name) + " to " + stat;
        if (!contributions.emplace(stat, name).second)
            throw Refused(where + ": the same stat and name appear twice; give each contribution its own name");

        std::string rule;
        for (const auto key : {"amount", "percent"})
            if (const auto* input = fields.find(key))
                rule += (rule.empty() ? "" : ",") + std::string(key) + "=" +
                        std::to_string(integer(*input, key, INT32_MIN, INT32_MAX));
        if (rule.empty())
            throw Refused(where + ": amount or percent is required");
        Set::Change change;
        change.definition = definition;
        change.where = where;
        change.locator = {"smtvv.unit_cap", stat, name, {}};
        change.property = "Contribution";
        change.value = core::Value::string(std::move(rule));
        set.changes_.push_back(std::move(change));
    }
};

std::optional<Failure> Set::parse(std::string mod, std::span<const Input> inputs,
                                  std::span<const ids::Declaration> elsewhere, std::string id) {
    *this = {};
    mod_ = std::move(mod);
    id_ = std::move(id);
    Parser parser{*this};
    try {
        for (; parser.definition < inputs.size(); ++parser.definition) {
            const auto& input = inputs[parser.definition];
            if (!input.counts)
                continue;
            if (!input.description)
                throw Refused("the description is missing");
            if (input.service == "unreal.data_table")
                parser.rows(*input.description, true);
            else if (input.service == "smtvv.script_message")
                parser.rows(*input.description, false);
            else if (input.service == "unreal.object")
                parser.object(*input.description);
            else if (input.service == "unreal.console_variable")
                parser.console_variable(*input.description);
            else if (input.service == "unreal.material")
                parser.material(*input.description);
            else if (input.service == "unreal.widget")
                parser.widget(*input.description);
            else if (input.service == "smtvv.tbcr")
                parser.record(*input.description);
            else if (input.service == "smtvv.unit")
                parser.unit(*input.description);
            else if (input.service == "smtvv.unit_cap")
                parser.contribution(*input.description);
            else if (input.service == "smtvv.event_flag")
                parser.flag(*input.description);
            else if (input.service == "smtvv.event_script")
                parser.script(*input.description);
            else if (input.service == "smtvv.mission_data")
                parser.mission(*input.description);
            else if (input.service == "smtvv.skill_data")
                parser.skill(*input.description);
            else if (input.service == "smtvv.devil_data")
                parser.demon(*input.description);
            else {
                std::string names;
                for (const auto& service : all_services)
                    names += (names.empty() ? "" : ", ") + std::string(service.name);
                throw Refused(in_quotes(input.service) + " is not a definition service; they are " + names,
                              ErrorCode::ProviderUnknown);
            }
        }

        created_ = declarations_.size();
        for (const auto& use : parser.uses) {
            parser.definition = use.definition;
            const auto called = [&](const ids::Declaration& declaration) {
                return declaration.mod == mod_ && declaration.name == use.name;
            };
            auto found = std::find_if(declarations_.begin(), declarations_.end(), called);
            if (found == declarations_.end()) {
                const auto other = std::find_if(elsewhere.begin(), elsewhere.end(), called);
                if (other == elsewhere.end())
                    throw Refused(
                        use.where + ": $id " + in_quotes(use.name) +
                        " is only referred to; nothing in this mod creates it. Use the same label where "
                        "the entry is defined" +
                        (use.space ? " (" + site_text(*use.space) + ")" : std::string{}) +
                        "; in Lua that comes first");
                found = declarations_.insert(declarations_.end(), *other);
                declared_in_.push_back(use.definition);
            }
            if (use.space && use.space != found->space)
                throw Refused(use.where + ": $id " + in_quotes(use.name) + " is a " + std::string(found->space->name) +
                              " but this field holds a " + std::string(use.space->name));
        }
    } catch (const Refused& e) {
        const auto at = parser.definition;
        *this = {};
        return Failure{at, e.code, e.what()};
    } catch (const std::exception& e) {
        const auto at = parser.definition;
        *this = {};
        return Failure{at, ErrorCode::InvalidArgument, e.what()};
    }
    return {};
}

std::vector<std::pair<std::size_t, std::uint64_t>> Set::functions() const {
    std::vector<std::pair<std::size_t, std::uint64_t>> found;
    for (const auto& change : changes_)
        if (change.function)
            found.emplace_back(change.definition, change.function);
    return found;
}

std::optional<Failure> Set::compile(std::span<const std::optional<std::uint64_t>> numbers,
                                    std::vector<core::Assignment>& out,
                                    std::vector<std::uint32_t>& definition_of) {
    if (numbers.size() != declarations_.size())
        return Failure{whole_set, ErrorCode::Internal, "$id numbers do not match the declarations"};
    const auto number = [&](const Symbol& s) {
        for (std::size_t i = 0; i < declarations_.size(); ++i)
            if (declarations_[i].name == s.name && numbers[i])
                return *numbers[i];
        throw Refused("$id " + in_quotes(s.name) + " has no number", ErrorCode::Internal);
    };
    const auto first = out.size();
    const auto refused = [&](ErrorCode code, const char* why) {
        out.resize(first);
        definition_of.resize(first);
        return Failure{changes_.empty() ? whole_set : changes_.front().definition, code, why};
    };
    try {

        core::SharedTexts texts;
        const auto push = [&](const Change& change, core::Assignment assignment, std::string label) {
            assignment.label = texts(label);
            auto& [provider, target, row, guard] = assignment.locator;
            for (auto* text : {&provider, &target, &row, &guard})
                *text = texts(*text);
            out.push_back(std::move(assignment));
            definition_of.push_back(static_cast<std::uint32_t>(change.definition));
        };
        std::map<std::string, core::Shared<core::PropertyPath>, std::less<>> paths;
        const auto path = [&](const std::string& text) {
            auto& known = paths[text];
            if (!known) {
                auto parsed = core::PropertyPath::parse(text);
                if (!parsed)
                    throw Refused(parsed.error().message, parsed.error().code);
                known = std::move(parsed).value();
            }
            return known;
        };
        const auto tbcr_assignment = [&](const Change& change, tbcr::Compiled compiled) {
            core::Assignment assignment;
            assignment.locator = {"smtvv.tbcr", std::move(compiled.asset), std::move(compiled.row), {}};
            assignment.path = path(compiled.property);
            assignment.value = core::Value::bytes(std::move(compiled.bytes));
            assignment.drift_policy = change.drift;
            return assignment;
        };
        const auto writes = [&](const Change& change) {
            std::vector<tbcr::Write> resolved;
            for (const auto& write : change.writes) {
                resolved.push_back(write.write);
                for (std::size_t i = 0; i < write.labels.size(); ++i)
                    if (write.labels[i])
                        resolved.back().values[i] = core::Value::unsigned_integer(number(*write.labels[i]));
            }
            return resolved;
        };
        for (; !changes_.empty(); changes_.pop_front()) {
            const auto& change = changes_.front();
            within(change.where, [&] {
                switch (change.kind) {
                case Change::Kind::Assign: {
                    core::Assignment assignment;
                    assignment.locator = change.locator;
                    assignment.path =
                        path(change.path_label ? filled(change.property, "{entry}",
                                                        std::to_string(number(*change.path_label)))
                                               : change.property);
                    assignment.value = change.value;
                    if (change.value_label)
                        assignment.value = core::Value::string(std::to_string(number(*change.value_label)));
                    if (change.row_label)
                        assignment.locator.row = std::to_string(number(*change.row_label));
                    if (const auto& numbered = change.numbered) {
                        const auto value = number(numbered->symbol);
                        const auto n = std::to_string(value);

                        assignment.locator.row =
                            std::string(numbered->before ? numbered->before(value) : std::string_view{}) +
                            filled(assignment.locator.row, numbered->mark,
                                   std::string(n.size() < numbered->digits ? numbered->digits - n.size() : 0,
                                               '0') +
                                       n);
                        if (!change.value_label)
                            assignment.value = core::Value::string(
                                change.property == "Place"
                                    ? std::to_string(static_cast<int64_t>(value) - *numbered->first)
                                    : filled(change.value.as_string(), numbered->mark, n));
                    }
                    assignment.drift_policy = change.drift;
                    assignment.restore_policy = change.restore;
                    assignment.lasts = change.lasts;
                    push(change, std::move(assignment), change.part);
                    break;
                }
                case Change::Kind::TbcrUpdate: {
                    tbcr::Records records{change.records, {}, change.function, change.from};
                    for (const auto& s : change.record_labels) {
                        const auto record = number(s);
                        if (record > UINT32_MAX)
                            throw Refused("entry " + std::to_string(record) + " is beyond a record index");
                        records.named.push_back(static_cast<uint32_t>(record));
                    }
                    std::ranges::sort(records.named);
                    const auto twice = std::ranges::unique(records.named);
                    records.named.erase(twice.begin(), twice.end());

                    std::vector<std::pair<uint64_t, uint64_t>> planes[2];
                    const auto resolved = writes(change);
                    std::ranges::copy_if(resolved, std::back_inserter(records.where),
                                         [](const auto& write) { return write.flags & tbcr::write_where; });
                    for (std::size_t w = 0; w < resolved.size(); ++w) {
                        const auto& write = resolved[w];
                        if (write.flags & tbcr::write_where)
                            continue;
                        auto compiled = tbcr::update(change.table, records, &write);
                        if (!compiled)
                            throw Refused((write.field.empty() ? "offset " + std::to_string(write.offset)
                                                               : write.field) +
                                              ": " + compiled.error().message,
                                          compiled.error().code);
                        const uint64_t begin = compiled->offset, end = begin + compiled->bytes.size();
                        auto& plane = planes[write.flags & tbcr::write_expect ? 1 : 0];
                        for (const auto& range : plane)
                            if (begin < range.second && range.first < end)
                                throw Refused((write.field.empty() ? "offset " + std::to_string(write.offset)
                                                                   : write.field) +
                                              " overlaps another field of this record");
                        plane.emplace_back(begin, end);
                        push(change, tbcr_assignment(change, std::move(compiled.value())),
                             change.writes[w].part);
                    }
                    if (change.function || change.from) {
                        auto compiled = tbcr::update(change.table, records, nullptr);
                        if (!compiled)
                            throw Refused(compiled.error().message, compiled.error().code);
                        push(change, tbcr_assignment(change, std::move(compiled.value())),
                             change.function ? "set" : "from");
                    }
                    break;
                }
                case Change::Kind::TbcrAppend: {
                    const auto resolved = writes(change);
                    std::optional<uint32_t> place;
                    if (const auto* own = change.place_from) {

                        const auto& given = resolved[change.place_write].values.front();
                        if (given.kind() != core::ValueKind::UnsignedInteger)
                            throw Refused(change.writes[change.place_write].part + " must be a whole number");
                        const auto value = given.as_unsigned();
                        if (value < *own->first_record || value > change.place_last)
                            throw Refused(change.writes[change.place_write].part + ": " +
                                          std::to_string(value) + " has no place in this table; it holds " +
                                          std::to_string(*own->first_record) + " to " +
                                          std::to_string(change.place_last));
                        place = static_cast<uint32_t>(value - *own->first_record);
                    }
                    auto compiled = tbcr::append(change.table, resolved, change.append_id, change.from, place);
                    if (!compiled)
                        throw Refused(compiled.error().message, compiled.error().code);
                    push(change, tbcr_assignment(change, std::move(compiled.value())), {});
                    break;
                }
                }
                return 0;
            });
        }
    } catch (const Refused& e) {
        return refused(e.code, e.what());
    } catch (const std::exception& e) {
        return refused(ErrorCode::Internal, e.what());
    }
    return {};
}

}
