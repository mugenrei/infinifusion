#pragma once

#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>

namespace infinifusion::platform {

struct PlatformError {
    uint32_t code{};
    std::string message;
};

struct WorkerOptions {
    std::size_t stack_bytes{256 * 1024};
};

using WorkerTask = void (*)(void* context, const std::atomic<bool>& stop_requested) noexcept;

class Worker final {
public:
    static std::unique_ptr<Worker> start(WorkerTask task, void* context, WorkerOptions options,
                                         PlatformError& error);

    ~Worker();
    Worker(const Worker&) = delete;
    Worker& operator=(const Worker&) = delete;
    Worker(Worker&&) = delete;
    Worker& operator=(Worker&&) = delete;

    void request_stop() noexcept;

    bool join(std::chrono::milliseconds timeout, PlatformError& error);

private:
    struct Impl;
    explicit Worker(std::unique_ptr<Impl> impl) noexcept;

    std::unique_ptr<Impl> impl_;
    std::atomic<bool> stop_requested_{false};
};

uint64_t current_thread_id() noexcept;
void sleep_for(std::chrono::milliseconds duration) noexcept;

}
