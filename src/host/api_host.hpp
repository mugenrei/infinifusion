#pragma once

#include "core/engine.hpp"
#include "core/tbcr_patch.hpp"
#include "core/table_patch.hpp"
#include "formats/id_spaces.hpp"
#include "infinifusion/api.h"
#include "host/game_services.hpp"
#include "host/capture_service.hpp"
#include <functional>
#include <chrono>
#include <memory>
#include <optional>
#include <span>
#include <string>

namespace infinifusion::host {

struct TimingWindow {
    uint64_t count{}, dropped{}, p50_us{}, p95_us{}, p99_us{}, max_us{};
    uint64_t prefix_max_us{}, reconcile_max_us{}, status_max_us{};
    uint64_t bind_max_us{}, prepare_max_us{};
    uint64_t admission_max_us{}, dispatch_max_us{};
};

struct PublicationSupport {
    bool tbcr_update{}, tbcr_append{}, table{}, message{};
};

class CallbackFrame {
public:
    virtual ~CallbackFrame() = default;
    virtual core::Result<core::Value> get(std::string_view name) const = 0;

    virtual core::Result<core::Value> check(std::string_view name, const core::Value& value,
                                            const core::Value* earlier) const = 0;
    virtual core::Error set(std::string_view name, const core::Value& value) = 0;
};

class Host {
public:
    Host();
    ~Host();
    Host(const Host&) = delete;
    Host& operator=(const Host&) = delete;
    core::Error add_provider(std::shared_ptr<core::Provider> provider);
    void set_game_services(std::shared_ptr<GameServices> services);
    void set_capture_service(std::shared_ptr<CaptureService>);
    void set_publication_support(PublicationSupport support);
    void set_backend_info(const IF_BackendInfo&);

    void executor_tick(
        std::chrono::steady_clock::time_point deadline = (std::chrono::steady_clock::time_point::max)(),
        std::chrono::steady_clock::time_point started = std::chrono::steady_clock::now());

    bool executor_definitions();

    bool executor_object_definitions(std::string_view target, bool refresh = true);

    std::vector<std::string> object_targets();

    std::optional<std::vector<std::string>> changed_object_targets(uint64_t& generation);

    std::optional<std::vector<std::string>> changed_definition_packages(uint64_t& generation);

    void log(std::string_view source, uint32_t level, std::string_view message);
    void drain_logs(const std::function<void(std::string_view)>& sink);
    TimingWindow drain_timing();
    void set_runtime_ready(bool ready);

    bool notify_target(std::string_view provider, std::string_view target);
    void fault(std::string message);

    void set_service(std::string id, bool available);

    void add_callback_point(std::string point, bool targeted);

    void dispatch(std::string_view point, std::string_view target, CallbackFrame* frame);

    void dispatch_named(std::string_view point, std::span<const std::string> targets, CallbackFrame* frame);

    std::vector<std::string> callback_targets(std::string_view point);
    std::uint64_t callback_generation() const noexcept;

    void tell_watchers(std::string_view target, uint32_t level, std::string_view message);
    IF_Api api() const;

    std::vector<core::TbcrPatchProvider::Definition> tbcr_definitions(std::string_view asset = {});
    std::vector<core::TablePatchProvider::Definition> table_definitions(std::string_view asset = {});
    std::vector<core::TablePatchProvider::Definition> message_definitions(std::string_view asset = {});

    void set_id_ledger(formats::ids::Ledger ledger);
    std::optional<formats::ids::Ledger> changed_id_ledger();
    void table_observed(std::string_view asset, const IF_TableState& state);
    void tbcr_observed(std::string_view asset, const IF_TbcrState& state);

    void published(std::string_view service, std::string_view asset, std::span<const core::Refusal> refused,
                   std::string_view failure = {});
    struct Impl;
    Impl& impl();

private:
    std::unique_ptr<Impl> impl_;
};

}
