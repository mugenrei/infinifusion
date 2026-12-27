#pragma once
#include "unreal/tbcr_source.hpp"
#include <array>
#include <map>
#include <optional>
#include <string>
#include <string_view>

namespace infinifusion::unreal {

struct TbcrSourceIdentity {
    std::uintptr_t object{}, outer{};
    std::int32_t index{}, serial{}, name_index{};
    std::uint32_t name_number{};
    bool operator==(const TbcrSourceIdentity&) const = default;
};

struct TbcrMaterialization {
    TbcrPublication state{TbcrPublication::Unchanged};
    bool cleanup_certain{true}, source_published{};
    std::uint32_t update_records{}, append_records{}, before_bytes{}, after_bytes{};
    std::uint32_t before_hash{}, after_hash{};
    std::vector<core::Refusal> refused;
    std::vector<std::uint32_t> table_records;
};

template <class ValidIdentity, class ReadHeader, class Read, class Write, class Writable,
          class PrepareAllocation, class Allocate, class Release, class WriteHeader>
struct TbcrMaterializerAccess {
    ValidIdentity valid_identity;
    ReadHeader read_header;
    Read read_bytes;
    Write write_bytes;
    Writable writable;
    PrepareAllocation prepare_allocation;
    Allocate allocate;
    Release release;
    WriteHeader write_header;
};

using TbcrOthers = std::function<std::optional<std::span<const core::TbcrPatchProvider::Definition>>(
    std::span<const core::Refusal>)>;

class TbcrSourceMaterializer {
    struct Projection {
        TbcrSourceIdentity identity;
        std::uintptr_t data{};
        infinifusion::tbcr::Bytes base;
        std::size_t last{};
    };
    std::map<std::string, Projection, std::less<>> projections_;

    static std::size_t hashed(const infinifusion::tbcr::Bytes& bytes) noexcept {
        return std::hash<std::string_view>{}({reinterpret_cast<const char*>(bytes.data()), bytes.size()});
    }
    static std::uint32_t fingerprint(std::span<const std::uint8_t> bytes) noexcept {
        std::uint32_t hash = 2166136261u;
        for (auto byte : bytes)
            hash = (hash ^ byte) * 16777619u;
        return hash;
    }

public:
    bool has_projection(std::string_view asset) const {
        return projections_.find(asset) != projections_.end();
    }

