#pragma once

#include "host/api_host.hpp"
#include "host/mods.hpp"
#include "runtime/shared/client_settings.hpp"
#include <atomic>
#include <chrono>
#include <exception>
#include <filesystem>
#include <functional>
#include <memory>
#include <string_view>
#include <vector>

namespace infinifusion::unreal {
class ReflectionBindings;
class ValueOperations;
class EngineAllocator;
class ObjectOperations;
class FunctionDispatcher;
}

#include "platform/native_module.hpp"
#include "host/client_session.hpp"

namespace infinifusion::runtime {

class EngineServices;
class CaptureClient;
class ReflectionDumpClient;

struct ModSettings {
    bool enabled{true};
    std::filesystem::path directory;
    bool hot_reload{true};
    std::chrono::milliseconds poll_interval{1000};
    std::filesystem::path ids_file;
    std::filesystem::path settings_file;
};

class SharedRuntime {

    std::shared_ptr<unreal::ReflectionBindings> bindings_;
    std::shared_ptr<unreal::ValueOperations> values_;
    std::shared_ptr<unreal::EngineAllocator> allocator_;
    std::shared_ptr<unreal::ObjectOperations> serial_;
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
                       std::shared_ptr<unreal::EngineAllocator>, std::shared_ptr<unreal::ObjectOperations>,
                       std::shared_ptr<unreal::FunctionDispatcher>,
                       std::function<void(std::string_view, std::string_view)> log = {});
    EngineServices& engine();

    template <class Work> bool guarded(const char* where, Work&& work) noexcept {
        try {
            work();
            return true;
        } catch (const std::exception& error) {
            stop(where, error.what());
        } catch (...) {
            stop(where, "native fault");
        }
        return false;
    }
    void stop(const char* where, const char* why) noexcept;

    bool stopped() const noexcept { return stopped_.load(std::memory_order_relaxed); }

    bool start_mods(const ModSettings& settings);
    bool has_mods() const noexcept;

#if defined(INFINIFUSION_DEVELOPMENT)
    void start_capture(const CaptureSettings&, const std::filesystem::path&, std::string backend);
#endif

    bool start_native(IF_PluginEntry entry, std::string_view label);
    platform::ModuleLoadStatus load_native(platform::NativeModuleLoader&, const std::filesystem::path&);

    bool start_executable_clients(platform::NativeModuleLoader&, const ClientSettings&, const ClientPaths&);

    void poll_clients(bool manual_reload,
                      std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now());

private:
    std::atomic<bool> stopped_{};
    void log(uint32_t level, std::string_view message);
    std::unique_ptr<EngineServices> engine_;

    void load_ids(const std::filesystem::path& file);
    void save_ids();

    void load_settings(const std::filesystem::path& file);
    void read_settings(bool at_once);
    void save_settings();
    void hide_absent_quests();

    bool define_own(std::string_view id, std::string_view name, const std::vector<sdk::Definition>&);
    std::filesystem::path ids_file_;
    std::optional<formats::ids::Ledger> unsaved_ids_;
    std::chrono::steady_clock::time_point next_ids_save_{};
    std::filesystem::path settings_file_;
    std::string settings_read_;
    std::optional<std::string> settings_next_;
    std::optional<std::string> unsaved_settings_;
    std::chrono::steady_clock::time_point next_settings_save_{};
    bool settings_refused_{}, settings_error_{}, reload_settings_{};
    std::unique_ptr<host::Mods> mods_;
    ModSettings mod_settings_;
    std::chrono::steady_clock::time_point next_mod_scan_{};
    bool mods_start_attempted_{}, mods_started_{};

#if defined(INFINIFUSION_DEVELOPMENT)
    std::unique_ptr<CaptureClient> capture_;
    std::unique_ptr<ReflectionDumpClient> reflection_;
#endif
    std::vector<std::unique_ptr<host::ClientSession>> native_clients_;
    std::vector<std::string> native_names_;
    bool native_names_resolved_{};
    std::size_t next_configured_native_{};
};

}
