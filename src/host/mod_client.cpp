#include "host/mod_client.hpp"
#include "infinifusion/sdk.hpp"
#include <limits>
#include <utility>

namespace infinifusion::host {
namespace {

std::string named(const IF_Status& status, const std::vector<std::string>& sources) {
    return status.definition && status.definition <= sources.size() ? sources[status.definition - 1] + ": "
                                                                    : std::string{};
}
bool load(adapters::LuaMod& script, const json_mods::Mod& files) {
    for (const auto& [file, text, name] : files.scripts) {
        const auto chunk = "@" + files.folder + "/" + file;
        if (!(&text == &files.scripts.front().text ? script.load(text, chunk)
                                                   : script.add(name, text, chunk)))
            return false;
    }
    return true;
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

std::string ModClient::script_error(const json_mods::Mod& files) {
    adapters::LuaMod trial;
    return load(trial, files) ? std::string{} : trial.error();
}

bool ModClient::start(json_mods::Mod files) {
    if (attempted_) {
        error_ = "a mod starts once";
        return false;
    }
    attempted_ = true;
    files_ = std::move(files);
    const auto count = files_.definitions.size();
    const bool started = begin();
    if (!started)
        log(2, "left out: " + error());
    else
        log(1, "started" + (files_.version.empty() ? std::string{} : " (version " + files_.version + ")") +
                   ": " + std::to_string(count) + " JSON definitions" +
                   (files_.scripts.empty() ? "" : ", main.lua") +
                   (files_.scripts.size() > 1 ? " and " + std::to_string(files_.scripts.size() - 1) +
                                                    " more Lua file" + (files_.scripts.size() > 2 ? "s" : "")
                                              : ""));
    return started;
}

bool ModClient::begin() {
    try {
        if (!files_.error.empty()) {
            error_ = files_.error;
            return false;
        }
        if (!files_.enabled) {
            error_ = "mod.json: enabled is false";
            return false;
        }
        if (!load(lua_, files_))
            return false;
        const IF_OwnerInfo owner{sizeof(IF_OwnerInfo), files_.priority, sdk::text(files_.id),
                                 sdk::text(files_.name), sdk::text(files_.order)};
        return session_.start(
                   owner,
                   [this](const IF_Api& api, IF_Owner token) -> uint32_t {
                       if (!files_.definitions.empty())
                           if (auto refused = define(std::exchange(files_.definitions, {}));
                               !refused.empty()) {
                               error_ = std::move(refused);
                               return IF_INVALID_ARGUMENT;
                           }
                       std::vector<std::string> mods{files_.id};
                       for (const auto& need : files_.needs)
                           mods.push_back(need.id);
                       return files_.scripts.empty() || lua_.initialize(api, token, std::move(mods))
                                  ? IF_OK
                                  : static_cast<uint32_t>(IF_INTERNAL);
                   },
                   [this](const IF_Api&, IF_Owner) { return files_.scripts.empty() || lua_.poll(); }) ==
               IF_OK;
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
    auto refused = define(std::exchange(files.definitions, {}));
    if (!refused.empty()) {
        log(2, "kept its previous version: " + refused);
        return false;
    }
    files.order = std::move(files_.order);
    files_ = std::move(files);
    return true;
}

std::string ModClient::define(std::vector<json_mods::Definition> definitions) {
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
    std::vector<std::string> sources;
    sources.reserve(definitions.size());
    for (auto& definition : definitions)
        sources.push_back(std::move(definition.source));

    IF_Status status{sizeof(status)};
    if (api_.status(session_.owner(), request, IF_STATUS_SUMMARY, &status) == IF_OK && status.settled &&
        status.state == IF_REJECTED && !status.operation_count) {
        api_.release(session_.owner(), request);
        return named(status, sources) + status.message;
    }
    release(pending_);
    pending_ = {request, std::move(sources), {}};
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
    const auto reason = named(status, pending_.sources) + status.message;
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

            return definition && definition <= defined.sources.size() ? defined.sources[definition - 1] + ": "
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
