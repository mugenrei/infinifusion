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
    static_assert(sizeof(build::SdkFilesystem::mount_rom_anchor) >= 16);
    mounted = callback;
    return platform::switch_runtime::hook_entry(
        sdk_base + build::SdkFilesystem::mount_rom_rva, build::SdkFilesystem::mount_rom_anchor,
        reinterpret_cast<u64>(&mount_rom), infinifusion_switch_mount_resume);
}
}
