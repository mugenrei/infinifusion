#pragma once
#include "game/facts.hpp"
#include "game/unit_cap.hpp"
#include <optional>
#include <span>
#include <stdint.h>
namespace infinifusion::runtime::switch_runtime {
void configure_api_runtime(uint64_t main_base, uint64_t sdk_base) noexcept;
void set_api_hooks_ready(bool ready) noexcept;

void set_unit_cap_ready(bool installed) noexcept;

void set_script_bodies_ready(bool installed) noexcept;

std::optional<game::UnitCapProvider::Caps> unit_caps(bool big_cap, std::span<const std::int32_t> skills,
                                                     game::Facts&) noexcept;
#ifdef INFINIFUSION_DEVELOPMENT
void set_native_loader_observer_ready(bool installed) noexcept;
void native_loader_initialized(uint64_t sdk_base, uint32_t result) noexcept;
#endif
void admit_mounted_catalog(const char* mounted_name) noexcept;
void before_object_postload(void* object) noexcept;
void after_object_postload(void* object) noexcept;
void before_component_copy(void* actor, void* source) noexcept;
void before_tbcr_parser(void* asset) noexcept;
void execute_api_tick() noexcept;
}
