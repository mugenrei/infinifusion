#include "runtime/runtime.hpp"

#include "bootstrap/startup.hpp"
#include "infinifusion_version.hpp"
#include "platform/windows/native_module.hpp"
#include "platform/worker.hpp"
#include "runtime/build_profile.hpp"
#include "runtime/shared/client_settings.hpp"
#include "runtime/windows/api_runtime.hpp"
#include "runtime/windows/entry_hook.hpp"
#include "runtime/windows/game_hooks.hpp"
#include "runtime/windows/log.hpp"

#include <Windows.h>

#include <TlHelp32.h>

#include <algorithm>
#include <charconv>
#include <chrono>
#include <cstring>
#include <filesystem>
#include <limits>
#include <memory>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>

namespace infinifusion {
namespace {
using namespace runtime::windows;
namespace build = runtime::windows::build;
using std::chrono::milliseconds;

std::string hex(std::uintptr_t value) {
    std::ostringstream text;
    text << "0x" << std::hex << std::uppercase << value;
    return text.str();
}

std::filesystem::path module_path(HMODULE module) {
    std::wstring path(32768, L'\0');
    path.resize(GetModuleFileNameW(module, path.data(), static_cast<DWORD>(path.size())));
    return path;
}

DWORD find_game_thread(DWORD loader_thread) {
    const HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snapshot == INVALID_HANDLE_VALUE)
        return loader_thread;
    DWORD oldest = loader_thread;
    auto earliest = std::numeric_limits<ULONGLONG>::max();
    THREADENTRY32 entry{.dwSize = sizeof(entry)};
    for (auto more = Thread32First(snapshot, &entry); more; more = Thread32Next(snapshot, &entry)) {
        if (entry.th32OwnerProcessID != GetCurrentProcessId() || entry.th32ThreadID == GetCurrentThreadId())
            continue;
        const HANDLE thread = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, entry.th32ThreadID);
        if (!thread)
            continue;
        FILETIME created{}, exited{}, kernel{}, user{};
        if (GetThreadTimes(thread, &created, &exited, &kernel, &user)) {
            const auto time = ULARGE_INTEGER{{created.dwLowDateTime, created.dwHighDateTime}}.QuadPart;
            if (time < earliest) {
                earliest = time;
                oldest = entry.th32ThreadID;
            }
        }
        CloseHandle(thread);
    }
    CloseHandle(snapshot);
    return oldest;
}

bool supported_build(const std::uint8_t* image) {
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(image);
    const auto* headers = reinterpret_cast<const IMAGE_NT_HEADERS64*>(image + dos->e_lfanew);
    const auto timestamp = headers->FileHeader.TimeDateStamp;
    const auto size = headers->OptionalHeader.SizeOfImage;
    if (timestamp == build::Image::timestamp && size == build::Image::image_size)
        return true;
    log_line("ERROR", "This is not the game build Infinifusion supports (timestamp " +
                          hex(build::Image::timestamp) + ", size " + hex(build::Image::image_size) +
                          "; this one has " + hex(timestamp) + ", " + hex(size) + "); nothing is loaded.");
    return false;
}

IF_BackendInfo backend_info() {
    IF_BackendInfo backend{sizeof(IF_BackendInfo), 1};
    std::memcpy(backend.platform, "windows", 8);
    const auto identity =
        "PE timestamp=" + hex(build::Image::timestamp) + " size=" + hex(build::Image::image_size);
    std::memcpy(backend.main_image, identity.data(),
                std::min(identity.size(), sizeof(backend.main_image) - 1));
    backend.timestamp = build::Image::timestamp;
    backend.image_size = build::Image::image_size;
    backend.object_registry_rva = build::Objects::registry_rva;
    backend.name_operation_rva = build::Objects::append_string_rva;
    return backend;
}

bool wait_for_objects(ObjectAccess& objects) {
    for (const auto deadline = GetTickCount64() + 60'000; GetTickCount64() < deadline; Sleep(250)) {
        const auto registry = objects.registry();
        if (registry && registry->header.num_elements > 0 && !objects.name({}).empty()) {
            log_line("INFO", "The engine is ready with " + std::to_string(registry->header.num_elements) +
                                 " objects.");
            return true;
        }
    }
    log_line("ERROR", "The engine's objects and names were not ready after a minute.");
    return false;
}

