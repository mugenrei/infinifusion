#pragma once

#include "core/provider.hpp"
#include "unreal/object_reflection.hpp"
#include <cstdint>
#include <string_view>
#include <unordered_map>

namespace infinifusion::unreal {

class ObjectInspectionProvider final : public core::Provider, private ObjectReflection {
    using Error = core::Error;
    using Code = core::ErrorCode;
    using Region = core::Region;
    using Locator = core::ResourceLocator;
    struct Binding {
        Locator locator;
        core::PropertyPath query;
        Snapshot snapshot;
        core::TargetIdentity identity;
    };

public:
    ObjectInspectionProvider(ReflectionBindings& bindings, ObjectDiscovery& discovery) noexcept;
    std::string_view id() const noexcept override;
    void frame(std::uint64_t epoch);
    core::Result<Region> bind(const Locator& locator, const core::PropertyPath& query) override;
    Error validate(const Region& region) override;
    core::Result<std::vector<std::uint8_t>> read(const Region& region) override;
    core::Result<core::Value> decode(const Region& region, std::span<const std::uint8_t> bytes) override;
    core::Result<core::EncodedValue> prepare(const Region&, const core::Value&) override;
    Error write(const Region&, std::span<const std::uint8_t>) override;

private:
    Snapshot observe(void* object, const core::PropertyPath& query);

    std::uint64_t frame_{1}, sequence_{};
    std::unordered_map<std::string, Binding> bindings_by_key_;
};

}
