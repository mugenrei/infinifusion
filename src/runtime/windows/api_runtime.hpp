#pragma once

#include "platform/native_module.hpp"
#include "runtime/shared/engine_services.hpp"
#include "runtime/shared/runtime.hpp"
#include "runtime/windows/object_access.hpp"

#include <atomic>
#include <chrono>
#include <memory>

namespace infinifusion::runtime::windows {

struct ApiRuntime : SharedRuntime {

    ApiRuntime(std::uint8_t* image, std::uint64_t game_thread, bool script_bodies);

    std::shared_ptr<ObjectAccess> objects;
    std::unique_ptr<platform::NativeModuleLoader> module_loader;
    std::chrono::microseconds callback_budget{};
    std::atomic<bool> admitted{};
};

extern std::atomic<ApiRuntime*> g_api;

template <class Work> void with_api(const char* where, Work&& work) noexcept {
    if (auto* api = g_api.load(std::memory_order_acquire); api && !api->stopped())
        api->guarded(where, [&] { work(*api); });
}

}
