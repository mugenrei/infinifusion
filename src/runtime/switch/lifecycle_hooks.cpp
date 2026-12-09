#include "runtime/switch/build_descriptor.hpp"
#include "lifecycle_hooks.hpp"
#include "api_runtime.hpp"
#include "platform/services.hpp"
#include "unreal/engine_types.hpp"

#include <array>
#include <limits>

extern "C" {
__attribute__((visibility("hidden"))) u64 infinifusion_switch_component_copy_resume;
__attribute__((visibility("hidden"))) void*
infinifusion_switch_component_copy_trampoline(void* actor, void* source, infinifusion::unreal::Name name);
__attribute__((visibility("hidden"))) u64 infinifusion_switch_unite_parser_resume;
__attribute__((visibility("hidden"))) void infinifusion_switch_unite_parser_trampoline(void* table,
                                                                                       void* asset);
}

namespace infinifusion::runtime::switch_runtime {
namespace {

void* component_copy(void* actor, void* source, unreal::Name name) {
    before_component_copy(actor, source);
    return infinifusion_switch_component_copy_trampoline(actor, source, name);
}

void unite_parser(void* table, void* asset) {
    before_tbcr_parser(asset);
    infinifusion_switch_unite_parser_trampoline(table, asset);
}

template <std::size_t N> bool matches_code(u64 address, const std::array<u8, N>& expected) noexcept {
    platform::MemoryRegion region{};
    std::uint32_t error{};
    if (!platform::query_memory(reinterpret_cast<const void*>(address), region, error) ||
        !region.executable || address < region.base || address - region.base > region.size ||
        N > region.size - (address - region.base))
        return false;
    std::array<u8, N> actual{};
    return platform::safe_copy(reinterpret_cast<const void*>(address), actual.data(), N) &&
           actual == expected;
}

template <std::size_t N>
platform::switch_runtime::CodePatch install(u64 main_base, u64 rva, const std::array<u8, N>& prefix,
                                            u64 callback, u64& resume) {
    constexpr unsigned displaced_size = 16;
    static_assert(N >= displaced_size);
    if (!main_base || (main_base & 4095) || main_base > std::numeric_limits<u64>::max() - rva - N)
        return {0xf001, false, true, true};
    const auto entry = main_base + rva;
    if (!matches_code(entry, prefix))
        return {0xf001, false, true, true};

    u8 replacement[displaced_size]{0x50, 0x00, 0x00, 0x58, 0x00, 0x02, 0x1f, 0xd6};
    for (unsigned i = 0; i < 8; ++i)
        replacement[8 + i] = static_cast<u8>(callback >> (i * 8));
    __atomic_store_n(&resume, entry + displaced_size, __ATOMIC_RELEASE);

    return platform::switch_runtime::replace_startup_code(entry, prefix.data(), replacement, displaced_size);
}

}

platform::switch_runtime::CodePatch install_component_copy_observer(u64 main_base) {
    return install(main_base, build::Hooks::component_copy_rva, build::Hooks::component_copy_prefix,
                   reinterpret_cast<u64>(&component_copy), infinifusion_switch_component_copy_resume);
}

platform::switch_runtime::CodePatch install_unite_parser_observer(u64 main_base) {
    return install(main_base, build::Hooks::unite_parser_rva, build::Hooks::unite_parser_prefix,
                   reinterpret_cast<u64>(&unite_parser), infinifusion_switch_unite_parser_resume);
}

}
