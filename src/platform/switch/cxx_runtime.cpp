#include "cxx_runtime.hpp"

extern "C" {
#include <sys/iosupport.h>
#include <switch/kernel/svc.h>
}
#include <errno.h>
#include <limits.h>
#include <malloc.h>
#include <new>
#include <stddef.h>
#include <time.h>

extern "C" {
void __register_frame(const void*);
extern const unsigned char __module_eh_frame[];
using ModuleInitializer = void (*)();
extern ModuleInitializer __module_init_array_start[], __module_init_array_end[];
__attribute__((visibility("hidden"))) void* __dso_handle = &__dso_handle;
}

extern "C" {
extern unsigned char __module_tdata_start[] __attribute__((visibility("hidden")));
extern unsigned char __module_tdata_end[] __attribute__((visibility("hidden")));
extern unsigned char __module_tbss_end[] __attribute__((visibility("hidden")));
}

extern "C" {
__attribute__((visibility("hidden"))) void* infinifusion_switch_contexts[64];
}

namespace {
constexpr size_t tls_capacity = 4096;
constexpr size_t tls_bias = 16;
static_assert(sizeof(_LOCK_T) == 4 && sizeof(_LOCK_RECURSIVE_T) == 8 && sizeof(_COND_T) == 4);
static_assert(offsetof(_LOCK_RECURSIVE_T, counter) == 4 && sizeof(time_t) == 8);

struct KeyValue {
    void* value;
    uint32_t id;
};
struct Context {
    uint32_t owner;
    bool releasing;
    Context* next;
    KeyValue* values;
    uint32_t value_count;
    struct _reent reent;

