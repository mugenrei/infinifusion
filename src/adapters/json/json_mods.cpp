#include "adapters/json/json_mods.hpp"
#include "platform/filesystem.hpp"
#include "adapters/json/property_values.hpp"
#include "formats/json.hpp"
#include "formats/tbcr_schema.hpp"
#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <fstream>
#include <iterator>
#include <limits>
#include <set>
#include <stdexcept>
#include <tuple>

namespace infinifusion::json_mods {
namespace {
namespace j = infinifusion::json;
namespace ids = infinifusion::formats::ids;
IF_String span(const std::string& s) {
    if (s.size() > UINT32_MAX)
        throw std::length_error("string cannot be represented by IF_String");
    return {s.data(), static_cast<uint32_t>(s.size())};
}
std::string lower(std::string s) {
    for (auto& c : s)
        if (c >= 'A' && c <= 'Z')
            c += 32;
    return s;
}
std::string path_text(const std::filesystem::path& p) {
    const auto s = p.generic_u8string();
    return {reinterpret_cast<const char*>(s.data()), s.size()};
}
std::string required(const j::Value& v, const char* key) {
    const auto* member = v.find(key);
    const auto* s = member ? member->string() : nullptr;
    if (!s || s->empty() || s->find('\0') != std::string::npos)
        throw std::runtime_error(std::string("required nonempty string: ") + key);
    return *s;
}
std::string optional(const j::Value& v, const char* key) {
    const auto* member = v.find(key);
    if (!member)
        return {};
    const auto* s = member->string();
    if (!s || s->find('\0') != std::string::npos)
        throw std::runtime_error(std::string("invalid string: ") + key);
    return *s;
}
int64_t integer(const j::Value& v) {
    const auto* n = v.number();
    if (!n)
        throw std::runtime_error("expected integer token");
    int64_t result{};
    const auto r = std::from_chars(n->text.data(), n->text.data() + n->text.size(), result);
    if (r.ec != std::errc{} || r.ptr != n->text.data() + n->text.size())
        throw std::runtime_error("invalid/out-of-range integer token");
    return result;
}
void schema(const j::Value& v) {
    const auto* n = v.find("schema_version");
    if (!v.object() || !n || integer(*n) != 1)
        throw std::runtime_error("schema_version must be integer 1");
}
bool symbolic(const j::Value& v) {
    return v.object() && v.find("$id");
}
Value value(const j::Value& v) {
    if (symbolic(v))
        throw std::runtime_error("$id is not supported in this value");
    Value out;
    if (auto b = v.boolean()) {
        out.kind = IF_BOOL;
        out.unsigned_integer = *b;
    } else if (auto s = v.string()) {
        out.kind = IF_ENUM;
        out.text = *s;
    } else if (auto n = v.number()) {
        const auto begin = n->text.data(), end = begin + n->text.size();
        if (n->text.find_first_of(".eE") != std::string::npos) {
            out.kind = IF_FLOAT64;
            auto r = std::from_chars(begin, end, out.number);
            if (r.ec != std::errc{} || r.ptr != end || !std::isfinite(out.number))
                throw std::runtime_error("non-finite/out-of-range number");
        } else if (n->text.starts_with('-')) {
            out.kind = IF_INT64;
            out.integer = integer(v);
        } else {
            out.kind = IF_UINT64;
            auto r = std::from_chars(begin, end, out.unsigned_integer);
            if (r.ec != std::errc{} || r.ptr != end)
                throw std::runtime_error("integer exceeds uint64");
        }
    } else if (v.object() || v.array()) {
        out.kind = IF_BYTES;
        out.text = property_text(v);
    } else
        throw std::runtime_error("object value must be a scalar or typed reflected value");
    if (out.text.find('\0') != std::string::npos)
        throw std::runtime_error("text contains NUL");
    return out;
}

std::optional<Symbol> symbol(const j::Value& v, std::optional<uint64_t>& prefer) {
    if (!symbolic(v))
        return {};
    for (const auto& [member, ignored] : *v.object())
        if (member != "$id" && member != "prefer")
            throw std::runtime_error("unknown member in $id: " + member);
    Symbol out{required(v, "$id")};
    if (const auto* wanted = v.find("prefer")) {
        const auto n = integer(*wanted);
        if (n < 0)
            throw std::runtime_error("prefer must be a whole number");
        prefer = static_cast<uint64_t>(n);
    }
    return out;
}
std::string describe(const Symbol& s) {
    return "{$id " + s.name + "}";
}

std::string site_text(const ids::Site& site) {
    const std::string asset(site.asset.substr(site.asset.rfind('.') + 1));
    switch (site.kind) {
    case ids::Site::Kind::TableRow:
        return "a row name of " + asset;
    case ids::Site::Kind::TbcrRecord:
        return "entry.index of " + asset + " table " + std::to_string(site.table);
    default:
        return "field " + std::string(site.field) + " of a record appended to " + asset + " table " +
               std::to_string(site.table);
    }
}
bool decimal(std::string_view text, uint64_t& out) {
    return !text.empty() && std::all_of(text.begin(), text.end(), [](char c) { return c >= '0' && c <= '9'; }) &&
           std::from_chars(text.data(), text.data() + text.size(), out).ptr == text.data() + text.size();
}
bool within(const std::filesystem::path& file, const std::filesystem::path& root) {
    const auto relative = platform::canonical_path(file).lexically_relative(platform::canonical_path(root));
    return !relative.empty() && !relative.is_absolute() && *relative.begin() != "..";
}
j::Value read(const std::filesystem::path& p, Candidate& result) {
    const auto size = std::filesystem::file_size(p);
    if (size > std::numeric_limits<std::size_t>::max() ||
        size > static_cast<std::uintmax_t>(std::numeric_limits<std::streamsize>::max()))
        throw std::length_error("JSON file cannot be represented by this filesystem reader");
    std::ifstream stream(p, std::ios::binary);
    if (!stream)
        throw std::runtime_error("cannot open JSON file");
    std::string text(static_cast<std::size_t>(size), '\0');
    stream.read(text.data(), text.size());
    if (!stream || stream.peek() != std::char_traits<char>::eof())
        throw std::runtime_error("file changed while reading");
    const auto path = path_text(p);
    result.fingerprint.append(std::to_string(path.size())).append(":").append(path);
    result.fingerprint.append(std::to_string(text.size())).append(":").append(text);
    auto parsed = j::parse(text);
    if (!parsed.value)
        throw std::runtime_error(parsed.error ? parsed.error->message + " at line " +
                                                    std::to_string(parsed.error->line)
                                              : "invalid JSON");
    return std::move(*parsed.value);
}

uint32_t status_level(const IF_Status& status) {
    return status.error && status.state != IF_WAITING_TARGET && status.state != IF_WAITING_RUNTIME ? 2u : 1u;
}
std::string write_label(const Edit::TbcrWrite& write, std::size_t index) {
    return " write[" + std::to_string(index) + "] " +
           (write.property.empty() ? "offset=" + std::to_string(write.offset) + " type=" + write.type
                                   : "property=" + write.property) +
           (write.flags & IF_TBCR_WRITE_EXPECT ? " (expected free entry)" : "");
}

struct Symbols {
    Mod& mod;
    std::vector<std::tuple<std::string, const ids::Space*, std::string>> uses;

