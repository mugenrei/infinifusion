#include "host/tbcr_service.hpp"
#include "formats/tbcr_schema.hpp"
#include <algorithm>
#include <cstring>
#include <span>
#include <stdexcept>

namespace infinifusion::host {
namespace {
std::string copy(IF_String s) {
    if (s.length && !s.data)
        throw std::invalid_argument("invalid string span");
    std::string result(s.length ? s.data : "", s.length);
    if (result.find('\0') != std::string::npos)
        throw std::invalid_argument("embedded NUL");
    return result;
}
template <size_t N> void put(char (&out)[N], std::string_view value) {
    const auto size = std::min(value.size(), N - 1);
    std::memcpy(out, value.data(), size);
    out[size] = 0;
}
core::Value scalar(const IF_Value& value) {
    if (value.size != sizeof(value))
        throw std::invalid_argument("value size mismatch");
    switch (value.kind) {
    case IF_INT64:
        return core::Value::signed_integer(value.signed_value);
    case IF_UINT64:
        return core::Value::unsigned_integer(value.unsigned_value);
    case IF_FLOAT64:
        return core::Value::floating(value.float_value);
    case IF_STRING:
    case IF_ENUM:
        return core::Value::string(value.text.data ? std::string(value.text.data, value.text.length) : std::string{});
    default:
        throw std::invalid_argument("TBCR writes require numeric or text values");
    }
}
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

uint32_t compiled_output(IF_TbcrCompiled& output, const IF_CopyBuffer* buffer, std::string_view asset,
                         std::string_view row, std::string_view property, std::span<const uint8_t> bytes) {
    constexpr std::string_view provider = "smtvv.tbcr";
    if (asset.size() > UINT32_MAX || row.size() > UINT32_MAX || property.size() > UINT32_MAX ||
        bytes.size() > UINT32_MAX) {
        put(output.message, "compiled target/value exceeds uint32 span representation");
        return IF_OUT_OF_RANGE;
    }
    output.provider = {nullptr, static_cast<uint32_t>(provider.size())};
    output.asset = {nullptr, static_cast<uint32_t>(asset.size())};
    output.row = {nullptr, static_cast<uint32_t>(row.size())};
    output.property = {nullptr, static_cast<uint32_t>(property.size())};
    output.byte_count = static_cast<uint32_t>(bytes.size());
    output.value.size = sizeof(IF_Value);
    output.value.kind = IF_BYTES;
    output.value.bytes = {nullptr, output.byte_count};
    output.payload_size =
        uint64_t(provider.size()) + asset.size() + row.size() + property.size() + bytes.size();
    if (buffer && buffer->capacity && !buffer->data)
        return IF_INVALID_ARGUMENT;
    if (!buffer || buffer->capacity < output.payload_size)
        return IF_LIMIT_EXCEEDED;
    auto* cursor = static_cast<char*>(buffer->data);
    const auto text = [&](std::string_view source) {
        const IF_String span{cursor, static_cast<uint32_t>(source.size())};
        if (!source.empty())
            std::memcpy(cursor, source.data(), source.size());
        cursor += source.size();
        return span;
    };
    output.provider = text(provider);
    output.asset = text(asset);
    output.row = text(row);
    output.property = text(property);
    if (!bytes.empty())
        std::memcpy(cursor, bytes.data(), bytes.size());
    output.value.bytes = {reinterpret_cast<const uint8_t*>(cursor), output.byte_count};
    return IF_OK;
}
}
uint32_t IF_CALL tbcr_compile_append(const IF_TbcrAppend* input, IF_TbcrCompiled* output,
                                     const IF_CopyBuffer* buffer) noexcept {
    if (!output || output->size != sizeof(*output))
        return IF_INVALID_ARGUMENT;
    *output = {};
    output->size = sizeof(*output);
    const auto fail = [&](uint32_t code, std::string_view reason) {
        put(output->message, reason);
        return code;
    };
    try {
        if (!input || input->size != sizeof(*input) || !input->writes || !input->write_count)
            return fail(IF_INVALID_ARGUMENT, "invalid append descriptor");
        namespace schema = formats::tbcr;
        const auto asset_name = copy(input->asset);
        const auto* asset = schema::asset(asset_name);
        const auto alias = copy(input->table_alias);
        const auto* table =
            asset ? (alias.empty() ? schema::table(*asset, input->table_index) : schema::table(*asset, alias))
                  : nullptr;
        const auto asset_path = asset ? std::string(asset->path) : asset_name;
        if (!exact_asset_path(asset_path))
            return fail(IF_INVALID_ARGUMENT,
                        "asset requires a known alias or fully qualified /Root/.../Package.Object path");
        const auto declaration_id = copy(input->id);
        if (declaration_id.empty())
            return fail(IF_INVALID_ARGUMENT, "append id must be nonempty");
        if (!alias.empty() && !table)
            return fail(IF_CAPABILITY_UNAVAILABLE,
                        "unknown table alias; raw tables require a numeric selector");
        if (table && input->record_size && input->record_size != table->stride)
            return fail(IF_GUARD_MISMATCH, "record_size differs from schema stride");
        const auto stride = table ? table->stride : input->record_size;
        if (!stride)
            return fail(IF_OUT_OF_RANGE, "record stride must be positive");
        const auto table_index = table ? table->index : input->table_index;
        std::vector<schema::Write> writes;
        writes.reserve(input->write_count);
        std::string unique;
        for (uint32_t i = 0; i < input->write_count; ++i) {
            const auto& write = input->writes[i];
            if (write.size != sizeof(write) || (write.flags & ~uint32_t(IF_TBCR_WRITE_UNIQUE)) ||
                !write.values || !write.value_count)
                return fail(IF_INVALID_ARGUMENT, "invalid write descriptor or flags for an append");
            const auto property = copy(write.property), type = copy(write.type);
            if (!property.empty() && (!type.empty() || write.offset))
                return fail(IF_INVALID_ARGUMENT, "named write cannot also specify raw offset/type");
            if (!property.empty() && !table)
                return fail(IF_CAPABILITY_UNAVAILABLE, "named writes require a known table schema");
            if (property.empty() && !input->record_size)
                return fail(IF_INVALID_ARGUMENT, "raw writes require record_size");
            std::vector<core::Value> values;
            values.reserve(write.value_count);
            for (uint32_t j = 0; j < write.value_count; ++j)
                values.push_back(scalar(write.values[j]));
            auto encoded = property.empty() ? schema::encode_raw(write.offset, type, values)
                                            : schema::encode_named(*table, property, values);
            if (!encoded)
                return fail(static_cast<uint32_t>(encoded.error().code), encoded.error().message);

            if (write.flags & IF_TBCR_WRITE_UNIQUE)
                unique += "u" + std::to_string(encoded->offset) + "." + std::to_string(encoded->bytes.size());
            writes.push_back(std::move(encoded.value()));
        }
        auto encoded = schema::assemble_record(stride, writes);
        if (!encoded)
            return fail(static_cast<uint32_t>(encoded.error().code), encoded.error().message);
        const auto& bytes = encoded.value();
        const auto row = "append:" + std::to_string(table_index) + ":" + std::to_string(stride) + unique + ":" +
                         declaration_id;
        put(output->message, "prepared logical append; source materialization is a separate outcome");
        return compiled_output(*output, buffer, asset_path, row, "Record", bytes);
    } catch (const std::invalid_argument& e) {
        return fail(IF_INVALID_ARGUMENT, e.what());
    } catch (const std::exception& e) {
        return fail(IF_INTERNAL, e.what());
    } catch (...) {
        return fail(IF_INTERNAL, "TBCR preparation failed");
    }
}
uint32_t IF_CALL tbcr_compile_update(const IF_TbcrUpdate* input, IF_TbcrCompiled* output,
                                     const IF_CopyBuffer* buffer) noexcept {
    if (!output || output->size != sizeof(*output))
        return IF_INVALID_ARGUMENT;
    *output = {};
    output->size = sizeof(*output);
    const auto fail = [&](uint32_t code, std::string_view reason) {
        put(output->message, reason);
        return code;
    };
    try {
        if (!input || input->size != sizeof(*input) || !input->write)
            return fail(IF_INVALID_ARGUMENT, "invalid update descriptor");
        namespace schema = formats::tbcr;
        const auto asset_name = copy(input->asset);
        const auto* asset = schema::asset(asset_name);
        const auto asset_path = asset ? std::string(asset->path) : asset_name;
        if (!exact_asset_path(asset_path))
            return fail(IF_INVALID_ARGUMENT,
                        "asset requires a known alias or fully qualified /Root/.../Package.Object path");
        const auto alias = copy(input->table_alias);
        const auto* table =
            asset ? (alias.empty() ? schema::table(*asset, input->table_index) : schema::table(*asset, alias))
                  : nullptr;
        if (!alias.empty() && !table)
            return fail(IF_CAPABILITY_UNAVAILABLE,
                        "unknown table alias; raw tables require a numeric selector");
        if (table && input->record_size && input->record_size != table->stride)
            return fail(IF_GUARD_MISMATCH, "record_size differs from schema stride");
        const auto stride = table ? table->stride : input->record_size;
        if (!stride)
            return fail(IF_OUT_OF_RANGE, "record stride must be positive");
        const auto table_index = table ? table->index : input->table_index;
        const auto& write = *input->write;
        if (write.size != sizeof(write) || (write.flags & ~uint32_t(IF_TBCR_WRITE_EXPECT)) || !write.values ||
            !write.value_count)
            return fail(IF_INVALID_ARGUMENT, "invalid write descriptor or flags for an update");
        const auto property = copy(write.property), type = copy(write.type);
        if (!property.empty() && (!type.empty() || write.offset))
            return fail(IF_INVALID_ARGUMENT, "named write cannot also specify raw offset/type");
        if (!property.empty() && !table)
            return fail(IF_CAPABILITY_UNAVAILABLE, "named writes require a known table schema");
        if (property.empty() && !input->record_size)
            return fail(IF_INVALID_ARGUMENT, "raw writes require record_size");
        std::vector<core::Value> values;
        values.reserve(write.value_count);
        for (uint32_t j = 0; j < write.value_count; ++j)
            values.push_back(scalar(write.values[j]));
        auto encoded = property.empty() ? schema::encode_raw(write.offset, type, values)
                                        : schema::encode_named(*table, property, values);
        if (!encoded)
            return fail(static_cast<uint32_t>(encoded.error().code), encoded.error().message);
        if (encoded->offset >= stride || encoded->bytes.size() > stride - encoded->offset)
            return fail(IF_OUT_OF_RANGE, "write exceeds record stride");
        const auto row = std::to_string(table_index) + ":" + std::to_string(input->record_index) + ":" +
                         std::to_string(stride);
        const auto field = std::string(write.flags & IF_TBCR_WRITE_EXPECT ? "Expect[" : "Bytes[") +
                           std::to_string(encoded->offset) + "][" + std::to_string(encoded->bytes.size()) + "]";
        output->byte_offset = encoded->offset;
        put(output->message, "prepared logical span; consumer application is a separate startup outcome");
        return compiled_output(*output, buffer, asset_path, row, field, encoded->bytes);
    } catch (const std::invalid_argument& e) {
        return fail(IF_INVALID_ARGUMENT, e.what());
    } catch (const std::exception& e) {
        return fail(IF_INTERNAL, e.what());
    } catch (...) {
        return fail(IF_INTERNAL, "TBCR update preparation failed");
    }
}

}
