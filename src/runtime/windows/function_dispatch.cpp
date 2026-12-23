#include "runtime/shared/function_dispatch.hpp"
#include "runtime/windows/build_descriptor.hpp"
#include "runtime/windows/engine_bindings.hpp"

#include <Windows.h>

namespace infinifusion::runtime::windows {
namespace {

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

}

std::unique_ptr<unreal::FunctionDispatcher> make_function_dispatcher(std::uint8_t* image) {
    return std::make_unique<FunctionDispatcher<build::Dispatch, enter>>(
        reinterpret_cast<std::uintptr_t>(image));
}

}