std::optional<int> key_code(const std::string& name) {
    constexpr std::pair<const char*, int> named[]{{"Insert", VK_INSERT}, {"Home", VK_HOME},
                                                  {"End", VK_END},       {"PageUp", VK_PRIOR},
                                                  {"PageDown", VK_NEXT}, {"Pause", VK_PAUSE}};
    for (const auto& [text, code] : named)
        if (!_stricmp(name.c_str(), text))
            return code;
    const bool function_key = name.starts_with('F') || name.starts_with('f');
    const auto* const end = name.data() + name.size();
    int number{};
    const auto parsed = std::from_chars(name.data() + function_key, end, number);
    if (parsed.ec != std::errc{} || parsed.ptr != end || number < 1 || number > (function_key ? 24 : 255))
        return std::nullopt;
    return function_key ? VK_F1 + number - 1 : number;
}

class ReloadKey {
    int code_;
    bool down_{}, pressed_{};

public:
    explicit ReloadKey(const std::string& name) : code_(key_code(name).value_or(VK_F6)) {
        if (!name.empty() && !key_code(name))
            log_line("WARN", "ReloadKey=" + name + " is not a key; F6 reloads the mods.");
    }
    void sample() {
        DWORD foreground{};
        GetWindowThreadProcessId(GetForegroundWindow(), &foreground);
        const bool down = foreground == GetCurrentProcessId() && (GetAsyncKeyState(code_) & 0x8000);
        pressed_ |= down && !down_;
        down_ = down;
    }
    bool take() { return std::exchange(pressed_, false); }
};

void log_metrics(ApiRuntime& api) {
    IF_Metrics metrics{};
    metrics.size = sizeof(metrics);
    if (api.host.api().metrics(&metrics) != IF_OK)
        return;
    const auto times = api.host.drain_timing();
    std::ostringstream record;
    record << "callbacks=" << metrics.callback_count << " samples=" << times.count
           << " p50_us=" << times.p50_us << " p95_us=" << times.p95_us << " p99_us=" << times.p99_us
           << " max_us=" << times.max_us << " prefix_max_us=" << times.prefix_max_us
           << " reconcile_max_us=" << times.reconcile_max_us << " bind_max_us=" << times.bind_max_us
           << " prepare_max_us=" << times.prepare_max_us << " status_max_us=" << times.status_max_us
           << " admission_max_us=" << times.admission_max_us << " dispatch_max_us=" << times.dispatch_max_us
           << api.engine().take_tick_phases() << " overruns=" << metrics.deadline_overruns
           << " queue=" << metrics.queue_depth << " active=" << metrics.active_operations
           << " journal=" << metrics.journal_bytes << " provider_calls=" << metrics.provider_calls
           << " sample_drops=" << times.dropped << " log_drops=" << metrics.dropped_logs
           << " faulted=" << metrics.faulted;
    log_line("API-PERF", record.str());
}

[[noreturn]] void serve_clients(ApiRuntime& api, const std::string& reload_key) {
    ReloadKey key(reload_key);
    auto next_metrics = std::chrono::steady_clock::now();
    for (;;) {
        api.poll_clients(key.take());
        api.host.drain_logs([](std::string_view message) { log_line("API", message); });
        if (const auto now = std::chrono::steady_clock::now(); debug_logging() && now >= next_metrics) {
            log_metrics(api);
            next_metrics = now + std::chrono::seconds(1);
        }

        for (int slice = 0; slice < 10; ++slice) {
            Sleep(10);
            key.sample();
        }
    }
}

