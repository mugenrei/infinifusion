#include "platform/switch/cxx_runtime.hpp"
#include "platform/switch/game_filesystem.hpp"
#include "platform/switch/process_memory.hpp"
#include "runtime/switch/api_runtime.hpp"
#include "runtime/switch/build_descriptor.hpp"
#include "runtime/switch/build_identity.hpp"
#include "runtime/switch/entry_hook.hpp"
#include "runtime/switch/filesystem_lifecycle.hpp"
#include "runtime/switch/lifecycle_hooks.hpp"
#include "runtime/switch/native_loader_lifecycle.hpp"
#include "runtime/switch/tick_hook.hpp"

#include <atomic>

extern "C" {
#include <switch/kernel/svc.h>
}

namespace {
namespace build = infinifusion::runtime::switch_runtime::build;
namespace platform = infinifusion::platform::switch_runtime;
namespace runtime = infinifusion::runtime::switch_runtime;
static_assert(sizeof(MemoryInfo) == 0x28 && offsetof(MemoryInfo, perm) == 0x18);

template <unsigned N> void log(const char (&message)[N]) {
    svcOutputDebugString(message, N - 1);
}

struct Line {
    char bytes[192];
    u64 size{};
    void text(const char* value) {
        while (*value && size < sizeof(bytes))
            bytes[size++] = *value++;
    }
    void hex(u64 value) {
        text("0x");
        for (unsigned shift = 64; shift; shift -= 4) {
            const auto digit = static_cast<unsigned>((value >> (shift - 4)) & 15);
            const char c = static_cast<char>(digit < 10 ? '0' + digit : 'a' + digit - 10);
            if (size < sizeof(bytes))
                bytes[size++] = c;
        }
    }
    void send() { svcOutputDebugString(bytes, size); }
};

[[noreturn]] void stop() {
    svcBreak(BreakReason_Assert, 0, 0);
    for (;;)
        asm volatile("yield" ::: "memory");
}

bool installed(const char* name, const platform::CodePatch& hook) {
    Line line;
    line.text("INFINIFUSION_SWITCH hook=");
    line.text(name);
    line.text(" result=");
    line.hex(hook.result);
    line.text(hook.installed ? " installed=true\n" : " installed=false\n");
    line.send();
    if (!hook.alias_unmapped || (!hook.installed && !hook.restored_on_failure)) {
        log("INFINIFUSION_SWITCH fatal: a hook left the game's code uncertain\n");
        stop();
    }
    return hook.installed;
}

u64 filesystem_main_base, filesystem_sdk_base;
std::atomic_flag mount_startup_active = ATOMIC_FLAG_INIT;
void rom_mounted(const char* name) {

    if (mount_startup_active.test_and_set(std::memory_order_acquire))
        return;
    struct ReleaseMount {
        ~ReleaseMount() { mount_startup_active.clear(std::memory_order_release); }
    } release_mount;
    Line line;
    line.text("INFINIFUSION_SWITCH mount_rom complete mount=");
    for (unsigned i = 0; i < 32 && name[i]; ++i) {
        char character[]{name[i] >= 0x20 && name[i] < 0x7f ? name[i] : '?', 0};
        line.text(character);
    }
    line.text("\n");
    line.send();
    static bool bind_attempted;
    static bool filesystem_bound;
    if (!bind_attempted) {
        filesystem_bound = platform::bind_game_filesystem(filesystem_main_base);
        bind_attempted = true;
    }
    if (!filesystem_bound) {
        log("INFINIFUSION_SWITCH fatal: game filesystem binding failed\n");
        return;
    }
    static bool sd_attempted;
    if (!sd_attempted) {
        sd_attempted = true;
        const auto result = platform::mount_game_sd_card(filesystem_sdk_base, "if_sd");
        Line mounted;
        mounted.text("INFINIFUSION_SWITCH sd_mount result=");
        mounted.hex(result);
        mounted.text("\n");
        mounted.send();
        if (!result && !platform::bind_sdk_threads(filesystem_sdk_base))
            log("INFINIFUSION_SWITCH SDK thread functions not certified; client worker unavailable\n");
        if (!result && !platform::bind_module_heap(filesystem_main_base, filesystem_sdk_base))
            log("INFINIFUSION_SWITCH memory functions not certified; module heap cannot grow\n");
        if (!result)
            runtime::start_mounted_runtime("if_sd");
    }
}

template <unsigned N> bool matches(const MemoryInfo& memory, u64 offset, const u8 (&expected)[N]) {
    if (offset > memory.size || N > memory.size - offset)
        return false;
    const auto* source = reinterpret_cast<const volatile u8*>(memory.addr + offset);
    for (unsigned i = 0; i < N; ++i)
        if (source[i] != expected[i])
            return false;
    return true;
}
}

