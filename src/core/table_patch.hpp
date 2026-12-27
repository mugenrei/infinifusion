#pragma once
#include "core/engine.hpp"
#include <functional>
#include <map>
#include <optional>

namespace infinifusion::core {

class TablePatchProvider final : public DefinitionProvider {
public:
    explicit TablePatchProvider(std::string provider_id = "unreal.data_table");

    enum class Missing { Refused, LeftOut, New };
    struct Definition {
        std::string asset, row, struct_guard;
        std::string operation = "upsert";
        std::map<std::string, std::string> from_fields;
        Missing missing = Missing::Refused;
        bool if_new{};
        std::map<std::string, std::string> fields;

        std::map<std::string, std::string> expected_fields;

        std::string place;

        std::vector<std::string> needs;

        std::vector<std::string> guards;

        std::string mod;
        std::vector<Definition> parts;

        std::vector<Definition> copies(const std::vector<std::string>& rows,
                                       const std::function<bool(const std::string&)>& taken) const;

        void starts(const std::string& now);

        bool starts() const { return operation != "upsert" && operation != "remove"; }

        std::optional<Definition> without_source() const;

        void refuse(std::string_view what, const std::string& reason,
                    const std::function<std::string(const Definition& part)>& fault,
                    std::vector<Refusal>& refused) const;

        std::string unmade(std::span<const Refusal> refused) const;
    };

    static std::string copy(const std::string& from, const std::map<std::string, std::string>& fields,
                            Missing, bool if_new = false);

    static bool valid_asset(std::string_view text);
    static bool valid_row(std::string_view text);

    static std::string field_key(std::string_view field);
    std::string_view id() const noexcept override { return id_; }
    Result<Region> bind(const ResourceLocator&, const PropertyPath&) override;

    Result<Region> bind_owned(const ResourceLocator&, const PropertyPath&,
                              std::string_view owner_id) override;
    Result<EncodedValue> prepare(const Region&, const Value&) override;
    Result<Value> decode(const Region&, std::span<const std::uint8_t>) override;

    static std::vector<Definition> definitions(std::span<const InEffect>);

private:
    const std::string id_;
    SharedTexts names_;
};
}
