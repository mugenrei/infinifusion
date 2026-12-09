#include "unreal/object_discovery.hpp"
#include <algorithm>
#include <unordered_set>
#include <utility>
#include <vector>

namespace infinifusion::unreal {
namespace {
constexpr std::uint32_t slot_unreachable = 1u << 28;
constexpr std::uint32_t slot_pending_kill = 1u << 29;
constexpr std::uint32_t slot_pending_destruction = 1u << 31;
constexpr std::uint32_t slot_garbage = 1u << 26;

constexpr std::uint32_t invalid_object_flags =
    0x200u | 0x400u | 0x1000u | 0x2000u | 0x4000u | 0x8000u | 0x10000u | 0x20000u;
constexpr std::uint32_t invalid_slot_flags =
    slot_unreachable | slot_pending_kill | slot_pending_destruction | slot_garbage;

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
        path.push_back('.');
        path += parts[i];
    }
    return path;
}

std::optional<ObjectSlot> SlotRun::at(std::int32_t index, bool forward) {
    if (index < 0 || index >= registry_.header.num_elements)
        return std::nullopt;
    if (index >= first_ && static_cast<std::size_t>(index - first_) < length_)
        return slots_[static_cast<std::size_t>(index - first_)];

    if (length_ == wanted_)
        wanted_ *= 2;
    const auto remaining = forward ? static_cast<std::size_t>(registry_.header.num_elements - index)
                                   : static_cast<std::size_t>(index) + 1;
    auto count = std::min(wanted_, remaining);
    auto first = forward ? index : index - static_cast<std::int32_t>(count - 1);
    for (;;) {
        if (slots_.size() < count)
            slots_.resize(count);
        first_ = first;
        length_ = std::min(count, bindings_.copy_slots(registry_, first, std::span(slots_.data(), count)));
        const auto offset = static_cast<std::size_t>(index - first);
        if (offset < length_)
            return slots_[offset];
        if (!length_)
            return std::nullopt;

        first += static_cast<std::int32_t>(length_);
        count -= length_;
    }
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
    return record && leaf_names_.contains(bindings_.name(record->name));
}

bool ObjectDiscovery::watch_target(std::string_view target) {
    if (target.empty())
        return false;
    if (targets_.emplace(target).second) {
        leaf_names_.emplace(target_leaf_name(target));

        sweep_ = true;
    }
    return true;
}

std::string ObjectDiscovery::requested_path(void* object) {
    if (targets_.empty() || !object)
        return {};
    const auto record = bindings_.object(object);
    if (!has_target_leaf(record))
        return {};
    const auto path = object_path(bindings_, object, record);
    return targets_.contains(path) ? path : std::string{};
}

std::string ObjectDiscovery::loaded(void* object, bool* changed) {
    if (changed)
        *changed = false;
    const auto path = requested_path(object);
    if (path.empty())
        return {};
    const auto identity = certify(object);
    if (!identity)
        return {};
    const auto old = known_.find(path);
    if (changed)
        *changed = old == known_.end() || old->second.object != identity->object ||
                   old->second.index != identity->index || old->second.serial != identity->serial ||
                   old->second.klass != identity->klass;
    known_[path] = identity.value();
    return path;
}

void ObjectDiscovery::discover(std::chrono::steady_clock::time_point deadline) {

    if (!sweep_ && cursor_ < 0)
        return;
    if (known_.size() == targets_.size()) {
        sweep_ = false;
        cursor_ = -1;
        return;
    }
    const auto registry = bindings_.registry();
    if (!registry || !valid_registry(*registry))
        return;
    if (sweep_ || cursor_ >= registry->header.num_elements)
        cursor_ = registry->header.num_elements - 1;
    sweep_ = false;
    SlotRun run(bindings_, *registry);
    while (cursor_ >= 0 && std::chrono::steady_clock::now() < deadline) {
        const auto index = cursor_--;
        const auto candidate = run.at(index, false);
        if (!candidate || !candidate->object)
            continue;

        const auto record = bindings_.object(candidate->object);
        if (!record || record->index != index || !has_target_leaf(record))
            continue;
        const auto path = object_path(bindings_, candidate->object, record);
        if (!targets_.contains(path))
            continue;

        const auto live = bindings_.slot(*registry, index);
        if (live && live->object == candidate->object) {
            known_[path] = {candidate->object, index, live->serial, nullptr};
            found_.push_back(path);
        }
        if (known_.size() == targets_.size())
            break;
    }
}

