#include "host/mods.hpp"
#include <algorithm>
#include <set>
#include <utility>

namespace infinifusion::host {
namespace {
using State = ClientSession::State;

std::string seen_key(const json_mods::Mod& files) {
    return files.fingerprint + (files.enabled ? "" : "\ndisabled") + "\n" + files.error;
}

bool same_start(const json_mods::Mod& a, const json_mods::Mod& b) {
    return a.id == b.id && a.name == b.name && a.priority == b.priority && a.needs == b.needs &&
           a.scripts == b.scripts;
}
}

Mods::Mods(IF_Api api, std::filesystem::path directory, ModClient::Log log, Others others)
    : api_(api), directory_(std::move(directory)), log_(std::move(log)), others_(std::move(others)) {}
Mods::~Mods() = default;

void Mods::log(std::string_view source, uint32_t level, std::string_view message) const {
    if (log_)
        log_(source, level, message);
}
bool Mods::running(const Entry& entry) const {
    return entry.client && entry.client->session().state() == State::Active;
}
ModClient* Mods::find(std::string_view folder) {
    const auto found = mods_.find(folder);
    return found == mods_.end() ? nullptr : found->second.client.get();
}

std::vector<json_mods::Mod> Mods::read(std::string& fingerprint) {
    std::vector<json_mods::Mod> out;
    for (const auto& path : json_mods::folders(directory_)) {
        auto files = json_mods::read(path);
        const auto key = seen_key(files);
        fingerprint.append(std::to_string(files.folder.size())).append(":").append(files.folder);
        fingerprint.append(std::to_string(key.size())).append(":").append(key);
        out.push_back(std::move(files));
    }
    return out;
}

bool Mods::start() {
    std::string fingerprint;
    std::vector<json_mods::Mod> next;
    try {
        next = read(fingerprint);
    } catch (const std::exception& e) {
        last_error_ = e.what();
        log("mods", 2, "the mods folder cannot be read: " + last_error_);
        return false;
    }
    active_ = std::move(fingerprint);
    have_active_ = true;
    apply(std::move(next), false);
    return true;
}

void Mods::poll(bool reload, bool scan) {
    bool outdated{};
    for (auto& [folder, entry] : mods_) {
        if (entry.client) {
            entry.client->poll();
            entry.outdated |= running(entry) && entry.client->outdated();
        }
        outdated |= entry.outdated;
    }
    for (auto& client : stopping_)
        client->poll();

    std::erase_if(stopping_, [](const auto& client) {
        const auto state = client->session().state();
        return state == State::Empty || state == State::Stopped;
    });

    for (auto& [folder, entry] : mods_)
        if (running(entry))
            if (const auto reason = unmet(entry.client->files()); !reason.empty()) {
                retire(entry, reason);
                entry.outdated = outdated = true;
            }
    start_waiting();

    reload_ |= reload;
    if (!scan && !reload_ && !outdated)
        return;
    std::string fingerprint;
    std::vector<json_mods::Mod> next;
    try {
        next = read(fingerprint);
    } catch (const std::exception& e) {
        have_pending_ = false;
        std::string().swap(pending_);
        reload_ = false;
        if (e.what() != last_error_) {
            last_error_ = e.what();
            log("mods", 2, "the mods folder cannot be read: " + last_error_ + "; the mods keep running as they are");
        }
        return;
    }
    last_error_.clear();
    if (!reload_ && !outdated && have_active_ && fingerprint == active_) {
        have_pending_ = false;
        std::string().swap(pending_);
        return;
    }
    if (!have_pending_ || pending_ != fingerprint) {
        pending_ = std::move(fingerprint);
        have_pending_ = true;
        return;
    }
    have_pending_ = false;
    std::string().swap(pending_);
    active_ = std::move(fingerprint);
    have_active_ = true;
    apply(std::move(next), std::exchange(reload_, false));
}

void Mods::apply(std::vector<json_mods::Mod> next, bool reload) {

    std::set<std::string, std::less<>> present;
    for (const auto& item : next)
        present.insert(item.folder);
    for (auto it = mods_.begin(); it != mods_.end();) {
        if (present.contains(it->first)) {
            ++it;
            continue;
        }
        if (it->second.client)
            retire(it->second, "its folder is no longer in the mods folder");
        waiting_.erase(it->first);
        it = mods_.erase(it);
    }
    for (auto& item : next) {
        if (item.enabled)
            continue;
        auto& entry = mods_[item.folder];
        entry.id = item.id;
        entry.seen = seen_key(item);
        entry.outdated = entry.enabled = false;
        waiting_.erase(item.folder);
        if (entry.client)
            retire(entry, "disabled in mod.json");
    }
    std::vector<std::pair<json_mods::Mod*, bool>> stay;
    for (auto& item : next) {
        if (!item.enabled)
            continue;
        const auto folder = item.folder;
        auto& entry = mods_[folder];
        entry.enabled = true;
        const auto key = seen_key(item);
        const bool outdated = std::exchange(entry.outdated, false);
        const bool same = entry.seen == key && !outdated;
        entry.seen = key;
        if (!running(entry))
            entry.id = item.id;
        if (const auto waiting = waiting_.find(folder); waiting != waiting_.end()) {
            waiting->second.files = std::move(item);
            continue;
        }
        if (running(entry)) {
            if (same || !item.error.empty() || (!outdated && same_start(entry.client->files(), item))) {
                stay.emplace_back(&item, !same);
                continue;
            }
            if (const auto refused = ModClient::script_error(item); !refused.empty()) {
                log(item.id, 2, "kept its previous version: " + refused);
                stay.emplace_back(&item, false);
                continue;
            }
            retire(entry, outdated ? "the player changed a setting that its script asked for; it starts again"
                                   : "mod.json or its script changed; it starts again");
            entry.id = item.id;
        } else if (same && !reload)
            continue;
        else if (entry.client)
            retire(entry, {});
        waiting_[folder].files = std::move(item);
    }
    for (const auto& [item, changed] : stay)
        if (auto& entry = mods_.at(item->folder); !running(entry)) {
            entry.outdated = false;
            waiting_[item->folder].files = std::move(*item);
        } else if (changed)
            entry.client->redefine(std::move(*item));
    start_waiting();
}

std::string Mods::unmet(const json_mods::Mod& files) const {
    for (const auto& [id, version] : files.needs) {
        const auto wanted = id + (json_mods::lower_version("0", version) ? " " + version + " or newer" : "");
        const auto found = std::ranges::find_if(mods_, [&](const auto& mod) {
            return running(mod.second) && mod.second.client->files().id == id;
        });
        const auto there = found != mods_.end() ? std::optional(found->second.client->files().version)
                           : others_            ? others_(id)
                                                : std::nullopt;
        if (there && !json_mods::lower_version(*there, version))
            continue;
        const auto known = std::ranges::find_if(mods_, [&](const auto& mod) { return mod.second.id == id; });
        const auto waiting = known != mods_.end() ? waiting_.find(known->first) : waiting_.end();
        return "it needs " + wanted + ", " +
               (there ? there->empty() ? "but the one here names no version" : "but the one here is " + *there
                : known == mods_.end()   ? "which is not here"
                : !known->second.enabled ? "which is disabled in its mod.json"
                : waiting != waiting_.end() &&
                        std::ranges::find(waiting->second.files.needs, files.id, &json_mods::Need::id) !=
                            waiting->second.files.needs.end()
                    ? "which needs this one, so neither can start first"
                    : "which does not run");
    }
    return {};
}

void Mods::start_waiting() {
    for (bool more = true; std::exchange(more, false);)
        for (auto it = waiting_.begin(); it != waiting_.end();) {
            const auto& [folder, waiting] = *it;

            const bool held = std::ranges::any_of(stopping_, [&](const auto& client) {
                return client->session().state() == State::Stopping &&
                       (client->files().folder == folder ||
                        (!waiting.files.id.empty() && client->files().id == waiting.files.id));
            });
            if (held || (waiting.files.error.empty() && !unmet(waiting.files).empty())) {
                ++it;
                continue;
            }
            auto next = waiting_.extract(it);
            launch(next.key(), std::move(next.mapped().files));
            more = true;
            break;
        }
    if (std::ranges::any_of(stopping_,
                            [](const auto& client) { return client->session().state() == State::Stopping; }))
        return;
    for (auto& [folder, waiting] : waiting_)
        if (auto reason = unmet(waiting.files); waiting.told != reason) {
            log(waiting.files.id, 2, "left out: " + reason);
            waiting.told = std::move(reason);
        }
}

void Mods::launch(const std::string& folder, json_mods::Mod files) {

    for (const auto& need : files.needs)
        for (const auto& [other, entry] : mods_)
            if (running(entry) && entry.client->files().id == need.id &&
                files.order <= entry.client->files().order)
                files.order = entry.client->files().order + '\x01' + folder;
    const auto& id = files.id;
    if (!id.empty())
        for (const auto& [other, entry] : mods_)
            if (other != folder && running(entry) && entry.client->files().id == id) {
                log(id, 2, "left out: folder " + folder + " has the same id as folder " + other +
                               "; each mod needs its own id in mod.json");

                mods_[folder].seen.clear();
                return;
            }
    auto& entry = mods_[folder];
    entry.client = std::make_unique<ModClient>(api_, log_);
    entry.client->start(std::move(files));
}

void Mods::retire(Entry& entry, std::string_view reason) {
    if (running(entry)) {
        const auto& id = entry.client->files().id;
        if (!reason.empty())
            log(id, 1, "stopped: " + std::string(reason));

        for (auto& [folder, other] : mods_)
            if (running(other) && std::ranges::find(other.client->files().needs, id, &json_mods::Need::id) !=
                                      other.client->files().needs.end()) {
                retire(other, "it needs " + id + ", which stops");
                other.outdated = true;
            }
    }
    entry.client->stop();
    stopping_.push_back(std::move(entry.client));
}

}
