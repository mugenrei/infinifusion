#include "runtime/switch/engine_bindings.hpp"
#include "runtime/switch/build_descriptor.hpp"
#include "platform/services.hpp"
#include <array>
#include <limits>

namespace infinifusion::runtime::switch_runtime {
namespace {

template <std::size_t N>
bool matches_code(std::uintptr_t address, const std::array<std::uint8_t, N>& expected) noexcept {
    platform::MemoryRegion region{};
    std::uint32_t error{};
    if (!platform::query_memory(reinterpret_cast<const void*>(address), region, error) ||
        !region.executable || address < region.base || address - region.base > region.size ||
        N > region.size - (address - region.base))
        return false;
    std::array<std::uint8_t, N> actual{};
    return platform::safe_copy(reinterpret_cast<const void*>(address), actual.data(), N) &&
           actual == expected;
}

using ProcessEvent = void (*)(void*, void*, void*);

class FunctionDispatcher final : public unreal::FunctionDispatcher {
    std::uintptr_t base_{};
    bool valid_base_{};

    bool select(void* receiver, bool actor, unreal::DispatchEntry& selected) const noexcept {
        if (!valid_base_ || !receiver ||
            !matches_code(base_ + build::Dispatch::object_rva, build::Dispatch::object_prefix))
            return false;
        const auto vptr = platform::safe_read<std::uintptr_t>(receiver);
        if (!vptr || !*vptr)
            return false;
        const auto route = platform::safe_read_at<std::uintptr_t>(reinterpret_cast<const void*>(*vptr),
                                                                  build::Dispatch::slot);
        if (!route)
            return false;
        if (*route != base_ + build::Dispatch::object_rva &&
            (!actor || *route != base_ + build::Dispatch::actor_rva ||
             !matches_code(*route, build::Dispatch::actor_prefix)))
            return false;
        selected = {*route, *vptr, actor};
        return true;
    }

public:
    explicit FunctionDispatcher(std::uint64_t certified_main_base) noexcept
        : base_(static_cast<std::uintptr_t>(certified_main_base)),
          valid_base_(certified_main_base &&
                      certified_main_base <= std::numeric_limits<std::uintptr_t>::max() -
                                                 build::Dispatch::actor_rva -
                                                 build::Dispatch::actor_prefix.size()) {
        static_assert(sizeof(std::uintptr_t) == sizeof(std::uint64_t));
    }

    core::Result<unreal::DispatchEntry> certify(void* receiver, bool actor) const override {
        unreal::DispatchEntry selected{};
        if (!select(receiver, actor, selected))
            return core::make_error(
                core::ErrorCode::CapabilityUnavailable,
                "Switch ProcessEvent receiver route or executable certificate unavailable");
        return selected;
    }

    unreal::DispatchOutcome invoke(unreal::DispatchEntry entry, void* receiver, void* function,
                                   void* parameters) const noexcept override {
        unreal::DispatchEntry current{};
        if (!function || !select(receiver, entry.actor, current) || current != entry)
            return {};

        reinterpret_cast<ProcessEvent>(entry.address)(receiver, function, parameters);
        return {true, true};
    }
};

}

std::unique_ptr<unreal::FunctionDispatcher> make_function_dispatcher(std::uint64_t certified_main_base) {
    return std::make_unique<FunctionDispatcher>(certified_main_base);
}

}
