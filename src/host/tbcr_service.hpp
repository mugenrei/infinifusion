#pragma once
#include "core/result.hpp"
#include "core/value.hpp"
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
    write_unique_name = 8u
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

core::Result<Compiled> append(const Table&, std::span<const Write>, std::string_view id);

core::Result<Compiled> update(const Table&, uint32_t record, const Write&);
}
}
