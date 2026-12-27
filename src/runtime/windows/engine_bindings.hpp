#pragma once

#include "unreal/function_dispatch.hpp"
#include "unreal/engine_allocator.hpp"
#include "unreal/object_operations.hpp"
#include "unreal/value_operations.hpp"
#include <cstdint>
#include <memory>

namespace infinifusion::runtime::windows {

std::unique_ptr<unreal::FunctionDispatcher> make_function_dispatcher(std::uint8_t* image);
std::unique_ptr<unreal::EngineAllocator> make_engine_allocator(std::uint8_t* image,
                                                               std::uint64_t game_thread);
std::unique_ptr<unreal::ObjectOperations> make_object_operations(std::uint8_t* image,
                                                                 std::uint64_t game_thread);
std::unique_ptr<unreal::ValueOperations> make_value_operations(std::uint8_t* image,
                                                               std::uint64_t game_thread);

}
