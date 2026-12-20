#include "api_runtime.hpp"
#include "object_access.hpp"
#include "runtime/shared/runtime.hpp"
#include "runtime/shared/engine_services.hpp"
#include "runtime/shared/client_settings.hpp"
#include "runtime/shared/reload_signal.hpp"
#include "runtime/build_profile.hpp"
#include "runtime/log_queue.hpp"
#include "host/api_host.hpp"
#include "platform/switch/game_file_device.hpp"
#include "runtime/switch/engine_bindings.hpp"
#include "runtime/switch/build_descriptor.hpp"
#include "platform/services.hpp"
#include "platform/worker.hpp"
#include "platform/switch/file_log.hpp"
#include "platform/switch/cxx_runtime.hpp"
#include "platform/switch/process_memory.hpp"
#include <atomic>
#include "unreal/tbcr_materializer.hpp"
#include "unreal/object_discovery.hpp"
#include "unreal/object_targets.hpp"
#include "unreal/object_inspection.hpp"
#include "unreal/game_services.hpp"
#include "unreal/object_property_provider.hpp"
#ifdef INFINIFUSION_DEVELOPMENT
#include "platform/switch/native_module.hpp"
#endif

extern "C" {
#include <switch/kernel/svc.h>
}
#include <algorithm>
#include <chrono>
#include <cstring>
#include <memory>
#include <fstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace infinifusion::runtime::switch_runtime {
namespace {
using Header = unreal::TbcrBufferHeader;
using Publication = unreal::TbcrPublication;
uint64_t configured_base, configured_sdk;
std::atomic<bool> hooks_ready{};
std::atomic<bool> unit_cap_ready{};
std::atomic<bool> script_bodies_ready{};
#ifdef INFINIFUSION_DEVELOPMENT
std::atomic<bool> native_loader_observer_ready{};
#endif

LogQueue api_logs;

void write_log(std::string_view text) noexcept {
    constexpr std::string_view prefix = "INFINIFUSION_SWITCH API ";
    char line[2048];
    do {
        const auto count = std::min(text.size(), sizeof(line) - prefix.size() - 1);
        std::memcpy(line, prefix.data(), prefix.size());
        std::memcpy(line + prefix.size(), text.data(), count);
        line[prefix.size() + count] = '\n';
        svcOutputDebugString(line, prefix.size() + count + 1);
        text.remove_prefix(count);
    } while (!text.empty());
}
void log(std::string_view text) noexcept {
    try {
        api_logs.push(std::string(text));
    } catch (...) {
        api_logs.lost();
    }
}
void flush_logs(platform::switch_runtime::FileLog* file = nullptr, bool* failed = nullptr) {
    std::vector<std::string> records;
    api_logs.take(records);
    if (const auto lost = api_logs.take_lost())
        records.push_back("log out of memory; records lost=" + std::to_string(lost));
    for (const auto& record : records) {
        write_log(record);
        if (file && file->is_open() && failed && !*failed) {
            auto result = file->append(record.data(), record.size());
            if (!result)
                result = file->append("\n", 1);
            if (result) {
                *failed = true;
                write_log("SD log write stopped result=" + std::to_string(result));
            }
        }
    }
    if (file && file->is_open() && failed && !*failed) {
        const auto result = file->flush();
        if (result) {
            *failed = true;
            write_log("SD log flush failed result=" + std::to_string(result));
        }
    }
}

std::string heap_text(std::string_view where) {
    const auto report = platform::switch_runtime::heap_report();
    const auto text = [](const platform::switch_runtime::HeapUsage& usage) {
        return std::string(usage.regions_bound ? "regions" : "bootstrap") +
               " bootstrap_used=" + std::to_string(usage.bootstrap_used) +
               " bootstrap_peak=" + std::to_string(usage.bootstrap_peak) +
               " bootstrap=" + std::to_string(usage.bootstrap) + " regions=" + std::to_string(usage.regions) +
               " region_bytes=" + std::to_string(usage.region_bytes) +
               " region_in_use=" + std::to_string(usage.region_bytes - usage.region_free) +
               (usage.growth_error ? " growth_error=" + std::to_string(usage.growth_error) : std::string());
    };
    auto line = "Module heap " + std::string(where) + ": " + text(report.now);
    if (report.failures)
        line += "; failures=" + std::to_string(report.failures) + " last_failed_request=" +
                std::to_string(report.failed_size) + " at_failure " + text(report.failure);
    return line;
}
void log_heap(std::string_view where) noexcept {
    try {
        log(heap_text(where));
    } catch (...) {
        log("Module heap state could not be formatted");
    }
}
[[noreturn]] void fatal(std::string_view why = "TBCR recovery uncertain; consumer withheld") noexcept {
    log("fatal: " + std::string(why));
    svcBreak(BreakReason_Assert, 0, 0);
    for (;;)
        asm volatile("yield" ::: "memory");
}

bool certified_sites(std::span<const game::CodeSite> sites) {
    return std::all_of(sites.begin(), sites.end(), [](const auto& site) {
        const auto* code = reinterpret_cast<const std::uint8_t*>(configured_base + site.rva);
        return std::equal(code, code + site.size, site.original.begin());
    });
}

std::vector<game::CapacitySites> certified_capacities() {
    std::vector<game::CapacitySites> out;
    for (const auto& binding : build::Capacity::bindings) {
        if (certified_sites(binding.sites))
            out.push_back(binding);
        else
            log(std::string(binding.capacity->constant.name) + " code does not match this build; it stays " +
                std::to_string(binding.capacity->constant.original));
    }
    return out;
}

bool replace_code_site(const game::CodeSite& site, std::span<const std::uint8_t> expected,
                       std::span<const std::uint8_t> replacement) {
    const auto patch =
        platform::switch_runtime::replace_code(configured_base + site.rva, expected.data(), replacement.data(), site.size);
    if (!patch.alias_unmapped || (!patch.installed && !patch.restored_on_failure))
        fatal("uncertain game constant code write");
    return patch.installed;
}
struct ApiRuntime : SharedRuntime {
    std::shared_ptr<ObjectAccess> bindings;
    std::shared_ptr<unreal::EngineAllocator> allocator;
    std::shared_ptr<unreal::ObjectSerialOperation> object_serial;
    std::shared_ptr<unreal::ValueOperations> value_operations;
    std::shared_ptr<unreal::FunctionDispatcher> dispatcher;
    explicit ApiRuntime(std::uint64_t base)
        : bindings(std::make_shared<ObjectAccess>(base, script_bodies_ready.load(std::memory_order_acquire))), allocator(make_engine_allocator(base)),
          object_serial(make_object_serial_operation(base)), value_operations(make_value_operations(base)),
          dispatcher(make_function_dispatcher(base)) {
        attach_engine(bindings, value_operations, allocator, object_serial, dispatcher,
                      [this](std::string_view level, std::string_view message) {
                          if (log_enabled(level, settings.debug_logging, message))
                              switch_runtime::log(message);
                      });
    }
    std::unique_ptr<platform::Worker> client_worker;
    platform::switch_runtime::FileLog file_log;
    std::string log_directory;
    bool file_log_failed{};
    ClientSettings settings;
    ClientPaths paths;
    std::filesystem::path reload_file;
    ReloadSignal reload_signal;
    std::chrono::steady_clock::time_point next_control_poll{};
    std::string control_error;
    bool json_admitted{};
    std::atomic<bool> admitted{}, startup_requested{}, startup_complete{};
    std::atomic_flag startup_active = ATOMIC_FLAG_INIT;
#ifdef INFINIFUSION_DEVELOPMENT
    std::unique_ptr<platform::NativeModuleLoader> module_loader;
#endif
    void logs() {
        host.drain_logs([this](std::string_view message) {
            if (log_enabled("API", settings.debug_logging, message))
                switch_runtime::log(message);
        });
        flush_logs(&file_log, &file_log_failed);
    }
};

std::atomic<ApiRuntime*> runtime_state{};
std::atomic_flag runtime_starting = ATOMIC_FLAG_INIT;

void startup_diagnostics(ApiRuntime& runtime, std::string_view message) noexcept {
    write_log(message);
    try {
        if (!runtime.file_log.is_open() && !runtime.log_directory.empty()) {
            const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
            const auto path = runtime.log_directory + "/startup-" + std::to_string(stamp) + ".log";
            const auto result = runtime.file_log.open(path.c_str());
            write_log(result ? "SD startup log unavailable result=" + std::to_string(result)
                             : "SD startup log=" + path);
        }
        log(message);
        runtime.logs();
    } catch (...) {
        write_log("Startup log could not be copied");
    }
}

bool manual_reload(ApiRuntime& runtime) {
    const auto now = std::chrono::steady_clock::now();
    if (now < runtime.next_control_poll)
        return false;
    runtime.next_control_poll = now + std::chrono::milliseconds(runtime.settings.poll_interval_ms);
    try {
        std::error_code error;
        const bool exists = std::filesystem::exists(runtime.reload_file, error);
        if (error)
            throw std::filesystem::filesystem_error("reload.request query", error);
        if (!exists) {
            runtime.control_error.clear();
            return runtime.reload_signal.observe({});
        }
        std::ifstream input(runtime.reload_file, std::ios::binary | std::ios::ate);
        if (!input)
            throw std::runtime_error("reload.request cannot be opened");
        const auto length = input.tellg();

        if (length < 0 || length > 4096)
            throw std::runtime_error("reload.request must contain at most 4096 bytes");
        std::string token(static_cast<std::size_t>(length), '\0');
        input.seekg(0);
        if (!token.empty() && !input.read(token.data(), static_cast<std::streamsize>(token.size())))
            throw std::runtime_error("reload.request changed or became unreadable");
        runtime.control_error.clear();
        const bool changed = runtime.reload_signal.observe(token);
        if (changed)
            log("Manual JSON reload requested by a stable reload.request token");
        return changed;
    } catch (const std::exception& error) {
        if (runtime.control_error != error.what()) {
            runtime.control_error = error.what();
            log(runtime.control_error);
        }
        return false;
    }
}

void client_work(void* context, const std::atomic<bool>& stop_requested) noexcept {
    auto& runtime = *static_cast<ApiRuntime*>(context);
    try {
        if (!runtime.file_log.is_open()) {
            const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
            const auto path = runtime.log_directory + "/runtime-" + std::to_string(stamp) + ".log";
            const auto opened = runtime.file_log.open(path.c_str());
            write_log(opened ? "SD log unavailable result=" + std::to_string(opened) : "SD log=" + path);
        } else
            write_log("SD startup log continues on client worker");
        std::uint64_t regions = 0, in_use = 0;
        auto next_heap_line = std::chrono::steady_clock::now();
        while (!stop_requested.load(std::memory_order_acquire)) {

            const auto heap = platform::switch_runtime::heap_report().now;
            const auto used = heap.region_bytes - heap.region_free;
            if (heap.regions != regions) {
                log_heap(heap.regions > regions ? "grew" : "returned a region");
                regions = heap.regions;
                in_use = used;
            } else if (used != in_use && std::chrono::steady_clock::now() >= next_heap_line) {
                log_heap("now");
                in_use = used;
                next_heap_line = std::chrono::steady_clock::now() + std::chrono::minutes(1);
            }
            runtime.poll_clients(manual_reload(runtime));
            runtime.logs();
            platform::sleep_for(std::chrono::milliseconds(100));
        }
    } catch (const std::exception& error) {
        log_heap("at client worker fault");
        try {
            runtime.host.fault(error.what());
            runtime.logs();
        } catch (...) {
        }
        log("client worker failed; API stopped");
        try {
            runtime.logs();
        } catch (...) {
            write_log("client worker failed; terminal log flush failed");
        }
    } catch (...) {
        try {
            runtime.host.fault("client worker failed");
            runtime.logs();
        } catch (...) {
        }
        log("client worker failed; API stopped");
        try {
            runtime.logs();
        } catch (...) {
            write_log("client worker failed; terminal log flush failed");
        }
    }
}

void complete_client_startup(ApiRuntime& runtime) noexcept {
    runtime.startup_requested.store(true, std::memory_order_release);
    if (runtime.startup_active.test_and_set(std::memory_order_acquire))
        return;
    for (;;) {
        runtime.startup_requested.store(false, std::memory_order_release);
        try {
            if (!runtime.startup_complete.load(std::memory_order_acquire)) {
                bool complete = true;
#ifdef INFINIFUSION_DEVELOPMENT
                if (!runtime.settings.native_plugins.empty()) {
                    const auto outcome =
                        platform::switch_runtime::native_loader_initialization_result(configured_sdk);
                    if (outcome && *outcome)
                        log("SDK native loader initialization failed result=" + std::to_string(*outcome));
                }
                complete =
                    !runtime.settings.api_enabled ||
                    runtime.start_executable_clients(*runtime.module_loader, runtime.settings, runtime.paths);
#else
                runtime.start_lua_mods(runtime.settings, runtime.paths);
#endif
                if (complete) {
#ifdef INFINIFUSION_DEVELOPMENT
                    runtime.start_capture(runtime.settings.capture, runtime.paths.capture_directory,
                                          "switch");
#endif
                    runtime.json_admitted =
                        runtime.start_json({runtime.settings.api_enabled && runtime.settings.overlay_enabled,
                                            runtime.paths.mods_directory, 0, runtime.settings.hot_reload,
                                            std::chrono::milliseconds(runtime.settings.poll_interval_ms),
                                            runtime.paths.ids_file});
                    log(runtime.json_admitted ? "JSON initial catalog queued at startup boundary"
                                              : "JSON initial catalog rejected or pending; client logs "
                                                "identify the catalog failure");
                    log_heap("after JSON catalog read");
                    runtime.startup_complete.store(true, std::memory_order_release);
                    runtime.engine().admit_clients();
                    log_heap("after initial definitions");
                    platform::PlatformError error;
                    runtime.client_worker = platform::Worker::start(client_work, &runtime, {}, error);
                    if (runtime.client_worker) {
                        runtime.admitted.store(true, std::memory_order_release);
                        log("Configured clients admitted at filesystem/native startup boundary");
                    } else {
                        runtime.host.fault("client worker start failed: " + error.message);
                        startup_diagnostics(runtime, "client startup failed: " + error.message);
                    }
                } else
                    startup_diagnostics(runtime, "Native client startup pending actual SDK loader readiness");
            }
        } catch (const std::exception& error) {
            runtime.startup_complete.store(true, std::memory_order_release);
            try {
                runtime.host.fault(error.what());
            } catch (...) {
            }
            log_heap("at startup fault");
            startup_diagnostics(runtime, error.what());
        } catch (...) {
            runtime.startup_complete.store(true, std::memory_order_release);
            try {
                runtime.host.fault("client startup failed");
            } catch (...) {
            }
            startup_diagnostics(runtime, "client startup failed; API stopped");
        }
        runtime.startup_active.clear(std::memory_order_release);
        if (!runtime.startup_requested.load(std::memory_order_acquire) ||
            runtime.startup_active.test_and_set(std::memory_order_acquire))
            break;
    }
}

}

