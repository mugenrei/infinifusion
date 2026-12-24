#include "host/definitions.hpp"
#include "core/path_identity.hpp"
#include "core/table_patch.hpp"
#include "formats/tbcr_schema.hpp"
#include "host/description.hpp"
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
namespace ids = formats::ids;
using J = json::Value;
using core::ErrorCode;

constexpr std::array<Service, 10> all_services{{
    {"unreal.object"},
    {"unreal.data_table"},
    {"unreal.console_variable"},
    {"unreal.material"},
    {"smtvv.script_message"},
    {"smtvv.tbcr"},
    {"smtvv.unit_cap"},
    {"smtvv.event_flag", "smtvv.tbcr"},
    {"smtvv.event_script", "unreal.data_table", "smtvv.script_message"},
    {"smtvv.mission_data", "smtvv.tbcr", "smtvv.script_message"},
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

std::string site_text(const ids::Space& space) {
    if (space.name == "mission_id")
        return "smtvv.mission_data";
    if (space.name == "event_flag")
        return "smtvv.event_flag";
    const auto& site = space.defined_by;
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
    const auto* defined = ids::defined_at(site);
    return defined ? defined : ids::referenced_at(site);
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

    void declare(const Set::Symbol& s, const ids::Space* space, std::optional<uint64_t> prefer,
                 const std::string& where) {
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
                if (prefer && declaration.prefer && *prefer != *declaration.prefer)
                    throw Refused(where + ": $id " + in_quotes(s.name) + " prefers " + std::to_string(*prefer) +
                                  " here but " + std::to_string(*declaration.prefer) + " at " + declaration.where);
                if (prefer)
                    declaration.prefer = prefer;
                return;
            }
        set.declarations_.push_back({set.mod_, s.name, space, prefer, where});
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
              const Set::Symbol* mission = {}, const ids::Space* holds = {}) {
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

        std::string operation = "upsert";
        if (const auto remove = fields.flag("remove")) {
            if (!*remove)
                throw Refused(where + ": remove takes only true; leave it out to keep the " + key);
            for (const auto* field : {"from", "set", "before", "after"})
                if (fields.find(field))
                    throw Refused(where + ": a removed " + key + " takes no " + field);
            operation = "remove";
        } else if (fields.find("from"))
            operation = "clone:" + entry_name("from", fields.text("from"));
        const bool removed = operation == "remove";
        if (const auto [seen, first] = rows_removed.try_emplace(
                core::name_key(std::string(service) + ' ' + object + ' ' + row_name), removed);
            !first && seen->second != removed)
            throw Refused(where + ": this mod both sets and removes it");
        const ids::Site row_site{ids::Site::Kind::TableRow, object, 0, {}};
        const ids::Space* declared{};
        if (row_label) {
            declared = ids::defined_at(row_site);
            if (declared && operation == "remove")
                throw Refused(where + ": a " + key + " created with $id cannot be removed");
            if (declared)
                declare(*row_label, declared, prefer, where);
            else
                use(*row_label, ids::referenced_at(row_site), where, prefer.has_value());
        } else if (uint64_t number{}; table && operation != "remove" && decimal(row_name, number))
            claim(ids::defined_at(row_site), number, where);
        const auto add = [&](std::string property, std::string text, std::string part) {
            Set::Change change;
            change.definition = definition;
            change.where = where;
            change.part = std::move(part);
            change.locator = {table ? "unreal.data_table" : "smtvv.script_message", object,
                              row_label ? std::string{} : row_name, guard};
            change.row_label = mission ? *mission : row_label;
            change.property = std::move(property);
            change.value = core::Value::string(std::move(text));
            set.changes_.push_back(std::move(change));
        };
        add("Operation", operation, {});
        if (fields.find("before") && fields.find("after"))
            throw Refused(where + ": give before or after, not both");
        for (const std::string side : {"before", "after"})
            if (fields.find(side)) {
                const auto neighbour = entry_name(side, fields.text(side));
                if (core::name_key(neighbour) == core::name_key(row_name))
                    throw Refused(where + ": " + side + " names the row itself");
                add("Place", side + ":" + neighbour, side);
            }
        if (!needs.empty())
            add("Needs", needs, {});

        if (declared)
            for (const auto& free : declared->free_entry)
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
        declare(own, ids::space("event_flag"), {}, change.where);
        change.writes.push_back(
            {{"name", {}, 0, tbcr::write_unique_name, {core::Value::string(change.append_id)}}, {}, {{}}});
        change.writes.push_back(
            {{"id", {}, 0, tbcr::write_unique_in_asset, {core::Value::unsigned_integer(0)}}, {}, {own}});
        set.changes_.push_back(std::move(change));
    }

    void mission(const J& description) {
        const Fields fields(description, "smtvv.mission_data",
                            {"name", "title", "client", "description", "help", "items", "rewards", "macca",
                             "exp", "level", "map"});
        const auto name = fields.text("name");
        const auto number = [](int64_t n) {
            return J(json::Number{std::to_string(n)});
        };
        const auto text = [](std::string value) {
            return J(std::move(value));
        };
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
        const auto id = [&](const std::string& label) {
            return J(J::Object{{"$id", text(label)}});
        };
        for (const auto& [end, column] :
             {std::pair{"_accepted", "entry_flag"}, std::pair{"_ready", "conditions_flag"},
              std::pair{"_completed", "completion_flags"}}) {
            if (column == std::string_view("conditions_flag") && !fields.find("items"))
                continue;
            flag(J(J::Object{{"name", text(name + end)}}));
            record_values.emplace_back(column, id(name + end));
        }
        record(J(J::Object{{"asset", text("mission")},
                           {"table", text("missions")},
                           {"entry", id(name)},
                           {"set", J(std::move(record_values))}}));

        const Set::Symbol own{name};
        const auto say = [&](std::string_view kind, J value) {
            rows(
                J(J::Object{{"asset", text("/Game/Blueprints/Gamedata/BinTable/Mission/MissionInfo")},
                            {"label", text("NotUsed_mis_info_{mission}_" + std::string(kind))},
                            {"set", J(J::Object{{"MessageTextPages",
                                                 J(J::Array{J(J::Object{{"$type", text("text")},
                                                                        {"value", std::move(value)}})})}})}}),
                false, {}, &own);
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

    void object(const J& description) {
        const Fields fields(description, "unreal.object",
                            {"object", "class", "defaults", "component", "set", "persistent", "restore"});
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
        changes(fields, "property paths such as Speed or RelativeScale3D.X",
                [&](auto& change, const auto& name, const J& input) {
                    change.locator = {"unreal.object", path, part, fields.optional_text("class")};
                    change.property = name;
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

    template <class F> void changes(const Fields& fields, const std::string& takes, F&& fill) {
        const auto persistent = fields.flag("persistent").value_or(false);
        const auto restore = fields.flag("restore").value_or(true);
        const auto* given = fields.find("set");
        if (!given || !given->object() || given->object()->empty())
            throw Refused("set is required: an object of " + takes + ", and values");
        std::set<std::string_view> names;
        for (const auto& [name, input] : *given->object()) {
            const auto where = "set." + name;
            if (name.empty())
                throw Refused("set takes " + takes);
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
            change.drift = persistent ? core::DriftPolicy::PersistentOverlay : core::DriftPolicy::PreserveExternalChange;
            change.restore = restore ? core::RestorePolicy::Required : core::RestorePolicy::NoRestore;
            set.changes_.push_back(std::move(change));
        }
    }

    void record(const J& description) {
        const Fields fields(description, "smtvv.tbcr",
                            {"asset", "table", "entry", "id", "record_size", "set", "expect", "raw"});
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
        const auto field_site = [&](const std::string& field, bool defining) -> const ids::Space* {
            if (!known_table || field.empty())
                return nullptr;
            const ids::Site site{ids::Site::Kind::TbcrField, asset_path, table_index, field};
            return defining ? ids::defined_at(site) : site_space(site);
        };
        const ids::Site record_site{ids::Site::Kind::TbcrRecord, asset_path, table_index, {}};
        const ids::Space* declared_record{};
        const auto* entry = fields.find("entry");
        if (entry) {
            change.kind = Set::Change::Kind::TbcrUpdate;
            if (fields.find("id"))
                throw Refused("id names a new record; a change to an existing record is named by entry");
            std::optional<uint64_t> prefer;
            if (auto s = label(*entry, prefer)) {
                change.where = "entry " + described(*s);
                declared_record = known_table ? ids::defined_at(record_site) : nullptr;
                if (declared_record)
                    declare(*s, declared_record, prefer, change.where);
                else
                    use(*s, known_table ? site_space(record_site) : nullptr, change.where, prefer.has_value());
                change.record_label = std::move(s);
            } else {
                change.record = u32(*entry, "entry");
                change.where = "entry " + std::to_string(change.record);
                if (known_table)
                    claim(ids::defined_at(record_site), change.record, change.where);
            }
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
        const auto add_values = [&](Set::Write& write, const J& input, const std::string& where) {
            const auto add = [&](const J& value, bool single) {
                std::optional<uint64_t> prefer;
                auto s = label(value, prefer);
                if (!s) {
                    write.write.values.push_back(within(where, [&] { return values::value(value); }));
                    write.labels.emplace_back();
                    const auto& added = write.write.values.back();
                    if (single && !update && added.kind() == core::ValueKind::UnsignedInteger)
                        claim(field_site(write.write.field, true), added.as_unsigned(), where);
                    return;
                }

                const auto* creates = update || write.write.field.empty() ? nullptr : field_site(write.write.field, true);
                if (creates) {
                    declare(*s, creates, prefer, where);
                    write.write.flags |= tbcr::write_unique;
                } else
                    use(*s, field_site(write.write.field, false), where, prefer.has_value());
                write.write.values.push_back(core::Value::unsigned_integer(0));
                write.labels.push_back(std::move(s));
            };
            if (const auto* list = input.array()) {
                if (list->empty())
                    throw Refused(where + ": give at least one value");
                for (const auto& value : *list)
                    add(value, list->size() == 1);
            } else
                add(input, true);
        };
        if (const auto* named = fields.find("set")) {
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
                change.writes.push_back(std::move(write));
            }
        }
        if (change.writes.empty())
            throw Refused(change.where + ": give set or raw with at least one field");

        if (const auto* expected = fields.find("expect")) {
            if (!update || declared_record)
                throw Refused(change.where + ": a new record has no values to expect");
            if (!expected->object())
                throw Refused(change.where + ": expect must be an object of field names and values");
            std::set<std::string_view> names;
            for (const auto& [name, input] : *expected->object()) {
                const auto where = change.where + ": expect." + name;
                if (name.empty())
                    throw Refused(change.where + ": expect takes the table's field names");
                if (!names.insert(name).second)
                    throw Refused(where + " appears twice");
                Set::Write check;
                check.write.field = name;
                check.part = "expect." + name;
                check.write.flags = tbcr::write_expect;
                add_values(check, input, where);
                change.writes.push_back(std::move(check));
            }
        }

        if (declared_record)
            for (const auto& expected : declared_record->free_entry) {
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
                                  std::span<const ids::Declaration> elsewhere) {
    *this = {};
    mod_ = std::move(mod);
    Parser parser{*this};
    try {
        for (; parser.definition < inputs.size(); ++parser.definition) {
            const auto& input = inputs[parser.definition];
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
            else if (input.service == "smtvv.tbcr")
                parser.record(*input.description);
            else if (input.service == "smtvv.unit_cap")
                parser.contribution(*input.description);
            else if (input.service == "smtvv.event_flag")
                parser.flag(*input.description);
            else if (input.service == "smtvv.event_script")
                parser.script(*input.description);
            else if (input.service == "smtvv.mission_data")
                parser.mission(*input.description);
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

std::optional<Failure> Set::compile(std::span<const std::optional<std::uint64_t>> numbers,
                                    std::vector<core::Assignment>& out,
                                    std::vector<std::uint32_t>& definition_of) const {
    if (numbers.size() != declarations_.size())
        return Failure{whole_set, ErrorCode::Internal, "$id numbers do not match the declarations"};
    const auto number = [&](const Symbol& s) {
        for (std::size_t i = 0; i < declarations_.size(); ++i)
            if (declarations_[i].name == s.name && numbers[i])
                return *numbers[i];
        throw Refused("$id " + in_quotes(s.name) + " has no number", ErrorCode::Internal);
    };
    const auto first = out.size();
    std::size_t at{};
    try {
        const auto push = [&](const Change& change, core::Assignment assignment, std::string label) {
            assignment.label = std::move(label);
            out.push_back(std::move(assignment));
            definition_of.push_back(static_cast<std::uint32_t>(change.definition));
        };
        const auto path = [](const std::string& text) {
            auto parsed = core::PropertyPath::parse(text);
            if (!parsed)
                throw Refused(parsed.error().message, parsed.error().code);
            return std::move(parsed.value());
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
        for (; at < changes_.size(); ++at) {
            const auto& change = changes_[at];
            within(change.where, [&] {
                switch (change.kind) {
                case Change::Kind::Assign: {
                    core::Assignment assignment;
                    assignment.locator = change.locator;
                    assignment.path = path(change.property);
                    assignment.value = change.value;
                    if (change.value_label)
                        assignment.value = core::Value::string(std::to_string(number(*change.value_label)));
                    if (change.row_label && assignment.locator.row.empty())
                        assignment.locator.row = std::to_string(number(*change.row_label));
                    else if (change.row_label) {
                        const auto n = std::to_string(number(*change.row_label));

                        constexpr std::string_view mark = "{mission}";
                        assignment.locator.row =
                            filled(assignment.locator.row, mark,
                                   std::string(n.size() < 4 ? 4 - n.size() : 0, '0') + n);
                        assignment.value = core::Value::string(filled(change.value.as_string(), mark, n));
                    }
                    assignment.drift_policy = change.drift;
                    assignment.restore_policy = change.restore;
                    push(change, std::move(assignment), change.part);
                    break;
                }
                case Change::Kind::TbcrUpdate: {
                    const auto record = change.record_label
                                            ? number(*change.record_label)
                                            : static_cast<uint64_t>(change.record);
                    if (record > UINT32_MAX)
                        throw Refused("entry " + std::to_string(record) + " is beyond a record index");

                    std::vector<std::pair<uint64_t, uint64_t>> planes[2];
                    const auto resolved = writes(change);
                    for (std::size_t w = 0; w < resolved.size(); ++w) {
                        const auto& write = resolved[w];
                        auto compiled = tbcr::update(change.table, static_cast<uint32_t>(record), write);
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
                    break;
                }
                case Change::Kind::TbcrAppend: {
                    auto compiled = tbcr::append(change.table, writes(change), change.append_id);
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
        out.resize(first);
        definition_of.resize(first);
        return Failure{at < changes_.size() ? changes_[at].definition : whole_set, e.code, e.what()};
    } catch (const std::exception& e) {
        out.resize(first);
        definition_of.resize(first);
        return Failure{at < changes_.size() ? changes_[at].definition : whole_set, ErrorCode::Internal, e.what()};
    }
    return {};
}

}
