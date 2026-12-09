#pragma once

#include "formats/json.hpp"
#include "host/game_services.hpp"
#include "infinifusion/api.h"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <string>
#include <utility>
#include <variant>

namespace infinifusion::host {

struct ObjectSummary {
    std::string path;
    std::string class_path;
    std::int32_t object_index{};
    std::int32_t object_serial{};
    std::uint32_t flags{};
};

struct ObjectSearchYield {};
using ObjectSearchStep = std::variant<std::monostate, ObjectSummary, ObjectSearchYield>;

namespace object_search_detail {

inline std::string item_json(const ObjectSummary& item) {
    return "{\"path\":" + infinifusion::json::quote(item.path) + ",\"class\":" +
           infinifusion::json::quote(item.class_path) +
           ",\"object_index\":" + std::to_string(item.object_index) +
           ",\"object_serial\":" + std::to_string(item.object_serial) + "}";
}

}

template <class Inspect>
core::Result<std::string> search_objects(const ObjectQuery& query, std::uint32_t registry_count,
                                         std::chrono::steady_clock::time_point deadline, Inspect&& inspect) {
    constexpr std::uint32_t include_defaults = IF_OBJECT_QUERY_INCLUDE_DEFAULTS;
    constexpr std::uint32_t known_flags = include_defaults;
    constexpr std::uint32_t default_object_flags = 0x10u | 0x20u;
    if ((query.flags & ~known_flags) != 0 || query.scan_limit == 0 || query.result_limit == 0)
        return core::make_error(core::ErrorCode::InvalidArgument, "invalid object search limits or flags");
    if (query.start_index > registry_count)
        return core::make_error(core::ErrorCode::OutOfRange, "object cursor beyond current registry");

    auto cursor = query.start_index;
    const auto stop = static_cast<std::uint32_t>(std::min<std::uint64_t>(
        registry_count, static_cast<std::uint64_t>(query.start_index) + query.scan_limit));
    std::string items;
    const auto suffix = [&](std::uint32_t next) {
        return "],\"next_index\":" + std::to_string(next) +
               ",\"registry_count\":" + std::to_string(registry_count) +
               ",\"done\":" + (next >= registry_count ? "true" : "false") + "}";
    };
    std::uint32_t matched{};
    while (cursor < stop && matched < query.result_limit && std::chrono::steady_clock::now() < deadline) {
        const auto index = cursor;
        auto inspected = inspect(index, query.class_path);
        if (!inspected)
            return inspected.error();
        const auto& step = inspected.value();
        if (std::holds_alternative<std::monostate>(step)) {
            ++cursor;
            continue;
        }
        if (std::holds_alternative<ObjectSearchYield>(step))
            break;
        const auto& summary = std::get<ObjectSummary>(step);
        if (!(query.flags & include_defaults) && (summary.flags & default_object_flags)) {
            ++cursor;
            continue;
        }
        if (!query.path_contains.empty() && summary.path.find(query.path_contains) == std::string::npos) {
            ++cursor;
            continue;
        }

        auto item = object_search_detail::item_json(summary);
        if (matched)
            items.push_back(',');
        items += item;
        ++matched;
        ++cursor;
    }

    return "{\"items\":[" + items + suffix(cursor);
}

}
