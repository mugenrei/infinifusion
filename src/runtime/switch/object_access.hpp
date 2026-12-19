#pragma once

#include "runtime/shared/script_calls.hpp"
#include "runtime/switch/build_descriptor.hpp"
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include "unreal/engine_bindings.hpp"

namespace infinifusion::runtime::switch_runtime {

class ObjectAccess : public unreal::ReflectionBindings {
public:

    explicit ObjectAccess(std::uint64_t main_base, bool script_bodies = false) noexcept;
    std::optional<unreal::ObjectRegistryView> registry() override;
    std::optional<unreal::ObjectRecord> object(void* address) override;
    std::optional<unreal::ObjectSlot> slot(const unreal::ObjectRegistryView&, std::int32_t index) override;
    std::size_t copy_slots(const unreal::ObjectRegistryView&, std::int32_t first,
                           std::span<unreal::ObjectSlot> out) override;
    std::string resolve_name(const unreal::Name&) override;
    const unreal::ReflectionLayout& reflection_layout() const noexcept override;
    unreal::PropertyMetadata property(void* field) override;
    bool read_memory(const void* source, std::span<std::byte> bytes) const noexcept override;
    bool class_default_layout_certified() const override;
    bool mmi_postload_certified(const void* object) const noexcept override;
    ImageRange main_image() const noexcept override { return {main_base_, build::MainImage::data_end}; }
    core::Result<const unreal::ScriptCallLayout*> script_calls() override {
        return script_calls_.get(static_cast<std::uintptr_t>(main_base_), script_bodies_);
    }

    bool read(std::uint64_t address, std::span<std::byte> output) noexcept;
    bool game_thread() noexcept;
    bool on_game_thread() noexcept override { return game_thread(); }

    [[nodiscard]] const char* last_error() const noexcept;

private:
    std::uint64_t main_base_{};
    bool script_bodies_{};
    ScriptCallCertificate<build::ScriptCalls> script_calls_;
    char last_error_[192]{};
};

}
