#include "unreal/sparse_containers.hpp"
#include "platform/services.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <iterator>

namespace infinifusion::unreal {
using namespace platform;
namespace {
std::size_t aligned(std::size_t size, std::size_t alignment) {
    return (size + alignment - 1) / alignment * alignment;
}
}

ElementLayout set_layout(std::size_t size, std::size_t alignment) {
    return {0, aligned(aligned(size, 4) + 8, std::max<std::size_t>(alignment, 4))};
}
ElementLayout map_layout(std::size_t key_size, std::size_t key_alignment, std::size_t value_size,
                         std::size_t value_alignment) {
    const auto widest = std::max({key_alignment, value_alignment, std::size_t{4}});
    const auto second = aligned(key_size, value_alignment);
    return {second, aligned(aligned(second + value_size, widest) + 8, widest)};
}
bool slot_allocated(const SparseContainerHeader& header, std::int32_t index) {
    if (index < 0 || index >= header.num_slots) {
        return false;
    }
    const auto word_index = static_cast<std::size_t>(index / 32);
    std::uint32_t word{};
    if (header.secondary_flags) {
        if (!safe_copy(header.secondary_flags + word_index, &word, sizeof(word))) {
            return false;
        }
    } else {
        if (word_index >= std::size(header.inline_flags)) {
            return false;
        }
        word = header.inline_flags[word_index];
    }
    return (word & (1u << (index & 31))) != 0;
}

bool sparse_header_valid(const SparseContainerHeader& header) {
    if (header.num_slots < 0 || header.max_slots < header.num_slots || header.num_bits != header.num_slots ||
        header.max_bits < header.num_bits || header.num_free_indices < 0 ||
        header.num_free_indices > header.num_slots || (header.num_slots > 0 && !header.data) ||
        (header.num_free_indices > 0 &&
         (header.first_free_index < 0 || header.first_free_index >= header.num_slots))) {
        return false;
    }

    const auto word_count =
        static_cast<std::size_t>((static_cast<std::uint32_t>(header.num_bits) + 31u) / 32u);
    if (!header.secondary_flags && word_count > std::size(header.inline_flags)) {
        return false;
    }

    std::array<std::uint32_t, 256> flags{};
    std::int32_t allocated_count{};
    for (std::size_t word_index = 0; word_index < word_count; ++word_index) {
        std::uint32_t word{};
        if (header.secondary_flags) {
            const auto block_index = word_index % flags.size();
            if (block_index == 0 &&
                !safe_copy(header.secondary_flags + word_index, flags.data(),
                           std::min(flags.size(), word_count - word_index) * sizeof(word))) {
                return false;
            }
            word = flags[block_index];
        } else {
            word = header.inline_flags[word_index];
        }

        if (word_index + 1 == word_count && (header.num_bits & 31) != 0) {
            word &= (1u << (header.num_bits & 31)) - 1u;
        }
        allocated_count += static_cast<std::int32_t>(std::popcount(word));
    }
    return allocated_count == header.num_slots - header.num_free_indices;
}

std::optional<TableRows> table_rows(const ReflectionBindings& bindings, const void* table,
                                    std::vector<Name>* order) {
    struct Pair {
        Name name;
        void* row;
        std::uint64_t links;
    };
    const auto& layout = bindings.reflection_layout();
    const auto map = safe_read_at<SparseContainerHeader>(table, layout.table_row_map);
    if (layout.table_pair_stride != sizeof(Pair) || !map || !sparse_header_valid(*map))
        return std::nullopt;
    const auto slots = static_cast<std::size_t>(map->num_slots);
    std::vector<Pair> pairs(slots);
    std::vector<std::uint32_t> flags(std::max((slots + 31) / 32, std::size(map->inline_flags)));
    std::copy(std::begin(map->inline_flags), std::end(map->inline_flags), flags.begin());
    if (slots && (!safe_copy(map->data, pairs.data(), slots * sizeof(Pair)) ||
                  (map->secondary_flags && !safe_copy(map->secondary_flags, flags.data(),
                                                      (slots + 31) / 32 * sizeof(std::uint32_t)))))
        return std::nullopt;
    TableRows rows;
    rows.reserve(slots - static_cast<std::size_t>(map->num_free_indices));
    if (order)
        order->assign(slots, {});
    for (std::size_t i = 0; i < slots; ++i)
        if (flags[i / 32] >> (i & 31) & 1u) {
            rows.emplace(pairs[i].name, pairs[i].row);
            if (order)
                (*order)[i] = pairs[i].name;
        }
    return rows;
}

}
