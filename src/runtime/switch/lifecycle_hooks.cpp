#include "runtime/switch/build_descriptor.hpp"
#include "lifecycle_hooks.hpp"
#include "api_runtime.hpp"
#include "platform/services.hpp"
#include "unreal/engine_types.hpp"
#include "game/unit_cap.hpp"
#include "unreal/function_hooks.hpp"

#include <optional>
#include <span>

#include <array>
#include <limits>

extern "C" {
__attribute__((visibility("hidden"))) u64 infinifusion_switch_component_copy_resume;
__attribute__((visibility("hidden"))) void*
infinifusion_switch_component_copy_trampoline(void* actor, void* source, infinifusion::unreal::Name name);
__attribute__((visibility("hidden"))) u64 infinifusion_switch_unite_parser_resume;
__attribute__((visibility("hidden"))) void infinifusion_switch_unite_parser_trampoline(void* table,
                                                                                       void* asset);
__attribute__((visibility("hidden"))) u64 infinifusion_switch_unit_cap_resume;
__attribute__((visibility("hidden"))) void infinifusion_switch_unit_cap_trampoline(std::int32_t* stats,
                                                                                   void* skills, bool big_cap);
__attribute__((visibility("hidden"))) u64 infinifusion_switch_script_body_resume;
__attribute__((visibility("hidden"))) void infinifusion_switch_script_body_trampoline(void* context, void* stack,
                                                                                     void* result);
__attribute__((visibility("hidden"))) u64 infinifusion_switch_process_internal_resume;
__attribute__((visibility("hidden"))) void infinifusion_switch_process_internal_trampoline(void* context,
                                                                                          void* stack,
                                                                                          void* result);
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

struct SkillArray {
    const std::int32_t* data;
    std::int32_t count, capacity;
};
u64 g_main_base{};
class GameFacts final : public game::Facts {
public:
    const std::uint8_t* passive_record(std::int32_t skill) override {
        return reinterpret_cast<const std::uint8_t* (*)(std::int32_t)>(g_main_base +
                                                                        build::Facts::passive_record_rva)(skill);
    }
};
void unit_cap(std::int32_t* stats, void* skills, bool big_cap) {
    const auto* array = static_cast<const SkillArray*>(skills);
    std::span<const std::int32_t> list;
    if (array && array->data && array->count > 0)
        list = {array->data, static_cast<std::size_t>(array->count)};
    GameFacts facts;
    const auto caps = unit_caps(big_cap, list, facts);
    infinifusion_switch_unit_cap_trampoline(stats, skills, caps ? true : big_cap);
    if (caps)
        game::UnitCapProvider::apply(stats, *caps);
}

void script_body(void* context, void* stack, void* result) {
    unreal::run_script_function(context, stack, result, &infinifusion_switch_script_body_trampoline);
}

void process_internal(void* context, void* stack, void* result) {
    if (!unreal::script_function_hooked(stack)) {
        infinifusion_switch_process_internal_trampoline(context, stack, result);
        return;
    }
    using Callspace = std::int32_t (*)(void* object, void* function, void* stack);
    auto* function = *reinterpret_cast<void**>(static_cast<std::byte*>(stack) + build::ScriptCalls::layout.frame_node);
    auto* vtable = *reinterpret_cast<std::byte**>(context);
    const auto callspace =
        (*reinterpret_cast<Callspace*>(vtable + build::ScriptCalls::callspace_slot))(context, function, nullptr);
    if ((callspace & 3) != 2) {
        unreal::script_function_skipped(stack, "Unreal did not run it only locally");
        infinifusion_switch_process_internal_trampoline(context, stack, result);
        return;
    }
    unreal::run_script_function(context, stack, result, &infinifusion_switch_script_body_trampoline);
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

    return platform::switch_runtime::replace_code(entry, prefix.data(), replacement, displaced_size);
}

}

platform::switch_runtime::CodePatch install_component_copy_observer(u64 main_base) {
    return install(main_base, build::Hooks::component_copy_rva, build::Hooks::component_copy_prefix,
                   reinterpret_cast<u64>(&component_copy), infinifusion_switch_component_copy_resume);
}

platform::switch_runtime::CodePatch install_unit_cap_hook(u64 main_base) {
    if (!main_base || !matches_code(main_base + build::Facts::passive_record_rva, build::Facts::passive_record))
        return {0xf001, false, true, true};
    g_main_base = main_base;
    return install(main_base, build::UnitCap::entry_rva, build::UnitCap::entry_prefix,
                   reinterpret_cast<u64>(&unit_cap), infinifusion_switch_unit_cap_resume);
}

platform::switch_runtime::CodePatch install_script_body_hook(u64 main_base) {
    return install(main_base, build::ScriptCalls::script_body_rva, build::ScriptCalls::script_body_prefix,
                   reinterpret_cast<u64>(&script_body), infinifusion_switch_script_body_resume);
}

platform::switch_runtime::CodePatch install_process_internal_hook(u64 main_base) {
    return install(main_base, build::ScriptCalls::process_internal_rva, build::ScriptCalls::process_internal_prefix,
                   reinterpret_cast<u64>(&process_internal), infinifusion_switch_process_internal_resume);
}

platform::switch_runtime::CodePatch install_unite_parser_observer(u64 main_base) {
    return install(main_base, build::Hooks::unite_parser_rva, build::Hooks::unite_parser_prefix,
                   reinterpret_cast<u64>(&unite_parser), infinifusion_switch_unite_parser_resume);
}

}
