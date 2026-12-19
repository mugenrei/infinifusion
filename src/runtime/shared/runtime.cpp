#include "runtime/shared/runtime.hpp"
#include "runtime/shared/engine_services.hpp"
#ifdef INFINIFUSION_DEVELOPMENT
#include "runtime/shared/capture_client.hpp"
#include "runtime/shared/reflection_dump_client.hpp"
#endif
#include "infinifusion/sdk.hpp"
#include <algorithm>
#include <string>
#include <stdexcept>
#include <utility>

namespace infinifusion::runtime {
namespace {
constexpr uint32_t log_info = 1;
constexpr uint32_t log_error = 2;

std::vector<std::string> configured_or_all(const std::vector<std::string>& configured,
                                           const std::filesystem::path& directory,
                                           std::string_view module_extension) {
    if (configured.size() != 1 || configured.front() != "*")
        return configured;
    std::vector<std::string> names;
    std::error_code error;
    for (std::filesystem::directory_iterator entry(directory, error), end; !error && entry != end;
         entry.increment(error)) {
        const bool wanted = module_extension.empty()
                                ? entry->is_directory(error) &&
                                      std::filesystem::is_regular_file(entry->path() / "main.lua", error)
                                : entry->is_regular_file(error) &&
                                      entry->path().extension() == std::filesystem::path(module_extension);
        if (!wanted)
            continue;
        const auto name = entry->path().filename().u8string();
        names.emplace_back(reinterpret_cast<const char*>(name.data()), name.size());
    }
    std::sort(names.begin(), names.end());
    return names;
}

#if defined(INFINIFUSION_DEVELOPMENT)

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
#endif
}

SharedRuntime::SharedRuntime() = default;
SharedRuntime::~SharedRuntime() = default;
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

bool SharedRuntime::start_json(const JsonSettings& settings) {
    if (json_start_attempted_)
        return json_start_admitted_;
    json_start_attempted_ = true;
    json_settings_ = settings;
    if (!settings.enabled)
        return json_start_admitted_ = true;

    json_ = std::make_unique<json_mods::Client>(host.api(), settings.directory, settings.flags, settings.ids_file);
    if (!json_->start()) {
        log(log_error, "JSON client could not register its controller owner");
        json_.reset();
        return false;
    }

    json_->poll(false, true);
    json_->poll(false, true);
    initial_json_ = !json_->has_active() && !json_->has_rejection();
    next_json_poll_ = std::chrono::steady_clock::now();
    json_start_admitted_ = json_->has_submission() || json_->has_active();
    return json_start_admitted_;
}

bool SharedRuntime::has_json() const noexcept {
    return static_cast<bool>(json_);
}

bool SharedRuntime::json_queued() const noexcept {
    return json_ && json_->has_submission();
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
platform::ModuleLoadStatus SharedRuntime::load_native(platform::NativeModuleLoader& loader,
                                                      const std::filesystem::path& file) {
    const auto readiness = loader.readiness();
    if (readiness.state == platform::ModuleReadinessState::Waiting)
        return platform::ModuleLoadStatus::NotReady;
    if (readiness.state == platform::ModuleReadinessState::Rejected) {
        log(log_error, "Native module " + file.filename().string() + ": " + std::string(readiness.message));
        return platform::ModuleLoadStatus::Rejected;
    }
    const auto loaded = loader.load(file);
    if (loaded.status == platform::ModuleLoadStatus::NotReady)
        return loaded.status;
    const auto label = file.filename().string();
    if (loaded.status != platform::ModuleLoadStatus::Loaded || !loaded.entry) {
        log(log_error, "Native module " + label + ": " + loaded.message);
        return loaded.status;
    }
    return start_native(loaded.entry, label) ? platform::ModuleLoadStatus::Loaded
                                             : platform::ModuleLoadStatus::Failed;
}
bool SharedRuntime::start_executable_clients(platform::NativeModuleLoader& loader,
                                             const ClientSettings& settings, const ClientPaths& paths) {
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

    start_lua_mods(settings, paths);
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

#endif
void SharedRuntime::start_lua_mods(const ClientSettings& settings, const ClientPaths& paths) {
    if (lua_started_)
        return;
    lua_started_ = true;
    for (const auto& name : configured_or_all(settings.lua_mods, paths.lua_directory, {}))
        load_lua(paths.lua_directory, name);
}
bool SharedRuntime::load_lua(const std::filesystem::path& root, std::string_view folder_view) {
    const std::string folder(folder_view);
    auto client = std::make_unique<host::LuaClient>(host.api());
    const bool loaded = client->load(root, folder);
    const auto error = client->error();
    std::string mod_id = client->metadata().id;
    lua_clients_.push_back(std::move(client));
    if (!loaded) {
        log(log_error, "Lua mod load failed: " + folder + ": " + error);
        return false;
    }
    log(log_info, "Lua mod initialized through public API: " + mod_id);
    return true;
}

void SharedRuntime::poll_clients(bool manual_reload, std::chrono::steady_clock::time_point now) {
#if defined(INFINIFUSION_DEVELOPMENT)
    if (capture_)
        capture_->poll(now);
    if (reflection_)
        reflection_->poll(now);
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
#endif
    for (auto& client : lua_clients_) {
        const auto previous = client->session().state();
        client->poll();
        const auto current = client->session().state();
        if (current != previous && (current == host::ClientSession::State::Faulted ||
                                    previous == host::ClientSession::State::Active)) {
            const auto detail = client->error();
            log(log_error, "Lua mod lifecycle changed for " + client->metadata().id +
                               (detail.empty() ? "" : ": " + detail));
        }
    }

    if (!json_ || (!manual_reload && now < next_json_poll_))
        return;

    json_->poll(manual_reload, json_settings_.hot_reload || initial_json_ || manual_reload);
    initial_json_ = !json_->has_active() && !json_->has_rejection();
    next_json_poll_ = now + json_settings_.poll_interval;
}

}
