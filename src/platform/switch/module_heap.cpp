#include "platform/switch/cxx_runtime.hpp"
#include "platform/switch/game_filesystem.hpp"
#include "runtime/switch/build_descriptor.hpp"

extern "C" {
#include <switch/kernel/svc.h>
}

#include <cerrno>
#include <cstdint>
#include <cstring>
#include <exception>
#include <new>
#include <sys/reent.h>

namespace {
namespace switch_runtime = infinifusion::platform::switch_runtime;
using Memory = infinifusion::runtime::switch_runtime::build::SdkMemory;

constexpr std::size_t bootstrap_bytes = 1024 * 1024;
alignas(4096) unsigned char bootstrap[bootstrap_bytes];

constexpr std::size_t guard_bytes = 64;
constexpr unsigned char guard = 0xa5;
constexpr std::uint32_t growth_disabled = 2;

struct Sdk {
    bool (*enabled)();
    Result (*allocate_region)(std::uintptr_t*, std::size_t);
    Result (*allocate_pages)(std::uintptr_t, std::size_t);
    Result (*free_pages)(std::uintptr_t, std::size_t);
    Result (*free_region)(std::uintptr_t);
    void (*construct)(void*);
    void (*initialize)(void*, void*, std::size_t, bool);
    void (*finalize)(void*);
    void* (*allocate)(void*, std::size_t, std::size_t);
    void (*free)(void*, void*);
    std::size_t (*free_size)(const void*);
    std::size_t (*size_of)(const void*, const void*);
} sdk;

struct Region {
    alignas(16) unsigned char allocator[Memory::allocator_bytes + guard_bytes];
    std::uintptr_t base;
    std::size_t size;
    std::size_t allocations;
    Region* next;
};
static_assert(sizeof(Region) <= Memory::page_bytes);

struct alignas(16) Header {
    std::uintptr_t first;
    std::uintptr_t second;
};
static_assert(sizeof(Header) == 16);
constexpr std::uintptr_t chunk_free = 0, chunk_used = 1, chunk_redirect = 2;

bool regions_bound;
Region* regions;
std::uint64_t region_count, region_bytes;
std::uint64_t bootstrap_used, bootstrap_peak;
bool bootstrap_ready;
std::uint32_t growth_error;
std::uint32_t lock_word;
switch_runtime::HeapUsage failure_usage;
std::uint64_t failure_count, failed_size;

struct Lock {
    Lock() {
        std::uint32_t expected = 0;
        while (!__atomic_compare_exchange_n(&lock_word, &expected, 1, false, __ATOMIC_ACQUIRE,
                                            __ATOMIC_RELAXED)) {
            expected = 0;
            svcSleepThread(1'000);
        }
    }
    ~Lock() { __atomic_store_n(&lock_word, 0, __ATOMIC_RELEASE); }
};

constexpr std::size_t round16(std::size_t value) {
    return (value + 15) & ~std::size_t{15};
}
std::size_t round_page(std::size_t value) {
    return (value + Memory::page_bytes - 1) & ~(Memory::page_bytes - 1);
}
bool in_bootstrap(const void* memory) {
    const auto address = reinterpret_cast<std::uintptr_t>(memory);
    return address >= reinterpret_cast<std::uintptr_t>(bootstrap) &&
           address < reinterpret_cast<std::uintptr_t>(bootstrap + bootstrap_bytes);
}
Header* header_of(void* memory) {
    return static_cast<Header*>(memory) - 1;
}

void* bootstrap_allocate(std::size_t size, std::size_t alignment) {
    if (!bootstrap_ready) {
        *reinterpret_cast<Header*>(bootstrap) = {bootstrap_bytes, chunk_free};
        bootstrap_ready = true;
    }
    const std::size_t extra = alignment > 16 ? alignment : 0;
    if (size > bootstrap_bytes || extra > bootstrap_bytes - size)
        return nullptr;
    const std::size_t need = sizeof(Header) + round16(size + extra);
    for (unsigned char* cursor = bootstrap; cursor < bootstrap + bootstrap_bytes;) {
        auto* chunk = reinterpret_cast<Header*>(cursor);
        if (chunk->second == chunk_free) {
            for (unsigned char* next = cursor + chunk->first; next < bootstrap + bootstrap_bytes;) {
                auto* following = reinterpret_cast<Header*>(next);
                if (following->second != chunk_free)
                    break;
                chunk->first += following->first;
                next += following->first;
            }
            if (chunk->first >= need) {
                if (chunk->first - need >= 2 * sizeof(Header)) {
                    *reinterpret_cast<Header*>(cursor + need) = {chunk->first - need, chunk_free};
                    chunk->first = need;
                }
                chunk->second = chunk_used;
                bootstrap_used += chunk->first;
                if (bootstrap_used > bootstrap_peak)
                    bootstrap_peak = bootstrap_used;
                auto* memory = cursor + sizeof(Header);
                if (!extra)
                    return memory;
                auto* aligned = reinterpret_cast<unsigned char*>(
                    (reinterpret_cast<std::uintptr_t>(memory) + sizeof(Header) + alignment - 1) & ~(alignment - 1));
                *header_of(aligned) = {static_cast<std::uintptr_t>(aligned - cursor), chunk_redirect};
                return aligned;
            }
        }
        cursor += chunk->first;
    }
    return nullptr;
}
Header* bootstrap_chunk(void* memory) {
    auto* header = header_of(memory);
    return header->second == chunk_redirect
               ? reinterpret_cast<Header*>(static_cast<unsigned char*>(memory) - header->first)
               : header;
}
std::size_t bootstrap_usable(void* memory) {
    const auto* chunk = bootstrap_chunk(memory);
    return reinterpret_cast<const unsigned char*>(chunk) + chunk->first - static_cast<unsigned char*>(memory);
}
void bootstrap_free(void* memory) {
    auto* chunk = bootstrap_chunk(memory);
    bootstrap_used -= chunk->first;
    chunk->second = chunk_free;
}

bool guard_intact(const Region& region) {
    for (std::size_t i = Memory::allocator_bytes; i < sizeof(region.allocator); ++i)
        if (region.allocator[i] != guard)
            return false;
    return true;
}

std::uintptr_t reserve(std::size_t size) {
    std::uintptr_t base{};
    growth_error = sdk.allocate_region(&base, size);
    if (growth_error)
        return 0;
    growth_error = sdk.allocate_pages(base, size);
    if (growth_error) {
        sdk.free_region(base);
        return 0;
    }
    return base;
}

Region* add_region(std::size_t request) {
    if (!sdk.enabled())
        return growth_error = growth_disabled, nullptr;
    if (request > SIZE_MAX / 2)
        return nullptr;
    const auto whole = [](std::size_t bytes) {
        return round_page(bytes + Memory::page_bytes + Memory::allocator_minimum_bytes);
    };
    const std::size_t least = whole(request), doubled = whole(bootstrap_bytes + region_bytes);
    std::size_t size = doubled > least ? doubled : least;
    std::uintptr_t base = reserve(size);
    if (!base && size > least)
        base = reserve(size = least);
    if (!base)
        return nullptr;
    auto* region = reinterpret_cast<Region*>(base);
    std::memset(region->allocator, guard, sizeof(region->allocator));
    sdk.construct(region->allocator);
    sdk.initialize(region->allocator, reinterpret_cast<void*>(base + Memory::page_bytes), size - Memory::page_bytes,
                   false);
    if (!guard_intact(*region))
        std::terminate();
    region->allocations = 0;
    region->base = base;
    region->size = size;

    region->next = nullptr;
    Region** tail = &regions;
    while (*tail)
        tail = &(*tail)->next;
    *tail = region;
    ++region_count;
    region_bytes += size;
    return region;
}

void release_region(Region* region) {
    for (Region** link = &regions; *link; link = &(*link)->next)
        if (*link == region) {
            *link = region->next;
            break;
        }
    --region_count;
    region_bytes -= region->size;
    const auto base = region->base, size = region->size;
    sdk.finalize(region->allocator);
    sdk.free_pages(base, size);
    sdk.free_region(base);
}

void* region_allocate(Region* region, std::size_t size, std::size_t alignment) {
    void* block = sdk.allocate(region->allocator, size + alignment, alignment);
    if (!block)
        return nullptr;
    void* memory = static_cast<unsigned char*>(block) + alignment;
    *header_of(memory) = {reinterpret_cast<std::uintptr_t>(region), reinterpret_cast<std::uintptr_t>(block)};
    ++region->allocations;
    return memory;
}

void* regions_allocate(std::size_t size, std::size_t alignment) {
    if (alignment < sizeof(Header))
        alignment = sizeof(Header);
    if (size > SIZE_MAX - alignment)
        return nullptr;
    for (Region* region = regions; region; region = region->next)
        if (void* memory = region_allocate(region, size, alignment))
            return memory;
    Region* region = add_region(size + alignment);
    return region ? region_allocate(region, size, alignment) : nullptr;
}

std::size_t region_usable(void* memory) {
    const Header header = *header_of(memory);
    const auto* region = reinterpret_cast<const Region*>(header.first);
    return sdk.size_of(region->allocator, reinterpret_cast<const void*>(header.second)) -
           (reinterpret_cast<std::uintptr_t>(memory) - header.second);
}

void region_free(void* memory) {
    const Header header = *header_of(memory);
    auto* region = reinterpret_cast<Region*>(header.first);
    sdk.free(region->allocator, reinterpret_cast<void*>(header.second));

    if (!--region->allocations && region_count > 1)
        release_region(region);
}

void record_failure(std::size_t size) {
    failure_usage = switch_runtime::heap_report().now;
    __atomic_store_n(&failed_size, size, __ATOMIC_RELAXED);
    __atomic_add_fetch(&failure_count, 1, __ATOMIC_RELAXED);
    if (!regions_bound)
        svcOutputDebugString("[Infinifusion heap] bootstrap block exhausted before regions were bound\n", 72);
}

void* heap_allocate(std::size_t size, std::size_t alignment) {
    if (!size)
        size = 1;
    if (alignment < 16)
        alignment = 16;
    if (alignment & (alignment - 1))
        return nullptr;
    void* memory;
    {
        Lock lock;
        memory = regions_bound ? regions_allocate(size, alignment) : bootstrap_allocate(size, alignment);
    }
    if (!memory)
        record_failure(size);
    return memory;
}

void heap_free(void* memory) {
    if (!memory)
        return;
    Lock lock;
    if (in_bootstrap(memory))
        bootstrap_free(memory);
    else
        region_free(memory);
}

std::size_t heap_usable(void* memory) {
    if (!memory)
        return 0;
    Lock lock;
    return in_bootstrap(memory) ? bootstrap_usable(memory) : region_usable(memory);
}

void* heap_reallocate(void* memory, std::size_t size) {
    if (!memory)
        return heap_allocate(size, 16);
    if (!size) {
        heap_free(memory);
        return nullptr;
    }
    const std::size_t usable = heap_usable(memory);
    if (size <= usable && (!regions_bound || !in_bootstrap(memory)))
        return memory;
    void* moved = heap_allocate(size, 16);
    if (!moved)
        return nullptr;
    std::memcpy(moved, memory, usable < size ? usable : size);
    heap_free(memory);
    return moved;
}

void* allocate_or_throw(std::size_t size, std::size_t alignment) {
    for (;;) {
        if (void* memory = heap_allocate(size, alignment))
            return memory;
        auto handler = std::get_new_handler();
        if (!handler)
            throw std::bad_alloc();
        handler();
    }
}

template <class Function> bool bind(std::uint64_t sdk_base, std::uint64_t rva, const std::uint8_t* bytes,
                                    unsigned size, Function& function) {
    std::uint64_t address{};
    if (!switch_runtime::certified_sdk_entry(sdk_base, rva, bytes, size, &address))
        return false;
    function = reinterpret_cast<Function>(address);
    return true;
}
}

namespace infinifusion::platform::switch_runtime {
bool bind_sdk_memory(std::uint64_t sdk_base) {
    using T = Memory;
    Sdk bound{};
#define IF_BIND(field, name) bind(sdk_base, T::name##_rva, T::name##_bytes, sizeof(T::name##_bytes), bound.field)
    if (!IF_BIND(enabled, enabled) || !IF_BIND(allocate_region, allocate_region) ||
        !IF_BIND(allocate_pages, allocate_pages) || !IF_BIND(free_pages, free_pages) ||
        !IF_BIND(free_region, free_region) || !IF_BIND(construct, allocator_construct) ||
        !IF_BIND(initialize, allocator_initialize) || !IF_BIND(finalize, allocator_finalize) ||
        !IF_BIND(allocate, allocator_allocate) || !IF_BIND(free, allocator_free) ||
        !IF_BIND(free_size, allocator_free_size) || !IF_BIND(size_of, allocator_size_of))
        return false;
#undef IF_BIND
    Lock lock;
    sdk = bound;
    regions_bound = true;
    return true;
}

HeapReport heap_report() {
    HeapUsage usage{};
    {
        Lock lock;
        usage.bootstrap = bootstrap_bytes;
        usage.bootstrap_used = bootstrap_used;
        usage.bootstrap_peak = bootstrap_peak;
        usage.regions = region_count;
        usage.region_bytes = region_bytes;
        for (const Region* region = regions; region; region = region->next)
            usage.region_free += sdk.free_size(region->allocator);
        usage.regions_bound = regions_bound;
        usage.growth_error = growth_error;
    }
    return {usage, failure_usage, __atomic_load_n(&failure_count, __ATOMIC_RELAXED),
            __atomic_load_n(&failed_size, __ATOMIC_RELAXED)};
}
}

extern "C" {
void* _malloc_r(struct _reent* reent, std::size_t size) {
    void* memory = heap_allocate(size, 16);
    if (!memory)
        reent->_errno = ENOMEM;
    return memory;
}
void _free_r(struct _reent*, void* memory) {
    heap_free(memory);
}
void* _realloc_r(struct _reent* reent, void* memory, std::size_t size) {
    void* moved = heap_reallocate(memory, size);
    if (!moved && size)
        reent->_errno = ENOMEM;
    return moved;
}
void* _calloc_r(struct _reent* reent, std::size_t count, std::size_t size) {
    if (size && count > SIZE_MAX / size) {
        reent->_errno = ENOMEM;
        return nullptr;
    }
    void* memory = _malloc_r(reent, count * size);
    if (memory)
        std::memset(memory, 0, count * size);
    return memory;
}
void* _memalign_r(struct _reent* reent, std::size_t alignment, std::size_t size) {
    void* memory = heap_allocate(size, alignment);
    if (!memory)
        reent->_errno = alignment & (alignment - 1) ? EINVAL : ENOMEM;
    return memory;
}
std::size_t _malloc_usable_size_r(struct _reent*, void* memory) {
    return heap_usable(memory);
}
void* malloc(std::size_t size) {
    return _malloc_r(_REENT, size);
}
void free(void* memory) {
    heap_free(memory);
}
void* realloc(void* memory, std::size_t size) {
    return _realloc_r(_REENT, memory, size);
}
void* calloc(std::size_t count, std::size_t size) {
    return _calloc_r(_REENT, count, size);
}
void* memalign(std::size_t alignment, std::size_t size) {
    return _memalign_r(_REENT, alignment, size);
}
void* aligned_alloc(std::size_t alignment, std::size_t size) {
    return _memalign_r(_REENT, alignment, size);
}
int posix_memalign(void** result, std::size_t alignment, std::size_t size) {
    if (!result || alignment < sizeof(void*) || (alignment & (alignment - 1)))
        return EINVAL;
    void* memory = heap_allocate(size, alignment);
    if (!memory)
        return ENOMEM;
    *result = memory;
    return 0;
}
std::size_t malloc_usable_size(void* memory) {
    return heap_usable(memory);
}
}

void* operator new(std::size_t size) {
    return allocate_or_throw(size, 16);
}
void* operator new(std::size_t size, std::align_val_t alignment) {
    return allocate_or_throw(size, static_cast<std::size_t>(alignment));
}
void operator delete(void* memory) noexcept {
    heap_free(memory);
}
void operator delete(void* memory, std::size_t) noexcept {
    heap_free(memory);
}
void operator delete(void* memory, std::align_val_t) noexcept {
    heap_free(memory);
}
void operator delete(void* memory, std::size_t, std::align_val_t) noexcept {
    heap_free(memory);
}
