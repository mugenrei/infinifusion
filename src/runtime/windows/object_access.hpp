#pragma once

#include "runtime/shared/engine_objects.hpp"
#include "runtime/windows/build_descriptor.hpp"

#include <cstdint>
#include <string>

namespace infinifusion::runtime::windows {

class ObjectAccess final : public EngineObjects<build::Objects, build::ScriptCalls> {
public:
    ObjectAccess(std::uint8_t* image, std::uint64_t game_thread, bool script_bodies)
        : EngineObjects(reinterpret_cast<std::uintptr_t>(image), script_bodies), game_thread_(game_thread) {}
    bool on_game_thread() noexcept override;

private:
    std::string resolve_name(const unreal::Name&) override;

    std::uint64_t game_thread_;
};

}
