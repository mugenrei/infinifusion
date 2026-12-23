#pragma once

#include "platform/services.hpp"
#include "unreal/function_dispatch.hpp"

#include <cstdint>

namespace infinifusion::runtime {

using ProcessEvent = void (*)(void* receiver, void* function, void* parameters);
template <class Dispatch, unreal::DispatchOutcome (*Enter)(ProcessEvent, void*, void*, void*) noexcept>
class FunctionDispatcher final : public unreal::FunctionDispatcher {
    std::uintptr_t base_;

    bool select(void* receiver, bool actor, unreal::DispatchEntry& selected) const noexcept {
        if (!base_ || !receiver ||
            !platform::code_matches(base_ + Dispatch::object_rva, Dispatch::object_prefix))
            return false;
        const auto vptr = platform::safe_read<std::uintptr_t>(receiver).value_or(0);
        const auto route =
            platform::safe_read_at<std::uintptr_t>(reinterpret_cast<const void*>(vptr), Dispatch::slot);
        if (!route || (*route != base_ + Dispatch::object_rva &&
                       (!actor || *route != base_ + Dispatch::actor_rva ||
                        !platform::code_matches(*route, Dispatch::actor_prefix))))
            return false;
        selected = {*route, vptr, actor};
        return true;
    }

public:
    explicit FunctionDispatcher(std::uintptr_t certified_base) noexcept : base_(certified_base) {}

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
        return Enter(reinterpret_cast<ProcessEvent>(entry.address), receiver, function, parameters);
    }
};

}
