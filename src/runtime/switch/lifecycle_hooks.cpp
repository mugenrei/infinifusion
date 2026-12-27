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
__attribute__((visibility("hidden"))) u64 infinifusion_switch_hit_check_resume;
__attribute__((visibility("hidden"))) std::uint8_t infinifusion_switch_hit_check_trampoline(void* hit,
                                                                                            bool forecast);
__attribute__((visibility("hidden"))) u64 infinifusion_switch_hit_hp_resume;
__attribute__((visibility("hidden"))) std::int32_t
infinifusion_switch_hit_hp_trampoline(void* hit, bool damage, float critical, float scale, std::uint8_t kind,
                                      bool reflected);
__attribute__((visibility("hidden"))) u64 infinifusion_switch_hit_mp_resume;
__attribute__((visibility("hidden"))) std::int32_t
infinifusion_switch_hit_mp_trampoline(void* hit, bool damage, float critical, float scale, std::uint8_t kind);
__attribute__((visibility("hidden"))) u64 infinifusion_switch_unite_resume;
__attribute__((visibility("hidden"))) std::int32_t infinifusion_switch_unite_trampoline(std::int32_t demon,
                                                                                        std::int32_t other);
__attribute__((visibility("hidden"))) u64 infinifusion_switch_save_body_resume;
__attribute__((visibility("hidden"))) u64 infinifusion_switch_save_body_trampoline(void* body, void* archive);
__attribute__((visibility("hidden"))) u64 infinifusion_switch_save_state_resume;
__attribute__((visibility("hidden"))) u64 infinifusion_switch_save_state_trampoline(void* state, void* body,
                                                                                    std::uint8_t saving);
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

std::uint8_t hit_check(void* hit, bool forecast) {
    const auto answer = hit_lands(hit, forecast, &infinifusion_switch_hit_check_trampoline);
    return answer ? *answer : infinifusion_switch_hit_check_trampoline(hit, forecast);
}
std::int32_t hit_hp(void* hit, bool damage, float critical, float scale, std::uint8_t kind, bool reflected) {
    const auto answer =
        hp_of_hit(hit, damage, critical, scale, kind, reflected, &infinifusion_switch_hit_hp_trampoline,
                  &infinifusion_switch_hit_mp_trampoline);
    return answer ? *answer
                  : infinifusion_switch_hit_hp_trampoline(hit, damage, critical, scale, kind, reflected);
}
std::int32_t hit_mp(void* hit, bool damage, float critical, float scale, std::uint8_t kind) {
    const auto answer = mp_of_hit(hit, damage, critical, scale, kind, &infinifusion_switch_hit_mp_trampoline);
    return answer ? *answer : infinifusion_switch_hit_mp_trampoline(hit, damage, critical, scale, kind);
}

std::int32_t unite(std::int32_t demon, std::int32_t other) {
    const auto answer = two_make(demon, other, &infinifusion_switch_unite_trampoline);
    return answer ? *answer : infinifusion_switch_unite_trampoline(demon, other);
}

u64 save_body(void* body, void* archive) {
    const auto result = infinifusion_switch_save_body_trampoline(body, archive);
    after_save_body(body, archive);
    return result;
}
u64 save_state(void* state, void* body, std::uint8_t saving) {
    const auto result = infinifusion_switch_save_state_trampoline(state, body, saving);
    after_save_state(body, saving != 0);
    return result;
}

void script_body(void* context, void* stack, void* result) {
    unreal::run_script_function(context, stack, result, &infinifusion_switch_script_body_trampoline);
}

void process_internal(void* context, void* stack, void* result) {
    if (!unreal::script_function_hooked(context, stack)) {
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

template <std::size_t N>
platform::switch_runtime::CodePatch install(u64 main_base, u64 rva, const std::array<u8, N>& prefix,
                                            u64 callback, u64& resume) {
    static_assert(N >= 16);
    if (!main_base || (main_base & 4095) || main_base > std::numeric_limits<u64>::max() - rva - N)
        return {0xf001, false, true, true};
    const auto entry = main_base + rva;
    if (!platform::code_matches(entry, prefix))
        return {0xf001, false, true, true};
    return platform::switch_runtime::hook_entry(entry, prefix.data(), callback, resume);
}

}

platform::switch_runtime::CodePatch install_component_copy_observer(u64 main_base) {
    return install(main_base, build::Hooks::component_copy_rva, build::Hooks::component_copy_prefix,
                   reinterpret_cast<u64>(&component_copy), infinifusion_switch_component_copy_resume);
}

platform::switch_runtime::CodePatch install_unit_cap_hook(u64 main_base) {
    if (!main_base || !platform::code_matches(main_base + build::Facts::passive_record_rva, build::Facts::passive_record))
        return {0xf001, false, true, true};
    g_main_base = main_base;
    return install(main_base, build::UnitCap::entry_rva, build::UnitCap::entry_prefix,
                   reinterpret_cast<u64>(&unit_cap), infinifusion_switch_unit_cap_resume);
}

platform::switch_runtime::CodePatch install_save_body_hook(u64 main_base) {
    return install(main_base, build::Saves::body_rva, build::Saves::body_prefix,
                   reinterpret_cast<u64>(&save_body), infinifusion_switch_save_body_resume);
}
platform::switch_runtime::CodePatch install_save_state_hook(u64 main_base) {
    return install(main_base, build::Saves::state_rva, build::Saves::state_prefix,
                   reinterpret_cast<u64>(&save_state), infinifusion_switch_save_state_resume);
}
platform::switch_runtime::CodePatch install_hit_check_hook(u64 main_base) {
    return install(main_base, build::Hits::check_rva, build::Hits::check_prefix,
                   reinterpret_cast<u64>(&hit_check), infinifusion_switch_hit_check_resume);
}
platform::switch_runtime::CodePatch install_hit_hp_hook(u64 main_base) {
    return install(main_base, build::Hits::hp_rva, build::Hits::hp_prefix, reinterpret_cast<u64>(&hit_hp),
                   infinifusion_switch_hit_hp_resume);
}
platform::switch_runtime::CodePatch install_hit_mp_hook(u64 main_base) {
    return install(main_base, build::Hits::mp_rva, build::Hits::mp_prefix, reinterpret_cast<u64>(&hit_mp),
                   infinifusion_switch_hit_mp_resume);
}

platform::switch_runtime::CodePatch install_unite_hook(u64 main_base) {
    return install(main_base, build::DemonPairs::unite_rva, build::DemonPairs::unite_prefix,
                   reinterpret_cast<u64>(&unite), infinifusion_switch_unite_resume);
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
