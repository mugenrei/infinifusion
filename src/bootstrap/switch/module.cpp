#include "runtime/switch/build_descriptor.hpp"
#include "runtime/switch/build_identity.hpp"

extern "C" {
#include <switch/kernel/svc.h>
}
#include "../../platform/switch/process_memory.hpp"
#include "../../runtime/switch/entry_hook.hpp"
#include "../../runtime/switch/api_runtime.hpp"
#include "../../runtime/switch/tick_hook.hpp"
#include "../../runtime/switch/lifecycle_hooks.hpp"
#include <atomic>
#ifdef INFINIFUSION_DEVELOPMENT
#include "../../runtime/switch/native_loader_lifecycle.hpp"
#endif
#ifdef INFINIFUSION_SWITCH_CXX_RUNTIME
#include "../../platform/switch/cxx_runtime.hpp"
#endif
#ifdef INFINIFUSION_SWITCH_FILESYSTEM
#include "../../platform/switch/game_filesystem.hpp"
#include "../../runtime/switch/filesystem_lifecycle.hpp"
#endif

struct SwitchBootDiagnostics {
    u64 magic{0x4946424f4f540001}, stage{}, main_base{}, sdk_base{};
    u64 tick_result{}, tick_installed{}, mount_result{}, mount_installed{};
    u64 postload_result{}, postload_installed{}, alias_result{}, sd_result{~u64{0}};
};
extern "C" {
__attribute__((visibility("hidden"))) SwitchBootDiagnostics infinifusion_switch_boot_diagnostics{};
}

namespace {
namespace build = infinifusion::runtime::switch_runtime::build;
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

#ifdef INFINIFUSION_SWITCH_FILESYSTEM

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
        filesystem_bound = infinifusion::platform::switch_runtime::bind_game_filesystem(filesystem_main_base);
        bind_attempted = true;
    }
    if (!filesystem_bound) {
        log("INFINIFUSION_SWITCH fatal: game filesystem binding failed\n");
        return;
    }
    static bool sd_attempted;
    if (!sd_attempted) {
        sd_attempted = true;
        const auto result =
            infinifusion::platform::switch_runtime::mount_game_sd_card(filesystem_sdk_base, "if_sd");
        infinifusion_switch_boot_diagnostics.sd_result = result;
        Line mounted;
        mounted.text("INFINIFUSION_SWITCH sd_mount result=");
        mounted.hex(result);
        mounted.text("\n");
        mounted.send();
        if (!result && !infinifusion::platform::switch_runtime::bind_sdk_threads(filesystem_sdk_base))
            log("INFINIFUSION_SWITCH SDK thread functions not certified; client worker unavailable\n");
        if (!result && !infinifusion::platform::switch_runtime::bind_sdk_memory(filesystem_sdk_base))
            log("INFINIFUSION_SWITCH SDK memory functions not certified; module heap cannot grow\n");
        if (!result)
            infinifusion::runtime::switch_runtime::admit_mounted_catalog("if_sd");
    }
}
#endif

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
    infinifusion_switch_boot_diagnostics.stage = 1;
    log("INFINIFUSION_SWITCH DT_INIT\n");
#ifdef INFINIFUSION_SWITCH_CXX_RUNTIME
    if (!infinifusion::platform::switch_runtime::initialize_module_cxx_runtime()) {
        log("INFINIFUSION_SWITCH fatal: owned C++ module runtime initialization failed\n");
        svcBreak(BreakReason_Assert, 0, 0);
        for (;;)
            asm volatile("yield" ::: "memory");
    }
#endif
    infinifusion_switch_boot_diagnostics.stage = 2;
    u64 cursor{}, static_modules{}, candidates{}, main_base{};
#ifdef INFINIFUSION_SWITCH_FILESYSTEM
    u64 sdk_base{}, sdk_candidates{};
#endif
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
#ifdef INFINIFUSION_SWITCH_FILESYSTEM
            if (matches(memory, build::SdkFilesystem::mount_rom_rva,
                        build::SdkFilesystem::mount_rom_anchor)) {
                sdk_base = memory.addr;
                ++sdk_candidates;
            }
