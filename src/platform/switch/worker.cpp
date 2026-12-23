#include "platform/worker.hpp"
#include "platform/switch/cxx_runtime.hpp"
#include "platform/switch/game_filesystem.hpp"
#include "runtime/switch/build_descriptor.hpp"

extern "C" {
#include <switch/kernel/svc.h>
#include <switch/result.h>
}

#include <cerrno>
#include <cstring>
#include <exception>
#include <memory>

namespace infinifusion::platform {
namespace {
namespace build = runtime::switch_runtime::build;
constexpr std::size_t guard_bytes = 64;
constexpr unsigned char guard = 0xa5;
struct SdkThreadType {
    alignas(16) unsigned char bytes[build::SdkThreads::thread_type_bytes + guard_bytes];
};
Result (*sdk_create)(SdkThreadType*, void (*)(void*), void*, void*, u64, s32, s32);
void (*sdk_start)(SdkThreadType*);

struct Worker {
    alignas(0x1000) unsigned char stack[256 * 1024];
    SdkThreadType thread;
    void (*work)(void*) noexcept;
    void* context;
};
void run(void* argument) {
    const auto* worker = static_cast<const Worker*>(argument);
    worker->work(worker->context);
    switch_runtime::release_current_thread();
}
}

namespace switch_runtime {
bool bind_sdk_threads(u64 sdk_base) {
    using T = build::SdkThreads;
    u64 create{}, start{};
    if (!certified_sdk_entry(sdk_base, T::create_rva, T::create_bytes, sizeof(T::create_bytes), &create) ||
        !certified_sdk_entry(sdk_base, T::start_rva, T::start_bytes, sizeof(T::start_bytes), &start))
        return false;
    sdk_create = reinterpret_cast<decltype(sdk_create)>(create);
    sdk_start = reinterpret_cast<decltype(sdk_start)>(start);
    return true;
}
}

std::uint32_t start_worker(void (*work)(void*) noexcept, void* context) {
    if (!sdk_create)
        return EPERM;
    u64 cores{};
    if (const Result result = svcGetInfo(&cores, InfoType_CoreMask, CUR_PROCESS_HANDLE, 0))
        return result;
    if (!cores)
        return EINVAL;
    auto worker = std::make_unique_for_overwrite<Worker>();
    std::memset(worker->thread.bytes, guard, sizeof(worker->thread.bytes));
    worker->work = work;
    worker->context = context;
    const Result result = sdk_create(&worker->thread, run, worker.get(), worker->stack, sizeof(worker->stack),
                                     build::SdkThreads::default_priority, __builtin_ctzll(cores));
    for (std::size_t i = build::SdkThreads::thread_type_bytes; i < sizeof(worker->thread.bytes); ++i)
        if (worker->thread.bytes[i] != guard)
            std::terminate();
    if (result)
        return result;
    sdk_start(&worker->thread);
    (void)worker.release();
    return 0;
}

std::uint64_t current_thread_id() noexcept {
    u64 id{};
    return svcGetThreadId(&id, CUR_THREAD_HANDLE) ? 0 : id;
}

void sleep_for(std::chrono::milliseconds duration) noexcept {
    if (duration.count() > 0)
        svcSleepThread(duration.count() * 1'000'000);
}

}
