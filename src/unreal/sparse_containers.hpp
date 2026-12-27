#pragma once
#include "unreal/engine_bindings.hpp"

#include <optional>
#include <unordered_map>
#include <vector>

namespace infinifusion::unreal {

struct SparseContainerHeader {
    void* data{};
    std::int32_t num_slots{}, max_slots{};
    std::uint32_t inline_flags[4]{};
    const std::uint32_t* secondary_flags{};
    std::int32_t num_bits{}, max_bits{}, first_free_index{}, num_free_indices{};
};
static_assert(sizeof(SparseContainerHeader) == 0x38 &&
              offsetof(SparseContainerHeader, secondary_flags) == 0x20 &&
              offsetof(SparseContainerHeader, num_bits) == 0x28);
bool slot_allocated(const SparseContainerHeader&, std::int32_t index);
bool sparse_header_valid(const SparseContainerHeader&);

struct ElementLayout {
    std::size_t second{}, stride{};
};
ElementLayout set_layout(std::size_t size, std::size_t alignment);
ElementLayout map_layout(std::size_t key_size, std::size_t key_alignment, std::size_t value_size,
                         std::size_t value_alignment);

using TableRows = std::unordered_map<Name, void*, NameHash>;
std::optional<TableRows> table_rows(const ReflectionBindings&, const void* table,
                                    std::vector<Name>* slots = nullptr);

}
