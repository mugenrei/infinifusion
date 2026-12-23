#pragma once

#include "runtime/shared/engine_objects.hpp"
#include "runtime/switch/build_descriptor.hpp"

#include <cstdint>
#include <string>

namespace infinifusion::runtime::switch_runtime {

bool on_game_thread(std::uintptr_t main_base) noexcept;

class ObjectAccess final : public EngineObjects<build::Objects, build::ScriptCalls> {
public:
    using EngineObjects::EngineObjects;
    bool on_game_thread() noexcept override { return switch_runtime::on_game_thread(image_); }

private:
    std::string resolve_name(const unreal::Name&) override;
};

}
