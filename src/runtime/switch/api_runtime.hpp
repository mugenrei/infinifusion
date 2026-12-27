#pragma once
#include "game/battle.hpp"
#include "game/demon_pairs.hpp"
#include "game/facts.hpp"
#include "game/unit_cap.hpp"
#include <optional>
#include <span>
#include <stdint.h>
namespace infinifusion::runtime::switch_runtime {
void configure_api_runtime(uint64_t main_base, uint64_t sdk_base) noexcept;
void set_api_hooks_ready(bool ready) noexcept;

void set_unit_cap_ready(bool installed) noexcept;

void set_hits_ready(bool installed) noexcept;

void set_saves_ready(bool installed) noexcept;

void set_script_bodies_ready(bool installed) noexcept;

std::optional<game::UnitCapProvider::Caps> unit_caps(bool big_cap, std::span<const std::int32_t> skills,
                                                     game::Facts&) noexcept;

std::optional<std::uint8_t> hit_lands(void* hit, bool forecast, game::Battle::HitCheck) noexcept;
std::optional<std::int32_t> hp_of_hit(void* hit, bool damage, float critical, float scale, std::uint8_t kind,
                                      bool reflected, game::Battle::HitHp, game::Battle::HitMp) noexcept;
std::optional<std::int32_t> mp_of_hit(void* hit, bool damage, float critical, float scale, std::uint8_t kind,
                                      game::Battle::HitMp) noexcept;

std::optional<std::int32_t> two_make(std::int32_t demon, std::int32_t other,
                                     game::DemonPairs::Unite) noexcept;
void set_native_loader_observer_ready(bool installed) noexcept;
void native_loader_initialized(uint64_t sdk_base, uint32_t result) noexcept;
void start_mounted_runtime(const char* mounted_name) noexcept;
void before_object_postload(void* object) noexcept;
void after_object_postload(void* object) noexcept;
void before_component_copy(void* actor, void* source) noexcept;
void before_tbcr_parser(void* asset) noexcept;
void after_save_body(void* body, void* archive) noexcept;
void after_save_state(void* body, bool saving) noexcept;
void execute_api_tick(float seconds) noexcept;
}
