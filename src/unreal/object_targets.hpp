#pragma once

#include "core/engine.hpp"
#include "unreal/object_reflection.hpp"

namespace infinifusion::unreal {

class ObjectTargets final : private ObjectReflection {
public:
    struct Selection {
        ObjectDiscovery::Resolved identity;
        std::string object_path;
        Snapshot certificate;
    };

    ObjectTargets(ReflectionBindings& bindings, ObjectDiscovery& discovery) noexcept;
    core::Result<Selection> select(const core::ResourceLocator& locator);
    void owned_serial_assigned(void* object);
    core::Error validate(const core::ResourceLocator& locator, const Selection& prior);
#ifdef INFINIFUSION_DEVELOPMENT

    struct SelectTimings {
        std::uint64_t resolve_us{}, roles_us{}, certify_us{}, references{}, reads{};
    };
    SelectTimings select_timings() const noexcept { return select_timings_; }

private:
    SelectTimings select_timings_;
#endif
};

}
