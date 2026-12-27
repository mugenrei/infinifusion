#pragma once

#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace infinifusion::formats::ids {

struct Site {
    enum class Kind { TableRow, TbcrRecord, TbcrField };
    Kind kind;
    std::string_view asset;
    std::uint32_t table{};
    std::string_view field;
};
struct Range {
    std::uint64_t first, last;
};

struct FreeValue {
    std::string_view field;
    std::string_view json;
};

struct Table {
    Site defined_by;
    std::span<const Range> free;

    std::span<const FreeValue> free_entry;

    std::uint64_t first_given{};

    std::optional<std::uint64_t> first_record;

    bool is_free(std::uint64_t value) const noexcept;
};
struct Space {
    std::string_view name;
    std::uint64_t minimum, maximum;
    std::uint64_t base_entries;
    std::span<const Table> tables;
    std::span<const Site> references;

    bool in_saves;
};
struct Defined {
    const Space* space{};
    const Table* table{};
    explicit operator bool() const noexcept { return space; }
};

const Space* space(std::string_view name) noexcept;
Defined defined_at(const Site&) noexcept;
const Space* referenced_at(const Site&) noexcept;
bool is_free(const Space&, std::uint64_t value) noexcept;

struct SkillEntry {
    std::string_view table;
    std::uint32_t entry;
};
SkillEntry skill_entry(std::uint64_t skill) noexcept;

struct Entry {
    std::string mod, space, name;
    std::uint64_t value{};
    bool operator==(const Entry&) const = default;
};
struct Ledger {
    std::vector<Entry> entries;
};

Ledger read_ledger(std::string_view text);
std::string write_ledger(const Ledger&);

struct Declaration {
    std::string mod, name;
    const Space* space{};
    const Table* table{};
    std::optional<std::uint64_t> prefer;
    std::string where;
};

struct Claim {
    std::string mod;
    const Space* space{};
    std::uint64_t value{};
    std::string where;
};
struct Allocation {
    std::vector<std::optional<std::uint64_t>> values;
    std::vector<std::pair<std::string, std::string>> failures;
    std::vector<std::string> notes;
    bool ledger_changed{};
};

Allocation allocate(std::span<const Declaration>, std::span<const Claim>, Ledger&);

Ledger adopt(Ledger, std::span<const Entry> saved);

bool is_claim(const Space&, std::uint64_t value) noexcept;

}
