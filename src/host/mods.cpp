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
    return a.id == b.id && a.name == b.name && a.priority == b.priority && a.script == b.script;
}
}

Mods::Mods(IF_Api api, std::filesystem::path directory, ModClient::Log log)
    : api_(api), directory_(std::move(directory)), log_(std::move(log)) {}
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
    for (auto& [folder, entry] : mods_)
        if (entry.client)
            entry.client->poll();
    for (auto& client : stopping_)
        client->poll();

    std::erase_if(stopping_, [](const auto& client) {
        const auto state = client->session().state();
        return state == State::Empty || state == State::Stopped;
    });
    std::vector<std::string> ready;
    for (const auto& [folder, waiting] : waiting_)
        ready.push_back(folder);
    for (const auto& folder : ready) {
        auto waiting = std::move(waiting_.at(folder));
        waiting_.erase(folder);
        launch(folder, std::move(waiting));
    }

    reload_ |= reload;
    if (!scan && !reload_)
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
    if (!reload_ && have_active_ && fingerprint == active_) {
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
        entry.seen = seen_key(item);
        waiting_.erase(item.folder);
        if (entry.client)
            retire(entry, "disabled in mod.json");
    }
    for (auto& item : next) {
        if (!item.enabled)
            continue;
        const auto folder = item.folder;
        auto& entry = mods_[folder];
        const auto key = seen_key(item);
        const bool changed = entry.seen != key;
        entry.seen = key;
        if (const auto waiting = waiting_.find(folder); waiting != waiting_.end()) {
            waiting->second = std::move(item);
            continue;
        }
        if (!changed && !(reload && !running(entry)))
            continue;
        if (running(entry)) {
            if (!item.error.empty() || same_start(entry.client->files(), item)) {
                entry.client->redefine(std::move(item));
                continue;
            }
            if (const auto refused = ModClient::script_error(item); !refused.empty()) {
                log(item.id, 2, "kept its previous version: " + refused);
                continue;
            }
            retire(entry, "mod.json or main.lua changed; it starts again");
        } else if (entry.client)
            retire(entry, {});
        launch(folder, std::move(item));
    }
}

void Mods::launch(const std::string& folder, json_mods::Mod files) {

    const auto& id = files.id;
    if (std::any_of(stopping_.begin(), stopping_.end(), [&](const auto& client) {
            return client->session().state() == State::Stopping &&
                   (client->files().folder == folder || (!id.empty() && client->files().id == id));
        })) {
        waiting_.insert_or_assign(folder, std::move(files));
        return;
    }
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
    if (!reason.empty() && running(entry))
        log(entry.client->files().id, 1, "stopped: " + std::string(reason));
    entry.client->stop();
    stopping_.push_back(std::move(entry.client));
}

}
