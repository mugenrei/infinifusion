#include "core/table_patch.hpp"
#include "core/field_name.hpp"
#include "core/path_identity.hpp"
#include <algorithm>
#include <charconv>
#include <stdexcept>

namespace infinifusion::core {
namespace {

bool utf8(std::string_view text) {
    for (std::size_t i = 0; i < text.size();) {
        const auto first = static_cast<unsigned char>(text[i++]);
        std::uint32_t code = first, minimum = 0;
        unsigned more = 0;
        if (first >= 0xC2 && first <= 0xDF) {
            code &= 0x1F;
            more = 1;
            minimum = 0x80;
        } else if (first >= 0xE0 && first <= 0xEF) {
            code &= 0x0F;
            more = 2;
            minimum = 0x800;
        } else if (first >= 0xF0 && first <= 0xF4) {
            code &= 7;
            more = 3;
            minimum = 0x10000;
        } else if (first >= 0x80)
            return false;
        if (text.size() - i < more)
            return false;
        for (unsigned j = 0; j < more; ++j) {
            const auto byte = static_cast<unsigned char>(text[i++]);
            if ((byte & 0xC0) != 0x80)
                return false;
            code = (code << 6) | (byte & 0x3F);
        }
        if (!code || code < minimum || code > 0x10FFFF || (code >= 0xD800 && code <= 0xDFFF))
            return false;
    }
    return true;
}
bool name(std::string_view text) {

    if (text.empty() || !utf8(text))
        return false;
    if (text.size() == 4 && (text[0] == 'n' || text[0] == 'N') && (text[1] == 'o' || text[1] == 'O') &&
        (text[2] == 'n' || text[2] == 'N') && (text[3] == 'e' || text[3] == 'E'))
        return false;
    return std::none_of(text.begin(), text.end(), [](unsigned char c) {
        return c < 0x20 || c == 0x7F || c == '/' || c == '\\' || c == ':' || c == '.' || c == '"' ||
               c == '\'' || c == '[' || c == ']';
    });
}
bool object_path(std::string_view text) {
    if (text.size() < 4 || text.front() != '/' || !utf8(text))
        return false;
    const auto dot = text.find('.');
    const auto slash = text.rfind('/');
    if (dot == text.npos || dot <= slash + 1 || dot + 1 == text.size() ||
        text.find('.', dot + 1) != text.npos || text.find("//") != text.npos)
        return false;
    return std::none_of(text.begin(), text.end(), [](unsigned char c) {
        return c <= 0x20 || c == 0x7F || c == '\\' || c == ':' || c == '*' || c == '?' || c == '"' ||
               c == '\'' || c == '[' || c == ']' || c == '(' || c == ')' || c == '<' || c == '>' ||
               c == '|' || c == ',' || c == '=';
    });
}

bool position(std::string_view text) {
    std::int32_t value{};
    const auto read = std::from_chars(text.data(), text.data() + text.size(), value);
    return read.ec == std::errc{} && read.ptr == text.data() + text.size() && value >= 0;
}
bool place(std::string_view text) {
    if (position(text))
        return true;
    const auto colon = text.find(':');
    return colon != text.npos && (text.substr(0, colon) == "before" || text.substr(0, colon) == "after") &&
           name(text.substr(colon + 1));
}

std::vector<std::string> lines(std::string_view text) {
    std::vector<std::string> out;
    for (std::size_t end; !text.empty(); text.remove_prefix(std::min(text.size(), end + 1))) {
        end = std::min(text.find('\n'), text.size());
        out.emplace_back(text.substr(0, end));
    }
    return out;
}

constexpr std::string_view or_nothing = "or nothing", or_new = "or new", only_new = "if new";
bool from(std::string_view text) {
    const auto all = lines(text);
    if (all.empty())
        return false;
    const std::string_view first = all.front();
    const bool named = first.starts_with("clone:") && name(first.substr(6));
    if (first != "clone" && !named)
        return all.size() == 1 && first.starts_with("line:") && position(first.substr(5));
    const auto fields = std::count_if(all.begin() + 1, all.end(), [](std::string_view line) {
        return line.find('\t') != line.npos && line.front() != '\t';
    });
    const auto others = std::count_if(all.begin() + 1, all.end(), [](std::string_view line) {
        return line == or_nothing || line == or_new;
    });
    const auto once = std::count(all.begin() + 1, all.end(), only_new);
    return others <= 1 && once <= 1 &&
           fields + others + once + 1 == static_cast<std::ptrdiff_t>(all.size()) && named == !fields;
}
bool needs(std::string_view text) {
    const auto all = lines(text);
    return !all.empty() && std::all_of(all.begin(), all.end(), [](std::string_view line) {
        return line == "next" || (line.starts_with("row:") && name(line.substr(4)));
    });
}
bool valid(std::string_view property, std::string_view text) {
    return utf8(text) && (property != "Operation" || text == "upsert" || text == "remove") &&
           (property != "From" || from(text)) && (property != "Place" || place(text)) &&
           (property != "Needs" || needs(text));
}
Result<std::string> property(const PropertyPath& path) {
    auto parsed = PropertyPath::parse(path.string());
    if (!parsed || parsed->segments != path.segments || !utf8(path.string()))
        return make_error(ErrorCode::InvalidArgument, "Malformed table definition property");
    if (path.segments.size() == 1)
        for (const auto* known : {"Operation", "From", "Place", "Needs"})
            if (path.segments[0].field == known)
                return path.string();
    if (path.segments.size() == 2 &&
        (path.segments[0].field == "Fields" || path.segments[0].field == "ExpectedFields") &&
        path.segments[1].kind == PathSegment::Kind::Field)
        return path.string();
    return make_error(ErrorCode::PathNotFound, "Table definition requires Operation, From, Place, Needs, "
                                               "Fields.<rootfield> or ExpectedFields.<rootfield>");
}
std::string part(std::string_view value) {
    return std::to_string(value.size()) + ':' + std::string(value);
}
std::string asset_part(std::string_view asset) {
    return part(path_key(asset));
}

std::string field_identity(std::string_view property) {
    const auto dot = property.find('.');
    if (dot == property.npos)
        return name_key(property);
    return name_key(std::string(property.substr(0, dot + 1)) +
                    std::string(authored_field_name(property.substr(dot + 1))));
}

TablePatchProvider::Definition joined(std::vector<TablePatchProvider::Definition> parts) {
    auto row = parts.size() > 1 ? parts.front() : std::move(parts.front());
    for (std::size_t i = 1; i < parts.size(); ++i) {
        const auto& part = parts[i];
        if (part.operation != "upsert" && row.operation != "remove") {
            row.operation = part.operation;
            row.from_fields = part.from_fields;
            row.missing = part.missing;
            row.if_new = part.if_new;
        }
        if (!part.place.empty())
            row.place = part.place;
        if (!part.needs.empty())
            row.needs = part.needs;
        row.fields.insert(part.fields.begin(), part.fields.end());
        for (const auto& guard : part.guards)
            if (std::find(row.guards.begin(), row.guards.end(), guard) == row.guards.end())
                row.guards.push_back(guard);
    }
    std::sort(row.guards.begin(), row.guards.end());
    if (!row.guards.empty())
        row.struct_guard = row.guards.front();
    if (parts.size() > 1) {
        row.expected_fields.clear();
        row.mod.clear();
        row.parts = std::move(parts);
    }
    return row;
}
}
bool TablePatchProvider::valid_asset(std::string_view text) {
    return object_path(text);
}
bool TablePatchProvider::valid_row(std::string_view text) {
    return name(text);
}
std::string TablePatchProvider::field_key(std::string_view field) {
    return field_identity("Fields." + std::string(field));
}
std::string TablePatchProvider::copy(const std::string& from,
                                     const std::map<std::string, std::string>& fields, Missing missing,
                                     bool if_new) {
    auto text = from.empty() ? std::string("clone") : "clone:" + from;
    if (missing != Missing::Refused)
        text += '\n' + std::string(missing == Missing::New ? or_new : or_nothing);
    if (if_new)
        text += '\n' + std::string(only_new);
    for (const auto& [field, value] : fields)
        text += '\n' + field + '\t' + value;
    return text;
}
std::vector<TablePatchProvider::Definition>
TablePatchProvider::Definition::copies(const std::vector<std::string>& rows,
                                       const std::function<bool(const std::string&)>& taken) const {
    std::vector<Definition> made;
    std::size_t number = 1;
    for (const auto& from : rows) {
        auto& one = made.emplace_back(*this);
        one.starts("clone:" + from);
        if (made.size() == 1)
            continue;
        do
            one.row = row + '_' + std::to_string(++number);
        while (taken(one.row));
        if (!place.empty())
            one.place = "after:" + made[made.size() - 2].row;
        for (auto& part : one.parts) {
            part.row = one.row;
            if (!part.place.empty())
                part.place = one.place;
        }
    }
    if (made.empty() && missing == Missing::New)
        made.emplace_back(*this).starts("upsert");
    return made;
}
void TablePatchProvider::Definition::starts(const std::string& now) {
    for (auto& part : parts)
        if (part.operation == operation)
            part.operation = now;
    operation = now;
}
std::optional<TablePatchProvider::Definition> TablePatchProvider::Definition::without_source() const {
    auto left = parts;
    std::erase_if(left, [](const auto& part) { return part.starts(); });
    return left.empty() ? std::nullopt : std::optional(joined(std::move(left)));
}
void TablePatchProvider::Definition::refuse(std::string_view what, const std::string& reason,
                                            const std::function<std::string(const Definition&)>& fault,
                                            std::vector<Refusal>& refused) const {
    const auto tell = [&](const Definition& part, const std::string& why) {
        refused.push_back({row, part.mod, std::string(what) + ' ' + row + " refused: " + why,
                           part.starts() ? why : std::string{}});
    };
    const auto before = refused.size();
    for (const auto& part : parts)
        if (const auto why = fault(part); !why.empty())
            tell(part, why);
    if (refused.size() == before)
        tell(*this, reason);
}
std::string TablePatchProvider::Definition::unmade(std::span<const Refusal> refused) const {
    if (operation == "upsert")
        for (const auto& refusal : refused)
            if (!refusal.unmade.empty() && name_key(refusal.row) == name_key(row))
                return refusal.owner + " makes it, which failed: " + refusal.unmade;
    return {};
}
TablePatchProvider::TablePatchProvider(std::string provider_id) : id_(std::move(provider_id)) {
    if (id_ != "unreal.data_table" && id_ != "smtvv.script_message")
        throw std::invalid_argument("Unsupported logical definition provider id");
}
Result<Region> TablePatchProvider::bind(const ResourceLocator& locator, const PropertyPath& path) {
    return bind_owned(locator, path, {});
}
Result<Region> TablePatchProvider::bind_owned(const ResourceLocator& locator, const PropertyPath& path,
                                              std::string_view owner_id) {
    if (locator.provider != id() || !object_path(locator.target) || !name(locator.row) ||
        (!locator.class_guard.empty() && !object_path(locator.class_guard)))
        return make_error(ErrorCode::InvalidArgument,
                          "Table definition requires exact asset/RowStruct paths and a row name");
    auto selected = property(path);
    if (!selected)
        return selected.error();

    const auto row_key = asset_part(locator.target) + part(name_key(locator.row));
    const bool expects = path.segments.front().field == "ExpectedFields";
    const SharedText key(row_key + part(field_identity(selected.value())) + (expects ? part(owner_id) : ""));
    Region region;
    region.identity = {1, 1, 0, 1};
    region.storage_key = key;
    region.byte_mask = {0xFF};
    region.type.kind = ScalarKind::UnsignedInt;
    region.type.size = 1;
    region.canonical_path = names_(selected.value());
    region.identity_tracking = IdentityTracking::VerifiedStructuralEpoch;
    region.restorable = true;
    region.whole_value = true;
    return region;
}
Result<EncodedValue> TablePatchProvider::prepare(const Region& region, const Value& value) {
    if (value.kind() != ValueKind::String)
        return make_error(ErrorCode::TypeMismatch, "Table definition requires import text string");
    const auto& text = value.as_string();
    if (!valid(region.canonical_path, text))
        return make_error(ErrorCode::InvalidArgument, "Invalid table definition text");
    return EncodedValue{{text.begin(), text.end()}, region.byte_mask};
}
Result<Value> TablePatchProvider::decode(const Region&, std::span<const std::uint8_t> bytes) {
    return Value::string({bytes.begin(), bytes.end()});
}
std::vector<TablePatchProvider::Definition>
TablePatchProvider::definitions(std::span<const InEffect> operations) {
    std::map<std::string, std::vector<Definition>> rows;
    for (const auto& [owner, assignment, request, index] : operations) {
        const auto& at = assignment->locator;
        const auto& text = assignment->value.as_string();
        auto& parts = rows[name_key(at.row)];
        auto found =
            std::find_if(parts.begin(), parts.end(), [&](const auto& part) { return part.mod == owner->id; });
        if (found == parts.end()) {
            found = parts.insert(parts.end(), Definition{});
            found->asset = at.target;
            found->row = at.row;
            found->mod = owner->id;
        }
        auto& row = *found;
        if (!at.class_guard.empty() &&
            std::find(row.guards.begin(), row.guards.end(), at.class_guard) == row.guards.end())
            row.guards.push_back(at.class_guard);
        const auto& path = assignment->path->segments;
        const std::string_view kind = path.front().field;
        if (kind == "Operation") {
            if (text == "remove")
                row.operation = text;
        } else if (kind == "From" && row.operation != "remove") {
            const auto all = lines(text);
            row.operation = all.front();
            for (std::size_t line = 1; line < all.size(); ++line)
                if (const auto tab = all[line].find('\t'); tab != std::string::npos)
                    row.from_fields.emplace(all[line].substr(0, tab), all[line].substr(tab + 1));
                else if (all[line] == only_new)
                    row.if_new = true;
                else
                    row.missing = all[line] == or_new ? Missing::New : Missing::LeftOut;
        } else if (kind == "Place")
            row.place = text;
        else if (kind == "Needs")
            row.needs = lines(text);
        else
            (kind == "ExpectedFields" ? row.expected_fields : row.fields).emplace(path.back().field, text);
    }
    std::vector<Definition> result;
    result.reserve(rows.size());
    for (auto& [key, parts] : rows)
        result.push_back(joined(std::move(parts)));
    return result;
}
}
