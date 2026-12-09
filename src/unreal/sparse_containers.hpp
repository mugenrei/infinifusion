#pragma once
#include "unreal/engine_bindings.hpp"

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
void* find_row(ReflectionBindings&, void* table, std::string_view requested_name,
               std::optional<Name> requested_key = std::nullopt);

}
