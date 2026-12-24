#include "host/callbacks.hpp"
#include "core/suggest.hpp"

#include <algorithm>
#include <chrono>
#include <limits>
#include <tuple>

namespace infinifusion::host {
namespace {
using core::ErrorCode;
thread_local CallbackContext* running_context{};
}

std::string source_line(std::string_view source, uint32_t level, std::string_view message) {
    return std::string(source) + (level >= 2 ? ": error: " : ": ") + std::string(message);
}

core::Result<core::Value> Event::get(std::string_view name) const {
    std::vector<std::string> names;
    for (const auto& [known, value] : values) {
        if (known == name)
            return value;
        names.push_back(known);
    }
    return core::make_error(ErrorCode::NotFound,
                            what + " has no " + std::string(name) + core::known_names(name, names));
}
core::Result<core::Value> Event::check(std::string_view, const core::Value&, const core::Value*) const {
    return core::make_error(ErrorCode::InvalidArgument, what + " is only read");
}

CallbackContext::CallbackContext(IF_Context handle, IF_Owner caller, CallbackFrame* call)
    : id(handle), owner(caller), frame(call), previous(running_context) {
    running_context = this;
}
CallbackContext::~CallbackContext() {
    running_context = previous;
}
CallbackContext* CallbackContext::find(IF_Context handle) {
    auto* context = running_context;
    while (context && context->id != handle)
        context = context->previous;
    return context;
}

struct Callbacks::Callback {
    IF_Callback id{};
    Owner owner;
    std::string point, target;
    IF_CallbackFunction function{};
    void* user_data{};
    std::atomic<bool> active{true};

