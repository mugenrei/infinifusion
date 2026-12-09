#pragma once

#include "unreal/tbcr_publication.hpp"
#include <memory>

namespace infinifusion::unreal {

class EngineAllocator;
class ObjectSerialOperation;
class PublicationContext;
class ReflectionBindings;

class MmiSourcePublisher {
    struct Impl;

public:
    MmiSourcePublisher(ReflectionBindings&, EngineAllocator&, ObjectSerialOperation&, PublicationContext&);
    ~MmiSourcePublisher();
    MmiSourcePublisher(const MmiSourcePublisher&) = delete;
    MmiSourcePublisher& operator=(const MmiSourcePublisher&) = delete;

    TbcrPublication observe(void* object, bool fresh_source) noexcept;

private:
    std::unique_ptr<Impl> impl_;
};

}
