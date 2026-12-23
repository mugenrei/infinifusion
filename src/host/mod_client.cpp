#include "host/mod_client.hpp"
#include "infinifusion/sdk.hpp"
#include "platform/filesystem.hpp"
#include <fstream>
#include <iterator>
#include <limits>

namespace infinifusion::host {
namespace {

std::string named(const IF_Status& status, const std::vector<json_mods::Definition>& definitions) {
    return status.definition && status.definition <= definitions.size()
               ? definitions[status.definition - 1].source + ": "
               : std::string{};
}
}

ModClient::ModClient(IF_Api api, Log log) : api_(api), log_(std::move(log)), session_(api) {}
ModClient::~ModClient() {
    release(pending_);
    release(active_);
}

void ModClient::log(uint32_t level, std::string_view message) const {
    if (log_)
        log_(source(), level, message);
}

bool ModClient::start(const std::filesystem::path& folder, json_mods::Mod files) {
    if (attempted_) {
        error_ = "a mod starts once";
        return false;
    }
    attempted_ = true;
    files_ = std::move(files);
    const bool started = begin(folder);
    if (!started)
        log(2, "left out: " + error());
    else
        log(1, "started" + (files_.version.empty() ? std::string{} : " (version " + files_.version + ")") + ": " +
                   std::to_string(files_.definitions.size()) + " JSON definitions" + (files_.lua ? ", main.lua" : ""));
    return started;
}

bool ModClient::begin(const std::filesystem::path& folder) {
    try {
        if (!files_.error.empty()) {
            error_ = files_.error;
            return false;
        }
        if (!files_.enabled) {
            error_ = "mod.json: enabled is false";
            return false;
        }
        if (files_.lua) {
            const auto canonical = platform::canonical_path(folder);
            const auto path = platform::canonical_path(canonical / "main.lua");
            const auto relative = path.lexically_relative(canonical);
            if (relative.empty() || relative.is_absolute() || *relative.begin() == "..") {
                error_ = "main.lua: leads outside the mod folder";
                return false;
            }
            std::ifstream file(path, std::ios::binary);
            std::string text{std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
            if (!file || file.bad()) {
                error_ = "main.lua: cannot be read";
                return false;
            }
            if (!lua_.load(text, "@" + files_.folder + "/main.lua"))
                return false;
        }
        const IF_OwnerInfo owner{sizeof(IF_OwnerInfo), files_.priority, sdk::text(files_.id),
                                 sdk::text(files_.name), sdk::text(files_.folder)};
        return session_.start(
                   owner,
                   [this](const IF_Api& api, IF_Owner token) -> uint32_t {
                       if (!files_.definitions.empty())
                           if (auto refused = define(files_.definitions); !refused.empty()) {
                               error_ = std::move(refused);
                               return IF_INVALID_ARGUMENT;
                           }
                       return !files_.lua || lua_.initialize(api, token) ? IF_OK : static_cast<uint32_t>(IF_INTERNAL);
                   },
                   [this](const IF_Api&, IF_Owner) { return !files_.lua || lua_.poll(); }) == IF_OK;
    } catch (const std::exception& e) {
        error_ = e.what();
        return false;
    }
}

bool ModClient::redefine(json_mods::Mod files) {
    if (session_.state() != ClientSession::State::Active)
        return false;
    if (!files.error.empty()) {
        log(2, "kept its previous version: " + files.error);
        return false;
    }
    auto refused = define(files.definitions);
    if (!refused.empty()) {
        log(2, "kept its previous version: " + refused);
        return false;
    }
    files_ = std::move(files);
    return true;
}

std::string ModClient::define(const std::vector<json_mods::Definition>& definitions) {
    if (definitions.size() > std::numeric_limits<uint32_t>::max())
        return "more definitions than one set can hold";
    std::vector<IF_Definition> list;
    list.reserve(definitions.size());
    for (const auto& definition : definitions)
        list.push_back({sizeof(IF_Definition), 0, sdk::text(definition.service), sdk::text(definition.description)});
    static constexpr std::string_view set = "json";
    const IF_DefinitionSet input{sizeof(input), static_cast<uint32_t>(list.size()), sdk::text(set), 0, 0,
                                 list.data()};
    IF_Request request{};
    const auto result = api_.define(session_.owner(), &input, &request);
    if (result != IF_OK)
        return "the definitions could not be submitted: " + std::string(sdk::error_name(result));

    IF_Status status{sizeof(status)};
    if (api_.status(session_.owner(), request, IF_STATUS_SUMMARY, &status) == IF_OK && status.settled &&
        status.state == IF_REJECTED && !status.operation_count) {
        api_.release(session_.owner(), request);
        return named(status, definitions) + status.message;
    }
    release(pending_);
    pending_ = {request, definitions, {}};
    return {};
}

void ModClient::release(Defined& defined) {
    if (defined.request && session_.owner())
        api_.release(session_.owner(), defined.request);
    defined = {};
}

void ModClient::observe() {
    if (!pending_.request)
        return;
    IF_Status status{sizeof(status)};
    if (api_.status(session_.owner(), pending_.request, IF_STATUS_SUMMARY, &status) != IF_OK || !status.observed)
        return;
    const bool refused = !status.operation_count && (status.state == IF_CANCELLED || status.state == IF_FAULTED ||
                                                     status.state == IF_REJECTED);
    if (!refused) {
        release(active_);
        active_ = std::move(pending_);
        pending_ = {};
        return;
    }
    const auto reason = named(status, pending_.definitions) + status.message;
    release(pending_);
    if (active_.request)
        log(2, "kept its previous version: " + reason);
    else {

        error_ = reason;
        log(2, "left out: " + reason);
        session_.stop();
    }
}

void ModClient::report(Defined& defined) {
    defined.log.update(
        api_, session_.owner(), defined.request, "JSON",
        [&](uint32_t definition) {

            return definition && definition <= defined.definitions.size()
                       ? defined.definitions[definition - 1].source + ": "
                       : std::string("removal ");
        },
        [&](uint32_t level, std::string_view line) { log(level, line); });
}

void ModClient::poll() {
    const bool active = session_.state() == ClientSession::State::Active;
    session_.poll();
    if (!active)
        return;
    if (session_.state() != ClientSession::State::Active) {
        log(2, "stopped: " + error());
        return;
    }
    observe();
    if (active_.request && session_.state() == ClientSession::State::Active)
        report(active_);
}

std::string ModClient::error() const {
    if (!error_.empty())
        return error_;
    if (!lua_.error().empty())
        return lua_.error();
    return session_.error();
}

}
