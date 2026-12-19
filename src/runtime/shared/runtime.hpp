#pragma once

#include "host/api_host.hpp"
#include "adapters/json/json_mods.hpp"
#include "runtime/shared/client_settings.hpp"
#include <chrono>
#include <filesystem>
#include <functional>
#include <memory>
#include <string_view>
#include <vector>

namespace infinifusion::unreal {
class ReflectionBindings;
class ValueOperations;
class EngineAllocator;
class ObjectSerialOperation;
class FunctionDispatcher;
}

#if defined(INFINIFUSION_DEVELOPMENT)
#include "platform/native_module.hpp"
#include "host/client_session.hpp"
#endif
#include "host/lua_client.hpp"

namespace infinifusion::runtime {

class EngineServices;
class CaptureClient;
class ReflectionDumpClient;

struct JsonSettings {
    bool enabled{true};
    std::filesystem::path directory;
    uint32_t flags{};
    bool hot_reload{true};
    std::chrono::milliseconds poll_interval{1000};
    std::filesystem::path ids_file;
};

class SharedRuntime {

    std::shared_ptr<unreal::ReflectionBindings> bindings_;
    std::shared_ptr<unreal::ValueOperations> values_;
    std::shared_ptr<unreal::EngineAllocator> allocator_;
    std::shared_ptr<unreal::ObjectSerialOperation> serial_;
    std::shared_ptr<unreal::FunctionDispatcher> dispatcher_;

public:
    SharedRuntime();
    ~SharedRuntime();
    SharedRuntime(const SharedRuntime&) = delete;
    SharedRuntime& operator=(const SharedRuntime&) = delete;
    SharedRuntime(SharedRuntime&&) = delete;
    SharedRuntime& operator=(SharedRuntime&&) = delete;

    host::Host host;
    void attach_engine(std::shared_ptr<unreal::ReflectionBindings>, std::shared_ptr<unreal::ValueOperations>,
                       std::shared_ptr<unreal::EngineAllocator>,
                       std::shared_ptr<unreal::ObjectSerialOperation>,
                       std::shared_ptr<unreal::FunctionDispatcher>,
                       std::function<void(std::string_view, std::string_view)> log = {});
    EngineServices& engine();

    bool start_json(const JsonSettings& settings);
    bool has_json() const noexcept;
    bool json_queued() const noexcept;

#if defined(INFINIFUSION_DEVELOPMENT)

    void start_capture(const CaptureSettings&, const std::filesystem::path&, std::string backend);
    bool start_native(IF_PluginEntry entry, std::string_view label);
    platform::ModuleLoadStatus load_native(platform::NativeModuleLoader&, const std::filesystem::path&);

    bool start_executable_clients(platform::NativeModuleLoader&, const ClientSettings&, const ClientPaths&);
#endif

    void start_lua_mods(const ClientSettings&, const ClientPaths&);

    void poll_clients(bool manual_reload,
                      std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now());

private:
    void log(uint32_t level, std::string_view message);
    std::unique_ptr<EngineServices> engine_;

    std::unique_ptr<json_mods::Client> json_;
    JsonSettings json_settings_;
    std::chrono::steady_clock::time_point next_json_poll_{};
    bool initial_json_{true}, json_start_attempted_{}, json_start_admitted_{};

#if defined(INFINIFUSION_DEVELOPMENT)
    std::unique_ptr<CaptureClient> capture_;
    std::unique_ptr<ReflectionDumpClient> reflection_;
    std::vector<std::unique_ptr<host::ClientSession>> native_clients_;
    std::vector<std::string> native_names_;
    bool native_names_resolved_{};
    std::size_t next_configured_native_{};
#endif
    bool load_lua(const std::filesystem::path& root, std::string_view folder);
    std::vector<std::unique_ptr<host::LuaClient>> lua_clients_;
    bool lua_started_{};
};

}
