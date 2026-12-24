#pragma once
#include "core/path_identity.hpp"
#include "core/tbcr_patch.hpp"
#include "formats/tbcr.hpp"
#include "unreal/tbcr_publication.hpp"
#include <algorithm>
#include <climits>
#include <cstring>
#include <map>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

namespace infinifusion::unreal {
struct TbcrSourceImage {
    infinifusion::tbcr::Bytes bytes;
    std::uint32_t update_records{}, append_records{};

    std::vector<core::Refusal> refused;
};

inline TbcrSourceImage compose_tbcr_source(std::span<const std::uint8_t> base, std::string_view asset,
                                           std::span<const core::TbcrPatchProvider::Definition> definitions) {
    auto document = infinifusion::tbcr::Document::parse(base);
    std::vector<infinifusion::tbcr::RecordPatch> patches;
    std::vector<const core::TbcrPatchProvider::Definition*> appends;
    TbcrSourceImage result;
    const auto active = [](const std::vector<std::uint8_t>& mask) {
        return std::any_of(mask.begin(), mask.end(), [](auto byte) { return byte != 0; });
    };
    for (const auto& definition : definitions)
        if (core::PathEqual{}(definition.asset, asset)) {
            const auto what =
                "table " + std::to_string(definition.table_index) +
                (definition.append ? ": append " + definition.owner_id + "/" + definition.append_id
                                   : " record " + std::to_string(definition.record_index));
            const auto refuse = [&](const std::string& reason) {
                result.refused.push_back({definition.row, definition.owner_id, what + " refused: " + reason});
            };
            if (definition.table_index >= document.sections().size()) {
                refuse("the asset has " + std::to_string(document.sections().size()) +
                       " tables, counted from 0");
                continue;
            }
            const auto& section = document.sections()[definition.table_index];
            if (section.record_stride != definition.record_size) {
                refuse("record_size is " + std::to_string(definition.record_size) +
                       ", but the loaded table's records are " + std::to_string(section.record_stride) +
                       " bytes");
                continue;
            }
            if (definition.bytes.size() != definition.record_size ||
                definition.active_mask.size() != definition.record_size)
                throw std::runtime_error("TBCR definition and record size mismatch");
            if (!definition.append && definition.record_index >= section.record_count) {
                refuse("the loaded table has " + std::to_string(section.record_count) +
                       " records, counted from 0; a new record takes id, not entry");
                continue;
            }
            if (definition.append) {
                if (!std::all_of(definition.active_mask.begin(), definition.active_mask.end(),
                                 [](auto byte) { return byte == 0xFF; }))
                    throw std::runtime_error("TBCR append record is not completely initialized");
                std::string clash;
                for (const auto& [offset, length, scope] : definition.unique) {
                    const auto same = [&, &offset = offset, &length = length,
                                       &scope = scope](const auto& other) {
                        return std::equal(other.begin() + offset, other.begin() + offset + length,
                                          definition.bytes.begin() + offset, [&](auto a, auto b) {
                                              return scope == 'n'
                                                         ? core::path_letter(static_cast<char>(a)) ==
                                                               core::path_letter(static_cast<char>(b))
                                                         : a == b;
                                          });
                    };
                    const auto value =
                        scope == 'n' ? "the name" : "the value at offset " + std::to_string(offset);
                    for (std::uint32_t table = 0; clash.empty() && table < document.sections().size();
                         ++table) {
                        const auto& other = document.sections()[table];
                        if (table != definition.table_index &&
                            (scope == 'u' || other.record_stride != section.record_stride))
                            continue;
                        for (std::size_t record = 0; clash.empty() && record < other.record_count; ++record)
                            if (same(document.record(table, record)))
                                clash =
                                    value + " is already used by loaded record " + std::to_string(record) +
                                    (table == definition.table_index ? ""
                                                                     : " of table " + std::to_string(table));
                    }
                    for (const auto* earlier : appends)
                        if (clash.empty() &&
                            (scope != 'u' ? earlier->record_size == definition.record_size
                                          : earlier->table_index == definition.table_index) &&
                            same(earlier->bytes))
                            clash = value + " is already used by a new record of " + earlier->owner_id;
                }
                if (clash.empty())
                    appends.push_back(&definition);
                else
                    refuse(clash);
                continue;
            }
            if (active(definition.expect_mask)) {
                const auto loaded = document.record(definition.table_index, definition.record_index);
                bool matches = true;
                for (std::size_t i = 0; matches && i < definition.expect_mask.size(); ++i)
                    matches = !definition.expect_mask[i] || loaded[i] == definition.expect_bytes[i];
                if (!matches) {
                    refuse("the loaded record does not hold the expected values, so it is not the free entry "
                           "its mods expect");
                    continue;
                }
            }
            if (active(definition.active_mask))
                patches.push_back({definition.table_index, definition.record_index, definition.bytes,
                                   definition.active_mask});
        }
    const auto edits = document.prepare_updates(patches);
    result.update_records = static_cast<std::uint32_t>(patches.size());
    result.bytes = document.serialize();
    for (const auto& edit : edits)
        std::copy(edit.after.begin(), edit.after.end(), result.bytes.begin() + edit.offset);
    document = infinifusion::tbcr::Document::parse(result.bytes);
    std::sort(appends.begin(), appends.end(), [](const auto* a, const auto* b) {
        return std::tie(a->owner_id, a->append_id, a->table_index) <
               std::tie(b->owner_id, b->append_id, b->table_index);
    });

    std::map<std::uint32_t, infinifusion::tbcr::Bytes> added;
    for (const auto* append : appends) {
        auto& records = added[append->table_index];
        records.insert(records.end(), append->bytes.begin(), append->bytes.end());
    }
    for (const auto& [table, records] : added)
        document.append(table, records);
    result.append_records = static_cast<std::uint32_t>(appends.size());
    result.bytes = document.serialize();
    return result;
}

struct TbcrBufferHeader {
    void* data{};
    std::int32_t num{}, max{};
    bool operator==(const TbcrBufferHeader&) const = default;
};
static_assert(sizeof(TbcrBufferHeader) == 16);
struct TbcrBufferResult {
    TbcrPublication state{TbcrPublication::Rejected};
    bool cleanup_certain{true};
};

template <class Valid, class Allocate, class Release, class Read, class Write, class ReadHeader,
          class WriteHeader>
TbcrBufferResult publish_tbcr_buffer(const TbcrBufferHeader& old, std::span<const std::uint8_t> candidate,
                                     std::span<std::uint8_t> scratch, Valid valid, Allocate allocate,
                                     Release release, Read read, Write write, ReadHeader read_header,
                                     WriteHeader write_header) noexcept {
    if (candidate.empty() || candidate.size() > INT32_MAX || scratch.size() != candidate.size() || !valid())
        return {};
    void* replacement{};
    if (!allocate(candidate.size(), &replacement))
        return {TbcrPublication::Rejected, false};
    if (!replacement)
        return {};
    const auto discard = [&]() noexcept {
        return release(replacement);
    };
    if (!write(replacement, candidate) || !read(replacement, scratch) ||
        !std::equal(candidate.begin(), candidate.end(), scratch.begin()) || !valid())
        return {TbcrPublication::Rejected, discard()};
    const TbcrBufferHeader next{replacement, static_cast<std::int32_t>(candidate.size()),
                                static_cast<std::int32_t>(candidate.size())};
    TbcrBufferHeader observed{};
    const bool changed = write_header(next);
    if (!changed || !read_header(observed) || observed != next) {

        if (!write_header(old) || !read_header(observed) || observed != old || !valid())
            return {TbcrPublication::RecoveryUncertain, false};
        return {TbcrPublication::Recovered, discard()};
    }
    return {TbcrPublication::Applied, !old.data || release(old.data)};
}
}
