#pragma once

#include "core/provider.hpp"
#include "unreal/engine_libraries.hpp"
#include "unreal/managed_value_bridge.hpp"
#include "unreal/object_operations.hpp"
#include "unreal/object_targets.hpp"
#include <cstdint>
#include <memory>

namespace infinifusion::unreal {

class ObjectPropertyProvider final : public core::Provider {
    struct Impl;

public:
    struct Timings {
        std::uint64_t validations{}, roles_us{}, membership_us{}, schema_us{};
        std::uint64_t exports_us{}, preparations_us{};
        std::uint64_t selects_us{}, leaves_us{};
        std::uint64_t certificates{};
    };

    ObjectPropertyProvider(ReflectionBindings&, ObjectTargets&, ObjectOperations&, ValueOperations&,
                           EngineAllocator&, EngineLibraries&, ManagedValueBridge::Log log = {});
    ~ObjectPropertyProvider() override;
    ObjectPropertyProvider(const ObjectPropertyProvider&) = delete;
    ObjectPropertyProvider& operator=(const ObjectPropertyProvider&) = delete;

    std::string_view id() const noexcept override;
    bool change_driven() const noexcept override;

    core::Result<core::Region> bind(const core::ResourceLocator&, const core::PropertyPath&) override;

    std::optional<core::Result<core::ReadResult>>
    read_value(const core::ResourceLocator&, const core::PropertyPath&, std::string_view mod) override;
    core::Error validate(const core::Region&) override;
    core::Result<std::vector<std::uint8_t>> read(const core::Region&) override;
    core::Result<core::EncodedValue> prepare(const core::Region&, const core::Value&) override;
    core::Result<core::EncodedValue> prepare_on(const core::Region&, const core::Value&,
                                                std::span<const std::uint8_t>) override;
    core::Result<core::Value> decode(const core::Region&, std::span<const std::uint8_t>) override;
    core::Error write(const core::Region&, std::span<const std::uint8_t>) override;

    Timings timings() const noexcept;
    ManagedValueBridge::ExportTimings export_timings() const noexcept;
    void frame();

    void begin_pass();

    void arrive(void* object, const ObjectRecord&);
    void pass_on();
    void forget_gone();

private:
    std::unique_ptr<Impl> impl_;
};

}
