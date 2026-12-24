#include "runtime/windows/api_runtime.hpp"
#include "runtime/windows/entry_hook.hpp"
#include "runtime/windows/game_hooks.hpp"
#include "platform/services.hpp"
#include "unreal/engine_types.hpp"
#include "unreal/function_hooks.hpp"
#include "unreal/tbcr_materializer.hpp"

#include <Windows.h>

#include <chrono>
#include <exception>
#include <stdexcept>

namespace infinifusion::runtime::windows {
namespace {

std::atomic<void (*)(void*, float, std::uint8_t)> g_tick{};
void tick(void* engine, float delta_seconds, std::uint8_t idle) {
    static thread_local bool inside{};
    if (!inside) {
        inside = true;
        with_api("a frame", [delta_seconds](ApiRuntime& api) {
            if (!api.admitted.load(std::memory_order_acquire))
                return;
            if (!api.objects->on_game_thread())
                throw std::runtime_error("the game runs it on another thread than before");
            const auto started = std::chrono::steady_clock::now();
            api.engine().tick(started + api.callback_budget, started, delta_seconds);
        });
        inside = false;
    }
    g_tick.load(std::memory_order_relaxed)(engine, delta_seconds, idle);
}

void require_certain(unreal::TbcrPublication outcome) {
    if (outcome != unreal::TbcrPublication::RecoveryUncertain)
        return;
    RaiseFailFastException(nullptr, nullptr, 0);
    std::terminate();
}

std::atomic<void (*)(void*)> g_postload{};
void postload(void* object) {
    const auto flags = platform::safe_read_at<std::uint32_t>(object, build::Objects::reflection.object_flags);
    const bool loads = flags && (*flags & unreal::object_flag::need_postload);
    if (loads)
        with_api("an asset that loads",
                 [&](ApiRuntime& api) { require_certain(api.engine().before_postload(object)); });
    g_postload.load(std::memory_order_relaxed)(object);
    if (loads)
        with_api("an object that loaded", [&](ApiRuntime& api) { api.engine().object_loaded(object); });
}

std::atomic<void* (*)(void*, void*, unreal::Name)> g_component_copy{};
void* component_copy(void* actor, void* source, unreal::Name name) {
    with_api("a component's template",
             [&](ApiRuntime& api) { api.engine().before_component_copy(actor, source); });
    return g_component_copy.load(std::memory_order_relaxed)(actor, source, name);
}

std::atomic<std::uint64_t (*)(void*, void*)> g_unite_parser{};
std::uint64_t unite_parser(void* table, void* asset) {
    with_api("a table before the game reads it",
             [&](ApiRuntime& api) { require_certain(api.engine().before_tbcr_parser(asset)); });
    return g_unite_parser.load(std::memory_order_relaxed)(table, asset);
}

std::atomic<void (*)(void*, void*, void*)> g_script_body{};
void script_body(void* context, void* stack, void* result) {
    unreal::run_script_function(context, stack, result, g_script_body.load(std::memory_order_relaxed));
}

}

bool hook_tick(EntryHooks& hooks) {
    return hooks.install("The game's frame", build::Tick::entry, tick, g_tick);
}
bool hook_postload(EntryHooks& hooks) {
    return hooks.install("Asset loading", build::PostLoad::entry, postload, g_postload);
}
bool hook_component_copy(EntryHooks& hooks) {
    return hooks.install("Component creation", build::ComponentCopy::entry, component_copy, g_component_copy);
}
bool hook_unite_parser(EntryHooks& hooks) {
    return hooks.install("The fusion table's parser", build::UniteParser::entry, unite_parser,
                         g_unite_parser);
}
bool hook_script_bodies(EntryHooks& hooks) {
    return hooks.install("Blueprint function bodies", build::ScriptCalls::script_body, script_body,
                         g_script_body);
}

}
