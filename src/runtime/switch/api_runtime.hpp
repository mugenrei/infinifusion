#pragma once
#include <stdint.h>
namespace infinifusion::runtime::switch_runtime {
void configure_api_runtime(uint64_t main_base, uint64_t sdk_base) noexcept;
void set_api_hooks_ready(bool ready) noexcept;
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
