#include "host/callbacks.hpp"
#include "core/path_identity.hpp"
#include "core/suggest.hpp"

#include <algorithm>
#include <charconv>
#include <chrono>
#include <cmath>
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

struct Callbacks::Account {
    std::string owner, name;
    std::int64_t frame_us{}, slowest_us{};
    std::uint32_t frame_runs{}, slowest_runs{}, slow_frames{}, failures{};
    std::string failure;
    std::chrono::steady_clock::time_point next_failure_log{}, next_slow_log{};
    void judge(std::chrono::steady_clock::time_point now, std::deque<std::string>& logs);
};
struct Callbacks::Callback {
    IF_Callback id{};
    Owner owner;
    std::string point, target;
    IF_CallbackFunction function{};
    void* user_data{};
    std::atomic<bool> active{true};
    std::shared_ptr<Account> account;
    double seconds{}, since{}, due{};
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
    const bool once = point == after, timer = once || point == every;
    if (timer) {
        const auto* const end = target.data() + target.size();
        const auto read = std::from_chars(target.data(), end, callback->seconds);
        if (read.ec != std::errc{} || read.ptr != end || !std::isfinite(callback->seconds) ||
            callback->seconds < 0)
            return core::make_error(ErrorCode::InvalidArgument,
                                    point + " takes seconds, such as 0.5" +
                                        (target.empty() ? "" : ", not " + target));
    } else if (known->second == target.empty())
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
    auto account = once ? once_[owner.id] : nullptr;
    if (!account) {
        account = std::make_shared<Account>();
        account->owner = owner.name;
        account->name = "callback at " + callback->point +
                        (once || callback->target.empty() ? "" : " " + callback->target);
        if (once)
            once_[owner.id] = account;
    }
    callback->account = std::move(account);
    if (timer) {
        callback->since = time_;
        callback->due = time_ + callback->seconds;
        timers_.push_back(std::move(callback));
        count_ = callbacks_.size() + timers_.size();
        return id;
    }
    callbacks_.insert(std::upper_bound(callbacks_.begin(), callbacks_.end(), callback,
                                       [](const auto& a, const auto& b) { return a->order() < b->order(); }),
                      std::move(callback));
    changed();
    return id;
}
bool Callbacks::remove(IF_Owner owner, IF_Callback id) {
    std::scoped_lock lock(mutex_);
    for (auto* const list : {&callbacks_, &timers_}) {
        const auto found = std::ranges::find_if(
            *list, [&](const auto& callback) { return callback->id == id && callback->owner.id == owner; });
        if (found == list->end())
            continue;
        (*found)->active = false;
        list->erase(found);
        if (list == &callbacks_)
            changed();
        count_ = callbacks_.size() + timers_.size();
        return true;
    }
    return false;
}
std::size_t Callbacks::retire(IF_Owner owner) {
    std::scoped_lock lock(mutex_);
    retired_.insert(owner);
    const auto of_owner = [&](const auto& callback) {
        if (callback->owner.id != owner)
            return false;
        callback->active = false;
        return true;
    };
    const auto removed = std::erase_if(callbacks_, of_owner);
    if (removed)
        changed();
    const auto waiting = std::erase_if(timers_, of_owner);
    once_.erase(owner);
    count_ = callbacks_.size() + timers_.size();
    return removed + waiting;
}
bool Callbacks::retired(IF_Owner owner) {
    std::scoped_lock lock(mutex_);
    return retired_.contains(owner);
}
bool Callbacks::listened(std::string_view point) {
    if (!count_.load(std::memory_order_relaxed) || !open_)
        return false;
    std::scoped_lock lock(mutex_);
    return table()->contains(point);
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
    count_ = callbacks_.size() + timers_.size();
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
    std::scoped_lock lock(mutex_);
    const auto now = std::chrono::steady_clock::now();
    for (const auto* const list : {&callbacks_, &timers_})
        for (const auto& callback : *list)
            if (callback->point != after)
                callback->account->judge(now, logs_);
    for (const auto& [owner, account] : once_)
        account->judge(now, logs_);
}
void Callbacks::Account::judge(std::chrono::steady_clock::time_point now, std::deque<std::string>& logs) {
    if (frame_us > 8000) {
        ++slow_frames;
        if (frame_us > slowest_us) {
            slowest_us = frame_us;
            slowest_runs = frame_runs;
        }
    }
    frame_us = 0;
    frame_runs = 0;

    if (slow_frames && now >= next_slow_log) {
        logs.push_back(source_line(
            owner, 1,
            "slow: " + name + " held the game for " + std::to_string((slowest_us + 500) / 1000) +
                " ms in one frame" +
                (slowest_runs > 1 ? ", in " + std::to_string(slowest_runs) + " runs" : "") +
                (slow_frames > 1
                     ? "; " + std::to_string(slow_frames) + " frames over 8 ms since the last line"
                     : "")));
        slow_frames = 0;
        slowest_us = 0;
        next_slow_log = now + std::chrono::seconds(10);
    }
    if (failures && now >= next_failure_log) {
        logs.push_back(source_line(owner, 2,
                                   name + " failed" +
                                       (failures > 1 ? " " + std::to_string(failures) + " times" : "") +
                                       failure + "; the game kept its own values"));
        failures = 0;
        next_failure_log = now + std::chrono::seconds(10);
    }
}

