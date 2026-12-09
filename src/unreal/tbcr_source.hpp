#pragma once
#include "core/tbcr_patch.hpp"
#include "formats/tbcr.hpp"
#include "unreal/tbcr_publication.hpp"
#include <algorithm>
#include <climits>
#include <cstring>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

namespace infinifusion::unreal {
struct TbcrSourceImage {
    infinifusion::tbcr::Bytes bytes;
    std::uint32_t update_records{}, append_records{};

    std::vector<std::string> refused;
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
        if (definition.asset == asset) {
            if (definition.table_index >= document.sections().size())
                throw std::runtime_error("TBCR definition selects a nonexistent table");
            const auto& section = document.sections()[definition.table_index];
            if (section.record_stride != definition.record_size ||
                definition.bytes.size() != definition.record_size ||
                definition.active_mask.size() != definition.record_size)
                throw std::runtime_error("TBCR definition/live record stride mismatch");
            const auto where = "table " + std::to_string(definition.table_index);
            if (definition.append) {
                if (!std::all_of(definition.active_mask.begin(), definition.active_mask.end(),
                                 [](auto byte) { return byte == 0xFF; }))
                    throw std::runtime_error("TBCR append record is not completely initialized");
                std::string clash;
                for (const auto& [offset, length] : definition.unique)
                    for (std::size_t record = 0; clash.empty() && record < section.record_count; ++record) {
                        const auto loaded = document.record(definition.table_index, record);
                        if (offset + length <= definition.bytes.size() &&
                            std::equal(loaded.begin() + offset, loaded.begin() + offset + length,
                                       definition.bytes.begin() + offset))
                            clash = where + ": append " + definition.owner_id + "/" + definition.append_id +
                                    " refused: the value at offset " + std::to_string(offset) +
                                    " is already used by loaded record " + std::to_string(record);
                    }
                if (clash.empty())
                    appends.push_back(&definition);
                else
                    result.refused.push_back(std::move(clash));
                continue;
            }
            if (active(definition.expect_mask)) {
                const bool present = definition.record_index < section.record_count;
                const auto loaded = present ? document.record(definition.table_index, definition.record_index)
                                            : std::span<const std::uint8_t>{};
                bool matches = present;
                for (std::size_t i = 0; matches && i < definition.expect_mask.size(); ++i)
                    matches = !definition.expect_mask[i] || loaded[i] == definition.expect_bytes[i];
                if (!matches) {
                    result.refused.push_back(where + " record " + std::to_string(definition.record_index) +
                                             " refused: the loaded record does not hold the expected values, "
                                             "so it is not the free entry its mods expect");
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
    for (const auto* append : appends)
        document.append(append->table_index, append->bytes);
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