extern "C" __attribute__((visibility("default"))) void infinifusion_switch_init() {
    log("INFINIFUSION_SWITCH DT_INIT\n");
    if (!platform::initialize_module_cxx_runtime()) {
        log("INFINIFUSION_SWITCH fatal: owned C++ module runtime initialization failed\n");
        stop();
    }
    u64 cursor{}, static_modules{}, candidates{}, main_base{}, sdk_base{}, sdk_candidates{};
    Result result{};
    const char* end_reason = "query_budget";
    for (unsigned query = 0; query < 4096; ++query) {
        MemoryInfo memory;
        u32 page_info;
        result = svcQueryMemory(&memory, &page_info, cursor);
        if (result) {
            end_reason = "query_result";
            break;
        }

        if (!memory.size || memory.addr > cursor || memory.size > ~u64{0} - memory.addr) {
            end_reason = "address_limit";
            break;
        }
        const auto end = memory.addr + memory.size;
        if (end <= cursor) {
            end_reason = "nonprogress";
            break;
        }
        if ((memory.type & MemState_Type) == MemType_CodeStatic && memory.perm == Perm_Rx) {
            ++static_modules;
            Line mapping;
            mapping.text("INFINIFUSION_SWITCH diagnostic static_rx base=");
            mapping.hex(memory.addr);
            mapping.text(" size=");
            mapping.hex(memory.size);
            mapping.text("\n");
            mapping.send();
            if (matches(memory, build::SdkFilesystem::mount_rom_rva,
                        build::SdkFilesystem::mount_rom_anchor)) {
                sdk_base = memory.addr;
                ++sdk_candidates;
            }
            if (matches(memory, build::Bootstrap::name_anchor_offset, build::Bootstrap::name_anchor) &&
                matches(memory, build::Bootstrap::postload_offset, build::Bootstrap::postload_anchor)) {
                ++candidates;
                main_base = memory.addr;
                Line match;
                match.text("INFINIFUSION_SWITCH diagnostic main_candidate=");
                match.hex(memory.addr);
                match.text(" name_anchor=match conditional_postload=match sampled_bytes_only\n");
                match.send();
            }
        }
        cursor = end;
    }
    Line summary;
    summary.text("INFINIFUSION_SWITCH diagnostic scan_end=");
    summary.text(end_reason);
    summary.text(" result=");
    summary.hex(result);
    summary.text(" static_rx=");
    summary.hex(static_modules);
    summary.text(" candidates=");
    summary.hex(candidates);
    summary.text("; sampled target scan\n");
    summary.send();
    if (candidates != 1)
        return;
    if (sdk_candidates != 1) {
        log("INFINIFUSION_SWITCH startup rejected: SDK candidate is not unique\n");
        return;
    }

    const auto identity = runtime::certify_build_identity(main_base, sdk_base);
    Line identity_line;
    identity_line.text("INFINIFUSION_SWITCH build_identity=");
    identity_line.text(runtime::build_identity_message(identity));
    identity_line.text("\n");
    identity_line.send();
    if (identity != runtime::BuildIdentityResult::Matched)
        return;
    runtime::configure_api_runtime(main_base, sdk_base);

    runtime::set_native_loader_observer_ready(
        installed("native_loader", runtime::install_native_loader_observer(main_base, sdk_base)));
    bool ready = installed("tick", runtime::install_tick_observer(main_base));
    filesystem_main_base = main_base;
    filesystem_sdk_base = sdk_base;
    installed("mount_rom", runtime::observe_rom_mount(sdk_base, rom_mounted));
    ready &=
        installed("postload", runtime::install_postload_hook(main_base + build::Bootstrap::postload_offset));
    ready &= installed("component_copy", runtime::install_component_copy_observer(main_base));
    ready &= installed("unite_parser", runtime::install_unite_parser_observer(main_base));
    runtime::set_api_hooks_ready(ready);

    runtime::set_unit_cap_ready(installed("unit_cap", runtime::install_unit_cap_hook(main_base)));

    runtime::set_hits_ready(installed("hit_check", runtime::install_hit_check_hook(main_base)) &&
                            installed("hit_mp", runtime::install_hit_mp_hook(main_base)) &&
                            installed("hit_hp", runtime::install_hit_hp_hook(main_base)));

    installed("unite", runtime::install_unite_hook(main_base));

    runtime::set_saves_ready(installed("save_body", runtime::install_save_body_hook(main_base)) &&
                             installed("save_state", runtime::install_save_state_hook(main_base)));

    const bool script_body = installed("script_body", runtime::install_script_body_hook(main_base));
    const bool process_internal =
        installed("process_internal", runtime::install_process_internal_hook(main_base));
    runtime::set_script_bodies_ready(script_body && process_internal);
}
