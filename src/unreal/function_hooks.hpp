#pragma once

#include "host/api_host.hpp"
#include "unreal/engine_allocator.hpp"
#include "unreal/engine_bindings.hpp"
#include "unreal/engine_libraries.hpp"
#include "unreal/managed_value_bridge.hpp"
#include "unreal/object_discovery.hpp"
#include "unreal/value_operations.hpp"
#include <chrono>
#include <functional>
#include <memory>
#include <string>

namespace infinifusion::unreal {

class FunctionHooks {
public:

    FunctionHooks(host::Host&, ReflectionBindings&, ObjectDiscovery&, ValueOperations&, EngineAllocator&,
                  EngineLibraries&, ManagedValueBridge::Log log);
    ~FunctionHooks();
    FunctionHooks(const FunctionHooks&) = delete;
    FunctionHooks& operator=(const FunctionHooks&) = delete;

    bool enable();

    void tick(std::chrono::steady_clock::time_point now);

    struct Watch {
        std::string path;
        std::function<bool()> wanted;
        std::function<void(void* self)> pre, post;
    };
    void watch(Watch);

    void refresh();

    void object_loaded(void* object, std::string_view path);

    struct Impl;

private:
    Impl* impl_;
};

using ScriptBody = ScriptCallLayout::Native;
void run_script_function(void* context, void* stack, void* result, ScriptBody body);

bool script_function_hooked(void* context, const void* stack) noexcept;

void script_function_skipped(const void* stack, const char* why) noexcept;

}