void Callbacks::pass(double seconds, bool held) {
    if (!open_)
        return;
    List due;
    {
        std::scoped_lock lock(mutex_);
        time_ += seconds;
        if (held)
            return;
        std::ranges::copy_if(timers_, std::back_inserter(due),
                             [&](const auto& callback) { return callback->due <= time_; });
        std::ranges::sort(due, [](const auto& a, const auto& b) {
            return a->due != b->due ? a->due < b->due : a->order() < b->order();
        });
    }
    for (const auto& callback : due) {
        Event event{callback->point, callback->point, {}};
        {
            std::scoped_lock lock(mutex_);
            if (!callback->active || callback->running)
                continue;
            event.values.emplace_back("seconds", core::Value::floating(time_ - callback->since));
            if (callback->point == every) {
                callback->since = time_;
                callback->due += callback->seconds;
                if (callback->due <= time_)
                    callback->due = time_ + callback->seconds;
            }
        }
        if (run(*callback, &event) != IF_NOT_READY && callback->point == after)
            callback->active = false;
    }
    if (due.empty())
        return;
    std::scoped_lock lock(mutex_);
    std::erase_if(timers_, [](const auto& callback) { return !callback->active; });
    count_ = callbacks_.size() + timers_.size();
}
void Callbacks::run(std::string_view point, std::span<const std::string> targets, CallbackFrame* frame,
                    bool held, IF_Owner owner) {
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

        if (callback->active && !callback->running && (!owner || callback->owner.id == owner))
            run(*callback, frame);
    }
}
uint32_t Callbacks::run(Callback& callback, CallbackFrame* frame) {
    uint32_t code{};
    auto reason = call(callback, frame, code);

    if (code != IF_OK && !(code == IF_NOT_READY && reason.empty())) {
        ++callback.account->failures;
        callback.account->failure = reason.empty() ? "" : ": " + std::move(reason);
    }
    return code;
}

std::string Callbacks::call(Callback& callback, CallbackFrame* frame, uint32_t& code) {
    const auto started = std::chrono::steady_clock::now();
    std::string reason;
    {
        CallbackContext context(next_context_.fetch_add(1), callback.owner.id, frame);
        callback.running = true;
        try {
            code = callback.function(context.id, callback.id, callback.user_data);
        } catch (...) {
            code = IF_INTERNAL;
        }
        callback.running = false;
        for (auto it = context.writes.begin(); code == IF_OK && it != context.writes.end(); ++it)
            if (auto error = frame->set(it->first, it->second); !error.ok()) {
                code = static_cast<uint32_t>(error.code);
                reason = it->first + ": " + error.message;
            }
    }
    callback.account->frame_us +=
        std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - started)
            .count();
    ++callback.account->frame_runs;
    if (reason.empty() && code != IF_OK && code != IF_INTERNAL && code != IF_NOT_READY)
        reason = core::to_string(static_cast<ErrorCode>(code));
    return reason;
}
bool Callbacks::has(IF_Owner owner, IF_Callback id, std::string_view point) {
    std::scoped_lock lock(mutex_);
    return std::ranges::any_of(callbacks_, [&](const auto& callback) {
        return callback->id == id && callback->owner.id == owner && callback->point == point;
    });
}
std::vector<std::pair<std::string, IF_Callback>> Callbacks::offered(std::string_view point,
                                                                    std::string_view mod) {
    const auto id = core::name_key(mod);
    std::vector<std::pair<std::string, IF_Callback>> found;
    std::scoped_lock lock(mutex_);
    for (const auto& callback : callbacks_)
        if (callback->point == point && core::name_key(callback->owner.name) == id)
            found.emplace_back(callback->target, callback->id);
    return found;
}
std::string Callbacks::run_one(IF_Callback id, CallbackFrame& frame, bool held) {
    std::shared_ptr<Callback> callback;
    {
        std::scoped_lock lock(mutex_);
        const auto found = std::ranges::find(callbacks_, id, &Callback::id);
        if (found != callbacks_.end())
            callback = *found;
    }
    if (!callback)
        return "the mod took it back";
    if (held || !open_)
        return "the game loaded this while no function can run";
    if (callback->running)
        return "it runs already, and a function cannot be called from inside itself";
    uint32_t code{};
    const auto reason = call(*callback, &frame, code);
    return code == IF_OK          ? ""
           : !reason.empty()      ? reason
           : code == IF_NOT_READY ? "the mod is still starting"
                                  : "the mod's log says why";
}

}
