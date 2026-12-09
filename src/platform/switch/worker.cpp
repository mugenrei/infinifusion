#include "platform/worker.hpp"
#include "platform/switch/cxx_runtime.hpp"
#include "platform/switch/game_filesystem.hpp"
#include "runtime/switch/build_descriptor.hpp"

extern "C" {
#include <switch/kernel/svc.h>
#include <switch/result.h>
}

#include <cerrno>
#include <chrono>
#include <cstdlib>
#include <exception>
#include <limits>
#include <new>
#include <utility>

namespace infinifusion::platform {

namespace {
namespace build = runtime::switch_runtime::build;
constexpr std::size_t thread_guard_bytes = 64;
constexpr unsigned char thread_guard = 0xa5;
struct SdkThreadType {
    alignas(16) unsigned char bytes[build::SdkThreads::thread_type_bytes + thread_guard_bytes];
};
using CreateThread = Result (*)(SdkThreadType*, void (*)(void*), void*, void*, u64, s32, s32);
using ThreadCall = void (*)(SdkThreadType*);
CreateThread sdk_create;
ThreadCall sdk_start, sdk_wait, sdk_destroy;

void set_error(PlatformError& error, uint32_t code, const char* message) {
    error.code = code;
    error.message = message;
}

int first_bit(uint64_t mask) {
    return mask ? static_cast<int>(__builtin_ctzll(mask)) : -1;
}

bool guard_intact(const SdkThreadType& thread) {
    for (std::size_t i = build::SdkThreads::thread_type_bytes; i < sizeof(thread.bytes); ++i)
        if (thread.bytes[i] != thread_guard)
            return false;
    return true;
}
}

namespace switch_runtime {
bool bind_sdk_threads(u64 sdk_base) {
    using T = build::SdkThreads;
    u64 create{}, start{}, wait{}, destroy{};
    if (!certified_sdk_entry(sdk_base, T::create_rva, T::create_bytes, sizeof(T::create_bytes), &create) ||
        !certified_sdk_entry(sdk_base, T::start_rva, T::start_bytes, sizeof(T::start_bytes), &start) ||
        !certified_sdk_entry(sdk_base, T::wait_rva, T::wait_bytes, sizeof(T::wait_bytes), &wait) ||
        !certified_sdk_entry(sdk_base, T::destroy_rva, T::destroy_bytes, sizeof(T::destroy_bytes), &destroy))
        return false;
    sdk_create = reinterpret_cast<CreateThread>(create);
    sdk_start = reinterpret_cast<ThreadCall>(start);
    sdk_wait = reinterpret_cast<ThreadCall>(wait);
    sdk_destroy = reinterpret_cast<ThreadCall>(destroy);
    return true;
}
}

struct Worker::Impl {
    static constexpr std::size_t stack_alignment = 0x1000;

    WorkerTask task{};
    void* context{};
    void* stack{};
    std::size_t stack_bytes{};
    SdkThreadType thread{};
    bool created{};
    std::atomic<bool>* stop_requested{};
    std::atomic<uint64_t> thread_id{0};
    std::atomic<bool> finished{false};

    ~Impl() { std::free(stack); }

    static void entry(void* argument) {
        auto* self = static_cast<Impl*>(argument);
        self->thread_id.store(current_thread_id(), std::memory_order_release);
        self->task(self->context, *self->stop_requested);
        switch_runtime::release_current_thread();
        self->finished.store(true, std::memory_order_release);
    }

