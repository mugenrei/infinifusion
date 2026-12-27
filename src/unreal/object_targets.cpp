#include "unreal/object_targets.hpp"
#include "platform/services.hpp"
#include <array>
#include <chrono>
#include <cstring>

namespace infinifusion::unreal {

ObjectTargets::ObjectTargets(ReflectionBindings& bindings, ObjectDiscovery& discovery) noexcept
    : ObjectReflection(bindings, discovery) {}

core::Result<ObjectTargets::Selection> ObjectTargets::select(const core::ResourceLocator& locator) {
    return select(locator, discovery_.resolve({locator.provider, locator.target, {}, {}}));
}

core::Result<ObjectTargets::Selection> ObjectTargets::select_now(const core::ResourceLocator& locator) {
    return select(locator, discovery_.find(locator.target));
}

core::Result<ObjectTargets::Selection> ObjectTargets::select_receiver(const core::ResourceLocator& locator) {
    return select(locator, discovery_.find(locator.target), true);
}

core::Result<ObjectTargets::Selection>
ObjectTargets::select(const core::ResourceLocator& locator,
                      const core::Result<ObjectDiscovery::Resolved>& found, bool receiver) {
    const platform::ReadScope reads;
#ifdef INFINIFUSION_DEVELOPMENT
    auto mark = std::chrono::steady_clock::now();
    const auto lap = [&](std::uint64_t& total) {
        const auto now = std::chrono::steady_clock::now();
        total += static_cast<std::uint64_t>(
            std::chrono::duration_cast<std::chrono::microseconds>(now - mark).count());
        mark = now;
    };
#endif
    if (!found)
        return found.error();
    try {
        Observation observation;
        RecordScope recording(*this, observation);
        const auto registry = bindings_.registry();
        if (!registry)
            fail(Code::NotReady, "object target registry unavailable");
        observation.registry = *registry;
        auto* object = found->object;
        reference(observation, object);
        if (receiver && locator.row.empty()) {
            if (is_a(observation, object, "/Script/CoreUObject.Class"))
                object = class_default(observation, object);
        } else if (!locator.row.empty() && locator.row != "object") {
            if (!is_a(observation, object, "/Script/CoreUObject.Class"))
                fail(Code::TypeMismatch, "default/component selector requires a class target");
            if (locator.row == "defaults")
                object = class_default(observation, object);
            else if (locator.row.str().starts_with("component:") && locator.row.str().size() > 10)
                object = component(observation, object, std::string_view(locator.row).substr(10)).object;
            else
                fail(Code::InvalidArgument, "unknown object selector");
        }
#ifdef INFINIFUSION_DEVELOPMENT
        lap(select_timings_.roles_us);
#endif
        const auto identity = discovery_.certify(object, *registry);
        if (!identity)
            return identity.error();
        if (!locator.class_guard.empty() &&
            !PathEqual{}(object_path_cached(observation, identity->klass), locator.class_guard))
            fail(Code::GuardMismatch, "selected object class guard mismatch");
        Selection result;
        result.identity = identity.value();
        result.object_path = object_path_cached(observation, object);
        result.certificate = std::move(static_cast<Snapshot&>(observation));
#ifdef INFINIFUSION_DEVELOPMENT
        lap(select_timings_.certify_us);
        select_timings_.references += result.certificate.references.size();
        select_timings_.reads += result.certificate.reads.size();
#endif
        return result;
    } catch (const Error& failure) {
        return failure;
    }
}

core::Error ObjectTargets::validate(const core::ResourceLocator& locator, const Selection& prior) {
    const platform::ReadScope reads;
    if (locator.row == "defaults" && !bindings_.class_default_layout_certified())
        return error(Code::CapabilityUnavailable, "class-default layout certificate unavailable");
    const auto registry = bindings_.registry();
    if (!registry)
        return error(Code::NotReady, "object target registry unavailable");

    const auto selected = discovery_.recertify(prior.identity, *registry);
    if (!selected)
        return selected.error();
    if (selected->index != prior.identity.index || !same_serial(prior.identity.serial, selected->serial) ||
        selected->klass != prior.identity.klass)
        return error(Code::TargetExpired, "selected object identity changed");
    for (const auto& old : prior.certificate.references) {
        const auto now = discovery_.recertify(old, *registry);
        if (!now)
            return now.error();
        if (now->index != old.index || !same_serial(old.serial, now->serial) || now->klass != old.klass ||
            ((now->flags ^ old.flags) & ~object_flag::loading) ||
            now->name.comparison_index != old.name.comparison_index || now->name.number != old.name.number ||
            now->outer != old.outer)
            return error(Code::LifetimeUnverifiable, "object role reference changed");
    }
    for (const auto& fact : prior.certificate.reads) {
        if (!fact.size || fact.size > fact.bytes.size())
            return error(Code::LifetimeUnverifiable, "object role source certificate invalid");
        std::array<std::byte, 80> bytes{};
        auto output = std::span<std::byte>(bytes.data(), fact.size);
        if (!bindings_.read_memory(fact.address, output) ||
            std::memcmp(bytes.data(), fact.bytes.data(), fact.size))
            return error(Code::LifetimeUnverifiable, "object role source changed");
    }
    for (const auto& [field, old] : prior.certificate.properties) {
        const auto now = bindings_.property(field);
        if (now.address != old.address || now.name != old.name || now.type != old.type ||
            now.offset != old.offset || now.element_size != old.element_size ||
            now.array_dim != old.array_dim || now.flags != old.flags)
            return error(Code::LifetimeUnverifiable, "object role field schema changed");
    }
    return {};
}

}
