#include "api_runtime.hpp"
#include "object_access.hpp"
#include "runtime/shared/runtime.hpp"
#include "runtime/shared/engine_services.hpp"
#include "runtime/shared/client_settings.hpp"
#include "runtime/shared/reload_signal.hpp"
#include "runtime/build_profile.hpp"
#include "infinifusion_version.hpp"
#include "runtime/log_file.hpp"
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
#include "platform/switch/native_module.hpp"
#include "unreal/tbcr_materializer.hpp"

extern "C" {
#include <switch/kernel/svc.h>
}
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <memory>
#include <fstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

extern "C" {
__attribute__((visibility("hidden"))) extern const std::uint8_t infinifusion_switch_passive_number_code[];
__attribute__((visibility("hidden"))) extern const std::uint8_t infinifusion_switch_passive_number_code_end[];
}

namespace infinifusion::runtime::switch_runtime {
namespace {
uint64_t configured_base, configured_sdk;
std::atomic<bool> hooks_ready{};
std::atomic<bool> unit_cap_ready{};
std::atomic<bool> hits_ready{};
std::atomic<bool> saves_ready{};
std::atomic<bool> script_bodies_ready{};
std::atomic<bool> native_loader_observer_ready{};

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

std::string log_record(std::string_view level, std::string_view text) {
    static const auto first = std::chrono::steady_clock::now();
    char time[32]{};
    std::snprintf(time, sizeof(time), "[%.3f] [",
                  std::chrono::duration<double>(std::chrono::steady_clock::now() - first).count());
    return std::string(time).append(level).append("] ").append(text);
}
void log(std::string_view level, std::string_view text) noexcept {
    try {
        api_logs.push(log_record(level, text));
    } catch (...) {
        api_logs.lost();
    }
}
void flush_logs(platform::switch_runtime::FileLog* file = nullptr, bool* failed = nullptr) {
    std::vector<std::string> records;
    api_logs.take(records);
    if (const auto lost = api_logs.take_lost())
        records.push_back(
            log_record("ERROR", "Runtime log out of memory; records lost=" + std::to_string(lost)));
    const bool to_file = file && file->is_open() && failed;

    constexpr std::size_t block_size = 64 * 1024;
    std::string block;
    const auto write_block = [&] {
        if (to_file && !*failed && !block.empty())
            if (const auto result = file->append(block.data(), block.size())) {
                *failed = true;
                write_log("SD log write stopped result=" + std::to_string(result));
            }
        block.clear();
    };
    for (const auto& record : records) {
        write_log(record);
        if (!to_file || *failed)
            continue;
        block.append(record).push_back('\n');
        if (block.size() >= block_size)
            write_block();
    }
    write_block();
    if (to_file && !*failed && !records.empty())
        if (const auto result = file->flush()) {
            *failed = true;
            write_log("SD log flush failed result=" + std::to_string(result));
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
               " region_in_use=" + std::to_string(usage.region_bytes - usage.region_free);
    };
    auto line = "Module heap " + std::string(where) + ": " + text(report.now) +
                "; game_used=" + std::to_string(report.game_used) +
                " game_limit=" + std::to_string(report.game_limit) +
                " game_left=" + std::to_string(report.game_left) +
                " game_unused=" + std::to_string(report.game_unused);
    if (report.failures)
        line += "; failures=" + std::to_string(report.failures) + " last_failed_request=" +
                std::to_string(report.failed_size) + " at_failure " + text(report.failure);
    return line;
}
void log_heap(std::string_view where) noexcept {
    try {
        log("INFO", heap_text(where));
    } catch (...) {
        log("WARN", "Module heap state could not be formatted");
    }
}
[[noreturn]] void fatal(std::string_view why = "TBCR recovery uncertain; consumer withheld") noexcept {
    log("ERROR", "fatal: " + std::string(why));
    svcBreak(BreakReason_Assert, 0, 0);
    for (;;)
        asm volatile("yield" ::: "memory");
}

bool replace_code_site(const game::CodeSite& site, std::span<const std::uint8_t> expected,
                       std::span<const std::uint8_t> replacement) {
    const auto patch =
        platform::switch_runtime::replace_code(configured_base + site.rva, expected.data(), replacement.data(), site.size);
    if (!patch.alias_unmapped || (!patch.installed && !patch.restored_on_failure))
        fatal("uncertain game constant code write");
    return patch.installed;
}

bool hook_passive_numbers() {
    const auto at = reinterpret_cast<std::uint64_t>(infinifusion_switch_passive_number_code);
    const auto room = reinterpret_cast<std::uint64_t>(infinifusion_switch_passive_number_code_end) - at;
    if (!certified(configured_base, build::passive_skill_sites))
        return false;
    const auto range =
        game::code_sites::second_range(build::passive_skill_sites, game::mod_passives, configured_base, at);
    if (!range || range->code.size() != room) {
        log("WARN", "Passive skill numbers: " + (range ? "no room for their code" : range.error().message));
        return false;
    }
    static constexpr std::uint8_t empty[4096]{};
    for (std::size_t done = 0; done < room;) {
        const auto size = std::min<std::size_t>(room - done, sizeof(empty) - (at + done) % sizeof(empty));
        const auto patch = platform::switch_runtime::replace_code(at + done, empty, range->code.data() + done,
                                                                  static_cast<unsigned>(size));
        if (!patch.alias_unmapped)
            fatal("uncertain write of the passive skill numbers' code");
        if (!patch.installed)
            return false;
        done += size;
    }
    const auto result = game::code_sites::apply(range->edits, replace_code_site);
    if (!result.changed)
        log("ERROR", "Passive skill numbers: " + result.message);
    return result.changed;
}
struct ApiRuntime : SharedRuntime {
    explicit ApiRuntime(std::uint64_t base) {
        attach_engine(
            std::make_shared<ObjectAccess>(base, script_bodies_ready.load(std::memory_order_acquire)),
            make_value_operations(base), make_engine_allocator(base), make_object_operations(base),
            make_function_dispatcher(base), [this](std::string_view level, std::string_view message) {
                if (log_enabled(level, settings.debug_logging))
                    switch_runtime::log(level, message);
            });
    }
    platform::switch_runtime::FileLog file_log;
    std::filesystem::path directory;
    bool file_log_failed{};
    ClientSettings settings;
    ClientPaths paths;
    std::filesystem::path reload_file;
    ReloadSignal reload_signal;
    std::chrono::steady_clock::time_point next_control_poll{};
    std::string control_error;
    bool mods_started{};
    std::atomic<bool> admitted{}, startup_requested{}, startup_complete{};
    std::atomic_flag startup_active = ATOMIC_FLAG_INIT;
    std::unique_ptr<platform::NativeModuleLoader> module_loader;
    void open_log() {
        if (file_log.is_open())
            return;
        const auto path = next_log(directory).string();
        const auto result = file_log.open(path.c_str());
        write_log(result ? "SD log unavailable result=" + std::to_string(result) : "SD log=" + path);
    }
    void logs() {
        host.drain_logs([this](std::string_view message) { switch_runtime::log("API", message); });
        flush_logs(&file_log, &file_log_failed);
    }
};

std::atomic<ApiRuntime*> runtime_state{};
std::atomic_flag runtime_starting = ATOMIC_FLAG_INIT;

void startup_diagnostics(ApiRuntime& runtime, std::string_view level, std::string_view message) noexcept {
    write_log(message);
    try {
        runtime.open_log();
        log(level, message);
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
            log("INFO", "Manual JSON reload requested by a stable reload.request token");
        return changed;
    } catch (const std::exception& error) {
        if (runtime.control_error != error.what()) {
            runtime.control_error = error.what();
            log("ERROR", runtime.control_error);
        }
        return false;
    }
}

void client_work(void* context) noexcept {
    auto& runtime = *static_cast<ApiRuntime*>(context);
    runtime.guarded("the client worker", [&] {
        runtime.open_log();
        std::uint64_t regions = 0, in_use = 0, highest = 0;
        auto next_heap_line = std::chrono::steady_clock::now();
        for (;;) {

            const auto report = platform::switch_runtime::heap_report();
            const auto& heap = report.now;
            const auto used = heap.region_bytes - heap.region_free;
            if (const auto game = report.game_used - report.game_unused; game >= highest + 16 * 1024 * 1024) {
                log_heap("the most so far");
                highest = game;
            }
            if (heap.regions != regions) {
                log_heap(heap.regions > regions ? "grew" : "returned a region");
                regions = heap.regions;
                in_use = used;
            } else if (used != in_use && std::chrono::steady_clock::now() >= next_heap_line) {
                log_heap("now");
                next_heap_line = std::chrono::steady_clock::now() + std::chrono::minutes(1);
            }
            runtime.poll_clients(manual_reload(runtime));
            runtime.logs();
            platform::sleep_for(std::chrono::milliseconds(100));
        }
    });
    log_heap("at the fault");
    try {
        runtime.logs();
    } catch (...) {
        write_log("client worker failed; its last log lines are lost");
    }
}

void complete_client_startup(ApiRuntime& runtime) noexcept {
    runtime.startup_requested.store(true, std::memory_order_release);
    if (runtime.startup_active.test_and_set(std::memory_order_acquire))
        return;
    for (;;) {
        runtime.startup_requested.store(false, std::memory_order_release);
        const bool worked = runtime.guarded("start-up", [&] {
            if (!runtime.startup_complete.load(std::memory_order_acquire)) {
                if (!runtime.settings.native_plugins.empty()) {
                    const auto outcome =
                        platform::switch_runtime::native_loader_initialization_result(configured_sdk);
                    if (outcome && *outcome)
                        log("ERROR",
                            "SDK native loader initialization failed result=" + std::to_string(*outcome));
                }
                const bool complete =
                    !runtime.settings.api_enabled ||
                    runtime.start_executable_clients(*runtime.module_loader, runtime.settings, runtime.paths);
                if (complete) {
#ifdef INFINIFUSION_DEVELOPMENT
                    runtime.start_capture(runtime.settings.capture, runtime.paths.capture_directory,
                                          "switch");
#endif
                    runtime.mods_started =
                        runtime.start_mods({runtime.settings.api_enabled && runtime.settings.mods_enabled,
                                            runtime.paths.mods_directory, runtime.settings.hot_reload,
                                            std::chrono::milliseconds(runtime.settings.poll_interval_ms),
                                            runtime.paths.ids_file, runtime.paths.settings_file});
                    if (runtime.mods_started)
                        log("INFO", "Mods started at the startup boundary");
                    else
                        log("ERROR", "The mods folder could not be read; the mod logs say why");
                    log_heap("after the mods started");
                    runtime.startup_complete.store(true, std::memory_order_release);
                    runtime.engine().admit_clients();
                    log_heap("after initial definitions");
                    if (const auto error = platform::start_worker(client_work, &runtime)) {
                        const auto why = "no thread for the mods, result=" + std::to_string(error);
                        runtime.host.fault(why);
                        startup_diagnostics(runtime, "ERROR", why);
                    } else {
                        runtime.admitted.store(true, std::memory_order_release);
                        log("INFO", "Configured clients admitted at filesystem/native startup boundary");
                    }
                } else
                    startup_diagnostics(runtime, "INFO",
                                        "Native client startup pending actual SDK loader readiness");
            }
        });
        if (!worked) {
            runtime.startup_complete.store(true, std::memory_order_release);
            log_heap("at the fault");
            startup_diagnostics(runtime, "ERROR", "client startup failed; API stopped");
        }
        runtime.startup_active.clear(std::memory_order_release);
        if (!runtime.startup_requested.load(std::memory_order_acquire) ||
            runtime.startup_active.test_and_set(std::memory_order_acquire))
            break;
    }
}

template <class Work> void with_api(const char* where, Work&& work) noexcept {
    auto* runtime = runtime_state.load(std::memory_order_acquire);
    if (runtime && !runtime->stopped() && !runtime->guarded(where, [&] { work(*runtime); }))
        log_heap("at the fault");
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
void set_hits_ready(bool installed) noexcept {
    hits_ready.store(installed, std::memory_order_release);
}
void set_saves_ready(bool installed) noexcept {
    saves_ready.store(installed, std::memory_order_release);
}
void set_script_bodies_ready(bool installed) noexcept {
    script_bodies_ready.store(installed, std::memory_order_release);
}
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

void start_mounted_runtime(const char* mounted_name) noexcept {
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
        write_log("runtime startup unavailable: required native lifecycle hooks are not attached");
        return;
    }
    try {
        if (!platform::switch_runtime::register_game_device(mounted_name)) {
            write_log("runtime unavailable: game file device registration failed");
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
        backend.object_registry_rva = build::Objects::registry_rva;
        owned->host.set_backend_info(backend);
        owned->directory = directory;
        owned->reload_file = directory / "reload.request";
        ClientSettings defaults;
        defaults.mods_directory = "mods";
        defaults.plugins_directory = "plugins";
        auto settings = read_client_settings(directory / "infinifusion.ini", defaults);
        if (!settings) {
            startup_diagnostics(*owned, "ERROR",
                                "Client configuration rejected: " + settings.error().message);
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
        if (!native_loader_observer_ready.load(std::memory_order_acquire)) {

            owned->settings.native_plugins.clear();
            log("WARN", "Native plugins are not loaded: the SDK initialization observer is unavailable");
        }
        owned->module_loader = platform::switch_runtime::make_native_module_loader(configured_sdk);
        if (unit_cap_ready.load(std::memory_order_acquire))
            owned->engine().enable_unit_caps(certified(configured_base, build::UnitCap::big_cap)
                                                 ? std::span<const game::CodeSite>{build::UnitCap::big_cap}
                                                 : std::span<const game::CodeSite>{},
                                             replace_code_site);
        else
            log("WARN", "Unit stat finalization hook unavailable; smtvv.unit_cap is not offered");
        if (hits_ready.load(std::memory_order_acquire))
            owned->engine().enable_hits();
        else
            log("WARN", "Hit functions unavailable; smtvv.battle.hit is not offered");
        if (saves_ready.load(std::memory_order_acquire))
            owned->engine().enable_saves(build::Saves::layout);
        else
            log("WARN", "Save functions unavailable; infinifusion.save is not offered");
        owned->engine().enable_capacities(configured_base, build::Capacity::bindings, replace_code_site);
        if (hook_passive_numbers())
            owned->engine().enable_passive_numbers();
        else
            log("WARN",
                "The places that tell passive skills by their number are not as expected; mods can add none");
        log("INFO", "Infinifusion " INFINIFUSION_VERSION "; product profile=" + std::string(profile_name) +
                        "; engine target=SMTVV Switch 1.0.3; startup hook certificates attached");
        log_heap("at startup");
        auto* runtime = owned.release();
        runtime_state.store(runtime, std::memory_order_release);
        complete_client_startup(*runtime);
    } catch (const std::exception& error) {
        write_log(error.what());
    } catch (...) {
        write_log("runtime startup failed");
    }
}

void execute_api_tick(float seconds) noexcept {
    with_api("a frame", [seconds](ApiRuntime& runtime) {
        if (!runtime.admitted.load(std::memory_order_acquire))
            return;
        const auto started = std::chrono::steady_clock::now();
        runtime.engine().tick(started + std::chrono::microseconds(runtime.settings.callback_budget_us),
                              started, seconds);
    });
}
void before_object_postload(void* object) noexcept {
    with_api("an asset that loads", [&](ApiRuntime& runtime) {
        if (runtime.admitted.load(std::memory_order_acquire) &&
            runtime.engine().before_postload(object) == unreal::TbcrPublication::RecoveryUncertain)
            fatal();
    });
}
void after_object_postload(void* object) noexcept {
    with_api("an object that loaded", [&](ApiRuntime& runtime) { runtime.engine().object_loaded(object); });
}
void before_component_copy(void* actor, void* source) noexcept {
    with_api("a component's template",
             [&](ApiRuntime& runtime) { runtime.engine().before_component_copy(actor, source); });
}
std::optional<game::UnitCapProvider::Caps> unit_caps(bool big_cap, std::span<const std::int32_t> skills,
                                                     game::Facts& facts) noexcept {
    std::optional<game::UnitCapProvider::Caps> caps;
    with_api("a unit's HP and MP cap",
             [&](ApiRuntime& runtime) { caps = runtime.engine().party_caps(big_cap, skills, facts); });
    return caps;
}
std::optional<std::uint8_t> hit_lands(void* hit, bool forecast, game::Battle::HitCheck original) noexcept {
    std::optional<std::uint8_t> answer;
    with_api("whether a hit lands",
             [&](ApiRuntime& runtime) { answer = runtime.engine().hit_check(hit, forecast, original); });
    return answer;
}
std::optional<std::int32_t> hp_of_hit(void* hit, bool damage, float critical, float scale, std::uint8_t kind,
                                      bool reflected, game::Battle::HitHp hp,
                                      game::Battle::HitMp mp) noexcept {
    std::optional<std::int32_t> answer;
    with_api("the HP of a hit", [&](ApiRuntime& runtime) {
        answer = runtime.engine().hit_hp(hit, damage, critical, scale, kind, reflected, hp, mp);
    });
    return answer;
}
std::optional<std::int32_t> mp_of_hit(void* hit, bool damage, float critical, float scale, std::uint8_t kind,
                                      game::Battle::HitMp original) noexcept {
    std::optional<std::int32_t> answer;
    with_api("the MP of a hit", [&](ApiRuntime& runtime) {
        answer = runtime.engine().hit_mp(hit, damage, critical, scale, kind, original);
    });
    return answer;
}
std::optional<std::int32_t> two_make(std::int32_t demon, std::int32_t other,
                                     game::DemonPairs::Unite original) noexcept {
    std::optional<std::int32_t> answer;
    with_api("what two demons make",
             [&](ApiRuntime& runtime) { answer = runtime.engine().unite(demon, other, original); });
    return answer;
}
void after_save_body(void* body, void* archive) noexcept {
    with_api("what mods keep in a save",
             [&](ApiRuntime& runtime) { runtime.engine().save_file(body, archive); });
}
void after_save_state(void* body, bool saving) noexcept {
    with_api("a game that is saved or loaded",
             [&](ApiRuntime& runtime) { runtime.engine().save_state(body, saving); });
}
void before_tbcr_parser(void* asset) noexcept {
    with_api("a table before the game reads it", [&](ApiRuntime& runtime) {
        if (runtime.engine().before_tbcr_parser(asset) == unreal::TbcrPublication::RecoveryUncertain)
            fatal();
    });
}
}