    void close() {
        sdk_wait(&thread);
        sdk_destroy(&thread);
        created = false;
        std::free(stack);
        stack = nullptr;
        stack_bytes = 0;
        thread_id.store(0, std::memory_order_release);
    }
};

Worker::Worker(std::unique_ptr<Impl> impl) noexcept : impl_(std::move(impl)) {}

std::unique_ptr<Worker> Worker::start(WorkerTask task, void* context, WorkerOptions options,
                                      PlatformError& error) {
    error = {};
    if (!task) {
        set_error(error, EINVAL, "worker task is null");
        return nullptr;
    }
    if (!switch_runtime::module_cxx_runtime_initialized()) {
        set_error(error, EPERM, "module C++ runtime is not initialized");
        return nullptr;
    }
    if (!sdk_create) {
        set_error(error, EPERM, "SDK thread functions are not bound");
        return nullptr;
    }
    if (options.stack_bytes == 0 ||
        options.stack_bytes > std::numeric_limits<std::size_t>::max() - (Impl::stack_alignment - 1)) {
        set_error(error, EINVAL, "worker stack size is invalid");
        return nullptr;
    }
    const std::size_t stack_bytes =
        (options.stack_bytes + Impl::stack_alignment - 1) & ~(Impl::stack_alignment - 1);

    uint64_t allowed_cores{};
    Result result = svcGetInfo(&allowed_cores, InfoType_CoreMask, CUR_PROCESS_HANDLE, 0);
    const int core = first_bit(allowed_cores);
    if (result || core < 0) {
        set_error(error, result ? static_cast<uint32_t>(result) : EINVAL,
                  "svcGetInfo did not provide an allowed core mask");
        return nullptr;
    }

    auto implementation = std::unique_ptr<Impl>(new (std::nothrow) Impl{});
    if (!implementation) {
        set_error(error, ENOMEM, "worker state allocation failed");
        return nullptr;
    }
    implementation->task = task;
    implementation->context = context;
    implementation->stack_bytes = stack_bytes;
    implementation->stack = std::aligned_alloc(Impl::stack_alignment, stack_bytes);
    if (!implementation->stack) {
        set_error(error, ENOMEM, "worker stack allocation failed");
        return nullptr;
    }
    for (auto& byte : implementation->thread.bytes)
        byte = thread_guard;

    auto worker = std::unique_ptr<Worker>(new (std::nothrow) Worker(std::move(implementation)));
    if (!worker) {
        set_error(error, ENOMEM, "worker allocation failed");
        return nullptr;
    }
    auto& impl = *worker->impl_;
    impl.stop_requested = &worker->stop_requested_;
    result = sdk_create(&impl.thread, &Impl::entry, &impl, impl.stack, stack_bytes,
                        build::SdkThreads::default_priority, core);
    if (!guard_intact(impl.thread))
        std::terminate();
    if (result) {
        set_error(error, static_cast<uint32_t>(result), "nn::os::CreateThread failed");
        return nullptr;
    }
    impl.created = true;
    sdk_start(&impl.thread);
    return worker;
}

Worker::~Worker() {
    request_stop();
    if (!impl_ || !impl_->created)
        return;
    if (impl_->thread_id.load(std::memory_order_acquire) == current_thread_id())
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
    if (!impl_ || !impl_->created)
        return true;
    if (impl_->thread_id.load(std::memory_order_acquire) == current_thread_id()) {
        set_error(error, EDEADLK, "worker cannot join itself");
        return false;
    }
    if (timeout.count() < 0 && timeout != std::chrono::milliseconds::max()) {
        set_error(error, EINVAL, "worker join timeout is negative");
        return false;
    }
    const bool infinite = timeout == std::chrono::milliseconds::max();
    const auto started = std::chrono::steady_clock::now();
    while (!impl_->finished.load(std::memory_order_acquire)) {
        if (!infinite && std::chrono::steady_clock::now() - started >= timeout) {
            set_error(error, ETIMEDOUT, "worker join timed out");
            return false;
        }
        sleep_for(std::chrono::milliseconds(1));
    }
    impl_->close();
    return true;
}

uint64_t current_thread_id() noexcept {
    uint64_t id{};
    if (svcGetThreadId(&id, CUR_THREAD_HANDLE) || !id)
        return 0;
    return id;
}

void sleep_for(std::chrono::milliseconds duration) noexcept {
    if (duration.count() <= 0)
        return;
    using Rep = std::chrono::milliseconds::rep;
    constexpr Rep max_milliseconds = std::numeric_limits<int64_t>::max() / 1'000'000;
    const int64_t nanoseconds = duration.count() > max_milliseconds
                                    ? std::numeric_limits<int64_t>::max()
                                    : static_cast<int64_t>(duration.count()) * 1'000'000;
    (void)svcSleepThread(nanoseconds);
}

}
