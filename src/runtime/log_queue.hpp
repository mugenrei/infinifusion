#pragma once
#include <atomic>
#include <cstdint>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

namespace infinifusion {
namespace runtime {

class LogQueue {
public:
    void push(std::string record) noexcept {
        try {
            std::lock_guard<std::mutex> lock(mutex_);
            records_.push_back(std::move(record));
        } catch (...) {
            lost();
        }
    }

    void lost() noexcept { lost_.fetch_add(1, std::memory_order_relaxed); }

    void take(std::vector<std::string>& records) {
        records.clear();
        std::lock_guard<std::mutex> lock(mutex_);
        records.swap(records_);
    }
    std::uint64_t take_lost() noexcept { return lost_.exchange(0, std::memory_order_relaxed); }

private:
    std::mutex mutex_;
    std::vector<std::string> records_;
    std::atomic<std::uint64_t> lost_{};
};
}
}
