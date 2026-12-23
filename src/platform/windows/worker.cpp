#include "platform/worker.hpp"

#include <windows.h>

#include <memory>

namespace infinifusion::platform {
namespace {
struct Worker {
    void (*work)(void*) noexcept;
    void* context;
};
DWORD WINAPI run(void* argument) {
    const auto worker = *std::unique_ptr<Worker>(static_cast<Worker*>(argument));
    worker.work(worker.context);
    return 0;
}
}

std::uint32_t start_worker(void (*work)(void*) noexcept, void* context) {
    auto worker = std::make_unique<Worker>(Worker{work, context});
    const HANDLE thread = ::CreateThread(nullptr, 0, run, worker.get(), 0, nullptr);
    if (!thread)
        return ::GetLastError();
    worker.release();
    ::CloseHandle(thread);
    return 0;
}

std::uint64_t current_thread_id() noexcept {
    return ::GetCurrentThreadId();
}

void sleep_for(std::chrono::milliseconds duration) noexcept {
    if (duration.count() > 0)
        ::Sleep(static_cast<DWORD>(duration.count()));
}

}
