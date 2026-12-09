#pragma once

#include "unreal/engine_allocator.hpp"
#include "unreal/engine_bindings.hpp"
#include "unreal/managed_value_bridge.hpp"
#include "unreal/value_operations.hpp"
#include <memory>

namespace infinifusion::unreal {

class PublicationContext;

class MessageDefinitions final {
    struct Impl;

public:
    MessageDefinitions(ReflectionBindings&, ValueOperations&, EngineAllocator&, PublicationContext&,
                       ManagedValueBridge::Log log = {});
    ~MessageDefinitions();
    MessageDefinitions(const MessageDefinitions&) = delete;
    MessageDefinitions& operator=(const MessageDefinitions&) = delete;

    void observe(void* object) noexcept;

private:
    std::unique_ptr<Impl> impl_;
};

}
