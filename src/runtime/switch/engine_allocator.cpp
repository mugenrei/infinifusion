#include "runtime/switch/engine_bindings.hpp"
#include "runtime/switch/build_descriptor.hpp"
#include "runtime/switch/object_access.hpp"
#include "platform/services.hpp"
#include <array>

namespace infinifusion::runtime::switch_runtime {
namespace {

static_assert(sizeof(std::uintptr_t) == sizeof(std::uint64_t));

bool pointer(const void* value) noexcept {
    const auto address = reinterpret_cast<std::uintptr_t>(value);
    return address && address < build::MainImage::max_address && !(address & 7);
}

template <std::size_t N>
bool anchor(std::uintptr_t address, const std::array<std::uint8_t, N>& expected) noexcept {
    platform::MemoryRegion region{};
    std::uint32_t error{};
    if ((address & 3) || !platform::query_memory(reinterpret_cast<const void*>(address), region, error) ||
        !region.executable || address < region.base || address - region.base > region.size ||
        N > region.size - (address - region.base))
        return false;
    std::array<std::uint8_t, N> actual{};
    return platform::safe_copy(reinterpret_cast<const void*>(address), actual.data(), N) &&
           actual == expected;
}

using Malloc = void* (*)(void*, std::size_t, std::uint32_t);
using Realloc = void* (*)(void*, void*, std::size_t, std::uint32_t);
using Free = void (*)(void*, void*);

class EngineAllocator final : public unreal::EngineAllocator {
    std::uintptr_t base_{};
    ObjectAccess access_;
    bool valid_base_{};

    void* at(std::uintptr_t rva) const noexcept { return reinterpret_cast<void*>(base_ + rva); }

    bool routes(void* allocator, bool wrapper, void*& vtable, void*& reallocate, void*& allocate,
                void*& release) const noexcept {
        if (!pointer(allocator))
            return false;
        const auto table = platform::safe_read<void*>(allocator);
        if (!table ||
            *table != at(wrapper ? build::Allocator::wrapper_vtable_rva : build::Allocator::base_vtable_rva))
            return false;
        const auto malloc_entry = platform::safe_read_at<void*>(*table, build::Allocator::malloc_slot);
        const auto realloc_entry = platform::safe_read_at<void*>(*table, build::Allocator::realloc_slot);
        const auto free_entry = platform::safe_read_at<void*>(*table, build::Allocator::free_slot);
        if (!malloc_entry || !realloc_entry || !free_entry ||
            *malloc_entry !=
                at(wrapper ? build::Allocator::wrapper_malloc_rva : build::Allocator::malloc_rva) ||
            *realloc_entry !=
                at(wrapper ? build::Allocator::wrapper_realloc_rva : build::Allocator::realloc_rva) ||
            *free_entry != at(wrapper ? build::Allocator::wrapper_free_rva : build::Allocator::free_rva))
            return false;
        vtable = *table;
        reallocate = *realloc_entry;
        allocate = *malloc_entry;
        release = *free_entry;
        return true;
    }

    bool identity(Certificate& result) const noexcept {
        result = {};
        const auto allocator = platform::safe_read<void*>(at(build::Allocator::global_rva));
        if (!allocator || !pointer(*allocator))
            return false;
        result.allocator = *allocator;
        const auto table = platform::safe_read<void*>(*allocator);
        if (!table)
            return false;
        const bool wrapper = *table == at(build::Allocator::wrapper_vtable_rva);
        if (!routes(*allocator, wrapper, result.vtable, result.function, result.malloc_function,
                    result.free_function))
            return false;
        if (wrapper) {
            const auto underlying = platform::safe_read_at<void*>(*allocator, build::Allocator::underlying);
            if (!underlying || *underlying == *allocator ||
                !routes(*underlying, false, result.underlying_vtable, result.underlying_function,
                        result.underlying_malloc, result.underlying_free))
                return false;
            result.underlying = *underlying;
        }
        return true;
    }

public:
    explicit EngineAllocator(std::uint64_t certified_main_base) noexcept
        : base_(static_cast<std::uintptr_t>(certified_main_base)), access_(certified_main_base),
          valid_base_(certified_main_base && certified_main_base < build::MainImage::max_address -
                                                                       build::Allocator::global_rva -
                                                                       sizeof(void*)) {}

    bool certify(Certificate& result) noexcept override {
        result = {};

        if (!valid_base_ || !access_.game_thread())
            return false;
        Certificate current{}, confirmed{};
        if (!identity(current) ||
            !anchor(base_ + build::Allocator::malloc_rva, build::Allocator::malloc_bytes) ||
            !anchor(base_ + build::Allocator::malloc_slow_rva, build::Allocator::malloc_slow_bytes) ||
            !anchor(base_ + build::Allocator::realloc_rva, build::Allocator::realloc_bytes) ||
            !anchor(base_ + build::Allocator::free_rva, build::Allocator::free_bytes))
            return false;
        if (current.underlying &&
            (!anchor(base_ + build::Allocator::wrapper_malloc_rva, build::Allocator::wrapper_malloc_bytes) ||
             !anchor(base_ + build::Allocator::wrapper_realloc_rva,
                     build::Allocator::wrapper_realloc_bytes) ||
             !anchor(base_ + build::Allocator::wrapper_free_rva, build::Allocator::wrapper_free_bytes)))
            return false;
        if (!identity(confirmed) || current != confirmed)
            return false;
        result = current;
        return true;
    }

    bool unchanged(const Certificate& expected) noexcept override {
        Certificate current{};
        return certify(current) && current == expected;
    }

    bool resize(const Certificate& expected, void* owned, std::size_t bytes, void** result,
                std::uint32_t alignment) noexcept override {
        if (!result || (alignment && (alignment & (alignment - 1))) || !unchanged(expected))
            return false;
        if (!bytes) {
            if (owned)
                reinterpret_cast<Free>(expected.free_function)(expected.allocator, owned);
            *result = nullptr;
            return true;
        }

        void* returned =
            owned ? reinterpret_cast<Realloc>(expected.function)(expected.allocator, owned, bytes, alignment)
                  : reinterpret_cast<Malloc>(expected.malloc_function)(expected.allocator, bytes, alignment);
        *result = returned;
        return pointer(returned) &&
               (!alignment || reinterpret_cast<std::uintptr_t>(returned) % alignment == 0);
    }
};

}

std::unique_ptr<unreal::EngineAllocator> make_engine_allocator(std::uint64_t certified_main_base) {
    return std::make_unique<EngineAllocator>(certified_main_base);
}

}