    alignas(4096) unsigned char tls[2 * tls_capacity];
};
struct Key {
    uint32_t id;
    void (*destructor)(void*);
};

static_assert(offsetof(Context, owner) == 0 && offsetof(Context, next) == 8 &&
              offsetof(Context, tls) == 4096 && tls_capacity - tls_bias == 0xff0);
constexpr uint32_t bucket_count = sizeof(infinifusion_switch_contexts) / sizeof(void*);
Key* keys;
uint32_t key_count;
uint32_t last_key_id;

struct _reent allocation_reent;
_LOCK_T context_lock;
_LOCK_T key_lock;
_LOCK_RECURSIVE_T malloc_lock;
uint32_t initialized;
size_t tdata_size;
uint32_t module_initialized;

void debug_text(const char* message) {
    if (!message)
        return;
    size_t length = 0;
    while (length < 512 && message[length])
        ++length;
    svcOutputDebugString(message, length);
}

[[noreturn]] void fatal(const char* message) {
    debug_text("[Infinifusion CRT] fatal: ");
    debug_text(message);
    debug_text("\n");
    for (;;)
        svcBreak(BreakReason_Assert, 0, 0);
}

uint32_t thread_id() {
    uintptr_t region;
    asm("mrs %0, tpidrro_el0" : "=r"(region));
    const uintptr_t id = region >> 9;
    if (!id || id > UINT32_MAX)
        fatal("thread identity unavailable or outside lock ABI");
    return static_cast<uint32_t>(id);
}

void spin_acquire(_LOCK_T* lock, uint32_t owner) {
    if (!lock)
        fatal("null lock");
    for (;;) {
        uint32_t expected = 0;
        if (__atomic_compare_exchange_n(lock, &expected, owner, false, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED))
            return;
        if (expected == owner)
            fatal("nonrecursive lock acquired recursively");
        svcSleepThread(1'000);
    }
}

void spin_release(_LOCK_T* lock, uint32_t owner) {
    if (!lock || __atomic_load_n(lock, __ATOMIC_RELAXED) != owner)
        fatal("lock released by nonowner");
    __atomic_store_n(lock, 0, __ATOMIC_RELEASE);
}

Context* bucket(uint32_t id) {
    return static_cast<Context*>(
        __atomic_load_n(&infinifusion_switch_contexts[id % bucket_count], __ATOMIC_ACQUIRE));
}

Context* find_context(uint32_t id, uint32_t owner) {
    for (auto* context = bucket(id); context; context = context->next)
        if (__atomic_load_n(&context->owner, __ATOMIC_RELAXED) == owner)
            return context;
    return nullptr;
}

void prepare_context(Context& context, uint32_t owner) {
    _REENT_INIT_PTR(&context.reent);
    for (auto& byte : context.tls)
        byte = 0;
    auto* image = context.tls + tls_capacity;
    for (size_t i = 0; i < tdata_size; ++i)
        image[i] = __module_tdata_start[i];
    context.releasing = false;
    __atomic_store_n(&context.owner, owner, __ATOMIC_RELEASE);
}

Context& current_context() {
    if (__atomic_load_n(&initialized, __ATOMIC_ACQUIRE) != 1)
        fatal("runtime used before initialization");
    const uint32_t owner = thread_id();
    if (auto* known = find_context(owner, owner))
        return *known;
    spin_acquire(&context_lock, owner);
    Context* context = find_context(owner, 0);
    if (context)
        prepare_context(*context, owner);
    spin_release(&context_lock, owner);
    if (context)
        return *context;

    void* storage = _memalign_r(&allocation_reent, alignof(Context), sizeof(Context));
    if (!storage)
        fatal("module heap exhausted while creating a thread context");
    context = new (storage) Context{};
    prepare_context(*context, owner);
    spin_acquire(&context_lock, owner);
    context->next = bucket(owner);
    __atomic_store_n(&infinifusion_switch_contexts[owner % bucket_count], context, __ATOMIC_RELEASE);
    spin_release(&context_lock, owner);
    return *context;
}

bool find_key(uint32_t id, uint32_t& slot) {
    if (!id)
        return false;
    for (slot = 0; slot < key_count; ++slot)
        if (keys[slot].id == id)
            return true;
    return false;
}

int clock_error(int error) {
    current_context().reent._errno = error;
    return -1;
}

uint64_t counter_frequency() {
    uint64_t frequency;
    asm volatile("mrs %0, cntfrq_el0" : "=r"(frequency));
    if (!frequency)
        fatal("zero architectural counter frequency");
    return frequency;
}

uint64_t counter_ticks() {
    uint64_t ticks;
    asm volatile("isb; mrs %0, cntpct_el0" : "=r"(ticks)::"memory");
    return ticks;
}

uint64_t elapsed_nanoseconds(uint64_t start, uint64_t frequency) {

    const auto elapsed = static_cast<unsigned __int128>(counter_ticks() - start) * 1'000'000'000 / frequency;
    return elapsed > UINT64_MAX ? UINT64_MAX : static_cast<uint64_t>(elapsed);
}

int wait_for_sequence(_COND_T* condition, uint32_t sequence, uint64_t timeout_ns, uint64_t start,
                      uint64_t frequency) {
    constexpr uint64_t poll_ns = 100'000;
    for (;;) {
        if (__atomic_load_n(condition, __ATOMIC_ACQUIRE) != sequence)
            return 0;
        uint64_t sleep_ns = poll_ns;
        if (timeout_ns != UINT64_MAX) {
            const uint64_t elapsed = elapsed_nanoseconds(start, frequency);
            if (elapsed >= timeout_ns)
                return ETIMEDOUT;
            const uint64_t remaining = timeout_ns - elapsed;
            if (remaining < sleep_ns)
                sleep_ns = remaining;
        }
        svcSleepThread(static_cast<s64>(sleep_ns));
    }
}
}

namespace infinifusion::platform::switch_runtime {
bool initialize_cxx_runtime() {
    const uint32_t owner = thread_id();
    spin_acquire(&context_lock, owner);
    if (__atomic_load_n(&initialized, __ATOMIC_RELAXED) == 1) {
        spin_release(&context_lock, owner);
        current_context();
        return true;
    }
    const uintptr_t begin = reinterpret_cast<uintptr_t>(__module_tdata_start);
    const uintptr_t data_end = reinterpret_cast<uintptr_t>(__module_tdata_end);
    const uintptr_t end = reinterpret_cast<uintptr_t>(__module_tbss_end);
    if ((begin & (tls_capacity - 1)) || data_end < begin || end < data_end || end - begin > tls_capacity) {
        spin_release(&context_lock, owner);
        debug_text("[Infinifusion CRT] invalid/oversized module TLS image\n");
        return false;
    }
    tdata_size = data_end - begin;
    __atomic_store_n(&initialized, 1, __ATOMIC_RELEASE);
    spin_release(&context_lock, owner);
    current_context();
    return true;
}

bool initialize_module_cxx_runtime() {
    if (__atomic_load_n(&module_initialized, __ATOMIC_ACQUIRE) == 1)
        return true;
    if (!initialize_cxx_runtime())
        return false;
    constexpr char bridge[] = "INFINIFUSION_SWITCH CXX_INIT owned runtime ready\n";
    svcOutputDebugString(bridge, sizeof(bridge) - 1);

    __register_frame(__module_eh_frame);
    constexpr char unwind[] = "INFINIFUSION_SWITCH CXX_INIT frame registration complete\n";
    svcOutputDebugString(unwind, sizeof(unwind) - 1);
    for (auto* init = __module_init_array_start; init != __module_init_array_end; ++init)
        (*init)();
    constexpr char constructors[] = "INFINIFUSION_SWITCH CXX_INIT constructor arrays complete\n";
    svcOutputDebugString(constructors, sizeof(constructors) - 1);
    __atomic_store_n(&module_initialized, 1, __ATOMIC_RELEASE);
    return true;
}

void release_current_thread() {
    const uint32_t owner = thread_id();
    spin_acquire(&context_lock, owner);
    Context* context = find_context(owner, owner);
    if (!context) {
        spin_release(&context_lock, owner);
        return;
    }
    if (context->releasing)
        fatal("recursive thread-context release");
    context->releasing = true;
    spin_release(&context_lock, owner);

    for (unsigned pass = 0; pass < PTHREAD_DESTRUCTOR_ITERATIONS; ++pass) {
        for (uint32_t slot = 0;; ++slot) {
            void (*destructor)(void*) = nullptr;
            void* value = nullptr;
            spin_acquire(&key_lock, owner);
            if (slot >= context->value_count) {
                spin_release(&key_lock, owner);
                break;
            }
            auto& stored = context->values[slot];
            if (stored.id && slot < key_count && keys[slot].id == stored.id) {
                destructor = keys[slot].destructor;
                value = stored.value;
            }
            stored = {};
            spin_release(&key_lock, owner);
            if (value && destructor)
                destructor(value);
        }
    }
    spin_acquire(&key_lock, owner);
    _free_r(&context->reent, context->values);
    context->values = nullptr;
    context->value_count = 0;
    spin_release(&key_lock, owner);
    _reclaim_reent(&context->reent);
    spin_acquire(&context_lock, owner);
    context->releasing = false;
    __atomic_store_n(&context->owner, 0, __ATOMIC_RELEASE);
    spin_release(&context_lock, owner);
}
}

extern "C" {
__attribute__((visibility("hidden"))) void* infinifusion_switch_tls_base() {
    auto& context = current_context();
    return context.tls + tls_capacity - tls_bias;
}

struct _reent* __syscall_getreent() {
    return &current_context().reent;
}

void __syscall_lock_init(_LOCK_T* lock) {
    if (!lock)
        fatal("null lock initialization");
    __atomic_store_n(lock, 0, __ATOMIC_RELAXED);
}
void __syscall_lock_acquire(_LOCK_T* lock) {
    spin_acquire(lock, thread_id());
}
int __syscall_lock_try_acquire(_LOCK_T* lock) {
    if (!lock)
        fatal("null try lock");
    uint32_t expected = 0;
    return __atomic_compare_exchange_n(lock, &expected, thread_id(), false, __ATOMIC_ACQUIRE,
                                       __ATOMIC_RELAXED)
               ? 0
               : EBUSY;
}
void __syscall_lock_release(_LOCK_T* lock) {
    spin_release(lock, thread_id());
}
void __syscall_lock_close(_LOCK_T* lock) {
    if (!lock || __atomic_load_n(lock, __ATOMIC_RELAXED))
        fatal("closing null or owned lock");
}
void __syscall_lock_init_recursive(_LOCK_RECURSIVE_T* lock) {
    if (!lock)
        fatal("null recursive lock initialization");
    lock->counter = 0;
    __atomic_store_n(&lock->lock, 0, __ATOMIC_RELAXED);
}
int __syscall_lock_try_acquire_recursive(_LOCK_RECURSIVE_T* lock) {
    if (!lock)
        fatal("null recursive try lock");
    const uint32_t owner = thread_id();
    if (__atomic_load_n(&lock->lock, __ATOMIC_RELAXED) != owner) {
        uint32_t expected = 0;
        if (!__atomic_compare_exchange_n(&lock->lock, &expected, owner, false, __ATOMIC_ACQUIRE,
                                         __ATOMIC_RELAXED))
            return EBUSY;
        if (lock->counter)
            fatal("recursive lock has unowned depth");
    }
    if (lock->counter == UINT32_MAX)
        fatal("recursive lock depth overflow");
    ++lock->counter;
    return 0;
}
void __syscall_lock_acquire_recursive(_LOCK_RECURSIVE_T* lock) {
    while (__syscall_lock_try_acquire_recursive(lock))
        svcSleepThread(1'000);
}
void __syscall_lock_release_recursive(_LOCK_RECURSIVE_T* lock) {
    const uint32_t owner = thread_id();
    if (!lock || __atomic_load_n(&lock->lock, __ATOMIC_RELAXED) != owner || !lock->counter)
        fatal("recursive lock released by nonowner or without depth");
    if (--lock->counter == 0)
        __atomic_store_n(&lock->lock, 0, __ATOMIC_RELEASE);
}
void __syscall_lock_close_recursive(_LOCK_RECURSIVE_T* lock) {
    if (!lock || __atomic_load_n(&lock->lock, __ATOMIC_RELAXED) || lock->counter)
        fatal("closing null or owned recursive lock");
}
void __syscall_malloc_lock(struct _reent*) {
    __syscall_lock_acquire_recursive(&malloc_lock);
}
void __syscall_malloc_unlock(struct _reent*) {
    __syscall_lock_release_recursive(&malloc_lock);
}

int __syscall_cond_signal(_COND_T* condition) {
    if (!condition)
        return EINVAL;

    __atomic_add_fetch(condition, 1, __ATOMIC_RELEASE);
    return 0;
}
int __syscall_cond_broadcast(_COND_T* condition) {
    return __syscall_cond_signal(condition);
}

int __syscall_cond_wait(_COND_T* condition, _LOCK_T* lock, uint64_t timeout_ns) {
    if (!condition || !lock)
        return EINVAL;
    const uint32_t owner = thread_id();
    if (__atomic_load_n(lock, __ATOMIC_RELAXED) != owner)
        return EPERM;
    const uint32_t sequence = __atomic_load_n(condition, __ATOMIC_ACQUIRE);
    const uint64_t frequency = timeout_ns == UINT64_MAX ? 0 : counter_frequency();
    const uint64_t start = timeout_ns == UINT64_MAX ? 0 : counter_ticks();

    spin_release(lock, owner);
    const int result = wait_for_sequence(condition, sequence, timeout_ns, start, frequency);
    spin_acquire(lock, owner);
    return result;
}

int __syscall_cond_wait_recursive(_COND_T* condition, _LOCK_RECURSIVE_T* lock, uint64_t timeout_ns) {
    if (!condition || !lock)
        return EINVAL;
    const uint32_t owner = thread_id();
    if (__atomic_load_n(&lock->lock, __ATOMIC_RELAXED) != owner || !lock->counter)
        return EPERM;
    const uint32_t depth = lock->counter;
    const uint32_t sequence = __atomic_load_n(condition, __ATOMIC_ACQUIRE);
    const uint64_t frequency = timeout_ns == UINT64_MAX ? 0 : counter_frequency();
    const uint64_t start = timeout_ns == UINT64_MAX ? 0 : counter_ticks();
    lock->counter = 0;
    spin_release(&lock->lock, owner);
    const int result = wait_for_sequence(condition, sequence, timeout_ns, start, frequency);
    spin_acquire(&lock->lock, owner);
    if (lock->counter)
        fatal("recursive condition reacquired with unowned depth");
    lock->counter = depth;
    return result;
}

void __syscall_cond_close(_COND_T* condition) {
    if (!condition)
        fatal("closing null condition");

}

int __syscall_tls_create(uint32_t* result, void (*destructor)(void*)) {
    if (!result)
        return EINVAL;
    auto& context = current_context();
    const uint32_t owner = thread_id();
    spin_acquire(&key_lock, owner);

    if (last_key_id == UINT32_MAX) {
        spin_release(&key_lock, owner);
        return EAGAIN;
    }
    uint32_t slot = 0;
    while (slot < key_count && keys[slot].id)
        ++slot;
    if (slot == key_count) {
        auto* grown = static_cast<Key*>(_realloc_r(&context.reent, keys, (size_t{key_count} + 1) * sizeof(Key)));
        if (!grown) {
            spin_release(&key_lock, owner);
            return ENOMEM;
        }
        keys = grown;
        keys[key_count++] = {};
    }
    keys[slot] = {++last_key_id, destructor};
    *result = keys[slot].id;
    spin_release(&key_lock, owner);
    return 0;
}
int __syscall_tls_set(uint32_t encoded, const void* value) {
    auto& context = current_context();
    const uint32_t owner = thread_id();
    spin_acquire(&key_lock, owner);
    uint32_t slot;
    int error = find_key(encoded, slot) ? 0 : EINVAL;
    if (!error && slot >= context.value_count) {
        auto* grown = static_cast<KeyValue*>(
            _realloc_r(&context.reent, context.values, (size_t{slot} + 1) * sizeof(KeyValue)));
        if (grown) {
            for (uint32_t i = context.value_count; i <= slot; ++i)
                grown[i] = {};
            context.values = grown;
            context.value_count = slot + 1;
        } else
            error = ENOMEM;
    }
    if (!error)
        context.values[slot] = {const_cast<void*>(value), encoded};
    spin_release(&key_lock, owner);
    return error;
}
void* __syscall_tls_get(uint32_t encoded) {
    auto& context = current_context();
    const uint32_t owner = thread_id();
    spin_acquire(&key_lock, owner);
    uint32_t slot;
    void* value = nullptr;
    if (find_key(encoded, slot) && slot < context.value_count && context.values[slot].id == encoded)
        value = context.values[slot].value;
    spin_release(&key_lock, owner);
    return value;
}
int __syscall_tls_delete(uint32_t encoded) {
    const uint32_t owner = thread_id();
    spin_acquire(&key_lock, owner);
    uint32_t slot;
    const bool valid = find_key(encoded, slot);
    if (valid)
        keys[slot] = {};
    spin_release(&key_lock, owner);
    return valid ? 0 : EINVAL;
}

int __syscall_clock_gettime(clockid_t clock, struct timespec* result) {
    if (!result)
        return clock_error(EFAULT);
    if (clock != CLOCK_MONOTONIC)
        return clock_error(ENOSYS);
    const uint64_t frequency = counter_frequency();
    const uint64_t ticks = counter_ticks();
    const uint64_t seconds = ticks / frequency;
    if (seconds > static_cast<uint64_t>(INT64_MAX))
        return clock_error(EOVERFLOW);
    result->tv_sec = static_cast<time_t>(seconds);
    result->tv_nsec =
        static_cast<long>((static_cast<unsigned __int128>(ticks % frequency) * 1'000'000'000) / frequency);
    return 0;
}
int __syscall_clock_getres(clockid_t clock, struct timespec* result) {
    if (clock != CLOCK_MONOTONIC)
        return clock_error(ENOSYS);
    if (!result)
        return 0;
    const uint64_t frequency = counter_frequency();
    const uint64_t ns = 1'000'000'000 / frequency + (1'000'000'000 % frequency != 0);
    result->tv_sec = static_cast<time_t>(ns / 1'000'000'000);
    result->tv_nsec = static_cast<long>(ns % 1'000'000'000);
    return 0;
}
int __syscall_clock_settime(clockid_t, const struct timespec*) {
    return clock_error(ENOSYS);
}

void __syscall_abort() {
    fatal("abort");
}
void __syscall_assert_func(const char* file, int, const char* function, const char* expression) {
    debug_text("[Infinifusion CRT] assertion: ");
    debug_text(file);
    debug_text(" ");
    debug_text(function);
    debug_text(" ");
    debug_text(expression);
    debug_text("\n");
    fatal("assertion failed");
}
void __syscall_exit(int status) {
    char text[] = "[Infinifusion CRT] exit status 0x00000000\n";
    constexpr char hex[] = "0123456789abcdef";
    const uint32_t value = static_cast<uint32_t>(status);
    constexpr size_t start = sizeof(text) - 10;
    for (unsigned i = 0; i < 8; ++i)
        text[start + i] = hex[(value >> (28 - i * 4)) & 15];
    debug_text(text);
    fatal("module exit requested");
}
}
