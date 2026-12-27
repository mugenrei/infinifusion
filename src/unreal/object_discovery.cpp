#include "unreal/object_discovery.hpp"
#include "unreal/property_text.hpp"
#include <algorithm>
#include <bit>
#include <span>
#include <unordered_set>
#include <utility>
#include <vector>

namespace infinifusion::unreal {
namespace {

constexpr std::uint32_t invalid_object_flags =
    object_flag::need_initialization | object_flag::need_load | object_flag::need_postload |
    object_flag::need_postload_subobjects | object_flag::newer_version_exists | object_flag::begin_destroyed |
    object_flag::finish_destroyed | object_flag::being_regenerated;
constexpr std::uint32_t invalid_slot_flags = slot_flag::unreachable | slot_flag::pending_kill |
                                             slot_flag::pending_construction | slot_flag::async_loading;

constexpr std::uint32_t arriving_object_flags =
    object_flag::need_postload | object_flag::need_postload_subobjects;

core::Error not_usable(std::uint32_t slot_flags, std::uint32_t object_flags = 0) {
    return (slot_flags & (slot_flag::unreachable | slot_flag::pending_kill)) ||
                   (object_flags & (object_flag::begin_destroyed | object_flag::finish_destroyed))
               ? core::make_error(core::ErrorCode::TargetExpired, "the object was destroyed")
               : core::make_error(core::ErrorCode::NotReady, "referenced object is still loading");
}

}

std::string object_name(ObjectBindings& bindings, const void* address) {
    if (!address)
        return {};
    const auto record = bindings.object(const_cast<void*>(address));
    return record ? bindings.name(record->name) : std::string{};
}

std::string class_name(ObjectBindings& bindings, const void* address) {
    if (!address)
        return {};
    const auto record = bindings.object(const_cast<void*>(address));
    return record && record->klass ? object_name(bindings, record->klass) : std::string{};
}

std::string object_path(ObjectBindings& bindings, const void* address) {
    return address ? object_path(bindings, address, bindings.object(const_cast<void*>(address)))
                   : std::string{};
}

std::string object_path(ObjectBindings& bindings, const void* address, std::optional<ObjectRecord> record) {
    if (!address)
        return {};
    const platform::ReadScope reads;
    std::vector<std::string> parts;
    std::unordered_set<const void*> visited;
    for (const void* current = address; current; current = record->outer) {
        if (!visited.insert(current).second)
            return {};

        if (current != address)
            record = bindings.object(const_cast<void*>(current));
        if (!record)
            return {};
        auto name = bindings.name(record->name);
        if (name.empty())
            return {};
        parts.push_back(std::move(name));
    }
    if (parts.empty())
        return {};
    std::reverse(parts.begin(), parts.end());
    std::string path = parts.front();
    for (std::size_t i = 1; i < parts.size(); ++i) {
        path.push_back(i == 2 ? ':' : '.');
        path += parts[i];
    }
    return path;
}

bool has_path(ObjectBindings& bindings, const void* object, std::string_view path) {
    for (;;) {
        const auto record = object ? bindings.object(const_cast<void*>(object)) : std::nullopt;
        if (!record)
            return false;
        const auto& name = bindings.name(record->name);
        if (name.empty() || name.size() > path.size() ||
            !PathEqual{}(path.substr(path.size() - name.size()), name))
            return false;
        path.remove_suffix(name.size());
        if (!record->outer)
            return path.empty();
        if (path.empty() || path_letter(path.back()) != '.')
            return false;
        path.remove_suffix(1);
        object = record->outer;
    }
}

void* base_class(ReflectionBindings& bindings, void* klass, std::string_view path) {
    const auto parent = [&](void* of) {
        const auto offset = static_cast<std::ptrdiff_t>(bindings.reflection_layout().fields.super);
        return bindings.read<void*>(of, offset).value_or(nullptr);
    };
    auto* behind = klass;
    for (bool second = false; klass; second = !second) {
        if (has_path(bindings, klass, path))
            return klass;
        klass = parent(klass);
        if (second)
            behind = parent(behind);
        if (klass == behind)
            return nullptr;
    }
    return nullptr;
}

std::optional<ObjectSlot> SlotRun::at(std::int32_t index) {
    if (index < 0 || index >= registry_.header.num_elements)
        return std::nullopt;
    if (index < first_ || static_cast<std::size_t>(index - first_) >= length_) {

        if (length_ == wanted_)
            wanted_ *= 2;
        const auto count = std::min(wanted_, static_cast<std::size_t>(registry_.header.num_elements - index));
        if (slots_.size() < count)
            slots_.resize(count);
        first_ = index;
        length_ = std::min(count, bindings_.copy_slots(registry_, index, std::span(slots_.data(), count)));
        if (!length_)
            return std::nullopt;
    }
    return slots_[static_cast<std::size_t>(index - first_)];
}

bool ObjectDiscovery::usable(std::uint32_t slot_flags, std::uint32_t object_flags) const noexcept {
    if (arriving_) {
        slot_flags &= ~slot_flag::async_loading;
        object_flags &= ~arriving_object_flags;
    }
    return !(slot_flags & invalid_slot_flags) && !(object_flags & invalid_object_flags);
}

bool ObjectDiscovery::valid_registry(const ObjectRegistryView& registry) const noexcept {
    const auto& header = registry.header;
    return header.objects && header.num_elements >= 0 && header.max_elements >= 0 &&
           header.num_elements <= header.max_elements && header.num_chunks > 0 && header.max_chunks >= 0 &&
           header.num_chunks <= header.max_chunks &&
           registry.chunks.size() == static_cast<std::size_t>(header.num_chunks);
}

std::optional<ObjectSlot> ObjectDiscovery::current_slot(std::int32_t index) {
    const auto registry = bindings_.registry();
    if (!registry || !valid_registry(*registry) || index < 0 || index >= registry->header.num_elements)
        return std::nullopt;
    return bindings_.slot(*registry, index);
}

bool ObjectDiscovery::has_target_leaf(const std::optional<ObjectRecord>& record) {
    if (!record)
        return false;

    while (namer_ && !unnamed_.empty()) {
        const auto name = namer_(unnamed_.back());
        if (!name)
            break;
        leaves_.insert(name.value());
        unnamed_.pop_back();
    }
    return namer_ && unnamed_.empty() ? leaves_.contains(std::bit_cast<std::int64_t>(record->name))
                                      : leaf_names_.contains(bindings_.name(record->name));
}

bool ObjectDiscovery::watch_target(std::string_view target) {
    if (target.empty())
        return false;
    if (targets_.emplace(target).second) {
        const auto [leaf, added] = leaf_names_.emplace(target_leaf_name(target));
        if (added)
            unnamed_.push_back(*leaf);
        unasked_.emplace(target);
    }
    return true;
}

std::string ObjectDiscovery::requested_path(void* object) {
    if (targets_.empty() || !object)
        return {};
    const auto record = bindings_.object(object);
    if (!has_target_leaf(record))
        return {};
    const auto target = targets_.find(object_path(bindings_, object, record));
    return target != targets_.end() ? *target : std::string{};
}

std::string ObjectDiscovery::loaded(void* object, bool* changed) {
    if (changed)
        *changed = false;
    const auto path = requested_path(object);
    if (path.empty())
        return {};
    const auto identity = certify(object);
    if (!identity) {

        if (identity.error().code == core::ErrorCode::NotReady)
            loading_[path] = object;
        return {};
    }
    loading_.erase(path);
    const auto old = known_.find(path);
    if (changed)
        *changed = old == known_.end() || old->second.object != identity->object ||
                   old->second.index != identity->index ||
                   !same_serial(old->second.serial, identity->serial) || old->second.klass != identity->klass;
    known_[path] = identity.value();
    return path;
}

void ObjectDiscovery::discover(std::chrono::steady_clock::time_point deadline) {
    for (auto it = loading_.begin(); it != loading_.end();) {
        const auto identity = certify(it->second);
        if (!identity && identity.error().code == core::ErrorCode::NotReady) {
            ++it;
            continue;
        }

        if (identity && has_path(bindings_, it->second, it->first)) {
            known_[it->first] = identity.value();
            found_.push_back(it->first);
        }
        it = loading_.erase(it);
    }
    while (lookup_ && !unasked_.empty() && std::chrono::steady_clock::now() < deadline) {
        const auto path = *unasked_.begin();
        const auto object = lookup_(path);
        if (!object && object.error().code == core::ErrorCode::NotReady)
            return;
        unasked_.erase(unasked_.begin());
        if (!object || !object.value())
            continue;
        const auto identity = certify(object.value());
        if (identity) {
            known_[path] = identity.value();
            found_.push_back(path);
        } else if (identity.error().code == core::ErrorCode::NotReady)
            loading_[path] = object.value();
    }
}

core::Result<ObjectDiscovery::Resolved> ObjectDiscovery::find(std::string_view path) {
    using namespace core;
    if (path.empty())
        return make_error(ErrorCode::InvalidArgument, "an object needs a path");
    if (!lookup_)
        return make_error(ErrorCode::NotReady, "the engine's object lookup is not available yet");
    const auto spelled = engine_path(path);
    const auto object = lookup_(spelled);
    if (!object)
        return object.error();
    if (!object.value())
        return make_error(ErrorCode::NotFound, spelled + " is not loaded, or does not exist");
    return certify(object.value());
}

core::Result<void*> ObjectDiscovery::load(std::string_view path) {
    return loader_ ? loader_(engine_path(path)) : nullptr;
}

core::Result<ObjectDiscovery::Resolved> ObjectDiscovery::scan(std::string_view path) {
    using namespace core;
    const auto registry = bindings_.registry();
    if (!registry || !valid_registry(*registry))
        return make_error(ErrorCode::NotReady, "object registry unavailable");
    const auto leaf = target_leaf_name(path);
    SlotRun run(bindings_, *registry);
    for (std::int32_t index = 0; index < registry->header.num_elements; ++index) {
        const auto candidate = run.at(index);
        if (!candidate || !candidate->object)
            continue;

        const auto record = bindings_.object(candidate->object);
        if (!record || record->index != index || bindings_.name(record->name) != leaf ||
            !has_path(bindings_, candidate->object, path))
            continue;
        return certify(candidate->object, *registry);
    }
    return make_error(ErrorCode::NotFound, std::string(path) + " is not loaded, or does not exist");
}

core::Result<ObjectDiscovery::Resolved> ObjectDiscovery::resolve(const core::ResourceLocator& locator) {
    using namespace core;
    if (locator.target.empty())
        return make_error(ErrorCode::InvalidArgument, "provider target path is empty");
    const auto found = known_.find(locator.target);
    if (found == known_.end()) {

        if (unasked_.contains(locator.target) || !targets_.contains(locator.target))
            return make_error(ErrorCode::NotReady, locator.target + " is about to be looked up");
        return make_error(ErrorCode::NotFound, locator.target + " is not loaded, or does not exist");
    }
    auto resolved = found->second;
    const auto slot = current_slot(resolved.index);

    if (!slot || slot->object != resolved.object) {
        known_.erase(found);
        unasked_.insert(locator.target);
        return make_error(ErrorCode::TargetExpired, "object registry slot changed");
    }
    if (slot->flags & (slot_flag::unreachable | slot_flag::pending_kill))
        return make_error(ErrorCode::NotReady, "object unreachable or pending kill");
    if (!same_serial(resolved.serial, slot->serial) ||
        !has_path(bindings_, resolved.object, locator.target)) {
        known_.erase(found);
        unasked_.insert(locator.target);
        return make_error(ErrorCode::NotFound, "discovered object identity changed");
    }
    resolved.serial = found->second.serial = slot->serial;
    const auto record = bindings_.object(resolved.object);
    if (!record || !record->klass)
        return make_error(ErrorCode::NotReady, "object class unavailable");
    resolved.klass = record->klass;
    resolved.flags = record->flags;
    resolved.name = record->name;
    resolved.outer = record->outer;
    if (!locator.class_guard.empty() && !has_path(bindings_, resolved.klass, locator.class_guard))
        return make_error(ErrorCode::GuardMismatch, "class guard mismatch");
    return resolved;
}

core::Result<ObjectDiscovery::Resolved> ObjectDiscovery::certify(void* object, bool require_serial) {
    const auto registry = bindings_.registry();
    if (!registry || !valid_registry(*registry))
        return core::make_error(core::ErrorCode::NotReady, "object registry unavailable");
    return certify(object, *registry, require_serial);
}

core::Result<ObjectDiscovery::Resolved>
ObjectDiscovery::certify(void* object, const ObjectRegistryView& registry, bool require_serial) {
    if (!valid_registry(registry))
        return core::make_error(core::ErrorCode::NotReady, "object registry view invalid");
    const auto record = object ? bindings_.object(object) : std::nullopt;
    const bool listed = record && record->index >= 0 && record->index < registry.header.num_elements;
    const auto slot = listed ? bindings_.slot(registry, record->index) : std::nullopt;
    return prove(object, record, slot, record ? record->index : -1, registry, require_serial);
}

core::Result<ObjectDiscovery::Resolved> ObjectDiscovery::certify(const ObjectSlot& slot, std::int32_t index,
                                                                 const ObjectRegistryView& registry,
                                                                 bool require_serial) {
    if (!valid_registry(registry))
        return core::make_error(core::ErrorCode::NotReady, "object registry view invalid");
    const auto record = slot.object ? bindings_.object(slot.object) : std::nullopt;
    return prove(slot.object, record, slot, index, registry, require_serial);
}

core::Result<ObjectDiscovery::Resolved> ObjectDiscovery::confirm(const Resolved& seen,
                                                                 const ObjectRegistryView& registry,
                                                                 bool require_serial) {
    if (!valid_registry(registry))
        return core::make_error(core::ErrorCode::NotReady, "object registry view invalid");
    const ObjectRecord record{seen.flags, seen.index, seen.klass, seen.name, seen.outer};
    const bool listed = seen.index >= 0 && seen.index < registry.header.num_elements;
    const auto slot = listed ? bindings_.slot(registry, seen.index) : std::nullopt;
    return prove(seen.object, record, slot, seen.index, registry, require_serial);
}

core::Result<ObjectDiscovery::Resolved> ObjectDiscovery::recertify(const Resolved& seen,
                                                                   const ObjectRegistryView& registry) {
    if (!valid_registry(registry))
        return core::make_error(core::ErrorCode::NotReady, "object registry view invalid");
    const bool listed = seen.object && seen.index >= 0 && seen.index < registry.header.num_elements;
    const auto slot = listed ? bindings_.slot(registry, seen.index) : std::nullopt;
    if (!slot || slot->object != seen.object)
        return core::make_error(core::ErrorCode::TargetExpired,
                                "referenced object registry slot unavailable");
    if (!usable(slot->flags))
        return not_usable(slot->flags);
    return prove(seen.object, bindings_.object(seen.object), slot, seen.index, registry, false);
}

core::Result<ObjectDiscovery::Resolved>
ObjectDiscovery::prove(void* object, const std::optional<ObjectRecord>& record,
                       const std::optional<ObjectSlot>& slot, std::int32_t index,
                       const ObjectRegistryView& registry, bool require_serial) const {
    using namespace core;
    if (!object || !record || record->index != index || index < 0 || index >= registry.header.num_elements ||
        !slot || slot->object != object)
        return make_error(ErrorCode::TargetExpired, "referenced object registry slot unavailable");
    if (!usable(slot->flags, record->flags))
        return not_usable(slot->flags, record->flags);
    if (slot->serial < 0 || (require_serial && slot->serial == 0) || !record->klass)
        return make_error(ErrorCode::NotReady, "referenced object serial/class unavailable");
    return Resolved{object,        record->index, slot->serial, record->klass,
                    record->flags, record->name,  record->outer};
}

}
