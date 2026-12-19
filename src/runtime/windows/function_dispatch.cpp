#include "runtime/windows/engine_bindings.hpp"
#include "runtime/windows/build_descriptor.hpp"
#include "platform/services.hpp"
#include <array>
#include <limits>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

namespace infinifusion::runtime::windows {
namespace {

static_assert(sizeof(std::uintptr_t) == sizeof(std::uint64_t));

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

using ProcessEvent = void(__fastcall*)(void*, void*, void*);

int fault_filter(EXCEPTION_POINTERS* pointers, unreal::DispatchOutcome& outcome) noexcept {
    outcome.fault_code = pointers->ExceptionRecord->ExceptionCode;
    outcome.fault_address = reinterpret_cast<std::uintptr_t>(pointers->ExceptionRecord->ExceptionAddress);
    return EXCEPTION_EXECUTE_HANDLER;
}
unreal::DispatchOutcome enter(ProcessEvent entry, void* receiver, void* function, void* parameters) noexcept {
    unreal::DispatchOutcome outcome{true, false};
    __try {
        entry(receiver, function, parameters);
        outcome.returned = true;
    } __except (fault_filter(GetExceptionInformation(), outcome)) {
    }
    return outcome;
}

class FunctionDispatcher final : public unreal::FunctionDispatcher {
    std::uintptr_t base_{};
    bool matching_build_{};

    bool select(void* receiver, bool actor, unreal::DispatchEntry& selected) const noexcept {
        if (!matching_build_ || !receiver ||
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
    FunctionDispatcher(std::uint8_t* base, std::uint32_t timestamp, std::uint32_t image_size) noexcept
        : base_(reinterpret_cast<std::uintptr_t>(base)),
          matching_build_(base && timestamp == build::Image::timestamp &&
                          image_size == build::Image::image_size &&
                          base_ <= std::numeric_limits<std::uintptr_t>::max() - build::Image::image_size) {}

    core::Result<unreal::DispatchEntry> certify(void* receiver, bool actor) const override {
        unreal::DispatchEntry selected{};
        if (!select(receiver, actor, selected))
            return core::make_error(
                core::ErrorCode::CapabilityUnavailable,
                "ProcessEvent build, receiver route or executable certificate unavailable");
        return selected;
    }

    unreal::DispatchOutcome invoke(unreal::DispatchEntry entry, void* receiver, void* function,
                                   void* parameters) const noexcept override {
        unreal::DispatchEntry current{};
        if (!function || !select(receiver, entry.actor, current) || current != entry)
            return {};
        return enter(reinterpret_cast<ProcessEvent>(entry.address), receiver, function, parameters);
    }
};

}

std::unique_ptr<unreal::FunctionDispatcher>
make_function_dispatcher(std::uint8_t* base, std::uint32_t timestamp, std::uint32_t image_size) {
    return std::make_unique<FunctionDispatcher>(base, timestamp, image_size);
}

}
