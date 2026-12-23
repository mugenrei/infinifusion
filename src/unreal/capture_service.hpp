#pragma once

#include "host/capture_service.hpp"
#include "unreal/engine_bindings.hpp"
#include "unreal/engine_allocator.hpp"
#include "unreal/engine_libraries.hpp"
#include "unreal/managed_value_bridge.hpp"
#include "unreal/object_discovery.hpp"
#include "unreal/value_operations.hpp"

namespace infinifusion::unreal {

class CaptureService final : public host::CaptureService {
public:
    CaptureService(ReflectionBindings&, ObjectDiscovery&, ValueOperations&, EngineAllocator&,
                   EngineLibraries&);
    core::Result<std::string> capture(const host::CaptureQuery&,
                                      std::chrono::steady_clock::time_point deadline) override;
    core::Result<std::string> reflect(const host::ReflectionQuery&,
                                      std::chrono::steady_clock::time_point deadline) override;

private:
    ReflectionBindings& bindings_;
    ObjectDiscovery& discovery_;
    ValueOperations& operations_;
    EngineLibraries& libraries_;
    ManagedValueBridge managed_;
};

}