    void declare(const Symbol& s, const ids::Space* space, std::optional<uint64_t> prefer,
                 const std::string& where) {
        if (prefer && (*prefer < space->minimum || *prefer > space->maximum))
            throw std::runtime_error(where + ": prefer " + std::to_string(*prefer) + " is outside the valid " +
                                     std::string(space->name) + " range " + std::to_string(space->minimum) +
                                     ".." + std::to_string(space->maximum));
        for (auto& declaration : mod.declarations)
            if (declaration.name == s.name) {
                if (declaration.space != space)
                    throw std::runtime_error(where + ": $id \"" + s.name + "\" creates a " +
                                             std::string(space->name) + " here but a " +
                                             std::string(declaration.space->name) + " at " + declaration.where);
                if (prefer && declaration.prefer && *prefer != *declaration.prefer)
                    throw std::runtime_error(where + ": $id \"" + s.name + "\" prefers " +
                                             std::to_string(*prefer) + " here but " +
                                             std::to_string(*declaration.prefer) + " at " + declaration.where);
                if (prefer)
                    declaration.prefer = prefer;
                return;
            }
        mod.declarations.push_back({mod.id, s.name, space, prefer, where});
    }
    void use(const Symbol& s, const ids::Space* space, const std::string& where, bool prefer) {
        if (prefer)
            throw std::runtime_error(where + ": prefer belongs where the entry is created");
        uses.emplace_back(s.name, space, where);
    }
    void claim(const ids::Space* space, uint64_t value, const std::string& where) {
        if (space && ids::is_claim(*space, value))
            mod.claims.push_back({mod.id, space, value, where});
    }
    void finish() const {
        for (const auto& [name, space, where] : uses) {
            const auto found = std::find_if(mod.declarations.begin(), mod.declarations.end(),
                                            [&](const auto& declaration) { return declaration.name == name; });
            if (found == mod.declarations.end())
                throw std::runtime_error(where + ": $id \"" + name +
                                         "\" is only referred to; nothing in this mod creates it. Use the same "
                                         "label where the entry is defined" +
                                         (space ? " (" + site_text(space->defined_by) + ")" : std::string{}));
            if (space && space != found->space)
                throw std::runtime_error(where + ": $id \"" + name + "\" is a " + std::string(found->space->name) +
                                         " but this field holds a " + std::string(space->name));
        }
    }
};
const ids::Space* site_space(const ids::Site& site) {
    const auto* defined = ids::defined_at(site);
    return defined ? defined : ids::referenced_at(site);
}

bool load_mod(const std::filesystem::path& directory, const std::filesystem::path& folder, uint32_t flags,
              Candidate& result, Mod& mod, std::string& source) {
    source = path_text(folder / "mod.json");
    if (!within(folder, directory) || !within(folder / "mod.json", folder))
        throw std::runtime_error("manifest/mod escapes configured root");
    const auto manifest = read(folder / "mod.json", result);
    schema(manifest);
    if (const auto* enabled = manifest.find("enabled")) {
        if (!enabled->boolean())
            throw std::runtime_error("enabled must be boolean");
        if (!*enabled->boolean())
            return false;
    }
    mod.id = lower(required(manifest, "id"));
    mod.name = optional(manifest, "name");
    if (mod.name.empty())
        mod.name = mod.id;
    if (const auto* priority = manifest.find("priority")) {
        auto n = integer(*priority);
        if (n < INT32_MIN || n > INT32_MAX)
            throw std::runtime_error("priority exceeds int32");
        mod.priority = static_cast<int32_t>(n);
    }
    Symbols symbols{mod, {}};
    const auto* patches = manifest.find("patches");
    if (!patches || !patches->array())
        throw std::runtime_error("patches must be array");
    for (const auto& file : *patches->array()) {
        if (!file.string() || file.string()->empty() || file.string()->find('\0') != std::string::npos)
            throw std::runtime_error("patch path must be nonempty string");
        const auto& utf8 = *file.string();
        const auto relative = std::filesystem::path(
            std::u8string_view(reinterpret_cast<const char8_t*>(utf8.data()), utf8.size()));
        const auto path = folder / relative;
        if (relative.has_root_path() || !std::filesystem::is_regular_file(path) || !within(path, folder))
            throw std::runtime_error("patch missing or escapes mod directory");
        source = path_text(path);
        const auto patch = read(path, result);
        schema(patch);
        const auto type = required(patch, "asset_type");
        if (type == "tbcr") {
            for (const auto& [key, ignored] : *patch.object())
                if (key != "schema_version" && key != "asset_type" && key != "asset" && key != "restore_policy" &&
                    key != "edits")
                    throw std::runtime_error("unknown/unsupported tbcr patch field: " + key);
            const auto asset = required(patch, "asset");
            refuse_localized_path(asset);
            const auto asset_path = formats::tbcr::canonical_asset(asset);
            const auto* asset_schema = formats::tbcr::asset(asset);
            const auto restore = optional(patch, "restore_policy");
            if (!restore.empty() && restore != "required")
                throw std::runtime_error("tbcr restore_policy must be required");
            const auto* list = patch.find("edits");
            if (!list || !list->array())
                throw std::runtime_error("tbcr edits must be array");
            std::size_t edit_index{};
            for (const auto& item : *list->array()) {
                if (!item.object())
                    throw std::runtime_error("tbcr edit must be object");
                if (item.find("op"))
                    throw std::runtime_error("tbcr edits take no op: an edit with entry changes that record, "
                                             "one without entry appends a record");
                Edit edit;
                edit.tbcr = true;
                edit.object = asset;
                edit.tbcr_update = item.find("entry") != nullptr;
                const std::string op = edit.tbcr_update ? "update" : "append";
                edit.tbcr_id = required(item, "id");
                edit.provenance = source + ": edit[" + std::to_string(edit_index++) + "] " + op;
                if (!edit.tbcr_id.empty())
                    edit.provenance += " id=" + edit.tbcr_id;
                edit.flags = IF_PERSISTENT_OVERLAY;
                for (const auto& previous : mod.edits)
                    if (previous.tbcr && !edit.tbcr_id.empty() && previous.tbcr_id == edit.tbcr_id)
                        throw std::runtime_error("duplicate tbcr edit id: " + edit.tbcr_id);
                for (const auto& [key, ignored] : *item.object())
                    if (key != "id" && key != "table" && key != "record_size" && key != "writes" && key != "entry")
                        throw std::runtime_error("unknown/unsupported tbcr edit field: " + key);
                const auto bounded = [&](const j::Value& v) {
                    const auto n = integer(v);
                    if (n < 0 || n > UINT32_MAX)
                        throw std::runtime_error("tbcr index/size out of range");
                    return static_cast<uint32_t>(n);
                };
                const auto* table_id = item.find("table");
                if (!table_id)
                    throw std::runtime_error("tbcr table required");
                if (table_id->string())
                    edit.table_alias = required(item, "table");
                else
                    edit.table_index = bounded(*table_id);
                if (const auto* size = item.find("record_size"))
                    edit.record_size = bounded(*size);

                const auto* table_schema = asset_schema && !edit.table_alias.empty()
                                               ? formats::tbcr::table(*asset_schema, edit.table_alias)
                                               : nullptr;
                const bool known_table = edit.table_alias.empty() || table_schema;
                const uint32_t table = table_schema ? table_schema->index : edit.table_index;
                const auto record_site = [&]() -> const ids::Space* {
                    return known_table ? site_space({ids::Site::Kind::TbcrRecord, asset_path, table, {}}) : nullptr;
                };
                const auto field_site = [&](const std::string& field, bool defining) -> const ids::Space* {
                    if (!known_table || field.empty())
                        return nullptr;
                    const ids::Site site{ids::Site::Kind::TbcrField, asset_path, table, field};
                    return defining ? ids::defined_at(site) : site_space(site);
                };
                const ids::Space* declared_record{};
                if (edit.tbcr_update) {
                    const auto* entry = item.find("entry");
                    if (!entry || !entry->object() || entry->object()->size() != 1 || !entry->find("index"))
                        throw std::runtime_error(edit.provenance + ": tbcr update entry must contain only index");
                    const auto& index = *entry->find("index");
                    std::optional<uint64_t> prefer;
                    if (auto s = symbol(index, prefer)) {
                        edit.provenance += " entry[" + describe(*s) + "]";
                        declared_record = known_table ? ids::defined_at({ids::Site::Kind::TbcrRecord,
                                                                         asset_path, table, {}})
                                                      : nullptr;
                        if (declared_record)
                            symbols.declare(*s, declared_record, prefer, edit.provenance);
                        else
                            symbols.use(*s, record_site(), edit.provenance, prefer.has_value());
                        edit.index_symbol = std::move(s);
                    } else {
                        edit.record_index = bounded(index);
                        edit.provenance += " entry[" + std::to_string(edit.record_index) + "]";
                        if (known_table)
                            symbols.claim(ids::defined_at({ids::Site::Kind::TbcrRecord, asset_path, table, {}}),
                                          edit.record_index, edit.provenance);
                    }
                }
                const auto* writes = item.find("writes");
                if (!writes || !writes->array() || writes->array()->empty())
                    throw std::runtime_error("tbcr requires nonempty writes");
                for (const auto& input : *writes->array()) {
                    if (!input.object())
                        throw std::runtime_error("tbcr write must be object");
                    for (const auto& [key, ignored] : *input.object())
                        if (key != "property" && key != "type" && key != "offset" && key != "value")
                            throw std::runtime_error("unknown/unsupported tbcr write field: " + key);
                    Edit::TbcrWrite write;
                    if (input.find("property")) {
                        write.property = required(input, "property");
                        if (input.find("offset") || input.find("type"))
                            throw std::runtime_error("named write cannot specify offset/type");
                    } else {
                        write.type = required(input, "type");
                        const auto* offset = input.find("offset");
                        if (!offset || !edit.record_size)
                            throw std::runtime_error("raw write needs offset and record_size");
                        write.offset = bounded(*offset);
                    }
                    const auto* values = input.find("value");
                    if (!values)
                        throw std::runtime_error("tbcr write value required");
                    const auto where = edit.provenance + " " +
                                       (write.property.empty() ? "offset " + std::to_string(write.offset)
                                                               : write.property);
                    const auto add = [&](const j::Value& v, bool single) {
                        std::optional<uint64_t> prefer;
                        auto s = symbol(v, prefer);
                        if (!s) {
                            write.values.push_back(value(v));
                            const auto& added = write.values.back();
                            if (single && !edit.tbcr_update && added.kind == IF_UINT64)
                                symbols.claim(field_site(write.property, true), added.unsigned_integer, where);
                            return;
                        }

                        const auto* creates =
                            edit.tbcr_update || write.property.empty() ? nullptr : field_site(write.property, true);
                        if (creates) {
                            symbols.declare(*s, creates, prefer, where);
                            write.flags |= IF_TBCR_WRITE_UNIQUE;
                        } else
                            symbols.use(*s, field_site(write.property, false), where, prefer.has_value());
                        Value out;
                        out.kind = IF_UINT64;
                        out.symbol = std::move(s);
                        write.values.push_back(std::move(out));
                    };
                    if (values->array()) {
                        if (values->array()->empty())
                            throw std::runtime_error("tbcr value array size invalid");
                        for (const auto& v : *values->array())
                            add(v, values->array()->size() == 1);
                    } else
                        add(*values, true);
                    edit.writes.push_back(std::move(write));
                }

                if (declared_record)
                    for (const auto& expected : declared_record->free_entry) {
                        Edit::TbcrWrite check;
                        check.property = std::string(expected.field);
                        check.flags = IF_TBCR_WRITE_EXPECT;
                        const auto parsed = j::parse(expected.json);
                        check.values.push_back(value(*parsed.value));
                        edit.writes.push_back(std::move(check));
                    }
                mod.edits.push_back(std::move(edit));
            }
            continue;
        }
        if (type == "unit_cap") {
            for (const auto& [key, ignored] : *patch.object())
                if (key != "schema_version" && key != "asset_type" && key != "contributions")
                    throw std::runtime_error("unknown/unsupported unit_cap patch field: " + key);
            const auto* list = patch.find("contributions");
            if (!list || !list->array())
                throw std::runtime_error("unit_cap contributions must be array");
            std::set<std::pair<std::string, std::string>> named;
            for (const auto& item : *list->array()) {
                if (!item.object())
                    throw std::runtime_error(source + ": unit_cap contribution must be object");
                const auto name = required(item, "name");
                const auto stat = required(item, "stat");
                const auto where = source + ": contribution[" + name + "]";
                if (!named.emplace(stat, name).second)
                    throw std::runtime_error(where + ": the same stat and name appear twice");
                if (!item.find("amount") && !item.find("percent"))
                    throw std::runtime_error(where + ": amount or percent is required");

                static constexpr std::array<std::string_view, 2> keys{"amount", "percent"};
                std::string rule;
                for (const auto key : keys)
                    if (const auto* input = item.find(std::string(key)))
                        rule += (rule.empty() ? "" : ",") + std::string(key) + "=" + std::to_string(integer(*input));
                for (const auto& [key, ignored] : *item.object())
                    if (key != "name" && key != "stat" && std::find(keys.begin(), keys.end(), key) == keys.end())
                        throw std::runtime_error(where + ": unknown field " + key +
                                                 " (conditions are smtvv.unit_cap callbacks in Lua or native code)");
                Edit edit;
                edit.provider = "smtvv.unit_cap";
                edit.object = stat;
                edit.row = name;
                edit.property = "Contribution";
                edit.value.kind = IF_STRING;
                edit.value.text = std::move(rule);
                edit.provenance = where;
                mod.edits.push_back(std::move(edit));
            }
            continue;
        }
        const bool message = type == "script_message";
        const bool table = type == "data_table";
        if (!message && !table && type != "object" && type != "blueprint_properties")
            throw std::runtime_error("unsupported asset_type: " + type);
        const auto object = required(patch, table ? "table" : message ? "asset" : "object");
        refuse_localized_path(object);
        const auto guard = optional(patch, table ? "row_struct" : "class");
        if ((table && !patch.find("rows")) || (message && !patch.find("definitions")))
            throw std::runtime_error("asset definitions require rows (data_table) or definitions "
                                     "(script_message); edits is not supported");
        if ((table && patch.find("rows")) || (message && patch.find("definitions"))) {
            const auto policy = optional(patch, "restore_policy");
            if (!policy.empty() && policy != "required")
                throw std::runtime_error("source definitions restore logical ownership; "
                                         "restore_policy must be required or omitted");
            if (patch.find("edits"))
                throw std::runtime_error("data_table uses rows or edits, not both");
            const auto* rows = patch.find(table ? "rows" : "definitions")->array();
            if (!rows)
                throw std::runtime_error("data_table rows must be array");
            const ids::Site row_site{ids::Site::Kind::TableRow, object, 0, {}};
            for (const auto& row : *rows) {
                const char* key = table ? "row" : "label";
                std::optional<uint64_t> prefer;
                std::optional<Symbol> row_symbol;
                std::string row_name;
                if (const auto* named = row.find(key); named && symbolic(*named)) {
                    row_symbol = symbol(*named, prefer);
                    row_name = describe(*row_symbol);
                } else
                    row_name = required(row, key);

                const auto where = source + ": row[" + row_name + "]";
                auto op = optional(row, "op");
                if (!op.empty() && op != "remove")
                    throw std::runtime_error(where + ": op takes only \"remove\"; leave it out to set the " +
                                             key + " (updated if it exists, added if not), give from to copy one");
                if (row.find("from")) {
                    if (!op.empty())
                        throw std::runtime_error(where + ": from copies an entry and cannot be removed");
                    op = "clone:" + required(row, "from");
                } else if (op.empty())
                    op = "upsert";
                const ids::Space* declared{};
                if (row_symbol) {
                    declared = ids::defined_at(row_site);
                    if (declared && op == "remove")
                        throw std::runtime_error(where + ": a row created with $id cannot be removed");
                    if (declared)
                        symbols.declare(*row_symbol, declared, prefer, where);
                    else
                        symbols.use(*row_symbol, ids::referenced_at(row_site), where, prefer.has_value());
                }
                else if (uint64_t number{}; table && op != "remove" && decimal(row_name, number))
                    symbols.claim(ids::defined_at(row_site), number, where);
                auto add = [&](std::string property, std::string text) {
                    Edit edit;
                    edit.provider = table ? "unreal.table_definition" : "unreal.message_definition";
                    edit.object = object;
                    edit.guard = guard;
                    edit.row = row_name;
                    edit.row_symbol = row_symbol;
                    edit.property = std::move(property);
                    edit.value.kind = IF_STRING;
                    edit.value.text = std::move(text);
                    edit.provenance = where;
                    mod.edits.push_back(std::move(edit));
                };
                add("Operation", op);

                if (declared)
                    for (const auto& free : declared->free_entry)
                        add("ExpectedFields." + std::string(free.field), property_text(*j::parse(free.json).value));
                if (const auto* fields = row.find("fields")) {
                    if (op == "remove" || !fields->object())
                        throw std::runtime_error("row fields require object and a non-remove op");
                    std::set<std::string> names;
                    for (const auto& [name, input] : *fields->object()) {
                        if (name.empty() || name.find_first_of(".[]") != name.npos || !names.insert(name).second)
                            throw std::runtime_error("fields require unique root property names");
                        if (symbolic(input))
                            throw std::runtime_error(where + ": $id is not supported in row fields");
                        add("Fields." + name, field_text(input));
                    }
                }
            }
            continue;
        }
        const auto restore = optional(patch, "restore_policy");

        uint32_t patch_flags = flags & ~IF_PERSISTENT_OVERLAY;
        const auto drift = optional(patch, "drift_policy");
        if (drift == "persistent_overlay")
            patch_flags |= IF_PERSISTENT_OVERLAY;
        else if (!drift.empty() && drift != "preserve_external_change")
            throw std::runtime_error("drift_policy must be preserve_external_change or persistent_overlay");
        if (restore == "none")
            patch_flags |= IF_NO_RESTORE;
        else if (restore == "required")
            patch_flags &= ~IF_NO_RESTORE;
        else if (!restore.empty())
            throw std::runtime_error("restore_policy must be required or none");
        const auto* list = patch.find("edits");
        if (!list || !list->array())
            throw std::runtime_error("edits must be array");
        std::size_t index{};
        for (const auto& item : *list->array()) {
            Edit edit;
            edit.provenance = source + ": edit[" + std::to_string(index++) + "]";
            if (!item.object())
                throw std::runtime_error(edit.provenance + " must be object");
            edit.provider = "unreal.object";
            edit.object = object;
            edit.row = optional(patch, "selector");
            if (!edit.row.empty() && edit.row != "object" && edit.row != "defaults" &&
                !(edit.row.starts_with("component:") && edit.row.size() > 10))
                throw std::runtime_error("object selector must be object, defaults or component:<name>");
            edit.guard = guard;
            edit.flags = patch_flags;
            edit.property = required(item, "property");
            const auto* input = item.find("value");
            if (!input)
                throw std::runtime_error(edit.provenance + " missing value/text");
            edit.value = value(*input);
            mod.edits.push_back(std::move(edit));
        }
    }
    source = path_text(folder / "mod.json");
    symbols.finish();
    return true;
}
}
IF_Value Value::view() const {
    IF_Value v{};
    v.size = sizeof(v);
    v.kind = kind;
    v.signed_value = integer;
    v.unsigned_value = unsigned_integer;
    v.float_value = number;
    if (kind == IF_BYTES)
        v.bytes = {reinterpret_cast<const uint8_t*>(text.data()), static_cast<uint32_t>(text.size())};
    else
        v.text = span(text);
    return v;
}
IF_Assignment Edit::view() const {
    IF_Assignment a{};
    a.size = sizeof(a);
    a.flags = flags;
    a.target = {span(provider), span(object), span(row), span(guard)};
    a.property = span(property);
    a.value = value.view();
    return a;
}
Candidate load(const std::filesystem::path& directory, uint32_t flags) {
    Candidate result;
    std::vector<std::filesystem::path> folders;
    try {
        std::filesystem::create_directories(directory);
        for (const auto& entry : std::filesystem::directory_iterator(directory)) {
            if (entry.is_directory() && std::filesystem::is_regular_file(entry.path() / "mod.json"))
                folders.push_back(entry.path());
        }
    } catch (const std::exception& e) {
        result.errors.push_back({{}, {}, path_text(directory) + ": " + e.what()});
        return result;
    }
    std::sort(folders.begin(), folders.end());
    std::map<std::string, std::string> ids;
    for (const auto& folder : folders) {
        Mod mod;
        mod.ordering_key = lower(path_text(folder.filename()));
        std::string source;
        try {
            if (!load_mod(directory, folder, flags, result, mod, source))
                continue;
            if (const auto [found, added] = ids.emplace(mod.id, path_text(folder.filename())); !added)
                throw std::runtime_error("duplicate enabled mod id " + mod.id + ", also used by folder " +
                                         found->second);
            result.mods.push_back(std::move(mod));
        } catch (const std::exception& e) {
            result.errors.push_back({mod.ordering_key, mod.id.empty() ? path_text(folder.filename()) : mod.id,
                                     source + ": " + e.what()});
        }
    }
    std::sort(result.mods.begin(), result.mods.end(), [](const Mod& a, const Mod& b) {
        return std::tie(a.priority, a.ordering_key, a.id) < std::tie(b.priority, b.ordering_key, b.id);
    });
    return result;
}
Resolution resolve(std::vector<Mod>& mods, ids::Ledger& ledger) {
    std::vector<ids::Declaration> declarations;
    std::vector<ids::Claim> claims;
    for (const auto& mod : mods) {
        declarations.insert(declarations.end(), mod.declarations.begin(), mod.declarations.end());
        claims.insert(claims.end(), mod.claims.begin(), mod.claims.end());
    }
    auto allocation = ids::allocate(declarations, claims, ledger);
    Resolution out{{}, std::move(allocation.notes), allocation.ledger_changed};
    std::map<std::pair<std::string, std::string>, uint64_t> numbers;
    for (std::size_t i = 0; i < declarations.size(); ++i)
        if (allocation.values[i])
            numbers[{declarations[i].mod, declarations[i].name}] = *allocation.values[i];
    for (auto mod = mods.begin(); mod != mods.end();) {
        const auto failed = std::find_if(allocation.failures.begin(), allocation.failures.end(),
                                         [&](const auto& failure) { return failure.first == mod->id; });
        if (failed != allocation.failures.end()) {
            out.failures.push_back({mod->ordering_key, mod->id, failed->second});
            mod = mods.erase(mod);
            continue;
        }
        const auto number = [&](const Symbol& s, std::string& provenance) {
            const auto value = numbers.at({mod->id, s.name});
            provenance += " " + s.name + "=" + std::to_string(value);
            return value;
        };
        for (auto& edit : mod->edits) {
            if (edit.row_symbol) {
                edit.row = std::to_string(number(*edit.row_symbol, edit.provenance));
                edit.row_symbol.reset();
            }
            if (edit.index_symbol) {

                edit.record_index = static_cast<uint32_t>(number(*edit.index_symbol, edit.provenance));
                edit.index_symbol.reset();
            }
            for (auto& write : edit.writes)
                for (auto& item : write.values)
                    if (item.symbol) {
                        item.unsigned_integer = number(*item.symbol, edit.provenance);
                        item.symbol.reset();
                    }
        }
        ++mod;
    }
    return out;
}
std::string compile(const IF_Api& api, IF_Owner, const Mod& mod, Compiled& output) {
    output = {};
    output.mod = &mod;
    try {
        for (const auto& edit : mod.edits) {
            if (edit.row_symbol || edit.index_symbol)
                return edit.provenance + ": $id was not resolved";
            if (!edit.tbcr) {
                output.assignments.push_back(edit.view());
                continue;
            }
            if (edit.tbcr_update ? !api.tbcr_compile_update : !api.tbcr_compile_append)
                return edit.provenance + ": TBCR compiler is unavailable";
            std::vector<std::vector<IF_Value>> values;
            std::vector<IF_TbcrWrite> writes;
            values.reserve(edit.writes.size());
            writes.reserve(edit.writes.size());
            for (const auto& write : edit.writes) {
                values.emplace_back();
                for (const auto& v : write.values) {
                    if (v.symbol)
                        return edit.provenance + ": $id was not resolved";
                    values.back().push_back(v.view());
                }
                writes.push_back({sizeof(IF_TbcrWrite), write.offset, span(write.property), span(write.type),
                                  static_cast<uint32_t>(values.back().size()), write.flags, values.back().data()});
            }
            const auto prepared_count = edit.tbcr_update ? writes.size() : 1;
            std::vector<std::pair<uint64_t, uint64_t>> ranges[2];
            for (std::size_t i = 0; i < prepared_count; ++i) {
                output.tbcr.emplace_back();
                auto& result = output.tbcr.back();
                uint32_t error;
                if (edit.tbcr_update) {
                    IF_TbcrUpdate input{sizeof(input),    edit.table_index,  span(edit.object), span(edit.table_alias),
                                        edit.record_size, edit.record_index, &writes[i]};
                    error = sdk::compile_tbcr_update(&api, input, result);
                } else {
                    IF_TbcrAppend input{sizeof(input),     edit.table_index,
                                        span(edit.object), span(edit.table_alias),
                                        edit.record_size,  static_cast<uint32_t>(writes.size()),
                                        writes.data(),     span(edit.tbcr_id)};
                    error = sdk::compile_tbcr_append(&api, input, result);
                }
                const auto provenance =
                    edit.provenance + (edit.tbcr_update ? write_label(edit.writes[i], i) : std::string{});
                if (error != IF_OK)
                    return provenance + ": " + result.metadata.message + " (" + std::string(sdk::error_name(error)) + ")";
                if (edit.tbcr_update) {
                    const uint64_t begin = result.metadata.byte_offset, end = begin + result.metadata.byte_count;
                    if (!result.metadata.byte_count || result.metadata.byte_count != result.metadata.value.bytes.length)
                        return provenance + ": compiled TBCR span is empty";

                    auto& plane = ranges[edit.writes[i].flags & IF_TBCR_WRITE_EXPECT ? 1 : 0];
                    for (const auto& range : plane)
                        if (begin < range.second && range.first < end)
                            return provenance + ": overlapping tbcr writes within edit";
                    plane.emplace_back(begin, end);
                }
                IF_Assignment assignment{};
                assignment.size = sizeof(assignment);
                assignment.flags = edit.flags;
                assignment.target = {result.metadata.provider, result.metadata.asset, result.metadata.row, {}};
                assignment.property = result.metadata.property;
                assignment.value = result.metadata.value;
                output.assignments.push_back(assignment);
            }
        }
        if (output.assignments.size() > UINT32_MAX)
            return "mod has more assignments than one catalog member can hold";
    } catch (const std::exception& e) {
        return std::string("mod cannot be compiled: ") + e.what();
    }
    return {};
}
uint32_t publish(const IF_Api& api, IF_Owner owner, std::span<const Compiled> mods, uint64_t revision,
                 IF_Request* out) {
    if (!api.catalog_publish)
        return IF_INVALID_ARGUMENT;
    if (mods.size() > UINT32_MAX)
        return IF_OUT_OF_RANGE;
    static const std::string set = "content";
    std::vector<IF_CatalogEntry> members;
    members.reserve(mods.size());
    for (const auto& compiled : mods) {
        const auto& mod = *compiled.mod;
        IF_CatalogEntry entry{};
        entry.size = sizeof(entry);
        entry.owner = {sizeof(IF_OwnerInfo), mod.priority, span(mod.id), span(mod.name), span(mod.ordering_key)};
        entry.patch = {sizeof(IF_PatchSet), static_cast<uint32_t>(compiled.assignments.size()), span(set), revision,
                       0, compiled.assignments.data()};
        members.push_back(entry);
    }
    IF_Catalog catalog{sizeof(IF_Catalog), static_cast<uint32_t>(members.size()), revision, members.data()};
    return api.catalog_publish(owner, &catalog, out);
}
uint32_t publish(const IF_Api& api, IF_Owner owner, const Candidate& candidate, uint64_t revision,
                 IF_Request* out, std::vector<Failure>* left_out) {
    if (std::any_of(candidate.errors.begin(), candidate.errors.end(),
                    [](const Failure& failure) { return failure.folder.empty(); }))
        return IF_INVALID_ARGUMENT;
    auto mods = candidate.mods;
    ids::Ledger ledger;
    auto resolution = resolve(mods, ledger);
    std::vector<Failure> failures = std::move(resolution.failures);
    std::vector<Compiled> compiled;
    compiled.reserve(mods.size());
    for (const auto& mod : mods) {
        Compiled next;
        if (auto error = compile(api, owner, mod, next); !error.empty())
            failures.push_back({mod.ordering_key, mod.id, std::move(error)});
        else
            compiled.push_back(std::move(next));
    }
    for (const auto& failure : failures)
        if (left_out)
            left_out->push_back(failure);
        else if (api.log) {
            const auto line = "JSON mod " + failure.mod + " left out: " + failure.message;
            api.log(owner, 2, span(line));
        }
    return publish(api, owner, compiled, revision, out);
}
Client::Client(IF_Api api, std::filesystem::path directory, uint32_t flags, std::filesystem::path ids_file)
    : api_(api), directory_(std::move(directory)), ids_file_(std::move(ids_file)), flags_(flags) {}
Client::~Client() {
    if (request_)
        api_.release(owner_, request_);
}
void Client::log(uint32_t level, const std::string& text) {
    api_.log(owner_, level, span(text));
}
void Client::log_once(uint32_t level, const std::string& text) {
    if (std::find(logged_.begin(), logged_.end(), text) != logged_.end())
        return;
    logged_.push_back(text);
    log(level, text);
}
bool Client::start() {
    const std::string id = "infinifusion.json", name = "JSON mods";
    IF_OwnerInfo info{sizeof(info), 0, span(id), span(name), span(id)};
    const auto r = api_.register_owner(&info, &owner_);
    if (r != IF_OK) {
        log(2, "JSON controller registration error=" + std::string(sdk::error_name(r)));
        return false;
    }
    return true;
}

void Client::load_ledger() {
    ledger_loaded_ = true;
    if (ids_file_.empty())
        return;
    auto written = ids_file_;
    written += ".new";
    std::error_code error;
    auto source = ids_file_;
    if (!std::filesystem::exists(source, error)) {
        if (!std::filesystem::exists(written, error)) {
            log(1, "JSON IDs: " + path_text(ids_file_) + " does not exist yet; it is created when a mod "
                                                        "creates a new entry with $id");
            return;
        }
        source = written;
    }
    try {
        std::ifstream input(source, std::ios::binary);
        if (!input)
            throw std::runtime_error("cannot open the file");
        const std::string text((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
        ledger_ = ids::read_ledger(text);
        log(1, "JSON IDs: " + std::to_string(ledger_.entries.size()) + " assignments read from " +
                   path_text(source));
    } catch (const std::exception& e) {
        ledger_ = {};
        auto aside = ids_file_;
        aside += ".corrupt";
        for (int n = 2; std::filesystem::exists(aside, error); ++n) {
            aside = ids_file_;
            aside += ".corrupt-" + std::to_string(n);
        }
        std::filesystem::rename(source, aside, error);
        log(2, "JSON IDs: " + path_text(source) + " cannot be read (" + e.what() + "); " +
                   (error ? "it could not be moved aside (" + error.message() + ")"
                          : "it was moved to " + path_text(aside)) +
                   ". A new record starts; mods that use $id may get different numbers");
    }
}
void Client::save_ledger() {
    if (ids_file_.empty())
        return;
    auto written = ids_file_;
    written += ".new";
    try {
        {
            std::ofstream output(written, std::ios::binary | std::ios::trunc);
            const auto text = ids::write_ledger(ledger_);
            output.write(text.data(), static_cast<std::streamsize>(text.size()));
            output.flush();
            if (!output)
                throw std::runtime_error("cannot write " + path_text(written));
        }
        std::error_code error;
        std::filesystem::rename(written, ids_file_, error);
        if (error) {
            std::filesystem::remove(ids_file_);
            std::filesystem::rename(written, ids_file_);
        }
    } catch (const std::exception& e) {
        log(2, "JSON IDs: cannot save the assignments to " + path_text(ids_file_) + ": " + e.what());
    }
}
bool Client::fall_back(std::vector<Member>& members, const std::string& folder, const std::string& mod,
                       const std::string& message) {
    const auto member = std::find_if(members.begin(), members.end(),
                                     [&](const Member& item) { return item.mod.ordering_key == folder; });
    const auto previous = admitted_.find(folder);
    if (previous != admitted_.end() && (member == members.end() || !member->previous)) {
        log_once(2, "JSON mod " + mod + " kept its previous version: " + message);
        if (member == members.end())
            members.push_back({previous->second, true});
        else
            *member = {previous->second, true};
        return true;
    }
    log_once(2, "JSON mod " + mod + " left out: " + message);
    if (member == members.end())
        return false;
    members.erase(member);
    return true;
}
void Client::build_and_publish() {
    if (!ledger_loaded_)
        load_ledger();
    std::vector<Member> members;
    for (const auto& mod : candidate_.mods)
        members.push_back({mod, false});
    for (const auto& failure : candidate_.errors)
        fall_back(members, failure.folder, failure.mod, failure.message);
    for (const auto& [folder, refusal] : refused_) {
        const auto member = std::find_if(members.begin(), members.end(),
                                         [&](const Member& item) { return item.mod.ordering_key == folder; });
        if (!refusal.previous)
            fall_back(members, folder, refusal.failure.mod, refusal.failure.message);
        else if (member != members.end()) {
            log_once(2, "JSON mod " + refusal.failure.mod + " left out: " + refusal.failure.message);
            members.erase(member);
        }
    }
    std::sort(members.begin(), members.end(), [](const Member& a, const Member& b) {
        return std::tie(a.mod.priority, a.mod.ordering_key, a.mod.id) <
               std::tie(b.mod.priority, b.mod.ordering_key, b.mod.id);
    });

    std::vector<Mod> resolved;
    std::vector<Compiled> compiled;
    ids::Ledger ledger;
    Resolution resolution;
    for (;;) {
        resolved.clear();
        for (const auto& member : members)
            resolved.push_back(member.mod);
        ledger = ledger_;
        resolution = resolve(resolved, ledger);
        auto failures = resolution.failures;
        compiled.clear();
        if (failures.empty()) {
            compiled.reserve(resolved.size());
            for (const auto& mod : resolved) {
                Compiled next;
                if (auto error = compile(api_, owner_, mod, next); !error.empty())
                    failures.push_back({mod.ordering_key, mod.id, std::move(error)});
                else
                    compiled.push_back(std::move(next));
            }
        }
        if (failures.empty())
            break;
        bool changed = false;
        for (const auto& failure : failures)
            changed |= fall_back(members, failure.folder, failure.mod, failure.message);
        if (!changed)
            return;
    }
    for (const auto& note : resolution.notes)
        log_once(1, "JSON IDs: " + note);
    if (resolution.ledger_changed) {
        ledger_ = std::move(ledger);
        save_ledger();
    }
    std::string names;
    for (const auto& member : members)
        names += (names.empty() ? "" : ", ") + member.mod.id + (member.previous ? " (previous version)" : "");
    IF_Request request{};
    const auto result = publish(api_, owner_, compiled, revision_ + 1, &request);
    if (result != IF_OK) {
        if (result != last_admission_error_)
            log(2, "JSON admission error=" + std::string(sdk::error_name(result)) + "; previous catalog preserved");
        last_admission_error_ = result;
        if (result != IF_LIMIT_EXCEEDED) {
            have_rejected_ = true;
            rejected_fingerprint_ = candidate_.fingerprint;
            manual_reload_ = false;
        }
        return;
    }
    log(1, "JSON revision=" + std::to_string(revision_ + 1) + " publishes " + std::to_string(members.size()) +
               " mods: " + (names.empty() ? "none" : names));
    last_admission_error_ = IF_OK;
    if (request_)
        api_.release(owner_, request_);
    request_ = request;
    members_ = std::move(members);
    published_ = std::move(resolved);
    ++revision_;
    awaiting_ = true;
    last_summary_.clear();
    last_status_error_ = IF_OK;
    have_rejected_ = false;
    manual_reload_ = false;
    operation_states_.clear();
    removal_cursor_ = 0;
}
void Client::poll(bool force, bool scan) {
    if (!owner_)
        return;
    manual_reload_ |= force;
    if (request_) {
        IF_Status state{sizeof(state)};
        const auto r = api_.status(owner_, request_, IF_STATUS_SUMMARY, &state);
        if (r != IF_OK) {
            if (r != last_status_error_)
                log(2, "JSON status error=" + std::string(sdk::error_name(r)));
            last_status_error_ = r;
            return;
        }
        last_status_error_ = IF_OK;
        const auto summary = "JSON revision=" + std::to_string(revision_) +
                             " state=" + std::string(sdk::state_name(state.state)) +
                             " error=" + std::string(sdk::error_name(state.error)) +
                             " pending=" + std::to_string(state.pending_count) +
                             " rejected=" + std::to_string(state.rejected_count) + " " + state.message;
        if (summary != last_summary_) {
            last_summary_ = summary;
            log(status_level(state), summary);
        }
        if (awaiting_ && state.observed) {
            awaiting_ = false;

            const bool refused = !state.operation_count && (state.state == IF_CANCELLED ||
                                                            state.state == IF_FAULTED || state.state == IF_REJECTED);
            if (!refused) {

                active_fingerprint_ = std::move(candidate_.fingerprint);
                have_active_ = true;
                admitted_.clear();
                for (const auto& member : members_)
                    admitted_.emplace(member.mod.ordering_key, member.mod);
            } else if (state.catalog_member && state.catalog_member <= members_.size()) {

                const auto index = static_cast<std::size_t>(state.catalog_member - 1);
                const auto& member = members_[index];
                std::string where = member.mod.id;
                uint64_t position = 0;
                for (const auto& edit : published_[index].edits) {
                    const auto expanded = edit.tbcr && edit.tbcr_update ? edit.writes.size() : 1;
                    if (state.catalog_assignment > position && state.catalog_assignment <= position + expanded)
                        where = edit.provenance;
                    position += expanded;
                }
                refused_[member.mod.ordering_key] = {member.previous, {member.mod.ordering_key, member.mod.id,
                                                                       where + ": " + state.message}};
                build_and_publish();
                return;
            } else {
                rejected_fingerprint_ = std::move(candidate_.fingerprint);
                have_rejected_ = true;
                log(2, "JSON publication rejected; previous catalog preserved");
            }
        }
        if (awaiting_)
            return;
        if (state.operation_count) {
            uint32_t index{};
            for (const auto& mod : published_)
                for (const auto& edit : mod.edits) {
                    const auto expanded = edit.tbcr && edit.tbcr_update ? edit.writes.size() : 1;
                    for (std::size_t write_index = 0; write_index < expanded; ++write_index) {
                        if (index >= state.operation_count)
                            break;
                        IF_Status operation{sizeof(operation)};
                        const auto result = api_.status(owner_, request_, index, &operation);
                        if (result == IF_OK) {
                            const auto signature = (static_cast<uint64_t>(operation.state) << 32) | operation.error;
                            if (operation_states_.size() <= index)
                                operation_states_.resize(index + 1, UINT64_MAX);
                            if (operation_states_[index] != signature) {
                                operation_states_[index] = signature;
                                auto provenance = edit.provenance;
                                if (edit.tbcr && edit.tbcr_update)
                                    provenance += write_label(edit.writes[write_index], write_index);
                                log(status_level(operation),
                                    "JSON " + mod.id + " " + provenance +
                                        " state=" + std::string(sdk::state_name(operation.state)) +
                                        " error=" + std::string(sdk::error_name(operation.error)) + " " +
                                        operation.message);
                            }
                        }
                        ++index;
                    }
                }

            const auto remaining = state.operation_count - index;
            const auto count = std::min<uint32_t>(remaining, 128);
            if (remaining) {
                removal_cursor_ %= remaining;
                for (uint32_t n = 0; n < count; ++n) {
                    const auto operation_index = index + (removal_cursor_ + n) % remaining;
                    IF_Status operation{sizeof(operation)};
                    if (api_.status(owner_, request_, operation_index, &operation) != IF_OK)
                        continue;
                    const auto signature = (static_cast<uint64_t>(operation.state) << 32) | operation.error;
                    if (operation_states_.size() <= operation_index)
                        operation_states_.resize(operation_index + 1, UINT64_MAX);
                    if (operation_states_[operation_index] != signature) {
                        operation_states_[operation_index] = signature;
                        log(status_level(operation),
                            "JSON prior removal index=" + std::to_string(operation_index) +
                                " path=" + operation.canonical_path +
                                " state=" + std::string(sdk::state_name(operation.state)) +
                                " error=" + std::string(sdk::error_name(operation.error)) + " " +
                                operation.message);
                    }
                }
                removal_cursor_ = (removal_cursor_ + count) % remaining;
            }
        }
    }
    if (!scan && !manual_reload_)
        return;

    const auto drop_pending = [this] {
        have_pending_ = false;
        std::string().swap(pending_fingerprint_);
    };
    auto next = load(directory_, flags_);
    if (!next.errors.empty() && next.errors.front().folder.empty()) {
        drop_pending();
        manual_reload_ = false;
        const auto error = next.errors.front().message;
        if (error != last_error_) {
            last_error_ = error;
            log(2, "JSON mods folder cannot be read: " + error + "; previous catalog preserved");
        }
        return;
    }
    last_error_.clear();
    if (!manual_reload_ && ((have_active_ && next.fingerprint == active_fingerprint_) ||
                            (have_rejected_ && next.fingerprint == rejected_fingerprint_))) {
        drop_pending();
        return;
    }

    if (!have_pending_ || pending_fingerprint_ != next.fingerprint) {
        pending_fingerprint_ = std::move(next.fingerprint);
        have_pending_ = true;
        return;
    }
    drop_pending();
    candidate_ = std::move(next);
    refused_.clear();
    logged_.clear();
    build_and_publish();
}
}
