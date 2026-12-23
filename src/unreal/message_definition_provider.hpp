#pragma once

#include <memory>

namespace infinifusion::unreal {

class EngineAllocator;
class PublicationContext;
class ReflectionBindings;
class ValueOperations;

class MessageDefinitions {
    struct Impl;

public:
    MessageDefinitions(ReflectionBindings&, ValueOperations&, EngineAllocator&, PublicationContext&);
    ~MessageDefinitions();
    MessageDefinitions(const MessageDefinitions&) = delete;
    MessageDefinitions& operator=(const MessageDefinitions&) = delete;

    void observe(void* object) noexcept;

private:
    std::unique_ptr<Impl> impl_;
};

}
