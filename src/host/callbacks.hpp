#pragma once
#include "core/result.hpp"
#include "core/value.hpp"
#include "infinifusion/api.h"
#include <atomic>
#include <deque>
#include <map>
#include <memory>
#include <mutex>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace infinifusion::host {

class CallbackFrame {
public:
    virtual ~CallbackFrame() = default;
    virtual core::Result<core::Value> get(std::string_view name) const = 0;

    virtual core::Result<core::Value> check(std::string_view name, const core::Value& value,
                                            const core::Value* earlier) const = 0;
    virtual core::Error set(std::string_view name, const core::Value& value) = 0;
};

struct Event final : CallbackFrame {
    std::string point, what;
    std::vector<std::pair<std::string, core::Value>> values;
    Event(std::string where, std::string name, std::vector<std::pair<std::string, core::Value>> told)
        : point(std::move(where)), what(std::move(name)), values(std::move(told)) {}
    core::Result<core::Value> get(std::string_view name) const override;
    core::Result<core::Value> check(std::string_view, const core::Value&, const core::Value*) const override;
    core::Error set(std::string_view, const core::Value&) override { return {}; }
};

struct CallbackContext {
    IF_Context id;
    IF_Owner owner;
    CallbackFrame* frame;
    std::map<std::string, core::Value, std::less<>> writes;
    CallbackContext* previous;
    CallbackContext(IF_Context handle, IF_Owner caller, CallbackFrame* call);
    ~CallbackContext();
    static CallbackContext* find(IF_Context handle);
};

std::string source_line(std::string_view source, uint32_t level, std::string_view message);

class Callbacks {
public:

    struct Owner {
        IF_Owner id{};
        std::string name;
        int32_t priority{};
        std::string ordering_key;
    };

    void add_point(std::string point, bool targeted);
    core::Result<IF_Callback> add(const Owner&, std::string point, std::string target, IF_CallbackFunction,
                                  void* user_data);
    bool remove(IF_Owner, IF_Callback);
    std::size_t retire(IF_Owner);

    void open(bool now) { open_ = now; }

    void run(std::string_view point, std::span<const std::string> targets, CallbackFrame*, bool held);

    void later(Event);
    std::vector<Event> take_events();

    void end_frame();

    std::vector<std::string> targets(std::string_view point);
    std::uint64_t generation() const noexcept { return generation_.load(std::memory_order_acquire); }

    void tell_watchers(std::string_view target, uint32_t level, std::string_view message);
    void take_logs(std::deque<std::string>& out);

private:
    struct Callback;
    using List = std::vector<std::shared_ptr<Callback>>;
    using Table = std::map<std::string, std::map<std::string, List, std::less<>>, std::less<>>;
    std::shared_ptr<const Table> table();
    void changed();

    std::mutex mutex_;
    std::map<std::string, bool, std::less<>> points_;
    List callbacks_;
    std::shared_ptr<const Table> table_;
    std::deque<std::string> logs_;
    std::vector<Event> events_;
    IF_Callback next_ = 1;
    std::atomic<IF_Context> next_context_{1};
    std::atomic<std::size_t> count_{};
    std::atomic<std::uint64_t> generation_{};
    std::atomic<bool> open_{};
};

}
