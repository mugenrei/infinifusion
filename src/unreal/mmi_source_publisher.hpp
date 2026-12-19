#pragma once

#include "unreal/tbcr_publication.hpp"
#include <cstdint>
#include <functional>
#include <memory>
#include <span>
#include <string_view>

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

    using Published = std::function<void(std::string_view asset, std::span<const std::uint32_t> table_records)>;
    void on_published(Published listener);

private:
    std::unique_ptr<Impl> impl_;
};

}
