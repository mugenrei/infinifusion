#pragma once
#include "host/api_host.hpp"
#include "unreal/managed_value_bridge.hpp"
#include <atomic>
#include <functional>
#include <optional>
#include <set>

namespace infinifusion::unreal {

class PublicationContext {
public:
    explicit PublicationContext(host::Host&, ManagedValueBridge::Log log = {});
    void admit() noexcept;
    bool ready() const noexcept;

    std::vector<core::TbcrPatchProvider::Definition> tbcr_definitions(std::string_view asset);
    std::vector<core::TablePatchProvider::Definition> table_definitions(std::string_view asset);
    std::vector<core::TablePatchProvider::Definition> message_definitions(std::string_view asset);

    void table_observed(std::string_view service, std::string_view asset, IF_TableState,
                        std::string_view message, std::span<const core::Refusal> refused = {});
    void tbcr_observed(std::string_view asset, IF_TbcrState, std::string_view message,
                       std::span<const core::Refusal> refused = {});
    void log(std::string_view level, std::string_view message) const noexcept;

    void set_language_source(std::function<std::string()> source) { language_ = std::move(source); }

    std::optional<std::string> field_text(std::string_view asset, std::string_view row, std::string_view field,
                                          const std::string& text);

private:
    void report(std::string_view service, std::string_view asset, uint32_t error, std::string_view message,
                std::span<const core::Refusal> refused);
    void execute_frontier();
    host::Host& host_;
    ManagedValueBridge::Log log_;
    std::atomic<bool> admitted_{};
    std::function<std::string()> language_;
    std::set<std::string> logged_;
};

}
