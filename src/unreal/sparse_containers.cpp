#include "unreal/sparse_containers.hpp"
#include "platform/services.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstring>

namespace infinifusion::unreal {
using namespace platform;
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

void* find_row(ReflectionBindings& runtime, void* table, std::string_view requested_name,
               std::optional<Name> requested_key) {
    if (runtime.reflection_layout().table_pair_stride != 24)
        return nullptr;
    const auto map = safe_read_at<SparseContainerHeader>(table, runtime.reflection_layout().table_row_map);
    if (!map || !sparse_header_valid(*map))
        return nullptr;
    const std::size_t element_size = runtime.reflection_layout().table_pair_stride;
    constexpr std::size_t block_size = 256;
    std::array<std::uint8_t, 24 * block_size> pairs{};
    std::array<std::uint32_t, block_size / 32> flags{};
    bool pairs_copied{}, flags_copied{};
    for (std::int32_t index = 0; index < map->num_slots; ++index) {
        auto* pair =
            reinterpret_cast<std::uint8_t*>(map->data) + static_cast<std::size_t>(index) * element_size;
        const auto block_index = static_cast<std::size_t>(index) % block_size;
        if (block_index == 0) {
            const auto count = std::min(block_size, static_cast<std::size_t>(map->num_slots - index));
            pairs_copied = safe_copy(pair, pairs.data(), count * element_size);
            flags_copied = map->secondary_flags && safe_copy(map->secondary_flags + index / 32, flags.data(),
                                                             ((count + 31) / 32) * sizeof(std::uint32_t));
        }
        const auto allocated = flags_copied ? (flags[block_index / 32] & (1u << (index & 31))) != 0
                                            : slot_allocated(*map, index);
        if (!allocated)
            continue;
        std::optional<Name> name;
        if (pairs_copied) {
            Name copied{};
            std::memcpy(&copied, pairs.data() + block_index * element_size, sizeof(copied));
            name = copied;
        } else
            name = safe_read<Name>(pair);
        if (!name || (requested_key ? (name->comparison_index != requested_key->comparison_index ||
                                       name->number != requested_key->number)
                                    : runtime.name(*name) != requested_name))
            continue;

        const auto live_name = safe_read<Name>(pair);
        const auto live_row = safe_read_at<void*>(pair, 0x08);
        const auto live_map =
            safe_read_at<SparseContainerHeader>(table, runtime.reflection_layout().table_row_map);
        if (!live_name || !live_row || !live_map || live_name->comparison_index != name->comparison_index ||
            live_name->number != name->number || std::memcmp(&*map, &*live_map, sizeof(*map)) != 0 ||
            !slot_allocated(*live_map, index))
            return nullptr;
        if (pairs_copied) {
            void* copied_row{};
            std::memcpy(&copied_row, pairs.data() + block_index * element_size + 8, sizeof(copied_row));
            if (copied_row != *live_row)
                return nullptr;
        }
        return *live_row;
    }
    return nullptr;
}

}
