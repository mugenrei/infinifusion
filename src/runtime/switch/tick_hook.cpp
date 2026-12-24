#include "runtime/switch/build_descriptor.hpp"
#include "tick_hook.hpp"
#include "object_access.hpp"
#include "platform/services.hpp"
#include "api_runtime.hpp"

extern "C" {
__attribute__((visibility("hidden"))) u64 infinifusion_switch_tick_resume;
__attribute__((visibility("hidden"))) void infinifusion_switch_tick_trampoline(void*, float, bool);
}

namespace infinifusion::runtime::switch_runtime {
namespace {

u64 configured_base;

u64 word_at(u64 address) noexcept {
    return platform::safe_read<u64>(reinterpret_cast<const void*>(address)).value_or(0);
}

void tick(void* engine, float delta_seconds, bool idle) {
    const auto vtable = word_at(reinterpret_cast<u64>(engine));
    const bool certified =
        on_game_thread(configured_base) &&
        (vtable == configured_base + build::Tick::project_vtable_offset ||
         vtable == configured_base + build::Tick::engine_vtable_offset) &&
        word_at(vtable + build::Tick::tick_slot) == configured_base + build::Tick::tick_offset;
    static thread_local bool executing;
    if (certified && !executing) {
        executing = true;
        execute_api_tick(delta_seconds);
        executing = false;
    }

    infinifusion_switch_tick_trampoline(engine, delta_seconds, idle);
}
}

platform::switch_runtime::CodePatch install_tick_observer(u64 main_base) {
    for (const auto vtable : {build::Tick::project_vtable_offset, build::Tick::engine_vtable_offset})
        if (word_at(main_base + vtable + build::Tick::tick_slot) != main_base + build::Tick::tick_offset)
            return {0xf001, false, true, true};
    static_assert(sizeof(build::Tick::prologue) == 16);
    configured_base = main_base;
    return platform::switch_runtime::hook_entry(main_base + build::Tick::tick_offset, build::Tick::prologue,
                                                reinterpret_cast<u64>(&tick),
                                                infinifusion_switch_tick_resume);
}
}