bool ObjectDiscovery::find_now(std::string_view target, std::chrono::steady_clock::time_point deadline) {
    if (!watch_target(target))
        return false;
    const std::string path(target);
    if (known_.contains(path))
        return true;
    const auto registry = bindings_.registry();
    if (!registry || !valid_registry(*registry))
        return false;
    SlotRun run(bindings_, *registry);
    for (std::int32_t index = 0; index < registry->header.num_elements && std::chrono::steady_clock::now() < deadline;
         ++index) {
        const auto candidate = run.at(index);
        if (!candidate || !candidate->object)
            continue;
        const auto record = bindings_.object(candidate->object);
        if (!record || record->index != index || !has_target_leaf(record) ||
            object_path(bindings_, candidate->object, record) != path)
            continue;

        const auto live = bindings_.slot(*registry, index);
        if (!live || live->object != candidate->object)
            return false;
        known_[path] = {candidate->object, index, live->serial, nullptr};
        found_.push_back(path);
        return true;
    }
    return false;
}

core::Result<ObjectDiscovery::Resolved> ObjectDiscovery::resolve(const core::ResourceLocator& locator) {
    using namespace core;
    if (!watch_target(locator.target))
        return make_error(ErrorCode::InvalidArgument, "provider target path is empty");
    const auto found = known_.find(locator.target);
    if (found == known_.end())
        return make_error(ErrorCode::NotFound, "target not loaded/discovered");
    auto resolved = found->second;
    const auto slot = current_slot(resolved.index);

    if (!slot || slot->object != resolved.object) {
        known_.erase(found);
        sweep_ = true;
        return make_error(ErrorCode::TargetExpired, "object registry slot changed");
    }
    if (slot->flags & (slot_unreachable | slot_pending_kill))
        return make_error(ErrorCode::NotReady, "object unreachable or pending kill");
    if (slot->serial != resolved.serial || object_path(bindings_, resolved.object) != locator.target) {
        known_.erase(found);
        sweep_ = true;
        return make_error(ErrorCode::NotFound, "discovered object identity changed");
    }
    const auto record = bindings_.object(resolved.object);
    if (!record || !record->klass)
        return make_error(ErrorCode::NotReady, "object class unavailable");
    resolved.klass = record->klass;
    resolved.flags = record->flags;
    resolved.name = record->name;
    resolved.outer = record->outer;
    if (!locator.class_guard.empty() && object_path(bindings_, resolved.klass) != locator.class_guard)
        return make_error(ErrorCode::GuardMismatch, "class guard mismatch");
    return resolved;
}

void ObjectDiscovery::owned_serial_assigned(void* object) {
    const auto live = certify(object, true);
    if (!live)
        return;
    for (auto& [path, known] : known_) {
        if (known.object == object && known.index == live->index && known.serial == 0 &&
            object_path(bindings_, object) == path)
            known.serial = live->serial;
    }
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
    if (slot->flags & invalid_slot_flags)
        return core::make_error(core::ErrorCode::NotReady, "referenced object loading or pending GC");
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
    if ((slot->flags & invalid_slot_flags) || (record->flags & invalid_object_flags))
        return make_error(ErrorCode::NotReady, "referenced object loading or pending GC");
    if (slot->serial < 0 || (require_serial && slot->serial == 0) || !record->klass)
        return make_error(ErrorCode::NotReady, "referenced object serial/class unavailable");
    return Resolved{object,        record->index, slot->serial, record->klass,
                    record->flags, record->name,  record->outer};
}

}
