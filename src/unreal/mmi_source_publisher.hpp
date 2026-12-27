#pragma once

#include "core/provider.hpp"
#include "unreal/tbcr_publication.hpp"
#include <cstdint>
#include <functional>
#include <memory>
#include <span>
#include <string_view>

namespace infinifusion::unreal {

class EngineAllocator;
class ObjectOperations;
class PublicationContext;
class ReflectionBindings;

class MmiSourcePublisher {
    struct Impl;

public:
    MmiSourcePublisher(ReflectionBindings&, EngineAllocator&, ObjectOperations&, PublicationContext&);
    ~MmiSourcePublisher();
    MmiSourcePublisher(const MmiSourcePublisher&) = delete;
    MmiSourcePublisher& operator=(const MmiSourcePublisher&) = delete;

    TbcrPublication observe(void* object, bool fresh_source) noexcept;

    using Published =
        std::function<void(std::string_view asset, std::span<const std::uint32_t> table_records)>;
    using Counted = std::function<bool(std::string_view asset)>;
    void on_published(Published listener, Counted counted);

private:
    std::unique_ptr<Impl> impl_;
};

}