void run_impl(HMODULE self_module, DWORD loader_thread, StartupAdmission* admission) {
    const auto folder = module_path(self_module).parent_path();
    if (_wcsicmp(module_path(nullptr).filename().c_str(), L"SMT5V-Win64-Shipping.exe") != 0) {
        OutputDebugStringW(
            L"Infinifusion: host executable is not SMT5V-Win64-Shipping.exe; runtime disabled.\n");
        return;
    }

    runtime::ClientSettings defaults;
    defaults.mods_directory = L"../../Content/Paks/~mods/Infinifusion";
    defaults.plugins_directory = L"infinifusion_plugins";
    const auto read = runtime::read_client_settings(folder / L"infinifusion.ini", defaults);
    start_log(folder, read && read->debug_logging);
    log_line("INFO", "Infinifusion " INFINIFUSION_VERSION " (" + std::string(runtime::profile_name) +
                         "), plugin API " + hex(IF_API_VERSION) + ", process " +
                         std::to_string(GetCurrentProcessId()) + (debug_logging() ? ", detailed log" : ""));
    if (!read) {
        log_line("ERROR", "infinifusion.ini cannot be used, so nothing is loaded: " + read.error().message);
        return;
    }
    const auto& settings = read.value();
    const auto paths = runtime::resolve_client_paths(settings, folder);
#ifdef INFINIFUSION_DEVELOPMENT
    const bool clients_enabled = settings.api_enabled;
    if (!clients_enabled && !settings.capture.enabled) {
        log_line("INFO", "[API] Enabled and [Capture] Enabled are both off; nothing is loaded.");
        return;
    }
#else
    constexpr bool clients_enabled = true;
#endif
    if (!admission)
        log_line("WARN", "Loaded after the game started: an asset it already read keeps what it had.");

    auto* const image = reinterpret_cast<std::uint8_t*>(GetModuleHandleW(nullptr));
    if (!supported_build(image))
        return;
    if (admission && admission->cancelled()) {
        log_line("ERROR", "The game did not wait for start-up; no hook is installed and nothing is loaded.");
        return;
    }
    EntryHooks hooks(image);
    const bool script_bodies = hook_script_bodies(hooks);
    if (!script_bodies)
        log_line("WARN", "Blueprint function body hook unavailable; unreal.function.on is not offered");
    auto owned = std::make_unique<ApiRuntime>(image, find_game_thread(loader_thread), script_bodies);
    owned->callback_budget = std::chrono::microseconds(settings.callback_budget_us);
    owned->host.set_backend_info(backend_info());
    if (!hook_postload(hooks) || !hook_tick(hooks)) {
        log_line("ERROR", "Infinifusion cannot run without this hook; nothing is loaded.");
        return;
    }
    auto& api = *owned.release();
    g_api.store(&api, std::memory_order_release);
    if (!hook_component_copy(hooks))
        log_line("WARN",
                 "A component created from a changed Blueprint may miss the change until it is made again");
    if (!hook_unite_parser(hooks))
        log_line("WARN", "A fusion table the game reads again may be read without the mods' changes");
    offer_rules(hooks, api);

    if (clients_enabled && !api.start_executable_clients(*api.module_loader, settings, paths))
        log_line("WARN", "Native plugins wait for the module loader.");
    const bool mods_started =
        api.start_mods({clients_enabled && settings.mods_enabled, paths.mods_directory, settings.hot_reload,
                        milliseconds(settings.poll_interval_ms), paths.ids_file, paths.settings_file});
    if (admission && admission->cancelled()) {
        api.host.fault("Startup admission timed out; early asset publication unavailable");
        log_line("ERROR", "Start-up took too long and the game went on without it; the API is stopped.");
        return;
    }
    api.engine().admit_clients();
    api.admitted.store(true, std::memory_order_release);
    const auto registry = api.objects->registry();
    log_line(
        mods_started ? "INFO" : "WARN",
        std::string(mods_started ? "Mods started" : "The mods folder could not be read; a later scan may") +
            "; object_count=" + std::to_string(registry ? registry->header.num_elements : -1));

    if (admission)
        admission->complete();
    if (!wait_for_objects(*api.objects)) {
        api.host.fault("UE object readiness timed out");
        return;
    }
#ifdef INFINIFUSION_DEVELOPMENT
    api.start_capture(settings.capture, paths.capture_directory, "windows");
#endif
    serve_clients(api, settings.reload_key);
}

void stop_worker(const char* why) noexcept {
    if (auto* api = g_api.load(std::memory_order_acquire))
        api->stop("the client worker", why);
    try {
        log_line("FATAL", "Infinifusion stopped: " + std::string(why));
    } catch (...) {
    }
}
}

void run(HMODULE self_module, DWORD bootstrap_thread_id, StartupAdmission* admission) noexcept {
    struct Completion {
        StartupAdmission* admission;
        ~Completion() {
            if (admission)
                admission->complete();
        }
    } completion{admission};
    try {
        run_impl(self_module, bootstrap_thread_id, admission);
    } catch (const std::exception& exception) {
        stop_worker(exception.what());
    } catch (...) {
        stop_worker("native fault");
    }
}
}
