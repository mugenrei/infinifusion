#pragma once
#include "core/engine.hpp"
#include <map>
#include <optional>

namespace infinifusion::core {

class TbcrPatchProvider final : public DefinitionProvider {
public:

    struct Definition {
        std::string asset;
        std::uint32_t table_index = 0, record_index = 0, record_size = 0;
        std::vector<std::uint8_t> bytes, active_mask;

        std::vector<std::uint8_t> expect_bytes, expect_mask;
        bool append = false;
        std::string owner_id, append_id;
        std::string row;

        struct Unique {
            std::uint32_t offset, length;
            char scope;
        };
        std::vector<Unique> unique;
        using Conditions = std::vector<std::pair<std::uint32_t, std::vector<std::uint8_t>>>;

        struct Source {
            std::uint32_t table = 0;
            std::optional<std::uint32_t> record;
            Conditions where;
            bool optional = false;
        };
        std::optional<Source> from;
        std::vector<std::pair<std::uint32_t, std::uint32_t>>
            kept;

        std::optional<std::uint32_t> place;

        std::optional<std::vector<std::uint32_t>> each;

        Conditions where;

        std::uint64_t function = 0;

        bool named() const noexcept { return !append && (!each || each->size() == 1); }
        std::uint32_t first() const noexcept { return each && !each->empty() ? each->front() : record_index; }
    };
    std::string_view id() const noexcept override { return "smtvv.tbcr"; }
    Result<Region> bind(const ResourceLocator&, const PropertyPath&) override;
    Result<Region> bind_owned(const ResourceLocator&, const PropertyPath&,
                              std::string_view owner_id) override;
    Result<EncodedValue> prepare(const Region&, const Value&) override;
    Result<Value> decode(const Region&, std::span<const std::uint8_t>) override;

    static std::vector<Definition> definitions(std::span<const InEffect>);

private:
    SharedTexts names_;
};
}
