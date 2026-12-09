#include "runtime/switch/build_descriptor.hpp"
#include "filesystem_lifecycle.hpp"
extern "C" {
__attribute__((visibility("hidden"))) u64 infinifusion_switch_mount_resume;
__attribute__((visibility("hidden"))) u32 infinifusion_switch_mount_trampoline(const char*, void*, u64);
}
namespace infinifusion::runtime::switch_runtime {
namespace {
FilesystemMounted mounted;
u32 mount_rom(const char* name, void* cache, u64 size) {
    const auto result = infinifusion_switch_mount_trampoline(name, cache, size);

    if (!result && mounted)
        mounted(name);
    return result;
}
}
platform::switch_runtime::CodePatch observe_rom_mount(u64 sdk_base, FilesystemMounted callback) {
    const auto* expected = build::SdkFilesystem::mount_rom_anchor;
    constexpr unsigned displaced_size = 16;
    u8 replacement[]{0x50, 0x00, 0x00, 0x58, 0x00, 0x02, 0x1f, 0xd6, 0, 0, 0, 0, 0, 0, 0, 0};
    const u64 destination = reinterpret_cast<u64>(&mount_rom);
    for (unsigned i = 0; i < 8; ++i)
        replacement[8 + i] = static_cast<u8>(destination >> (i * 8));
    mounted = callback;
    const auto entry = sdk_base + build::SdkFilesystem::mount_rom_rva;
    __atomic_store_n(&infinifusion_switch_mount_resume, entry + displaced_size, __ATOMIC_RELEASE);
    return platform::switch_runtime::replace_startup_code(entry, expected, replacement, displaced_size);
}
}
