#include "platform/worker.hpp"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <cerrno>
#include <exception>
#include <new>
#include <utility>

namespace infinifusion::platform {

struct Worker::Impl {
    WorkerTask task{};
    void* context{};
    HANDLE thread{};
    DWORD thread_id{};
    std::atomic<bool>* stop_requested{};

    static DWORD WINAPI entry(void* argument) {
        auto* self = static_cast<Impl*>(argument);
        self->task(self->context, *self->stop_requested);
        return 0;
    }

    bool close(PlatformError& error) {
        if (!thread)
            return true;
        if (!::CloseHandle(thread)) {
            error.code = ::GetLastError();
            error.message = "CloseHandle failed for worker thread";
            return false;
        }
        thread = nullptr;
        thread_id = 0;
        return true;
    }
};

namespace {
void set_error(PlatformError& error, uint32_t code, const char* message) {
    error.code = code;
    error.message = message;
}
}

Worker::Worker(std::unique_ptr<Impl> impl) noexcept : impl_(std::move(impl)) {}

std::unique_ptr<Worker> Worker::start(WorkerTask task, void* context, WorkerOptions options,
                                      PlatformError& error) {
    error = {};
    if (!task) {
        set_error(error, EINVAL, "worker task is null");
        return nullptr;
    }
    if (options.stack_bytes == 0) {
        set_error(error, EINVAL, "worker stack size is invalid");
        return nullptr;
    }

    auto implementation = std::unique_ptr<Impl>(new (std::nothrow) Impl{});
    if (!implementation) {
        set_error(error, ERROR_NOT_ENOUGH_MEMORY, "worker state allocation failed");
        return nullptr;
    }
    implementation->task = task;
    implementation->context = context;

    auto worker = std::unique_ptr<Worker>(new (std::nothrow) Worker(std::move(implementation)));
    if (!worker) {
        set_error(error, ERROR_NOT_ENOUGH_MEMORY, "worker allocation failed");
        return nullptr;
    }

    worker->impl_->stop_requested = &worker->stop_requested_;
    DWORD thread_id{};
    const auto stack_size = static_cast<SIZE_T>(options.stack_bytes);
    worker->impl_->thread = ::CreateThread(nullptr, stack_size, Worker::Impl::entry, worker->impl_.get(),
                                           STACK_SIZE_PARAM_IS_A_RESERVATION, &thread_id);
    if (!worker->impl_->thread) {
        const DWORD code = ::GetLastError();
        set_error(error, code, "CreateThread failed");
        return nullptr;
    }
    worker->impl_->thread_id = thread_id;
    return worker;
}

Worker::~Worker() {
    request_stop();
    if (!impl_ || !impl_->thread)
        return;
    if (impl_->thread_id == ::GetCurrentThreadId())
        std::terminate();
    PlatformError error;
    if (!join(std::chrono::milliseconds::max(), error))
        std::terminate();
}

void Worker::request_stop() noexcept {
    stop_requested_.store(true, std::memory_order_release);
}

bool Worker::join(std::chrono::milliseconds timeout, PlatformError& error) {
    error = {};
    if (!impl_ || !impl_->thread)
        return true;
    if (impl_->thread_id == ::GetCurrentThreadId()) {
        set_error(error, ERROR_POSSIBLE_DEADLOCK, "worker cannot join itself");
        return false;
    }
    if (timeout.count() < 0 && timeout != std::chrono::milliseconds::max()) {
        set_error(error, ERROR_INVALID_PARAMETER, "worker join timeout is negative");
        return false;
    }

    DWORD wait_ms = INFINITE;
    if (timeout != std::chrono::milliseconds::max()) {
        const auto count = timeout.count();
        wait_ms =
            count >= static_cast<decltype(count)>(INFINITE - 1) ? INFINITE - 1 : static_cast<DWORD>(count);
    }
    const DWORD result = ::WaitForSingleObject(impl_->thread, wait_ms);
    if (result == WAIT_TIMEOUT) {
        set_error(error, WAIT_TIMEOUT, "worker join timed out");
        return false;
    }
    if (result != WAIT_OBJECT_0) {
        const DWORD code = ::GetLastError();
        set_error(error, code, "WaitForSingleObject failed for worker thread");
        return false;
    }
    return impl_->close(error);
}

uint64_t current_thread_id() noexcept {
    return static_cast<uint64_t>(::GetCurrentThreadId());
}

void sleep_for(std::chrono::milliseconds duration) noexcept {
    if (duration.count() <= 0)
        return;
    auto remaining = static_cast<uint64_t>(duration.count());
    constexpr uint64_t max_finite_sleep = static_cast<uint64_t>(INFINITE) - 1;
    while (remaining) {
        const DWORD chunk = static_cast<DWORD>(remaining > max_finite_sleep ? max_finite_sleep : remaining);
        ::Sleep(chunk);
        remaining -= chunk;
    }
}

}
