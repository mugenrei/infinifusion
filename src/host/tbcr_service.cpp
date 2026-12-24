#include "host/tbcr_service.hpp"
#include "formats/tbcr_schema.hpp"
#include <algorithm>
#include <cstring>
#include <span>
#include <stdexcept>
#include <vector>

namespace infinifusion::host {
namespace {
bool exact_asset_path(std::string_view path) {
    if (!path.starts_with('/'))
        return false;
    const auto dot = path.find('.');
    if (dot == path.npos || path.find('.', dot + 1) != path.npos)
        return false;
    const auto package = path.substr(0, dot), object = path.substr(dot + 1);
    const auto slash = package.rfind('/');
    if (!slash || slash == package.npos || slash + 1 == package.size() || object.empty() ||
        object.find('/') != object.npos || path.find('\\') != path.npos ||
        std::any_of(path.begin(), path.end(), [](unsigned char c) { return c < 32; }))
        return false;
    auto remaining = package.substr(1);
    while (!remaining.empty()) {
        const auto end = remaining.find('/');
        if (remaining.substr(0, end).empty())
            return false;
        if (end == remaining.npos)
            return true;
        remaining.remove_prefix(end + 1);
    }
    return false;
}

}
namespace tbcr {
namespace schema = formats::tbcr;
namespace {
using core::ErrorCode;
struct Selected {
    std::string asset_path;
    const schema::TableSchema* table{};
    uint32_t stride{}, index{};
};
core::Result<Selected> select(const Table& input) {
    const auto* asset = schema::asset(input.asset);
    const auto* table = asset ? (input.alias.empty() ? schema::table(*asset, input.index)
                                                     : schema::table(*asset, input.alias))
                              : nullptr;
    Selected out{asset ? std::string(asset->path) : input.asset, table, 0, 0};
    if (!exact_asset_path(out.asset_path))
        return core::make_error(ErrorCode::InvalidArgument, schema::no_asset(input.asset));
    if (!input.alias.empty() && !table)
        return core::make_error(ErrorCode::CapabilityUnavailable, schema::no_table(asset, input.alias));
    if (table && input.record_size && input.record_size != table->stride)
        return core::make_error(ErrorCode::GuardMismatch, "record_size differs from schema stride");
    out.stride = table ? table->stride : input.record_size;
    if (!out.stride)
        return core::make_error(ErrorCode::OutOfRange,
                                "a table given by its number needs record_size, the bytes of one entry");
    out.index = table ? table->index : input.index;
    return out;
}
core::Result<schema::Write> encode(const Table& input, const Selected& selected, const Write& write) {
    if (write.values.empty())
        return core::make_error(ErrorCode::InvalidArgument, "a write needs at least one value");
    if (!write.field.empty() && (!write.type.empty() || write.offset))
        return core::make_error(ErrorCode::InvalidArgument, "named write cannot also specify raw offset/type");
    if (!write.field.empty() && !selected.table)
        return core::make_error(ErrorCode::CapabilityUnavailable, "named writes require a known table schema");
    if (write.field.empty() && !input.record_size)
        return core::make_error(ErrorCode::InvalidArgument, "raw writes require record_size");
    return write.field.empty() ? schema::encode_raw(write.offset, write.type, write.values)
                               : schema::encode_named(*selected.table, write.field, write.values);
}
}
core::Error check(const Table& input) {
    const auto selected = select(input);
    return selected ? core::Error{} : selected.error();
}
core::Result<Compiled> append(const Table& input, std::span<const Write> writes, std::string_view id) {
    auto selected = select(input);
    if (!selected)
        return selected.error();
    if (id.empty())
        return core::make_error(ErrorCode::InvalidArgument, "append id must be nonempty");
    if (writes.empty())
        return core::make_error(ErrorCode::InvalidArgument, "an appended record needs at least one write");
    std::vector<schema::Write> encoded_writes;
    encoded_writes.reserve(writes.size());
    std::string unique;
    for (const auto& write : writes) {
        if (write.flags & ~uint32_t(write_unique | write_unique_in_asset | write_unique_name))
            return core::make_error(ErrorCode::InvalidArgument, "invalid write flags for an append");
        auto encoded = encode(input, selected.value(), write);
        if (!encoded)
            return core::make_error(
                encoded.error().code,
                (write.field.empty() ? "offset " + std::to_string(write.offset) : write.field) + ": " +
                    encoded.error().message);

        if (write.flags)
            unique += (write.flags & write_unique_name       ? 'n'
                       : write.flags & write_unique_in_asset ? 'a'
                                                             : 'u') +
                      std::to_string(encoded->offset) + "." + std::to_string(encoded->bytes.size());
        encoded_writes.push_back(std::move(encoded.value()));
    }
    auto record = schema::assemble_record(selected->stride, encoded_writes);
    if (!record)
        return record.error();
    return Compiled{selected->asset_path,
                    "append:" + std::to_string(selected->index) + ":" + std::to_string(selected->stride) + unique +
                        ":" + std::string(id),
                    "Record", std::move(record.value()), 0};
}
core::Result<Compiled> update(const Table& input, uint32_t record, const Write& write) {
    auto selected = select(input);
    if (!selected)
        return selected.error();
    if (write.flags & ~uint32_t(write_expect))
        return core::make_error(ErrorCode::InvalidArgument, "invalid write flags for an update");
    auto encoded = encode(input, selected.value(), write);
    if (!encoded)
        return encoded.error();
    if (encoded->offset >= selected->stride || encoded->bytes.size() > selected->stride - encoded->offset)
        return core::make_error(ErrorCode::OutOfRange, "write exceeds record stride");
    return Compiled{selected->asset_path,
                    std::to_string(selected->index) + ":" + std::to_string(record) + ":" +
                        std::to_string(selected->stride),
                    std::string(write.flags & write_expect ? "Expect[" : "Bytes[") +
                        std::to_string(encoded->offset) + "][" + std::to_string(encoded->bytes.size()) + "]",
                    std::move(encoded->bytes), encoded->offset};
}
}

}