    std::int64_t frame_us{}, slowest_us{};
    std::uint32_t frame_runs{}, slowest_runs{}, slow_frames{}, failures{};
    std::string failure;
    std::chrono::steady_clock::time_point next_failure_log{}, next_slow_log{};
    std::string told;
    bool running{};
    auto order() const { return std::tie(owner.priority, owner.ordering_key, owner.name, id); }
};

void Callbacks::add_point(std::string point, bool targeted) {
    std::scoped_lock lock(mutex_);
    points_.insert_or_assign(std::move(point), targeted);
}
core::Result<IF_Callback> Callbacks::add(const Owner& owner, std::string point, std::string target,
                                         IF_CallbackFunction function, void* user_data) {
    auto callback = std::make_shared<Callback>();
    std::scoped_lock lock(mutex_);
    const auto known = points_.find(point);
    if (known == points_.end()) {
        std::string names;
        for (const auto& [name, targeted] : points_)
            names += (names.empty() ? "" : ", ") + name;
        return core::make_error(ErrorCode::NotFound,
                                "there is no callback point " + point + "; this build has " + names);
    }
    if (known->second == target.empty())
        return core::make_error(ErrorCode::InvalidArgument,
                                point + (known->second ? " needs a function to watch" : " takes no target"));
    if (next_ == std::numeric_limits<IF_Callback>::max())
        return core::make_error(ErrorCode::LimitExceeded, "no callback handle is left");
    const auto id = next_++;
    callback->id = id;
    callback->owner = owner;
    callback->point = std::move(point);
    callback->target = std::move(target);
    callback->function = function;
    callback->user_data = user_data;
    callbacks_.insert(std::upper_bound(callbacks_.begin(), callbacks_.end(), callback,
                                       [](const auto& a, const auto& b) { return a->order() < b->order(); }),
                      std::move(callback));
    changed();
    return id;
}
bool Callbacks::remove(IF_Owner owner, IF_Callback id) {
    std::scoped_lock lock(mutex_);
    const auto found = std::find_if(callbacks_.begin(), callbacks_.end(), [&](const auto& callback) {
        return callback->id == id && callback->owner.id == owner;
    });
    if (found == callbacks_.end())
        return false;
    (*found)->active = false;
    callbacks_.erase(found);
    changed();
    return true;
}
std::size_t Callbacks::retire(IF_Owner owner) {
    std::scoped_lock lock(mutex_);
    const auto removed = std::erase_if(callbacks_, [&](const auto& callback) {
        if (callback->owner.id != owner)
            return false;
        callback->active = false;
        return true;
    });
    if (removed)
        changed();
    return removed;
}
std::shared_ptr<const Callbacks::Table> Callbacks::table() {
    if (!table_) {
        auto next = std::make_shared<Table>();
        for (const auto& callback : callbacks_)
            (*next)[callback->point][callback->target].push_back(callback);
        table_ = std::move(next);
    }
    return table_;
}
void Callbacks::changed() {
    table_.reset();
    count_ = callbacks_.size();
    generation_.fetch_add(1, std::memory_order_release);
}

void Callbacks::later(Event event) {
    std::scoped_lock lock(mutex_);
    events_.push_back(std::move(event));
}
std::vector<Event> Callbacks::take_events() {
    if (!open_)
        return {};
    std::scoped_lock lock(mutex_);
    return std::exchange(events_, {});
}
std::vector<std::string> Callbacks::targets(std::string_view point) {
    std::shared_ptr<const Table> known;
    {
        std::scoped_lock lock(mutex_);
        known = table();
    }
    std::vector<std::string> names;
    if (const auto found = known->find(point); found != known->end())
        for (const auto& [target, callbacks] : found->second)
            names.push_back(target);
    return names;
}
void Callbacks::tell_watchers(std::string_view target, uint32_t level, std::string_view message) {
    std::scoped_lock lock(mutex_);
    for (const auto& [point, by_target] : *table())
        if (const auto found = by_target.find(target); found != by_target.end())
            for (const auto& callback : found->second)
                if (callback->told != message) {
                    callback->told = message;
                    logs_.push_back(source_line(callback->owner.name, level, message));
                }
}
void Callbacks::take_logs(std::deque<std::string>& out) {
    std::scoped_lock lock(mutex_);
    for (auto& line : logs_)
        out.push_back(std::move(line));
    logs_.clear();
}

void Callbacks::end_frame() {
    if (!count_.load(std::memory_order_relaxed))
        return;
    std::scoped_lock lock(mutex_);
    const auto now = std::chrono::steady_clock::now();
    for (const auto& callback : callbacks_) {
        const auto name = [&] {
            return "callback at " + callback->point + (callback->target.empty() ? "" : " " + callback->target);
        };
        if (callback->frame_us > 8000) {
            ++callback->slow_frames;
            if (callback->frame_us > callback->slowest_us) {
                callback->slowest_us = callback->frame_us;
                callback->slowest_runs = callback->frame_runs;
            }
        }
        callback->frame_us = 0;
        callback->frame_runs = 0;

        if (callback->slow_frames && now >= callback->next_slow_log) {
            logs_.push_back(source_line(
                callback->owner.name, 1,
                "slow: " + name() + " held the game for " +
                    std::to_string((callback->slowest_us + 500) / 1000) + " ms in one frame" +
                    (callback->slowest_runs > 1 ? ", in " + std::to_string(callback->slowest_runs) + " runs"
                                                : "") +
                    (callback->slow_frames > 1 ? "; " + std::to_string(callback->slow_frames) +
                                                     " frames over 8 ms since the last line"
                                               : "")));
            callback->slow_frames = 0;
            callback->slowest_us = 0;
            callback->next_slow_log = now + std::chrono::seconds(10);
        }
        if (callback->failures && now >= callback->next_failure_log) {
            logs_.push_back(source_line(
                callback->owner.name, 2,
                name() + " failed" +
                    (callback->failures > 1 ? " " + std::to_string(callback->failures) + " times" : "") +
                    callback->failure + "; the game kept its own values"));
            callback->failures = 0;
            callback->next_failure_log = now + std::chrono::seconds(10);
        }
    }
}

void Callbacks::run(std::string_view point, std::span<const std::string> targets, CallbackFrame* frame,
                    bool held) {
    if (!count_.load(std::memory_order_relaxed) || !open_)
        return;
    std::shared_ptr<const Table> known;
    {
        std::scoped_lock lock(mutex_);
        known = table();
    }
    const auto at_point = known->find(point);
    if (at_point == known->end())
        return;
    const List* list{};
    List merged;
    for (const auto& target : targets) {
        const auto found = at_point->second.find(target);
        if (found == at_point->second.end())
            continue;
        if (!list) {
            list = &found->second;
            continue;
        }
        if (merged.empty())
            merged = *list;
        merged.insert(merged.end(), found->second.begin(), found->second.end());
        list = &merged;
    }
    if (!list)
        return;
    if (!merged.empty())
        std::ranges::sort(merged, [](const auto& a, const auto& b) { return a->order() < b->order(); });
    if (held) {
        std::scoped_lock lock(mutex_);
        logs_.push_back("API callback point " + std::string(point) +
                        " reached inside the executor; callbacks not run");
        return;
    }
    for (const auto& callback : *list) {

        if (!callback->active || callback->running)
            continue;
        const auto started = std::chrono::steady_clock::now();
        uint32_t code{};
        std::string commit_error;
        {
            CallbackContext context(next_context_.fetch_add(1), callback->owner.id, frame);
            callback->running = true;
            try {
                code = callback->function(context.id, callback->id, callback->user_data);
            } catch (...) {
                code = IF_INTERNAL;
            }
            callback->running = false;
            for (auto it = context.writes.begin(); code == IF_OK && it != context.writes.end(); ++it)
                if (auto error = frame->set(it->first, it->second); !error.ok()) {
                    code = static_cast<uint32_t>(error.code);
                    commit_error = it->first + ": " + error.message;
                }
        }
        callback->frame_us += std::chrono::duration_cast<std::chrono::microseconds>(
                                  std::chrono::steady_clock::now() - started)
                                  .count();
        ++callback->frame_runs;
        if (code != IF_OK) {
            ++callback->failures;

            callback->failure = !commit_error.empty() ? ": " + commit_error
                                : code == IF_INTERNAL
                                    ? ""
                                    : ": " + std::string(core::to_string(static_cast<ErrorCode>(code)));
        }
    }
}

}
