#pragma once

#include "unreal/function_dispatch.hpp"
#include "unreal/engine_allocator.hpp"
#include "unreal/object_serial.hpp"
#include "unreal/value_operations.hpp"
#include <cstdint>
#include <memory>

namespace infinifusion::runtime::switch_runtime {

std::unique_ptr<unreal::FunctionDispatcher> make_function_dispatcher(std::uint64_t certified_main_base);

std::unique_ptr<unreal::EngineAllocator> make_engine_allocator(std::uint64_t certified_main_base);

std::unique_ptr<unreal::ObjectSerialOperation>
make_object_serial_operation(std::uint64_t certified_main_base);

std::unique_ptr<unreal::ValueOperations> make_value_operations(std::uint64_t certified_main_base);

}
