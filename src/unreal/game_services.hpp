#pragma once
#include "host/game_services.hpp"
#include "unreal/engine_bindings.hpp"
#include "unreal/engine_libraries.hpp"
#include "unreal/function_dispatch.hpp"
#include "unreal/managed_value_bridge.hpp"
#include "unreal/object_targets.hpp"
#include <memory>

namespace infinifusion::unreal {

std::shared_ptr<host::GameServices> make_game_services(ReflectionBindings&, ObjectDiscovery&, ObjectTargets&,
                                                       ValueOperations&, EngineAllocator&,
                                                       FunctionDispatcher&, EngineLibraries&,
                                                       ManagedValueBridge::Log log = {});

}
