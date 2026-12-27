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
    ObjectDiscovery& discovery() const noexcept { return discovery_; }

    core::Result<Selection> select(const core::ResourceLocator& locator);

    core::Result<Selection> select_now(const core::ResourceLocator& locator);

    core::Result<Selection> select_receiver(const core::ResourceLocator& locator);
    core::Error validate(const core::ResourceLocator& locator, const Selection& prior);
#ifdef INFINIFUSION_DEVELOPMENT

    struct SelectTimings {
        std::uint64_t roles_us{}, certify_us{}, references{}, reads{};
    };
    SelectTimings select_timings() const noexcept { return select_timings_; }
#endif

private:
    core::Result<Selection> select(const core::ResourceLocator& locator,
                                   const core::Result<ObjectDiscovery::Resolved>& found,
                                   bool receiver = false);
#ifdef INFINIFUSION_DEVELOPMENT
    SelectTimings select_timings_;
#endif
};

}