void configure_api_runtime(uint64_t main_base, uint64_t sdk_base) noexcept {
    configured_base = main_base;
    configured_sdk = sdk_base;
}
void set_api_hooks_ready(bool ready) noexcept {
    hooks_ready.store(ready, std::memory_order_release);
}
void set_unit_cap_ready(bool installed) noexcept {
    unit_cap_ready.store(installed, std::memory_order_release);
}
void set_script_bodies_ready(bool installed) noexcept {
    script_bodies_ready.store(installed, std::memory_order_release);
}
#ifdef INFINIFUSION_DEVELOPMENT
void set_native_loader_observer_ready(bool installed) noexcept {
    native_loader_observer_ready.store(installed, std::memory_order_release);
}
void native_loader_initialized(uint64_t sdk_base, uint32_t result) noexcept {
    if (sdk_base != configured_sdk)
        return;
    auto* runtime = runtime_state.load(std::memory_order_acquire);
    if (!runtime)
        return;
    (void)result;
    complete_client_startup(*runtime);
}
#endif

void admit_mounted_catalog(const char* mounted_name) noexcept {
    if (runtime_state.load(std::memory_order_acquire) || !configured_base || !mounted_name)
        return;
    if (runtime_starting.test_and_set(std::memory_order_acquire))
        return;
    struct ReleaseStartup {
        ~ReleaseStartup() { runtime_starting.clear(std::memory_order_release); }
    } release_startup;
    if (runtime_state.load(std::memory_order_acquire))
        return;
    if (!hooks_ready.load(std::memory_order_acquire)) {
        write_log("catalog startup unavailable: required native lifecycle hooks are not attached");
        return;
    }
    try {
        if (!platform::switch_runtime::register_game_device(mounted_name)) {
            write_log("catalog unavailable: game file device registration failed");
            return;
        }
        auto owned = std::make_unique<ApiRuntime>(configured_base);
        const auto directory = std::filesystem::path(std::string(mounted_name) + ":/infinifusion");
        IF_BackendInfo backend{sizeof(IF_BackendInfo), 3};
        std::memcpy(backend.platform, "switch", 7);
        const std::string main_identity =
            std::string("loaded GNU build ID ") + std::string(build::MainImage::build_id_prefix);
        const std::string sdk_identity =
            std::string("loaded GNU build ID ") + std::string(build::SdkImage::build_id);
        std::memcpy(backend.main_image, main_identity.data(),
                    std::min(main_identity.size(), sizeof(backend.main_image) - 1));
        std::memcpy(backend.sdk_image, sdk_identity.data(),
                    std::min(sdk_identity.size(), sizeof(backend.sdk_image) - 1));
        backend.object_registry_rva = build::Objects::kObjectArrayOffset;
        owned->host.set_backend_info(backend);
        owned->log_directory = (directory / "logs").string();
        owned->reload_file = directory / "reload.request";
        ClientSettings defaults;
        defaults.api_enabled = true;
        defaults.overlay_enabled = true;
        defaults.hot_reload = true;
        defaults.mods_directory = "mods";
        defaults.plugins_directory = "plugins";
        defaults.lua_mods = {"*"};
        defaults.poll_interval_ms = 1000;
        defaults.callback_budget_us = 1500;
        auto settings = read_client_settings(directory / "infinifusion.ini", defaults);
        if (!settings) {
            startup_diagnostics(*owned, "Client configuration rejected: " + settings.error().message);
            return;
        }
        owned->settings = std::move(settings.value());
#ifndef INFINIFUSION_DEVELOPMENT
        owned->settings.api_enabled = true;
#endif
#ifdef INFINIFUSION_DEVELOPMENT
        if (!owned->settings.api_enabled && !owned->settings.capture.enabled) {
            write_log("API and capture disabled by configuration");
            return;
        }
#endif
        owned->paths = resolve_client_paths(owned->settings, directory);
#ifdef INFINIFUSION_DEVELOPMENT
        if (owned->settings.api_enabled && !owned->settings.native_plugins.empty() &&
            !native_loader_observer_ready.load(std::memory_order_acquire)) {
            startup_diagnostics(
                *owned,
                "Configured native clients rejected: required SDK initialization observer is unavailable");
            return;
        }
        owned->module_loader = platform::switch_runtime::make_native_module_loader(configured_sdk);
#endif
        if (unit_cap_ready.load(std::memory_order_acquire))
            owned->engine().enable_unit_caps(certified_sites(build::UnitCap::big_cap)
                                                 ? std::span<const game::CodeSite>{build::UnitCap::big_cap}
                                                 : std::span<const game::CodeSite>{},
                                             replace_code_site);
        else
            log("Unit stat finalization hook unavailable; smtvv.unit_cap is not offered");
        owned->engine().enable_capacities(certified_capacities(), replace_code_site);
        log("Product profile=" + std::string(profile_name) +
            "; engine target=SMTVV Switch 1.0.3; startup hook certificates attached");
        log_heap("at startup");
        auto* runtime = owned.release();
        runtime_state.store(runtime, std::memory_order_release);
        complete_client_startup(*runtime);
    } catch (const std::exception& error) {
        write_log(error.what());
    } catch (...) {
        write_log("initial catalog bootstrap failed");
    }
}

