#include "runtime/shared/function_dispatch.hpp"
#include "runtime/switch/build_descriptor.hpp"
#include "runtime/switch/engine_bindings.hpp"

namespace infinifusion::runtime::switch_runtime {
namespace {

unreal::DispatchOutcome enter(ProcessEvent entry, void* receiver, void* function, void* parameters) noexcept {
    entry(receiver, function, parameters);
    return {true, true};
}

}

std::unique_ptr<unreal::FunctionDispatcher> make_function_dispatcher(std::uint64_t certified_main_base) {
    return std::make_unique<FunctionDispatcher<build::Dispatch, enter>>(certified_main_base);
}

}
