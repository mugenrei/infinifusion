#include "runtime/shared/runtime.hpp"
#include "runtime/shared/engine_services.hpp"
#ifdef INFINIFUSION_DEVELOPMENT
#include "runtime/shared/capture_client.hpp"
#include "runtime/shared/reflection_dump_client.hpp"
#endif
#include "formats/id_spaces.hpp"
#include "infinifusion/sdk.hpp"
#include "platform/filesystem.hpp"
#include <algorithm>
#include <fstream>
#include <iterator>
#include <string>
#include <stdexcept>
#include <utility>

namespace infinifusion::runtime {
namespace {
constexpr uint32_t log_info = 1;
constexpr uint32_t log_error = 2;

using platform::path_text;

std::vector<std::string> configured_or_all(const std::vector<std::string>& configured,
                                           const std::filesystem::path& directory,
                                           std::string_view module_extension) {
    if (configured.size() != 1 || configured.front() != "*")
        return configured;
    std::vector<std::string> names;
    std::error_code error;
    for (std::filesystem::directory_iterator entry(directory, error), end; !error && entry != end;
         entry.increment(error)) {
        if (!entry->is_regular_file(error) ||
            !platform::has_module_extension(entry->path(), module_extension))
            continue;
        const auto name = entry->path().filename().u8string();
        names.emplace_back(reinterpret_cast<const char*>(name.data()), name.size());
    }
    std::sort(names.begin(), names.end());
    return names;
}

uint32_t guarded_plugin_entry(IF_PluginEntry entry, const IF_Api* api, IF_Plugin* plugin) noexcept {
    try {
        return entry(api, plugin);
    } catch (...) {
        return IF_INTERNAL;
    }
}

uint32_t guarded_plugin_initialize(const IF_Plugin& plugin, const IF_Api* api, IF_Owner owner) noexcept {
    try {
        return plugin.initialize(api, owner);
    } catch (...) {
        return IF_INTERNAL;
    }
}

bool guarded_plugin_poll(const IF_Plugin& plugin, const IF_Api* api, IF_Owner owner) noexcept {
    try {
        plugin.poll(api, owner);
        return true;
    } catch (...) {
        return false;
    }
}
}

SharedRuntime::SharedRuntime() = default;
SharedRuntime::~SharedRuntime() = default;
void SharedRuntime::stop(const char* where, const char* why) noexcept {
    stopped_.store(true, std::memory_order_relaxed);
    try {
        host.fault(std::string(where) + ": " + why + "; the API changes nothing more");
    } catch (...) {
    }
}
void SharedRuntime::attach_engine(std::shared_ptr<unreal::ReflectionBindings> bindings,
                                  std::shared_ptr<unreal::ValueOperations> values,
                                  std::shared_ptr<unreal::EngineAllocator> allocator,
                                  std::shared_ptr<unreal::ObjectSerialOperation> serial,
                                  std::shared_ptr<unreal::FunctionDispatcher> dispatch,
                                  std::function<void(std::string_view, std::string_view)> log) {
    if (engine_)
        throw std::logic_error("engine services already attached");
    if (!bindings || !values || !allocator || !serial || !dispatch)
        throw std::invalid_argument("complete engine backends are required");
    bindings_ = std::move(bindings);
    values_ = std::move(values);
    allocator_ = std::move(allocator);
    serial_ = std::move(serial);
    dispatcher_ = std::move(dispatch);
    engine_ = std::make_unique<EngineServices>(host, *bindings_, *values_, *allocator_, *serial_,
                                               *dispatcher_, std::move(log));
}
EngineServices& SharedRuntime::engine() {
    if (!engine_)
        throw std::logic_error("engine services are not attached");
    return *engine_;
}

void SharedRuntime::log(uint32_t level, std::string_view message) {
    host.log("runtime", level, message);
}

void SharedRuntime::load_ids(const std::filesystem::path& file) {
    if (file.empty() || !ids_file_.empty())
        return;
    ids_file_ = file;
    auto written = file;
    written += ".new";
    std::error_code error;
    auto source = file;
    if (!std::filesystem::exists(source, error)) {
        if (!std::filesystem::exists(written, error)) {
            log(log_info, "$id: " + path_text(file) + " does not exist yet; it is created when a mod creates a new "
                                                     "entry with $id");
            return;
        }
        source = written;
    }
    try {
        std::ifstream input(source, std::ios::binary);
        if (!input)
            throw std::runtime_error("cannot open the file");
        const std::string text((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
        auto ledger = formats::ids::read_ledger(text);
        log(log_info, "$id: " + std::to_string(ledger.entries.size()) + " assignments read from " + path_text(source));
        host.set_id_ledger(std::move(ledger));
    } catch (const std::exception& e) {
        auto aside = file;
        aside += ".corrupt";
        for (int n = 2; std::filesystem::exists(aside, error); ++n) {
            aside = file;
            aside += ".corrupt-" + std::to_string(n);
        }
        std::filesystem::rename(source, aside, error);
        log(log_error, "$id: " + path_text(source) + " cannot be read (" + e.what() + "); " +
                           (error ? "it could not be moved aside (" + error.message() + ")"
                                  : "it was moved to " + path_text(aside)) +
                           ". A new record starts; mods that use $id may get different numbers");
    }
}
void SharedRuntime::save_ids() {
    if (auto changed = host.changed_id_ledger()) {
        unsaved_ids_ = std::move(changed);
        next_ids_save_ = {};
    }
    const auto& file = ids_file_;
    if (!unsaved_ids_ || file.empty() || std::chrono::steady_clock::now() < next_ids_save_)
        return;
    auto written = file;
    written += ".new";
    try {
        {
            std::ofstream output(written, std::ios::binary | std::ios::trunc);
            const auto text = formats::ids::write_ledger(*unsaved_ids_);
            output.write(text.data(), static_cast<std::streamsize>(text.size()));
            output.flush();
            if (!output)
                throw std::runtime_error("cannot write " + path_text(written));
        }
        std::error_code error;
        std::filesystem::rename(written, file, error);
        if (error) {
            std::filesystem::remove(file);
            std::filesystem::rename(written, file);
        }
        unsaved_ids_.reset();
    } catch (const std::exception& e) {
        next_ids_save_ = std::chrono::steady_clock::now() + std::chrono::seconds(30);
        log(log_error, "$id: cannot save the assignments to " + path_text(file) + ": " + e.what() +
                           "; trying again in 30 seconds");
    }
}

void SharedRuntime::hide_absent_quests() {
    const auto numbers = host.absent_ids("mission_id");
    if (numbers.empty())
        return;
    std::vector<sdk::Definition> definitions;
    std::string names;
    for (const auto number : numbers) {
        definitions.push_back(
            {"smtvv.tbcr", sdk::object({{"asset", "mission"},
                                        {"table", "missions"},
                                        {"entry", number},
                                        {"set", sdk::object({{"major_type", 2},
                                                             {"conditions.1.type", "E_MISSION_COND_COUNT"},
                                                             {"conditions.1.count", 1}})}})});
        names += (names.empty() ? "" : ", ") + std::to_string(number);
    }
    const auto api = host.api();
    const IF_OwnerInfo info{sizeof(info), INT32_MIN, sdk::text("infinifusion.quests"),
                            sdk::text("Quests of mods that are gone"), sdk::text("infinifusion")};
    IF_Owner owner{};
    IF_Request request{};
    if (api.register_owner(&info, &owner) != IF_OK ||
        sdk::define(&api, owner, "quests", definitions, &request) != IF_OK)
        log(log_error, "quests of mods that are not here could not be hidden from the quest log: " + names);
    else
        log(log_info, "hidden from the quest log, as their mods are not here: " + names);
    if (request)
        api.release(owner, request);
}

bool SharedRuntime::start_mods(const ModSettings& settings) {
    if (mods_start_attempted_)
        return mods_started_;
    mods_start_attempted_ = true;
    mod_settings_ = settings;
    mods_started_ = true;
    load_ids(settings.ids_file);
    if (settings.enabled) {
        mods_ = std::make_unique<host::Mods>(
            host.api(), settings.directory,
            [this](std::string_view source, uint32_t level, std::string_view message) {
                host.log(source, level, message);
            });
        mods_started_ = mods_->start();
    }
    hide_absent_quests();
    save_ids();
    next_mod_scan_ = std::chrono::steady_clock::now() + settings.poll_interval;
    return mods_started_;
}

bool SharedRuntime::has_mods() const noexcept {
    return static_cast<bool>(mods_);
}

#if defined(INFINIFUSION_DEVELOPMENT)
void SharedRuntime::start_capture(const CaptureSettings& settings, const std::filesystem::path& output,
                                  std::string backend) {
    if (settings.reflection_dump && !reflection_)
        try {
            reflection_ = std::make_unique<ReflectionDumpClient>(
                host.api(), std::chrono::milliseconds(settings.initial_delay_ms), output, backend);
        } catch (const std::exception& error) {
            log(log_error, "Reflection dump startup rejected: " + std::string(error.what()));
        }
    if (!settings.enabled || capture_)
        return;
    try {
        capture_ = std::make_unique<CaptureClient>(host.api(), settings, output, std::move(backend));
    } catch (const std::exception& error) {
        log(log_error, "Capture startup rejected: " + std::string(error.what()));
    }
}
#endif

platform::ModuleLoadStatus SharedRuntime::load_native(platform::NativeModuleLoader& loader,
                                                      const std::filesystem::path& file) {
    const auto readiness = loader.readiness();
    if (readiness.state == platform::ModuleReadinessState::Waiting)
        return platform::ModuleLoadStatus::NotReady;
    if (readiness.state == platform::ModuleReadinessState::Rejected) {
        log(log_error, "Native module " + path_text(file.filename()) + ": " + std::string(readiness.message));
        return platform::ModuleLoadStatus::Rejected;
    }
    const auto loaded = loader.load(file);
    if (loaded.status == platform::ModuleLoadStatus::NotReady)
        return loaded.status;
    const auto label = path_text(file.filename());
    if (loaded.status != platform::ModuleLoadStatus::Loaded || !loaded.entry) {
        log(log_error, "Native module " + label + ": " + loaded.message);
        return loaded.status;
    }
    return start_native(loaded.entry, label) ? platform::ModuleLoadStatus::Loaded
                                             : platform::ModuleLoadStatus::Failed;
}
bool SharedRuntime::start_executable_clients(platform::NativeModuleLoader& loader,
                                             const ClientSettings& settings, const ClientPaths& paths) {
    load_ids(paths.ids_file);
    if (!native_names_resolved_) {
        native_names_ =
            configured_or_all(settings.native_plugins, paths.plugins_directory, loader.module_extension());
        native_names_resolved_ = true;
    }
    while (next_configured_native_ < native_names_.size()) {
        const auto& name = native_names_[next_configured_native_];
        const std::filesystem::path filename(
            std::u8string_view(reinterpret_cast<const char8_t*>(name.data()), name.size()));
        if (filename.empty() || filename.has_parent_path() || filename == "." || filename == "..") {
            log(log_error, "Native module configuration requires a basename: " + name);
            ++next_configured_native_;
            continue;
        }
        if (load_native(loader, paths.plugins_directory / filename) == platform::ModuleLoadStatus::NotReady)
            return false;
        ++next_configured_native_;
    }
    return true;
}
bool SharedRuntime::start_native(IF_PluginEntry entry, std::string_view label) {
    const std::string name = label.empty() ? "<native plugin>" : std::string(label);
    if (!entry) {
        log(log_error, "Native plugin entry is null: " + name);
        return false;
    }

    const auto api = host.api();
    IF_Plugin plugin{};
    plugin.size = sizeof(plugin);
    const auto entry_result = guarded_plugin_entry(entry, &api, &plugin);
    if (entry_result != IF_OK || plugin.size != sizeof(plugin) ||
        !IF_API_HOST_ACCEPTS(plugin.required_api_version) || !plugin.initialize) {
        log(log_error,
            "Native plugin descriptor invalid: " + name + " (entry=" + std::to_string(entry_result) + ")");
        return false;
    }

    auto client = std::make_unique<host::ClientSession>(api);
    const auto result = client->start(
        plugin.owner,
        [plugin](const IF_Api& client_api, IF_Owner owner) {
            return guarded_plugin_initialize(plugin, &client_api, owner);
        },
        [plugin](const IF_Api& client_api, IF_Owner owner) {
            return !plugin.poll || guarded_plugin_poll(plugin, &client_api, owner);
        });

    const auto error = client->error();
    native_clients_.push_back(std::move(client));
    if (result != IF_OK) {
        log(log_error, "Native plugin initialization/registration failed: " + name +
                           (error.empty() ? "" : ": " + error));
        return false;
    }
    log(log_info, "Native plugin initialized through public API: " + name);
    return true;
}

void SharedRuntime::poll_clients(bool manual_reload, std::chrono::steady_clock::time_point now) {
#if defined(INFINIFUSION_DEVELOPMENT)
    if (capture_)
        capture_->poll(now);
    if (reflection_)
        reflection_->poll(now);
#endif
    for (auto& client : native_clients_) {
        const auto previous = client->state();
        client->poll();
        const auto current = client->state();
        if (current != previous && (current == host::ClientSession::State::Faulted ||
                                    previous == host::ClientSession::State::Active)) {
            const auto detail = client->error();
            log(log_error, "Native plugin lifecycle changed for owner " + std::to_string(client->owner()) +
                               (detail.empty() ? "" : ": " + detail));
        }
    }
    if (mods_) {

        const bool scan = mod_settings_.hot_reload && now >= next_mod_scan_;
        if (scan)
            next_mod_scan_ = now + mod_settings_.poll_interval;
        mods_->poll(manual_reload, scan);
    }
    save_ids();
}

}
