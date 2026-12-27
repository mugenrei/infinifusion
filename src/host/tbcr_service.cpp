#include "host/tbcr_service.hpp"
#include "core/suggest.hpp"
#include "host/values.hpp"
#include <algorithm>
#include <cmath>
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
    if (!write.field.empty() && (!write.type.empty() || write.offset))
        return core::make_error(ErrorCode::InvalidArgument, "named write cannot also specify raw offset/type");
    if (!write.field.empty() && !selected.table)
        return core::make_error(ErrorCode::CapabilityUnavailable, "named writes require a known table schema");
    if (write.field.empty() && !input.record_size)
        return core::make_error(ErrorCode::InvalidArgument, "raw writes require record_size");
    return write.field.empty() ? schema::encode_raw(write.offset, write.type, write.values)
                               : schema::encode_named(*selected.table, write.field, write.values);
}

core::Result<std::string> source_shape(const Table& input, const Selected& selected, const Source& from) {
    const auto said = [](core::Error error) {
        error.message = "from: " + error.message;
        return error;
    };
    const Table table{input.asset, from.alias, from.index, from.alias.empty() ? selected.stride : 0};
    const auto source = select(table);
    if (!source)
        return said(source.error());
    if (source->stride != selected.stride)
        return core::make_error(ErrorCode::InvalidArgument,
                                "from names a table whose records are " + std::to_string(source->stride) +
                                    " bytes, and this one's are " + std::to_string(selected.stride));
    auto shape = "f" + std::to_string(source->index);
    if (from.record)
        shape += "." + std::to_string(*from.record);
    for (const auto& condition : from.where) {
        const auto encoded = encode(table, source.value(), condition);
        if (!encoded)
            return said(core::make_error(encoded.error().code,
                                         "where." + condition.field + ": " + encoded.error().message));
        shape += "w" + std::to_string(encoded->offset) + ".";
        for (const auto byte : encoded->bytes)
            for (const auto digit : {byte >> 4, byte & 15})
                shape += "0123456789ABCDEF"[digit];
    }
    return shape + (from.optional ? "o" : "");
}
}
core::Error check(const Table& input) {
    const auto selected = select(input);
    return selected ? core::Error{} : selected.error();
}
core::Result<Compiled> append(const Table& input, std::span<const Write> writes, std::string_view id,
                              const std::optional<Source>& from, std::optional<uint32_t> place) {
    auto selected = select(input);
    if (!selected)
        return selected.error();
    if (id.empty())
        return core::make_error(ErrorCode::InvalidArgument, "append id must be nonempty");
    if (writes.empty())
        return core::make_error(ErrorCode::InvalidArgument, "an appended record needs at least one write");
    std::vector<schema::Write> encoded_writes;
    encoded_writes.reserve(writes.size());
    std::string shape;
    std::vector<bool> written(selected->stride);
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
            shape += (write.flags & write_unique_name       ? 'n'
                      : write.flags & write_unique_in_asset ? 'a'
                                                            : 'u') +
                     std::to_string(encoded->offset) + "." + std::to_string(encoded->bytes.size());
        for (std::size_t i = encoded->offset; i < encoded->offset + encoded->bytes.size() && i < written.size(); ++i)
            written[i] = true;
        encoded_writes.push_back(std::move(encoded.value()));
    }
    const std::vector<uint8_t> blank(from ? selected->stride : 0);
    auto record = schema::assemble_record(selected->stride, encoded_writes, blank);
    if (!record)
        return record.error();
    if (from && std::find(written.begin(), written.end(), false) != written.end()) {
        const auto source = source_shape(input, selected.value(), *from);
        if (!source)
            return source.error();
        shape += source.value();
        for (std::size_t i = 0; i < written.size(); ++i) {
            const auto begin = i;
            while (i < written.size() && !written[i])
                ++i;
            if (i > begin)
                shape += "k" + std::to_string(begin) + "." + std::to_string(i - begin);
        }
    }
    if (place)
        shape += "p" + std::to_string(*place);
    return Compiled{selected->asset_path,
                    "append:" + std::to_string(selected->index) + ":" + std::to_string(selected->stride) + shape +
                        ":" + std::string(id),
                    "Record", std::move(record.value()), 0};
}
core::Result<Compiled> update(const Table& input, const Records& records, const Write* write) {
    auto selected = select(input);
    if (!selected)
        return selected.error();
    const auto table = std::to_string(selected->index), stride = std::to_string(selected->stride);
    std::string row;
    if (records.named.size() == 1 && records.where.empty() && !records.function && !records.from)
        row = table + ":" + std::to_string(records.named[0]) + ":" + stride;
    else {
        row = "each:" + table + ":" + stride + ":";
        for (const auto record : records.named)
            row += std::to_string(record) + ",";
        if (records.named.empty())
            row += "*";
        else
            row.pop_back();
        std::string where;
        for (const auto& condition : records.where) {
            const auto encoded = encode(input, selected.value(), condition);
            if (!encoded)
                return core::make_error(encoded.error().code,
                                        "where." + condition.field + ": " + encoded.error().message);
            where += (where.empty() ? "" : ",") + std::to_string(encoded->offset) + "=";
            for (const auto byte : encoded->bytes)
                for (const auto digit : {byte >> 4, byte & 15})
                    where += "0123456789abcdef"[digit];
        }
        row += ":" + where + ":" + std::to_string(records.function);
        if (records.from) {
            const auto source = source_shape(input, selected.value(), *records.from);
            if (!source)
                return source.error();
            row += ":" + source.value();
        }
    }
    if (!write) {
        if (records.function && !selected->table)
            return core::make_error(ErrorCode::CapabilityUnavailable,
                                    "a function needs a table with field names");
        return Compiled{selected->asset_path, std::move(row), "Function", {1}, 0};
    }
    if (write->flags & ~uint32_t(write_expect))
        return core::make_error(ErrorCode::InvalidArgument, "invalid write flags for an update");
    auto encoded = encode(input, selected.value(), *write);
    if (!encoded)
        return encoded.error();
    if (encoded->offset >= selected->stride || encoded->bytes.size() > selected->stride - encoded->offset)
        return core::make_error(ErrorCode::OutOfRange, "write exceeds record stride");
    return Compiled{selected->asset_path, std::move(row),
                    std::string(write->flags & write_expect ? "Expect[" : "Bytes[") +
                        std::to_string(encoded->offset) + "][" + std::to_string(encoded->bytes.size()) + "]",
                    std::move(encoded->bytes), encoded->offset};
}