void execute_api_tick() noexcept {
    auto* runtime = runtime_state.load(std::memory_order_acquire);
    if (!runtime || !runtime->admitted.load(std::memory_order_acquire))
        return;
    try {
        const auto started = std::chrono::steady_clock::now();
        runtime->engine().tick(started + std::chrono::microseconds(runtime->settings.callback_budget_us),
                               started);
    } catch (const std::exception& error) {
        static bool heap_logged;
        if (!std::exchange(heap_logged, true))
            log_heap("at Tick fault");
        try {
            runtime->host.fault(error.what());
        } catch (...) {
        }
        log("Tick executor failed; API stopped");
    } catch (...) {
        try {
            runtime->host.fault("Switch Tick executor failed");
        } catch (...) {
        }
        log("Tick executor failed; API stopped");
    }
}

void before_object_postload(void* object) noexcept {
    auto* runtime = runtime_state.load(std::memory_order_acquire);
    if (!runtime || !runtime->admitted.load(std::memory_order_acquire))
        return;
    try {
        if (runtime->engine().before_postload(object) == unreal::TbcrPublication::RecoveryUncertain)
            fatal();
    } catch (const std::exception& error) {
        try {
            runtime->host.fault(error.what());
        } catch (...) {
        }
        log("asset publication callback faulted; API stopped");
    } catch (...) {
        try {
            runtime->host.fault("asset publication callback failed");
        } catch (...) {
        }
        log("asset publication callback faulted; API stopped");
    }
}
void after_object_postload(void* object) noexcept {
    auto* runtime = runtime_state.load(std::memory_order_acquire);
    if (!runtime)
        return;
    try {
        runtime->engine().object_loaded(object);
    } catch (...) {
        try {
            runtime->host.fault("object load reconciliation failed");
        } catch (...) {
        }
    }
}
void before_component_copy(void* actor, void* source) noexcept {
    auto* runtime = runtime_state.load(std::memory_order_acquire);
    if (!runtime)
        return;
    try {
        runtime->engine().before_component_copy(actor, source);
    } catch (...) {
        try {
            runtime->host.fault("component source reconciliation failed");
        } catch (...) {
        }
    }
}
std::optional<game::UnitCapProvider::Caps> unit_caps(bool big_cap, std::span<const std::int32_t> skills,
                                                     game::Facts& facts) noexcept {
    auto* runtime = runtime_state.load(std::memory_order_acquire);
    if (!runtime)
        return std::nullopt;
    try {
        return runtime->engine().party_caps(big_cap, skills, facts);
    } catch (...) {
        try {
            runtime->host.fault("unit cap rules failed");
        } catch (...) {
        }
    }
    return std::nullopt;
}
void before_tbcr_parser(void* asset) noexcept {
    auto* runtime = runtime_state.load(std::memory_order_acquire);
    if (!runtime)
        return;
    try {
        if (runtime->engine().before_tbcr_parser(asset) == unreal::TbcrPublication::RecoveryUncertain)
            fatal();
    } catch (...) {
        try {
            runtime->host.fault("consumer source reconciliation failed");
        } catch (...) {
        }
    }
}
}
