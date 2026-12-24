#include "core/table_patch.hpp"
#include "core/field_name.hpp"
#include "core/path_identity.hpp"
#include <algorithm>
#include <limits>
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
bool operation(std::string_view text) {
    return text == "upsert" || text == "remove" || (text.starts_with("clone:") && name(text.substr(6)));
}
bool place(std::string_view text) {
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
bool needs(std::string_view text) {
    const auto all = lines(text);
    return !all.empty() && std::all_of(all.begin(), all.end(), [](std::string_view line) {
        return line == "next" || (line.starts_with("row:") && name(line.substr(4)));
    });
}
bool valid(std::string_view property, std::string_view text) {
    return utf8(text) && (property != "Operation" || operation(text)) &&
           (property != "Place" || place(text)) && (property != "Needs" || needs(text));
}
Result<std::string> property(const PropertyPath& path) {
    auto parsed = PropertyPath::parse(path.string());
    if (!parsed || parsed->segments != path.segments || !utf8(path.string()))
        return make_error(ErrorCode::InvalidArgument, "Malformed table definition property");
    if (path.segments.size() == 1 && (path.segments[0].field == "Operation" ||
                                      path.segments[0].field == "Place" || path.segments[0].field == "Needs"))
        return path.string();
    if (path.segments.size() == 2 &&
        (path.segments[0].field == "Fields" || path.segments[0].field == "ExpectedFields") &&
        path.segments[1].kind == PathSegment::Kind::Field)
        return path.string();
    return make_error(ErrorCode::PathNotFound, "Table definition requires Operation, Place, Needs, "
                                               "Fields.<rootfield> or ExpectedFields.<rootfield>");
}
struct Payload {
    std::string guard, text;
};
Result<Payload> payload(std::span<const std::uint8_t> bytes, std::string_view property) {
    if (bytes.empty())
        return make_error(ErrorCode::NotFound, "Table definition is inactive");
    if (bytes.size() < TablePatchProvider::payload_header_bytes)
        return make_error(ErrorCode::InvalidArgument, "Truncated table definition payload header");
    if (bytes[0] != 1)
        return make_error(ErrorCode::InvalidArgument, "Invalid table definition active marker");
    const auto length_at = [&](std::size_t offset) {
        return std::uint32_t(bytes[offset]) | (std::uint32_t(bytes[offset + 1]) << 8) |
               (std::uint32_t(bytes[offset + 2]) << 16) | (std::uint32_t(bytes[offset + 3]) << 24);
    };
    const auto guard_length = length_at(1), length = length_at(5);
    const auto payload_length = bytes.size() - TablePatchProvider::payload_header_bytes;
    if (guard_length > payload_length || length != payload_length - guard_length)
        return make_error(ErrorCode::InvalidArgument,
                          "Table definition length prefix does not match payload size");
    const auto guard_at = TablePatchProvider::payload_header_bytes;
    const auto text_at = guard_at + static_cast<std::size_t>(guard_length);
    Payload result{{bytes.begin() + guard_at, bytes.begin() + text_at},
                   {bytes.begin() + text_at, bytes.end()}};
    if ((!result.guard.empty() && !object_path(result.guard)) || !valid(property, result.text))
        return make_error(ErrorCode::InvalidArgument, "Invalid table definition text");
    return result;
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
TablePatchProvider::TablePatchProvider(std::string provider_id) : id_(std::move(provider_id)) {
    if (id_ != "unreal.data_table" && id_ != "smtvv.script_message")
        throw std::invalid_argument("Unsupported logical definition provider id");
}
Result<Region> TablePatchProvider::bind(const ResourceLocator& locator, const PropertyPath& path) {
    if (locator.provider != id() || !object_path(locator.target) || !name(locator.row) ||
        (!locator.class_guard.empty() && !object_path(locator.class_guard)))
        return make_error(ErrorCode::InvalidArgument,
                          "Table definition requires exact asset/RowStruct paths and a row name");
    auto selected = property(path);
    if (!selected)
        return selected.error();

    const auto row_key = asset_part(locator.target) + part(name_key(locator.row));
    const auto key = row_key + part(field_identity(selected.value()));
    auto found = slots_.find(key);
    if (found == slots_.end()) {
        auto display = row_display_.find(row_key);
        Slot next{locator.target,
                  display == row_display_.end() ? locator.row : display->second,
                  selected.value(),
                  {1, slots_.size() + 1, 0, 1},
                  {}};
        found = slots_.emplace(key, std::move(next)).first;
        if (display == row_display_.end()) {
            try {
                row_display_.emplace(row_key, locator.row);
            } catch (...) {
                slots_.erase(found);
                throw;
            }
        }
    }
    Region region;
    region.identity = found->second.identity;
    region.storage_key = key;
    region.byte_mask = {0xFF};
    region.type.kind = ScalarKind::UnsignedInt;
    region.type.size = 1;
    region.canonical_path = found->second.property;
    region.provider_certificate = locator.class_guard;
    region.identity_tracking = IdentityTracking::VerifiedStructuralEpoch;
    region.restorable = true;
    region.whole_value = true;
    return region;
}
Result<const TablePatchProvider::Slot*> TablePatchProvider::slot(const Region& region) const {
    auto found = slots_.find(region.storage_key);
    if (found == slots_.end())
        return make_error(ErrorCode::InvalidArgument, "Unknown table definition storage certificate");
    if (region.identity != found->second.identity || region.offset || !region.whole_value ||
        region.byte_sequence || !region.restorable ||
        region.identity_tracking != IdentityTracking::VerifiedStructuralEpoch ||
        region.canonical_path != found->second.property || region.byte_mask.size() != 1 ||
        region.byte_mask[0] != 0xFF ||
        (!region.provider_certificate.empty() && !object_path(region.provider_certificate)) ||
        region.type.kind != ScalarKind::UnsignedInt || region.type.size != 1 ||
        region.type.bool_field_mask != 0xFF || region.type.bool_true_bits != 1 || region.type.enum_signed ||
        region.type.enum_numeric_allowed || !region.type.enum_type.empty() ||
        !region.type.enum_entries.empty())
        return make_error(ErrorCode::InvalidArgument, "Invalid table definition storage certificate");
    return &found->second;
}
Error TablePatchProvider::validate(const Region& region) {
    auto checked = slot(region);
    return checked ? Error{} : checked.error();
}
Result<EncodedValue> TablePatchProvider::prepare(const Region& region, const Value& value) {
    if (auto error = validate(region); !error.ok())
        return error;
    if (value.kind() != ValueKind::String)
        return make_error(ErrorCode::TypeMismatch, "Table definition requires import text string");
    const auto& text = value.as_string();
    if (!valid(region.canonical_path, text))
        return make_error(ErrorCode::InvalidArgument, "Invalid table definition text");
    const auto guard = std::string_view(region.provider_certificate);
    constexpr auto max_length = std::numeric_limits<std::uint32_t>::max();
    if (text.size() > max_length || guard.size() > max_length)
        return make_error(ErrorCode::OutOfRange,
                          "Table definition guard/text exceeds its uint32 length prefix");
    const auto maximum = std::vector<std::uint8_t>().max_size();
    if (guard.size() > maximum - payload_header_bytes ||
        text.size() > maximum - payload_header_bytes - guard.size())
        return make_error(ErrorCode::OutOfRange, "Table definition payload size is not representable");
    if (!guard.empty() && !object_path(guard))
        return make_error(ErrorCode::InvalidArgument, "Invalid table definition struct guard");
    EncodedValue result{{}, region.byte_mask};
    result.bytes.reserve(payload_header_bytes + guard.size() + text.size());
    result.bytes.push_back(1);
    const auto length = static_cast<std::uint32_t>(text.size());
    const auto guard_length = static_cast<std::uint32_t>(guard.size());
    for (unsigned i = 0; i < 4; ++i) {
        result.bytes.push_back(static_cast<std::uint8_t>(guard_length >> (8 * i)));
    }
    for (unsigned i = 0; i < 4; ++i)
        result.bytes.push_back(static_cast<std::uint8_t>(length >> (8 * i)));
    result.bytes.insert(result.bytes.end(), guard.begin(), guard.end());
    result.bytes.insert(result.bytes.end(), text.begin(), text.end());
    return result;
}
Result<Value> TablePatchProvider::decode(const Region& region, std::span<const std::uint8_t> bytes) {
    if (auto error = validate(region); !error.ok())
        return error;
    auto text = payload(bytes, region.canonical_path);
    if (!text)
        return text.error();
    return Value::string(std::move(text.value().text));
}
Result<std::vector<std::uint8_t>> TablePatchProvider::read(const Region& region) {
    auto checked = slot(region);
    if (!checked)
        return checked.error();
    return checked.value()->storage;
}
Error TablePatchProvider::write(const Region& region, std::span<const std::uint8_t> bytes) {
    if (auto error = validate(region); !error.ok())
        return error;
    if (!bytes.empty()) {
        auto checked = payload(bytes, region.canonical_path);
        if (!checked)
            return checked.error();
    }
    slots_.at(region.storage_key).storage.assign(bytes.begin(), bytes.end());
    return {};
}
std::vector<TablePatchProvider::Definition> TablePatchProvider::definitions(std::string_view asset) const {
    std::map<std::pair<std::string, std::string>, Definition> rows;
    const auto prefix = asset.empty() ? std::string{} : asset_part(asset);
    for (auto at = slots_.lower_bound(prefix); at != slots_.end() && at->first.starts_with(prefix); ++at) {
        const auto& slot = at->second;
        if (slot.storage.empty())
            continue;
        auto text = payload(slot.storage, slot.property);

        auto [found, inserted] = rows.try_emplace({path_key(slot.asset), name_key(slot.row)});
        auto& row = found->second;
        if (inserted) {
            row.asset = slot.asset;
            row.row = slot.row;
        }
        if (!text->guard.empty() &&
            std::find(row.guards.begin(), row.guards.end(), text->guard) == row.guards.end())
            row.guards.push_back(std::move(text.value().guard));
        if (slot.property == "Operation")
            row.operation = std::move(text.value().text);
        else if (slot.property == "Place")
            row.place = std::move(text.value().text);
        else if (slot.property == "Needs")
            row.needs = lines(text.value().text);
        else if (slot.property.starts_with("ExpectedFields."))
            row.expected_fields.emplace(slot.property.substr(15), std::move(text.value().text));
        else
            row.fields.emplace(slot.property.substr(7), std::move(text.value().text));
    }
    std::vector<Definition> result;
    result.reserve(rows.size());
    for (auto& [key, row] : rows) {
        std::sort(row.guards.begin(), row.guards.end());
        if (!row.guards.empty())
            row.struct_guard = row.guards.front();
        result.push_back(std::move(row));
    }
    return result;
}
}
