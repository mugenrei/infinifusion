#pragma once
#include "core/engine.hpp"
#include "formats/id_spaces.hpp"
#include "formats/json.hpp"
#include "host/tbcr_service.hpp"
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace infinifusion::host::definitions {

struct Service {
    std::string_view name;
    std::string_view provider = name, second = provider;
};
std::span<const Service> services() noexcept;

struct Input {
    std::string_view service;
    const json::Value* description{};
};

inline constexpr std::size_t whole_set = SIZE_MAX;
struct Failure {
    std::size_t definition{};
    core::ErrorCode code = core::ErrorCode::InvalidArgument;
    std::string message;
};

class Set {
public:

    std::optional<Failure> parse(std::string mod, std::span<const Input>,
                                 std::span<const formats::ids::Declaration> elsewhere = {});

    const std::vector<formats::ids::Declaration>& declarations() const noexcept { return declarations_; }
    std::size_t created() const noexcept { return created_; }
    const std::vector<formats::ids::Claim>& claims() const noexcept { return claims_; }

    std::size_t declaration_definition(std::size_t declaration) const { return declared_in_.at(declaration); }

    std::optional<Failure> compile(std::span<const std::optional<std::uint64_t>> numbers,
                                   std::vector<core::Assignment>& out,
                                   std::vector<std::uint32_t>& definition_of) const;

    struct Symbol {
        std::string name;
    };
    struct Write {
        tbcr::Write write;
        std::string part;
        std::vector<std::optional<Symbol>> labels;
    };
    struct Change {
        enum class Kind { Assign, TbcrUpdate, TbcrAppend } kind{Kind::Assign};
        std::size_t definition{};
        std::string where;
        std::string part;

        core::ResourceLocator locator;
        std::optional<Symbol>
            row_label;
        std::optional<Symbol> value_label;
        std::string property;
        core::Value value;
        core::DriftPolicy drift = core::DriftPolicy::PreserveExternalChange;
        core::RestorePolicy restore = core::RestorePolicy::Required;

        tbcr::Table table;
        std::uint32_t record{};
        std::optional<Symbol> record_label;
        std::string append_id;
        std::vector<Write> writes;
    };

private:
    std::string mod_;
    std::vector<Change> changes_;
    std::vector<formats::ids::Declaration> declarations_;
    std::size_t created_{};
    std::vector<std::size_t> declared_in_;
    std::vector<formats::ids::Claim> claims_;
    friend struct Parser;
};

}