    template <class Access>
    TbcrPublication apply(std::string_view asset, const TbcrSourceIdentity& identity,
                          std::uintptr_t current_data_stamp, bool fresh_source, TbcrBufferHeader header,
                          std::span<const core::TbcrPatchProvider::Definition> definitions, Access& access,
                          TbcrMaterialization& partial, const TbcrFunction& run = {},
                          const TbcrOthers& others = {}) {
        partial = {};
        if (!header.data || header.num < 12 || header.max < header.num)
            throw std::runtime_error("TBCR source header unavailable");
        const auto same_source = [&]() noexcept {
            TbcrBufferHeader current{};
            return access.read_header(current) && access.valid_identity() && current == header;
        };
        const auto data_at = [&](std::size_t offset) noexcept {
            return static_cast<std::uint8_t*>(header.data) + offset;
        };
        infinifusion::tbcr::Bytes original(static_cast<std::size_t>(header.num));
        if (!same_source() || !access.read_bytes(header.data, std::span(original)) || !same_source())
            throw std::runtime_error("TBCR source copy unavailable");
        const auto current_document = infinifusion::tbcr::Document::parse(original);
        auto projection = projections_.find(asset);
        const bool new_identity = projection == projections_.end() || projection->second.identity != identity;
        if (fresh_source || new_identity) {
            Projection next;
            next.identity = identity;
            next.data = current_data_stamp;
            next.base = original;
            next.last = hashed(original);
            if (projection == projections_.end())
                projection = projections_.emplace(std::string(asset), std::move(next)).first;
            else
                projection->second = std::move(next);
        } else if (projection->second.data != current_data_stamp ||
                   projection->second.last != hashed(original)) {
            throw std::runtime_error(
                "TBCR source changed outside the owned image; no reappend or baseline overwrite");
        }
        auto candidate = compose_tbcr_source(projection->second.base, asset, definitions, run);
        for (auto told = candidate.refused; others;) {
            const auto instead = others(told);
            if (!instead)
                break;
            auto next = compose_tbcr_source(projection->second.base, asset, *instead, run);
            told = next.refused;
            next.refused.insert(next.refused.begin(), candidate.refused.begin(), candidate.refused.end());
            candidate = std::move(next);
        }
        if (candidate.bytes.size() > static_cast<std::size_t>(INT32_MAX))
            throw std::runtime_error("TBCR composed source exceeds native TArray int32 capacity");
        partial.before_bytes = static_cast<std::uint32_t>(original.size());
        partial.after_bytes = static_cast<std::uint32_t>(candidate.bytes.size());
        partial.update_records = candidate.update_records;
        partial.append_records = candidate.append_records;
        partial.refused = candidate.refused;
        const auto target_document = infinifusion::tbcr::Document::parse(candidate.bytes);
        bool same_framing = original.size() == candidate.bytes.size() &&
                            current_document.header_size() == target_document.header_size() &&
                            current_document.sections().size() == target_document.sections().size() &&
                            std::equal(original.begin(), original.begin() + current_document.header_size(),
                                       candidate.bytes.begin());
        for (std::size_t i = 0; same_framing && i < current_document.sections().size(); ++i) {
            const auto& before = current_document.sections()[i];
            const auto& after = target_document.sections()[i];
            same_framing = before.offset == after.offset &&
                           std::equal(original.begin() + before.offset, original.begin() + before.offset + 16,
                                      candidate.bytes.begin() + after.offset);
        }
        if (candidate.bytes != original && same_framing) {
            std::vector<infinifusion::tbcr::RecordEdit> edits;
            std::size_t scratch_size = 16;
            for (const auto& section : current_document.sections()) {
                if (std::equal(original.begin() + section.data_offset,
                               original.begin() + section.data_offset + section.data_bytes,
                               candidate.bytes.begin() + section.data_offset))
                    continue;
                for (std::size_t record = 0; record < section.record_count; ++record) {
                    const auto before = current_document.record(section.index, record),
                               after = target_document.record(section.index, record);
                    if (!std::equal(before.begin(), before.end(), after.begin())) {
                        edits.push_back({section.data_offset + record * section.record_stride,
                                         {before.begin(), before.end()},
                                         {after.begin(), after.end()}});
                        scratch_size = std::max(scratch_size, before.size());
                    }
                }
            }
            infinifusion::tbcr::Bytes scratch(scratch_size), observed_header(current_document.header_size());
            const auto valid = [&]() noexcept {
                if (!same_source() || !access.read_bytes(header.data, std::span(observed_header)) ||
                    !std::equal(observed_header.begin(), observed_header.end(), original.begin()))
                    return false;
                std::array<std::uint8_t, 16> section_header{};
                for (const auto& section : current_document.sections())
                    if (!access.read_bytes(data_at(section.offset), std::span(section_header)) ||
                        !std::equal(section_header.begin(), section_header.end(),
                                    original.begin() + section.offset))
                        return false;
                return true;
            };
            for (const auto& edit : edits)
                if (!access.writable(data_at(edit.offset), edit.after.size()))
                    throw std::runtime_error("TBCR source record storage not writable");
            partial.state = publish_tbcr_records(
                edits, scratch, valid,
                [&](std::size_t offset, std::span<std::uint8_t> bytes) noexcept {
                    return access.read_bytes(data_at(offset), bytes);
                },
                [&](std::size_t offset, std::span<const std::uint8_t> bytes) noexcept {
                    return access.write_bytes(data_at(offset), bytes);
                });
            partial.source_published = partial.state == TbcrPublication::Applied;
        } else if (candidate.bytes != original) {
            if (!access.prepare_allocation())
                throw std::runtime_error("TBCR engine allocation/header certificate unavailable");
            infinifusion::tbcr::Bytes scratch(candidate.bytes.size()), source_check(original.size());
            const auto valid = [&]() noexcept {
                return same_source() && access.read_bytes(header.data, std::span(source_check)) &&
                       source_check == original;
            };
            const auto result = publish_tbcr_buffer(
                header, candidate.bytes, scratch, valid, access.allocate, access.release, access.read_bytes,
                [&](void* pointer, std::span<const std::uint8_t> bytes) noexcept {
                    return access.writable(pointer, bytes.size()) && access.write_bytes(pointer, bytes);
                },
                [&](TbcrBufferHeader& output) noexcept {
                    return access.valid_identity() && access.read_header(output);
                },
                [&](const TbcrBufferHeader& output) noexcept {
                    return access.valid_identity() && access.write_header(output);
                });
            partial.state = result.state;
            partial.cleanup_certain = result.cleanup_certain;
            partial.source_published = partial.state == TbcrPublication::Applied;
        }
        if (partial.state == TbcrPublication::Rejected || partial.state == TbcrPublication::Recovered ||
            partial.state == TbcrPublication::RecoveryUncertain)
            return partial.state;

        TbcrBufferHeader published{};
        if (!access.read_header(published) || !access.valid_identity())
            throw std::runtime_error("TBCR source publication identity outcome unknown");
        for (const auto& section : target_document.sections())
            partial.table_records.push_back(section.record_count);
        projection->second.last = hashed(candidate.bytes);
        projection->second.data = reinterpret_cast<std::uintptr_t>(published.data);
        partial.before_hash = fingerprint(original);
        partial.after_hash = fingerprint(candidate.bytes);
        return partial.state;
    }
};
}
