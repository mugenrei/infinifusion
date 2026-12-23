#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace infinifusion::unreal {

enum class ImportKind { Scalar, Struct, Array, Set, Map };
struct ImportSchema {
    ImportKind kind{ImportKind::Scalar};
    std::size_t fixed_count{1};
    std::uintptr_t inner{}, key{}, value{};

    std::optional<std::string_view> unset{};

    bool own_text{};
    std::size_t text_length{std::string_view::npos};
};

struct ImportMember {
    std::uintptr_t field{};
    std::string name;
};
struct ImportCallbacks {
    std::function<ImportSchema(std::uintptr_t)> describe;

    std::function<ImportMember(std::uintptr_t, std::string_view)> member;

    std::function<void(std::uintptr_t, std::string_view)> scalar_validation;
};

[[nodiscard]] std::vector<std::string> prepare_property_import(std::uintptr_t property, std::string_view text,
                                                               const ImportCallbacks& callbacks,
                                                               std::string_view current = {});

}
