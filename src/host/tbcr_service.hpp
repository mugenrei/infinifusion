#pragma once
#include "core/result.hpp"
#include "core/value.hpp"
#include "formats/tbcr_schema.hpp"
#include "host/callbacks.hpp"
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>
namespace infinifusion::host {
namespace tbcr {

struct Write {
    std::string field;
    std::string type;
    uint32_t offset{};
    uint32_t flags{};
    std::vector<core::Value> values;
};

enum WriteFlags : uint32_t {
    write_expect = 1u,
    write_unique = 2u,
    write_unique_in_asset = 4u,
    write_unique_name = 8u,
    write_where = 16u
};

struct Table {
    std::string asset;
    std::string alias;
    uint32_t index{};
    uint32_t record_size{};
};

struct Compiled {
    std::string asset, row, property;
    std::vector<uint8_t> bytes;
    uint32_t offset{};
};

core::Error check(const Table&);

struct Source {
    std::string alias;
    uint32_t index{};
    std::optional<uint32_t> record;
    std::vector<Write> where;
    bool optional{};
};

core::Result<Compiled> append(const Table&, std::span<const Write>, std::string_view id,
                              const std::optional<Source>& from = {}, std::optional<uint32_t> place = {});

inline constexpr const char* record_functions = "smtvv.tbcr.set";

struct Records {
    std::vector<uint32_t> named;
    std::vector<Write> where;
    uint64_t function{};
    std::optional<Source> from;
};

core::Result<Compiled> update(const Table&, const Records&, const Write*);

class RecordFrame final : public CallbackFrame {
public:
    RecordFrame(const formats::tbcr::TableSchema& table, uint32_t entry, std::span<uint8_t> record)
        : table_(table), entry_(entry), record_(record), changed_(record.begin(), record.end()) {}
    core::Result<core::Value> get(std::string_view name) const override;
    core::Result<core::Value> check(std::string_view name, const core::Value&,
                                    const core::Value*) const override;
    core::Error set(std::string_view name, const core::Value&) override;

private:
    json::Value read(const std::string& path) const;
    void write(const std::string& path, const json::Value&) const;
    void write(const std::string& path, std::vector<core::Value>) const;
    std::vector<std::string> inside(const std::string& path) const;
    const formats::tbcr::TableSchema& table_;
    uint32_t entry_;
    std::span<uint8_t> record_;
    mutable std::vector<uint8_t>
        changed_;
};
}
}
