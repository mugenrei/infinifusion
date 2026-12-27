#pragma once
#include "core/path_identity.hpp"
#include "core/tbcr_patch.hpp"
#include "formats/tbcr.hpp"
#include "unreal/tbcr_publication.hpp"
#include <algorithm>
#include <climits>
#include <cstring>
#include <functional>
#include <map>
#include <set>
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

using TbcrFunction = std::function<std::string(const core::TbcrPatchProvider::Definition&,
                                               std::uint32_t record, std::span<std::uint8_t> bytes)>;

inline TbcrSourceImage compose_tbcr_source(std::span<const std::uint8_t> base, std::string_view asset,
                                           std::span<const core::TbcrPatchProvider::Definition> definitions,
                                           const TbcrFunction& run = {}) {
    using Definition = core::TbcrPatchProvider::Definition;
    auto document = infinifusion::tbcr::Document::parse(base);
    struct Append {
        const Definition* definition;
        std::vector<std::uint8_t> bytes;
    };
    std::vector<Append> appends;
    std::vector<const Definition*> changes;
    TbcrSourceImage result;
    const auto tell = [&](const Definition& definition, const std::string& what) {
        result.refused.push_back(
            {definition.row, definition.owner_id, "table " + std::to_string(definition.table_index) + what});
    };
    const auto refuse = [&](const Definition& definition, const std::string& reason) {
        tell(definition, (definition.append ? ": append " + definition.owner_id + "/" + definition.append_id
                          : definition.named() ? " record " + std::to_string(definition.first())
                          : definition.each->empty()
                              ? ", all records"
                              : ", a list of " + std::to_string(definition.each->size()) + " records") +
                             " refused: " + reason);
    };
    const auto holds = [](std::span<const std::uint8_t> bytes, const Definition::Conditions& conditions) {
        return std::ranges::all_of(conditions, [&](const auto& condition) {
            return std::equal(condition.second.begin(), condition.second.end(),
                              bytes.begin() + condition.first);
        });
    };

    const auto source = [&](const Definition& definition) -> std::span<const std::uint8_t> {
        const auto& from = *definition.from;
        const auto tables = document.sections();
        const bool fits =
            from.table < tables.size() && tables[from.table].record_stride == definition.record_size;
        const auto count = fits ? tables[from.table].record_count : 0u;
        auto record = from.record.value_or(0);
        while (!from.record && record < count && !holds(document.record(from.table, record), from.where))
            ++record;
        if (record < count)
            return document.record(from.table, record);
        if (!from.optional)
            refuse(definition, from.record
                                   ? "it starts from record " + std::to_string(record) + " of table " +
                                         std::to_string(from.table) + ", which the loaded asset does not have"
                                   : "from: none of the records of table " + std::to_string(from.table) +
                                         " holds the values in where");
        return {};
    };
    std::map<const Definition*, std::vector<std::uint8_t>> sources;
    for (const auto& definition : definitions) {
        if (!core::PathEqual{}(definition.asset, asset))
            continue;
        if (definition.table_index >= document.sections().size()) {
            refuse(definition,
                   "the asset has " + std::to_string(document.sections().size()) + " tables, counted from 0");
            continue;
        }
        const auto& section = document.sections()[definition.table_index];
        if (section.record_stride != definition.record_size) {
            refuse(definition, "record_size is " + std::to_string(definition.record_size) +
                                   ", but the loaded table's records are " +
                                   std::to_string(section.record_stride) + " bytes");
            continue;
        }
        if (definition.bytes.size() != definition.record_size ||
            definition.active_mask.size() != definition.record_size)
            throw std::runtime_error("TBCR definition and record size mismatch");
        if (!definition.append) {
            if (definition.from) {
                const auto record = source(definition);
                if (record.empty())
                    continue;
                sources.emplace(&definition, std::vector<std::uint8_t>(record.begin(), record.end()));
            }
            changes.push_back(&definition);
            continue;
        }
        if (!std::all_of(definition.active_mask.begin(), definition.active_mask.end(),
                         [](auto byte) { return byte == 0xFF; }))
            throw std::runtime_error("TBCR append record is not completely initialized");
        Append made{&definition, definition.bytes};
        if (definition.from) {
            const auto loaded = source(definition);
            if (loaded.empty())
                continue;
            for (const auto& [offset, length] : definition.kept)
                std::copy_n(loaded.begin() + offset, length, made.bytes.begin() + offset);
        }
        std::string clash;
        if (definition.place && *definition.place < section.record_count)
            clash =
                "the loaded table already has a record at its place, " + std::to_string(*definition.place);
        for (const auto& [offset, length, scope] : definition.unique) {
            const auto same = [&, &offset = offset, &length = length, &scope = scope](const auto& other) {
                return std::equal(other.begin() + offset, other.begin() + offset + length,
                                  made.bytes.begin() + offset, [&](auto a, auto b) {
                                      return scope == 'n' ? core::path_letter(static_cast<char>(a)) ==
                                                                core::path_letter(static_cast<char>(b))
                                                          : a == b;
                                  });
            };
            const auto value = scope == 'n' ? "the name" : "the value at offset " + std::to_string(offset);
            for (std::uint32_t table = 0; clash.empty() && table < document.sections().size(); ++table) {
                const auto& other = document.sections()[table];
                if (table != definition.table_index &&
                    (scope == 'u' || other.record_stride != section.record_stride))
                    continue;
                for (std::size_t record = 0; clash.empty() && record < other.record_count; ++record)
                    if (same(document.record(table, record)))
                        clash = value + " is already used by loaded record " + std::to_string(record) +
                                (table == definition.table_index ? "" : " of table " + std::to_string(table));
            }
            for (const auto& earlier : appends)
                if (clash.empty() &&
                    (scope != 'u' ? earlier.definition->record_size == definition.record_size
                                  : earlier.definition->table_index == definition.table_index) &&
                    same(earlier.bytes))
                    clash = value + " is already used by a new record of " + earlier.definition->owner_id;
        }
        if (!clash.empty()) {
            refuse(definition, clash);
            continue;
        }
        appends.push_back(std::move(made));
        changes.push_back(&definition);
    }
    std::vector<std::uint32_t> loaded_count;
    for (const auto& section : document.sections())
        loaded_count.push_back(section.record_count);

    std::sort(appends.begin(), appends.end(), [](const auto& left, const auto& right) {
        const auto &a = *left.definition, &b = *right.definition;
        return std::tie(a.place, a.owner_id, a.append_id, a.table_index) <
               std::tie(b.place, b.owner_id, b.append_id, b.table_index);
    });

    std::map<std::uint32_t, infinifusion::tbcr::Bytes> added;
    std::map<const Definition*, std::uint32_t> stands;
    std::set<std::pair<std::uint32_t, std::uint32_t>> new_records;
    for (const auto& [definition, bytes] : appends) {
        const auto table = definition->table_index;
        auto& records = added[table];
        if (definition->place) {
            const auto begins =
                static_cast<std::size_t>(*definition->place - loaded_count[table]) * definition->record_size;
            if (records.size() > begins) {
                refuse(*definition,
                       "another new record already has its place, " + std::to_string(*definition->place));
                continue;
            }
            records.resize(begins);
        }
        const auto place =
            loaded_count[table] + static_cast<std::uint32_t>(records.size() / definition->record_size);
        stands.emplace(definition, place);
        new_records.emplace(table, place);
        records.insert(records.end(), bytes.begin(), bytes.end());
        ++result.append_records;
    }
    for (const auto& [table, records] : added)
        if (!records.empty())
            document.append(table, records);

    const auto loaded = document;
    const auto chosen = [&](const Definition& definition, std::uint32_t record) {
        return holds(loaded.record(definition.table_index, record), definition.where);
    };
    const auto expected = [&](const Definition& definition, std::uint32_t record) {
        const auto bytes = loaded.record(definition.table_index, record);
        for (std::size_t i = 0; i < definition.expect_mask.size(); ++i)
            if (definition.expect_mask[i] && bytes[i] != definition.expect_bytes[i])
                return false;
        return true;
    };

    std::set<std::tuple<std::string_view, std::uint32_t, std::uint32_t>> left_out;
    for (const auto* definition : changes)
        if (const auto record = definition->first();
            definition->named() && record < loaded_count[definition->table_index] &&
            chosen(*definition, record) && !expected(*definition, record)) {
            left_out.emplace(definition->owner_id, definition->table_index, record);
            refuse(*definition,
                   "the loaded record does not hold the expected values; if an id names it, it is not free");
        }
    std::set<std::pair<std::uint32_t, std::uint32_t>> updated;
    infinifusion::tbcr::Bytes scratch;
    for (const auto* change : changes) {
        const auto& definition = *change;
        const auto table = definition.table_index;
        if (definition.append) {
            const auto at = stands.find(change);
            if (at == stands.end())
                continue;
            auto own = definition.active_mask;
            for (const auto& [offset, length] : definition.kept)
                std::fill_n(own.begin() + offset, length, std::uint8_t{0});
            const auto now = document.record(table, at->second);
            scratch.assign(now.begin(), now.end());
            for (std::size_t i = 0; i < own.size(); ++i)
                if (own[i])
                    scratch[i] = definition.bytes[i];
            document.update(table, at->second, 0, scratch);
            continue;
        }
        const bool all = definition.each && definition.each->empty();
        const auto count = all ? document.sections()[table].record_count
                               : static_cast<std::uint32_t>(definition.each ? definition.each->size() : 1);

        struct Trouble {
            std::string reason;
            std::uint32_t records{}, first{};
            void add(std::uint32_t record, std::string why) {
                if (!records++) {
                    first = record;
                    reason = std::move(why);
                }
            }
        } missing, unexpected, failed;
        std::uint32_t found{};
        for (std::uint32_t i = 0; i < count; ++i) {
            const auto record = all ? i : definition.each ? (*definition.each)[i] : definition.record_index;
            if (record >= loaded_count[table] && !(all && new_records.contains({table, record}))) {
                if (!all)
                    missing.add(record, {});
                continue;
            }
            if (!chosen(definition, record))
                continue;
            ++found;
            if (definition.named()) {
                if (left_out.contains({definition.owner_id, table, record}))
                    continue;
            } else if (!expected(definition, record)) {
                unexpected.add(record, {});
                continue;
            }
            const auto start = sources.find(change);
            const auto now = start == sources.end() ? document.record(table, record)
                                                    : std::span<const std::uint8_t>(start->second);
            scratch.assign(now.begin(), now.end());
            for (std::size_t at = 0; at < scratch.size(); ++at)
                if (definition.active_mask[at])
                    scratch[at] = definition.bytes[at];
            if (definition.function)
                if (auto why = run ? run(definition, record, scratch) : "a function runs only in the game";
                    !why.empty()) {
                    failed.add(record, std::move(why));
                    continue;
                }
            document.update(table, record, 0, scratch);
            updated.emplace(table, record);
        }
        const auto left = [&](const Trouble& trouble, const std::string& reason) {
            if (!trouble.records)
                return;
            if (definition.named())
                return refuse(definition, reason);
            const auto first = std::to_string(trouble.first);
            tell(definition, trouble.records == 1
                                 ? " record " + first + " left out: " + reason
                                 : ", " + std::to_string(trouble.records) +
                                       " records left out, the first is " + first + ": " + reason);
        };
        left(missing, "the loaded table has " + std::to_string(loaded_count[table]) +
                          " records, counted from 0" +
                          (definition.named() ? "; a new record takes id, not entry" : ""));
        left(unexpected, "the loaded record does not hold the expected values");
        left(failed, "the function failed: " + failed.reason);
        if (!found && !missing.records)
            refuse(definition, definition.named() ? "it does not hold the values in where"
                                                  : "none holds the values in where");
    }
    result.update_records = static_cast<std::uint32_t>(updated.size());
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