namespace {
template <class Work> auto answered(Work&& work) -> core::Result<decltype(work())> {
    try {
        return work();
    } catch (const core::Error& error) {
        return error;
    } catch (const std::exception& error) {
        return core::make_error(ErrorCode::InvalidArgument, error.what());
    }
}
bool holds(const schema::FieldSchema& field, std::string_view path) {
    return field.property.size() > path.size() && field.property[path.size()] == '.' &&
           field.property.starts_with(path);
}
}

std::vector<std::string> RecordFrame::inside(const std::string& path) const {
    std::vector<std::string> names;
    for (const auto& field : table_.fields)
        if (path.empty() || holds(field, path)) {
            const auto rest = field.property.substr(path.empty() ? 0 : path.size() + 1);
            if (std::string name(rest.substr(0, rest.find('.')));
                std::ranges::find(names, name) == names.end())
                names.push_back(std::move(name));
        }
    return names;
}

static bool numbered(const std::vector<std::string>& names) {
    return !names.empty() && std::ranges::all_of(names.front(), [](char c) { return c >= '0' && c <= '9'; });
}
json::Value RecordFrame::read(const std::string& path) const {
    const auto names = inside(path);
    if (names.empty()) {
        auto value = schema::decode_named(table_, path, changed_);
        if (!value)
            throw value.error();
        return std::move(value).value();
    }
    if (numbered(names)) {
        json::Value::Array list;
        for (std::size_t i = 1; i <= names.size(); ++i)
            list.push_back(read(path + "." + std::to_string(i)));
        return json::Value(std::move(list));
    }
    json::Value::Object fields;
    for (const auto& name : names)
        fields.emplace_back(name, read(path + "." + name));
    return json::Value(std::move(fields));
}
void RecordFrame::write(const std::string& path, std::vector<core::Value> values) const {
    const auto field = std::ranges::find(table_.fields, path, &schema::FieldSchema::property);
    if (field != table_.fields.end() && field->type != "f32")
        for (auto& value : values)
            if (value.kind() == core::ValueKind::Float && std::abs(value.as_float()) < 0x1p63)
                value = core::Value::signed_integer(static_cast<int64_t>(value.as_float()));
    const auto encoded = schema::encode_named(table_, path, values);
    if (!encoded)
        throw core::make_error(encoded.error().code, path + ": " + encoded.error().message);
    std::ranges::copy(encoded->bytes, changed_.begin() + encoded->offset);
}
void RecordFrame::write(const std::string& path, const json::Value& value) const {
    const auto names = inside(path);
    if (names.empty()) {
        std::vector<core::Value> values;
        if (const auto* list = value.array())
            for (const auto& item : *list)
                values.push_back(values::value(item));
        else
            values.push_back(values::value(value));
        return write(path, std::move(values));
    }
    if (const auto* list = value.array(); numbered(names)) {
        if (!list || list->size() != names.size())
            throw core::make_error(ErrorCode::InvalidArgument, path + ": this is a list of " +
                                                                   std::to_string(names.size()) +
                                                                   "; give all of them");
        for (std::size_t i = 0; i < list->size(); ++i)
            write(path + "." + std::to_string(i + 1), (*list)[i]);
    } else if (const auto* fields = value.object())
        for (const auto& [name, field] : *fields)
            write(path + "." + name, field);
    else if (!list || !list->empty())
        throw core::make_error(ErrorCode::TypeMismatch, path + ": this takes a table of its fields");
}
core::Result<core::Value> RecordFrame::get(std::string_view name) const {
    return answered([&] {
        const std::string path(name);
        if (path == "entry")
            return core::Value::unsigned_integer(entry_);
        const bool dotted = path.find('.') != path.npos;
        if (dotted || std::ranges::none_of(table_.fields, [&](const auto& field) {
                return field.property == path || holds(field, path);
            }))
            throw core::make_error(ErrorCode::NotFound, std::string(table_.alias) + " has no " + path +
                                                            (dotted ? ": " + path.substr(0, path.find('.')) +
                                                                          " is a table in a table"
                                                                    : core::known_names(path, inside({}))));
        const auto value = read(path);
        return value.array() || value.object() ? core::Value::json(json::stringify(value))
                                               : values::value(value);
    });
}
core::Result<core::Value> RecordFrame::check(std::string_view name, const core::Value& value,
                                             const core::Value*) const {
    if (name == "entry")
        return core::make_error(ErrorCode::InvalidArgument,
                                "this is only read; it is the number of the entry");
    if (auto known = get(name); !known)
        return known;
    const auto before = changed_;
    const auto written = answered([&] {
        const bool table = value.kind() == core::ValueKind::Json;
        if (table || !inside(std::string(name)).empty())
            write(std::string(name), table ? *json::parse(value.as_json()).value : json::Value());
        else
            write(std::string(name), std::vector{value});
        return true;
    });
    if (written)
        return get(name);
    changed_ = before;

    auto error = written.error();
    if (error.message.starts_with(name))
        error.message.erase(0, name.size() + (error.message[name.size()] == ':' ? 2 : 1));
    return error;
}
core::Error RecordFrame::set(std::string_view, const core::Value&) {
    std::ranges::copy(changed_, record_.begin());
    return {};
}
}

}
