#include "runtime/switch/build_descriptor.hpp"
#include "tick_hook.hpp"
#include "object_access.hpp"
#include "api_runtime.hpp"

#include <cstdio>
#include <cstring>
#include <span>

extern "C" {
__attribute__((visibility("hidden"))) u64 infinifusion_switch_tick_resume;
__attribute__((visibility("hidden"))) void infinifusion_switch_tick_trampoline(void*, float, bool);
}

namespace infinifusion::runtime::switch_runtime {
namespace {

u64 configured_base;
u64 observations;

template <class T> bool read(ObjectAccess& access, u64 address, T& value) noexcept {
    return access.read(address, std::as_writable_bytes(std::span{&value, 1}));
}

void tick(void* engine, float delta_seconds, bool idle) {
    ObjectAccess access(configured_base);
    u64 vtable{}, entry{};
    const bool certified = access.game_thread() && read(access, reinterpret_cast<u64>(engine), vtable) &&
                           (vtable == configured_base + build::Tick::project_vtable_offset ||
                            vtable == configured_base + build::Tick::engine_vtable_offset) &&
                           read(access, vtable + build::Tick::tick_slot, entry) &&
                           entry == configured_base + build::Tick::tick_offset;
    const auto count = __atomic_add_fetch(&observations, u64{1}, __ATOMIC_RELAXED);
    if (count <= 4 || count == 60 || count == 600 || count == 3600) {
        u32 delta_bits{};
        std::memcpy(&delta_bits, &delta_seconds, sizeof(delta_bits));
        char line[256];
        const auto size = std::snprintf(
            line, sizeof(line),
            "INFINIFUSION_SWITCH TICK count=%llu game_thread=%s engine_vtable=%llx delta_bits=%08x idle=%u\n",
            static_cast<unsigned long long>(count), certified ? "certified" : "rejected",
            static_cast<unsigned long long>(vtable), delta_bits, static_cast<unsigned>(idle));
        if (size > 0 && static_cast<unsigned>(size) < sizeof(line))
            svcOutputDebugString(line, size);
    }
    static thread_local bool executing;
    if (certified && !executing) {
        executing = true;
        execute_api_tick();
        executing = false;
    }

    infinifusion_switch_tick_trampoline(engine, delta_seconds, idle);
}
}

platform::switch_runtime::CodePatch install_tick_observer(u64 main_base) {
    ObjectAccess access(main_base);
    u64 project_entry{}, engine_entry{};
    if (!read(access, main_base + build::Tick::project_vtable_offset + build::Tick::tick_slot,
              project_entry) ||
        !read(access, main_base + build::Tick::engine_vtable_offset + build::Tick::tick_slot, engine_entry) ||
        project_entry != main_base + build::Tick::tick_offset || engine_entry != project_entry)
        return {0xf001, false, true, true};
    const auto& expected = build::Tick::prologue;
    u8 replacement[]{0x50, 0x00, 0x00, 0x58, 0x00, 0x02, 0x1f, 0xd6, 0, 0, 0, 0, 0, 0, 0, 0};
    const auto destination = reinterpret_cast<u64>(&tick);
    for (unsigned i = 0; i < 8; ++i)
        replacement[8 + i] = static_cast<u8>(destination >> (i * 8));
    configured_base = main_base;
    const auto entry = main_base + build::Tick::tick_offset;
    __atomic_store_n(&infinifusion_switch_tick_resume, entry + sizeof(expected), __ATOMIC_RELEASE);
    return platform::switch_runtime::replace_startup_code(entry, expected, replacement, sizeof(expected));
}
}
