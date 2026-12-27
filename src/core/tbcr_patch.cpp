#include "core/tbcr_patch.hpp"
#include "core/path_identity.hpp"
#include <algorithm>
#include <charconv>
#include <stdexcept>

namespace infinifusion::core {
namespace {
using Definition = TbcrPatchProvider::Definition;
Result<std::uint32_t> decimal(std::string_view text) {
    std::uint32_t number{};
    if (text.empty() || !std::all_of(text.begin(), text.end(), [](char c) { return c >= '0' && c <= '9'; }))
        return make_error(ErrorCode::InvalidArgument, "TBCR selector requires decimal digits");
    auto result = std::from_chars(text.data(), text.data() + text.size(), number);
    if (result.ec != std::errc{} || result.ptr != text.data() + text.size())
        return make_error(ErrorCode::OutOfRange, "TBCR selector overflow");
    return number;
}

std::string_view next(std::string_view& text, char separator) {
    const auto at = text.find(separator);
    const auto part = text.substr(0, at);
    text.remove_prefix(at == text.npos ? text.size() : at + 1);
    return part;
}

struct Span {
    std::uint32_t offset, length, plane;
};
constexpr std::uint32_t function_plane = 2;
Result<Span> span(const PropertyPath& path, std::uint32_t stride) {
    const auto& s = path.segments;
    if (s.size() == 1 && s[0].kind == PathSegment::Kind::Field && s[0].field == "Function")
        return Span{0, 1, function_plane};
    if (s.size() != 3 || s[0].kind != PathSegment::Kind::Field ||
        (s[0].field != "Bytes" && s[0].field != "Expect") || s[1].kind != PathSegment::Kind::Index ||
        s[2].kind != PathSegment::Kind::Index || !s[1].field.empty() || !s[2].field.empty() || s[0].index != 0 ||
        !s[2].index)
        return make_error(ErrorCode::PathNotFound,
                          "TBCR property requires Bytes[offset][length] or Expect[offset][length]");
    if (s[1].index >= stride || s[2].index > stride - s[1].index)
        return make_error(ErrorCode::OutOfRange, "TBCR span exceeds record stride");
    return Span{s[1].index, s[2].index, s[0].field == "Expect" ? 1u : 0u};
}
std::string part(std::string_view value) {
    return std::to_string(value.size()) + ':' + std::string(value);
}

Error hex(std::string_view text, std::vector<std::uint8_t>& out) {
    for (; text.size() >= 2; text.remove_prefix(2)) {
        auto& byte = out.emplace_back();
        if (const auto read = std::from_chars(text.data(), text.data() + 2, byte, 16);
            read.ec != std::errc{} || read.ptr != text.data() + 2)
            return make_error(ErrorCode::InvalidArgument, "TBCR condition requires bytes in hex");
    }
    if (out.empty() || !text.empty())
        return make_error(ErrorCode::InvalidArgument, "TBCR condition requires whole bytes");
    return {};
}

Error shape(std::string_view text, TbcrPatchProvider::Definition& out) {
    constexpr std::string_view letters = "uanfkpwo";
    auto at = text.find_first_of(letters);
    if (out.append) {
        auto stride = decimal(text.substr(0, at));
        if (!stride)
            return stride.error();
        out.record_size = stride.value();
    } else if (at != 0)
        return make_error(ErrorCode::InvalidArgument, "TBCR rule requires the record it starts from");
    while (at != text.npos) {
        const char kind = text[at];
        text.remove_prefix(at + 1);
        at = text.find_first_of(letters);
        const auto item = text.substr(0, at);
        const auto dot = std::min(item.find('.'), item.size());
        const bool alone = kind == 'p' || (kind == 'f' && dot == item.size());
        if (!out.append && kind != 'f' && kind != 'w' && kind != 'o')
            return make_error(ErrorCode::InvalidArgument, "TBCR rule has no such mark");
        if ((kind == 'w' || kind == 'o') && !out.from)
            return make_error(ErrorCode::InvalidArgument, "TBCR source requires its table first");
        if (kind == 'o') {
            if (!item.empty())
                return make_error(ErrorCode::InvalidArgument, "TBCR mark takes no number");
            out.from->optional = true;
            continue;
        }
        auto first = decimal(item.substr(0, dot));
        auto second = alone || kind == 'w' ? Result<std::uint32_t>(0u)
                                           : decimal(item.substr(std::min(dot + 1, item.size())));
        if (!first)
            return first.error();
        if (!second)
            return second.error();
        if (kind == 'p' && dot == item.size())
            out.place = first.value();
        else if (kind == 'f') {
            out.from.emplace().table = first.value();
            if (!alone)
                out.from->record = second.value();
        } else if (kind == 'w') {
            std::vector<std::uint8_t> bytes;
            if (auto error = hex(item.substr(std::min(dot + 1, item.size())), bytes); !error.ok())
                return error;
            if (first.value() >= out.record_size || bytes.size() > out.record_size - first.value())
                return make_error(ErrorCode::OutOfRange, "TBCR span exceeds record stride");
            out.from->where.emplace_back(first.value(), std::move(bytes));
        } else if (!second.value() || first.value() >= out.record_size ||
                   second.value() > out.record_size - first.value())
            return make_error(ErrorCode::OutOfRange, "TBCR span exceeds record stride");
        else if (kind == 'k')
            out.kept.emplace_back(first.value(), second.value());
        else
            out.unique.push_back({first.value(), second.value(), kind});
    }
    if (out.append && out.kept.empty() == out.from.has_value())
        return make_error(ErrorCode::InvalidArgument, "TBCR append keeps spans of the record it starts from");
    if (out.from && out.from->record.has_value() != out.from->where.empty())
        return make_error(ErrorCode::InvalidArgument, "TBCR source is a record's number or what it holds");
    return {};
}

Error conditions(std::string_view text, Definition& out) {
    while (!text.empty()) {
        auto item = next(text, ',');
        const auto offset = decimal(next(item, '='));
        if (!offset)
            return offset.error();
        std::vector<std::uint8_t> bytes;
        if (auto error = hex(item, bytes); !error.ok())
            return error;
        if (offset.value() >= out.record_size || bytes.size() > out.record_size - offset.value())
            return make_error(ErrorCode::OutOfRange, "TBCR span exceeds record stride");
        out.where.emplace_back(offset.value(), std::move(bytes));
    }
    return {};
}

Result<Definition> row_of(std::string_view row) {
    Definition out;
    out.row = row;
    const auto number = [](std::string_view text, std::uint32_t& to) {
        auto read = decimal(text);
        if (read)
            to = read.value();
        return read ? Error{} : read.error();
    };
    const bool each = row.starts_with("each:");
    out.append = row.starts_with("append:");
    if (each || out.append)
        next(row, ':');
    if (auto error = number(next(row, ':'), out.table_index); !error.ok())
        return error;
    if (out.append) {
        if (auto error = shape(next(row, ':'), out); !error.ok())
            return error;
        out.append_id = row;
        if (row.empty() || row.find('\0') != row.npos)
            return make_error(ErrorCode::InvalidArgument, "append id must be nonempty and contain no NUL");
    } else if (each) {
        if (auto error = number(next(row, ':'), out.record_size); !error.ok())
            return error;
        out.each.emplace();
        if (auto records = next(row, ':'); records != "*")
            do {
                if (auto error = number(next(records, ','), out.each->emplace_back()); !error.ok())
                    return error;
            } while (!records.empty());
        if (auto error = conditions(next(row, ':'), out); !error.ok())
            return error;
        const bool copies = row.find(':') != row.npos;
        const auto function = next(row, ':');
        if (const auto read =
                std::from_chars(function.data(), function.data() + function.size(), out.function);
            read.ec != std::errc{} || read.ptr != function.data() + function.size())
            return make_error(ErrorCode::InvalidArgument, "TBCR rule requires a function's number, or 0");
        if (copies)
            if (auto error = shape(row, out); !error.ok())
                return error;
    } else {
        if (auto error = number(next(row, ':'), out.record_index); !error.ok())
            return error;
        if (auto error = number(row, out.record_size); !error.ok())
            return error;
    }
    if (!out.record_size)
        return make_error(ErrorCode::OutOfRange, "TBCR record stride must be positive");
    return out;
}
}
Result<Region> TbcrPatchProvider::bind(const ResourceLocator& locator, const PropertyPath& path) {
    return bind_owned(locator, path, {});
}
Result<Region> TbcrPatchProvider::bind_owned(const ResourceLocator& locator, const PropertyPath& path,
                                             std::string_view owner_id) {
    if (locator.provider != id() || locator.target.empty() ||
        locator.target.str().find('\0') != std::string::npos || !locator.class_guard.empty())
        return make_error(ErrorCode::InvalidArgument,
                          "TBCR requires an exact asset identity and no class guard");
    auto read = row_of(locator.row);
    if (!read)
        return read.error();
    const auto& row = read.value();
    if ((row.append || row.each) && (owner_id.empty() || owner_id.find('\0') != owner_id.npos))
        return make_error(ErrorCode::InvalidArgument,
                          "a TBCR append or rule requires authoritative owner identity");
    const auto stride = row.record_size;
    auto selected = Result<Span>(Span{0, stride, 0});
    if (!row.append)
        selected = span(path, stride);
    else if (path.string() != "Record" || path.segments.size() != 1 ||
             path.segments[0].kind != PathSegment::Kind::Field || path.segments[0].index != 0)
        return make_error(ErrorCode::PathNotFound, "TBCR append requires complete Record property");
    if (!selected)
        return selected.error();
    const bool acts = row.function || (row.each && row.from);
    if (selected->plane == function_plane && !acts)
        return make_error(ErrorCode::PathNotFound, "only a TBCR rule with a function or a source has one");

    const auto table = std::to_string(stride) + ':' + std::to_string(row.table_index);
    const SharedText key(part(path_key(locator.target)) +
                         (row.append ? ":append:" + table + ':' + part(owner_id) + ':' + part(row.append_id)
                          : row.each ? ":each:" + part(owner_id) + ':' + row.row
                                     : ":" + table + ':' + std::to_string(row.record_index)));
    Region region;
    region.identity = {1, 1, 0, 1};
    region.storage_key = key;
    region.offset = std::uint64_t(selected->plane) * stride + selected->offset;
    region.byte_mask.assign(selected->length, 0xFF);
    region.type.kind = ScalarKind::UnsignedInt;
    region.type.size = 1;
    region.canonical_path = names_(path.string());
    region.identity_tracking = IdentityTracking::VerifiedStructuralEpoch;
    region.restorable = true;
    region.byte_sequence = true;
    return region;
}
Result<EncodedValue> TbcrPatchProvider::prepare(const Region& region, const Value& value) {
    if (value.kind() != ValueKind::Bytes)
        return make_error(ErrorCode::TypeMismatch, "TBCR span requires bytes input");
    if (value.as_bytes().size() != region.byte_mask.size())
        return make_error(ErrorCode::InvalidArgument, "TBCR bytes length mismatch");
    return EncodedValue{value.as_bytes(), region.byte_mask};
}
Result<Value> TbcrPatchProvider::decode(const Region&, std::span<const std::uint8_t> bytes) {
    return Value::bytes({bytes.begin(), bytes.end()});
}
std::vector<Definition> TbcrPatchProvider::definitions(std::span<const InEffect> operations) {
    std::vector<Definition> result;
    const auto checked = [](auto value) {
        if (!value)
            throw std::runtime_error(value.error().message);
        return std::move(value).value();
    };
    for (const auto& [owner, assignment, request, index] : operations) {
        const auto& at = assignment->locator;
        if (result.empty() || result.back().owner_id != owner->id || result.back().row != at.row) {
            auto& made = result.emplace_back(checked(row_of(at.row)));
            made.asset = at.target;
            made.owner_id = owner->id;
            for (auto* bytes : {&made.bytes, &made.active_mask, &made.expect_bytes, &made.expect_mask})
                bytes->resize(made.record_size);
        }
        auto& made = result.back();
        const auto& bytes = assignment->value.as_bytes();
        const auto [offset, length, plane] =
            made.append ? Span{0, made.record_size, 0} : checked(span(*assignment->path, made.record_size));
        if (plane == function_plane)
            continue;
        std::copy_n(bytes.begin(), length, (plane ? made.expect_bytes : made.bytes).begin() + offset);
        std::fill_n((plane ? made.expect_mask : made.active_mask).begin() + offset, length,
                    std::uint8_t{0xFF});
    }
    for (auto begin = result.begin(); begin != result.end();) {
        const auto end = std::find_if(begin, result.end(),
                                      [&](const auto& other) { return other.owner_id != begin->owner_id; });
        std::ranges::stable_sort(begin, end, {}, [](const auto& made) {
            return made.each && !made.named() ? 0 : made.from && !made.append ? 1 : 2;
        });
        begin = end;
    }
    return result;
}
}
