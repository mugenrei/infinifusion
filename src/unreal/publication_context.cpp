#include "unreal/publication_context.hpp"
#include "infinifusion/sdk.hpp"
#include "formats/text_languages.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <utility>

namespace infinifusion::unreal {

PublicationContext::PublicationContext(host::Host& host, ManagedValueBridge::Log log)
    : host_(host), log_(std::move(log)) {}
void PublicationContext::admit() noexcept {
    admitted_.store(true, std::memory_order_release);
}
bool PublicationContext::ready() const noexcept {
    return admitted_.load(std::memory_order_acquire);
}
void PublicationContext::execute_frontier() {
    if (!ready())
        throw std::runtime_error("asset callback preceded initial client admission");
    if (!host_.executor_definitions())
        throw std::runtime_error("the runtime has faulted; the asset stays as it was loaded");
}
std::vector<core::TbcrPatchProvider::Definition>
PublicationContext::tbcr_definitions(std::string_view asset) {
    execute_frontier();
    return host_.tbcr_definitions(asset);
}
std::vector<core::TablePatchProvider::Definition>
PublicationContext::table_definitions(std::string_view asset) {
    execute_frontier();
    return host_.table_definitions(asset);
}
std::vector<core::TablePatchProvider::Definition>
PublicationContext::message_definitions(std::string_view asset) {
    execute_frontier();
    return host_.message_definitions(asset);
}
void PublicationContext::log(std::string_view level, std::string_view message) const noexcept {
    if (log_)
        try {
            log_(level, message);
        } catch (...) {
        }
}
std::optional<std::string> PublicationContext::field_text(std::string_view asset, std::string_view row,
                                                          std::string_view field, const std::string& text) {
    if (!formats::languages::is_envelope(text))
        return text;
    const auto language = language_ ? language_() : std::string{};
    auto choice = formats::languages::choose(text, language);
    const auto where = "TEXT asset=" + std::string(asset) + " row=" + std::string(row) + " field=" + std::string(field);
    if (choice.text)
        log("DEBUG", where + " language=" + language + " uses " + choice.used);
    else if (const auto line = where + (language.empty() ? ": the game's language could not be read"
                                                         : ": no text for language " + language) +
                               " and no default; the game's text is kept";
             logged_.insert(line).second)
        log("WARN", line);
    return std::move(choice.text);
}
void PublicationContext::report(std::string_view service, std::string_view asset, uint32_t error,
                                std::string_view message, std::span<const core::Refusal> refused) {
    for (const auto& refusal : refused)
        log("ERROR", std::string(service) + " asset=" + std::string(asset) + " " + refusal.text);
    host_.published(service, asset, refused, error ? message : std::string_view{});
}
void PublicationContext::table_observed(std::string_view service, std::string_view asset,
                                        IF_TableState outcome, std::string_view message,
                                        std::span<const core::Refusal> refused) {
    outcome.size = sizeof(outcome);
    const auto count = std::min(message.size(), sizeof(outcome.message) - 1);
    std::memcpy(outcome.message, message.data(), count);
    outcome.message[count] = '\0';
    host_.table_observed(asset, outcome);
    log(outcome.error ? "WARN" : "INFO",
        "TABLE asset=" + std::string(asset) + " application=" + std::to_string(outcome.application) +
            " state=" + std::string(sdk::publication_state_name(outcome.state)) + " error=" + std::string(sdk::error_name(outcome.error)) +
            " updated=" + std::to_string(outcome.updated_rows) + " added=" +
            std::to_string(outcome.added_rows) + " removed=" + std::to_string(outcome.removed_rows) +
            " fields=" + std::to_string(outcome.imported_fields) + " " + std::string(message));
    if (outcome.state != IF_TABLE_WAITING)
        report(service, asset, outcome.error, message, refused);
}
void PublicationContext::tbcr_observed(std::string_view asset, IF_TbcrState outcome, std::string_view message,
                                       std::span<const core::Refusal> refused) {
    outcome.size = sizeof(outcome);
    const auto count = std::min(message.size(), sizeof(outcome.message) - 1);
    std::memcpy(outcome.message, message.data(), count);
    outcome.message[count] = '\0';
    host_.tbcr_observed(asset, outcome);
    log(outcome.error ? "WARN" : "INFO",
        "TBCR asset=" + std::string(asset) + " application=" + std::to_string(outcome.application) +
            " state=" + std::string(sdk::publication_state_name(outcome.state)) + " error=" + std::string(sdk::error_name(outcome.error)) + " " +
            std::string(message));
    report("smtvv.tbcr", asset, outcome.error, message, refused);
}
}
