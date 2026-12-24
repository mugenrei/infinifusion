#pragma once
#include "core/provider.hpp"
#include <map>

namespace infinifusion::core {

class TablePatchProvider final : public Provider {
public:
    explicit TablePatchProvider(std::string provider_id = "unreal.data_table");
    static constexpr std::size_t payload_header_bytes = 9;
    struct Definition {
        std::string asset, row, struct_guard;
        std::string operation = "upsert";
        std::map<std::string, std::string> fields;

        std::map<std::string, std::string> expected_fields;

        std::string place;

        std::vector<std::string> needs;

        std::vector<std::string> guards;
    };

    static bool valid_asset(std::string_view text);
    static bool valid_row(std::string_view text);

    static std::string field_key(std::string_view field);
    std::string_view id() const noexcept override { return id_; }
    bool logical_definition() const noexcept override { return true; }
    Result<Region> bind(const ResourceLocator&, const PropertyPath&) override;
    Error validate(const Region&) override;
    Result<EncodedValue> prepare(const Region&, const Value&) override;
    Result<Value> decode(const Region&, std::span<const std::uint8_t>) override;
    Result<std::vector<std::uint8_t>> read(const Region&) override;
    Error write(const Region&, std::span<const std::uint8_t>) override;

    std::vector<Definition> definitions(std::string_view asset = {}) const;

private:
    const std::string id_;
    struct Slot {
        std::string asset, row, property;
        TargetIdentity identity;
        std::vector<std::uint8_t> storage;
    };
    std::map<std::string, Slot> slots_;

    std::map<std::string, std::string> row_display_;
    Result<const Slot*> slot(const Region&) const;
};
}
