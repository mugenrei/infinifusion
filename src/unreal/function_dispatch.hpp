#pragma once
#include "core/result.hpp"
#include <cstdint>

namespace infinifusion::unreal {

struct DispatchEntry {
    std::uintptr_t address{};
    std::uintptr_t receiver_vptr{};
    bool actor{};
    friend bool operator==(const DispatchEntry&, const DispatchEntry&) = default;
};
struct DispatchOutcome {
    bool entered{}, returned{};

    std::uint32_t fault_code{};
    std::uintptr_t fault_address{};
};

class FunctionDispatcher {
public:
    virtual ~FunctionDispatcher() = default;

    virtual core::Result<DispatchEntry> certify(void* receiver, bool actor) const = 0;

    virtual DispatchOutcome invoke(DispatchEntry entry, void* receiver, void* function,
                                   void* parameters) const noexcept = 0;
};
}