#endif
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
    if (candidates == 1) {
        if (sdk_candidates != 1) {
            log("INFINIFUSION_SWITCH startup rejected: SDK candidate is not unique\n");
            return;
        }
        const auto identity =
            infinifusion::runtime::switch_runtime::certify_build_identity(main_base, sdk_base);
        Line identity_line;
        identity_line.text("INFINIFUSION_SWITCH build_identity=");
        identity_line.text(infinifusion::runtime::switch_runtime::build_identity_message(identity));
        identity_line.text("\n");
        identity_line.send();
        if (identity != infinifusion::runtime::switch_runtime::BuildIdentityResult::Matched)
            return;
        infinifusion_switch_boot_diagnostics.main_base = main_base;
#ifdef INFINIFUSION_SWITCH_FILESYSTEM
        infinifusion_switch_boot_diagnostics.sdk_base = sdk_base;
#endif
        infinifusion_switch_boot_diagnostics.stage = 3;
        infinifusion::runtime::switch_runtime::configure_api_runtime(main_base, sdk_base);
#ifdef INFINIFUSION_DEVELOPMENT
        if (sdk_candidates == 1) {
            const auto observer =
                infinifusion::runtime::switch_runtime::install_native_loader_observer(main_base, sdk_base);
            Line line;
            line.text("INFINIFUSION_SWITCH native_loader_observer result=");
            line.hex(observer.result);
            line.text(observer.installed ? " installed=true\n" : " installed=false\n");
            line.send();
            if (!observer.alias_unmapped || (!observer.installed && !observer.restored_on_failure)) {
                log("INFINIFUSION_SWITCH fatal: uncertain native loader import exchange\n");
                svcBreak(BreakReason_Assert, 0, 0);
                for (;;)
                    asm volatile("yield" ::: "memory");
            }
            infinifusion::runtime::switch_runtime::set_native_loader_observer_ready(observer.installed);
        }
#endif
        const auto tick_hook = infinifusion::runtime::switch_runtime::install_tick_observer(main_base);
        infinifusion_switch_boot_diagnostics.tick_result = tick_hook.result;
        infinifusion_switch_boot_diagnostics.tick_installed = tick_hook.installed;
        Line tick_line;
        tick_line.text("INFINIFUSION_SWITCH tick_observer result=");
        tick_line.hex(tick_hook.result);
        tick_line.text(tick_hook.installed ? " installed=true" : " installed=false");
        tick_line.text(tick_hook.alias_unmapped ? " alias_unmapped=true\n" : " alias_unmapped=false\n");
        tick_line.send();
        if (!tick_hook.alias_unmapped || (!tick_hook.installed && !tick_hook.restored_on_failure)) {
            log("INFINIFUSION_SWITCH fatal: uncertain Tick patch cleanup\n");
            svcBreak(BreakReason_Assert, 0, 0);
            for (;;)
                asm volatile("yield" ::: "memory");
        }
#ifdef INFINIFUSION_SWITCH_FILESYSTEM
        filesystem_main_base = main_base;
        filesystem_sdk_base = sdk_base;
        if (sdk_candidates == 1) {
            const auto mount_hook =
                infinifusion::runtime::switch_runtime::observe_rom_mount(sdk_base, rom_mounted);
            infinifusion_switch_boot_diagnostics.mount_result = mount_hook.result;
            infinifusion_switch_boot_diagnostics.mount_installed = mount_hook.installed;
            Line line;
            line.text("INFINIFUSION_SWITCH mount_observer result=");
            line.hex(mount_hook.result);
            line.text(mount_hook.installed ? " installed=true" : " installed=false");
            line.text(mount_hook.alias_unmapped ? " alias_unmapped=true\n" : " alias_unmapped=false\n");
            line.send();
            if (!mount_hook.alias_unmapped || (!mount_hook.installed && !mount_hook.restored_on_failure)) {
                log("INFINIFUSION_SWITCH fatal: uncertain SDK mount patch cleanup\n");
                svcBreak(BreakReason_Assert, 0, 0);
                for (;;)
                    asm volatile("yield" ::: "memory");
            }
        } else {
            log("INFINIFUSION_SWITCH mount_observer unavailable: SDK anchor not unique\n");
        }
#endif
        const auto load_hook = infinifusion::runtime::switch_runtime::install_postload_hook(
            main_base + build::Bootstrap::postload_offset);
        infinifusion_switch_boot_diagnostics.postload_result = load_hook.result;
        infinifusion_switch_boot_diagnostics.postload_installed = load_hook.installed;
        const auto component_hook =
            infinifusion::runtime::switch_runtime::install_component_copy_observer(main_base);
        const auto parser_hook =
            infinifusion::runtime::switch_runtime::install_unite_parser_observer(main_base);
        const infinifusion::platform::switch_runtime::CodePatch required_hooks[]{load_hook, component_hook,
                                                                                 parser_hook};
        const char* labels[]{"postload", "component_copy", "unite_parser"};
        bool hooks_installed = tick_hook.installed;
        for (unsigned i = 0; i < 3; ++i) {
            const auto& hook = required_hooks[i];
            Line line;
            line.text("INFINIFUSION_SWITCH hook=");
            line.text(labels[i]);
            line.text(" result=");
            line.hex(hook.result);
            line.text(hook.installed ? " installed=true\n" : " installed=false\n");
            line.send();
            if (!hook.alias_unmapped || (!hook.installed && !hook.restored_on_failure)) {
                log("INFINIFUSION_SWITCH fatal: uncertain executable patch cleanup\n");
                svcBreak(BreakReason_Assert, 0, 0);
                for (;;)
                    asm volatile("yield" ::: "memory");
            }
            hooks_installed = hooks_installed && hook.installed;
        }
        infinifusion::runtime::switch_runtime::set_api_hooks_ready(hooks_installed);

        const auto unit_cap_hook = infinifusion::runtime::switch_runtime::install_unit_cap_hook(main_base);
        {
            Line line;
            line.text("INFINIFUSION_SWITCH hook=unit_cap result=");
            line.hex(unit_cap_hook.result);
            line.text(unit_cap_hook.installed ? " installed=true\n" : " installed=false\n");
            line.send();
        }
        if (!unit_cap_hook.alias_unmapped || (!unit_cap_hook.installed && !unit_cap_hook.restored_on_failure)) {
            log("INFINIFUSION_SWITCH fatal: uncertain executable patch cleanup\n");
            svcBreak(BreakReason_Assert, 0, 0);
            for (;;)
                asm volatile("yield" ::: "memory");
        }
        infinifusion::runtime::switch_runtime::set_unit_cap_ready(unit_cap_hook.installed);

        const infinifusion::platform::switch_runtime::CodePatch body_hooks[]{
            infinifusion::runtime::switch_runtime::install_script_body_hook(main_base),
            infinifusion::runtime::switch_runtime::install_process_internal_hook(main_base)};
        const char* body_labels[]{"script_body", "process_internal"};
        bool bodies_installed = true;
        for (unsigned i = 0; i < 2; ++i) {
            const auto& hook = body_hooks[i];
            Line line;
            line.text("INFINIFUSION_SWITCH hook=");
            line.text(body_labels[i]);
            line.text(" result=");
            line.hex(hook.result);
            line.text(hook.installed ? " installed=true\n" : " installed=false\n");
            line.send();
            if (!hook.alias_unmapped || (!hook.installed && !hook.restored_on_failure)) {
                log("INFINIFUSION_SWITCH fatal: uncertain executable patch cleanup\n");
                svcBreak(BreakReason_Assert, 0, 0);
                for (;;)
                    asm volatile("yield" ::: "memory");
            }
            bodies_installed = bodies_installed && hook.installed;
        }
        infinifusion::runtime::switch_runtime::set_script_bodies_ready(bodies_installed);
        infinifusion_switch_boot_diagnostics.stage = 4;
    }
}
