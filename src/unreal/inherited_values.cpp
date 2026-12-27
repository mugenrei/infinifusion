#include "unreal/inherited_values.hpp"
#include "platform/services.hpp"
#include "unreal/property_chain.hpp"

#include <algorithm>

namespace infinifusion::unreal {
namespace {
std::uint8_t* at(void* object, std::int32_t offset) {
    return static_cast<std::uint8_t*>(object) + offset;
}
}

InheritedValues::~InheritedValues() {
    for (auto& [object, changes] : changes_)
        drop(changes);
}

void InheritedValues::drop(std::vector<Change>& changes) {
    for (auto& change : changes) {
        change.first.abandon();
        change.from.abandon();
    }
    changes.clear();
}

bool InheritedValues::there(const ObjectDiscovery::Resolved& object) {
    const auto registry = bindings_.registry();
    if (!registry || object.index < 0 || object.index >= registry->header.num_elements)
        return false;
    const auto slot = bindings_.slot(*registry, object.index);
    if (!slot || slot->object != object.object || !same_serial(object.serial, slot->serial) ||
        slot->flags & (slot_flag::unreachable | slot_flag::pending_kill))
        return false;
    const auto record = bindings_.object(object.object);
    return record && record->klass == object.klass && record->name == object.name;
}

void* InheritedValues::parent(void* klass) {
    return bindings_
        .read<void*>(klass, static_cast<std::ptrdiff_t>(bindings_.reflection_layout().fields.super))
        .value_or(nullptr);
}

void* InheritedValues::origin_class(const ObjectRecord& record) {
    return record.flags & object_flag::class_default ? parent(record.klass) : record.klass;
}

void InheritedValues::forget_gone() {
    std::erase_if(changes_, [&](auto& known) {
        const bool gone = known.second.empty() || !there(known.second.front().object);
        if (gone)
            drop(known.second);
        return gone;
    });
    classes_.clear();
    for (const auto& [object, changes] : changes_)
        classes_.insert(changes.front().object.klass);
}

void InheritedValues::changed(const ObjectDiscovery::Resolved& object, void* property,
                              ManagedValueBridge::Scratch before) {
    pending_.push_back(object.object);
    auto& changes = changes_[object.object];
    if (!changes.empty() && !there(changes.front().object))
        drop(changes);
    const auto known = std::ranges::find(changes, property, &Change::property);
    if (known == changes.end()) {
        Change change;
        change.object = object;
        change.property = property;
        change.offset = bindings_.property(property).offset;
        change.first = std::move(before);
        changes.push_back(std::move(change));
        classes_.insert(object.klass);
    } else if (!known->pending) {
        known->from = std::move(before);
        known->pending = true;
    }
}

bool InheritedValues::follow(void* property, const std::uint8_t* before, const std::uint8_t* now,
                             std::uint8_t* to, Change* own) {
    if (bridge_.identical_property(property, before, now))
        return false;
    const auto& layout = bindings_.reflection_layout();
    const auto info = bindings_.property(property);
    if (info.array_dim == 1 && info.type == "StructProperty") {
        auto* const structure = bindings_.read<void*>(property, layout.property_inner).value_or(nullptr);
        if (structure && !bridge_.own_text(structure)) {
            bool fields{}, any{};
            visit_property_names(structure, layout.fields, [&](void* field, const Name&) {
                const auto offset = bindings_.property(field).offset;
                fields = true;
                any |= follow(field, before + offset, now + offset, to + offset, own);
                return true;
            });
            if (fields)
                return any;
        }
    } else if (info.array_dim == 1 && info.type == "MapProperty") {
        auto* const value = bindings_.read<void*>(property, layout.property_second).value_or(nullptr);
        auto map = bridge_.scratch_property(property, to);
        bool any{};
        for (const auto& entry : bridge_.entries(property, now)) {
            auto* const was = bridge_.find_entry(property, before, entry.key);
            if (was && bridge_.identical_property(value, was, entry.value))
                continue;
            auto* const has = bridge_.find_entry(property, map.data(), entry.key);
            if (was ? !has || !bridge_.identical_property(value, was, has) : has != nullptr)
                continue;
            bridge_.put_entry(property, map.data(), entry.key, entry.value);
            any = true;
        }
        for (const auto& entry : bridge_.entries(property, before)) {
            if (bridge_.find_entry(property, now, entry.key))
                continue;
            auto* const has = bridge_.find_entry(property, map.data(), entry.key);
            if (!has || !bridge_.identical_property(value, entry.value, has))
                continue;
            bridge_.remove_entry(property, map.data(), entry.key);
            any = true;
        }
        if (any)
            bridge_.exchange_property(property, to, map);
        return any;
    }
    const std::pair<void*, void*> place{to, property};
    if (!bridge_.identical_property(property, before, to)) {
        if (own && bridge_.identical_property(property, now, to))
            own->own.insert(place);
        return false;
    }
    if (own && own->own.erase(place))
        return false;
    auto value = bridge_.scratch_property(property, now);
    bridge_.exchange_property(property, to, value);
    return true;
}

bool InheritedValues::give(Change& change, const void* before, const Copy& to, bool arriving) {
    const auto* const now = at(change.object.object, change.offset);
    auto* const value = at(to.object, change.offset);
    if (arriving && bridge_.identical_property(change.property, now, value))
        return false;
    const bool source = to.record.flags & object_flag::made_from;
    auto kept = source ? bridge_.scratch_property(change.property, value) : ManagedValueBridge::Scratch{};
    if (!follow(change.property, static_cast<const std::uint8_t*>(before), now, value,
                arriving ? nullptr : &change))
        return false;
    if (source) {
        const auto registry = bindings_.registry();
        const auto slot = registry ? bindings_.slot(*registry, to.record.index) : std::nullopt;
        changed({to.object, to.record.index, slot ? slot->serial : 0, to.record.klass, to.record.flags,
                 to.record.name, to.record.outer},
                change.property, std::move(kept));
    }
    return true;
}

bool InheritedValues::arrive(void* object, const ObjectRecord& record) {
    if (changes_.empty())
        return false;
    auto* const klass = origin_class(record);
    if (!classes_.contains(klass))
        return false;
    const auto found = changes_.find(operations_.archetype(object));
    if (found == changes_.end() || found->second.empty() || found->second.front().object.klass != klass ||
        !there(found->second.front().object))
        return false;
    bool any{};
    for (auto& change : found->second)
        any |= give(change, change.first.data(), {object, record, klass}, true);
    return any;
}

std::vector<InheritedValues::Copy> InheritedValues::copies() {
    std::vector<Copy> found;
    const auto registry = bindings_.registry();
    if (!registry)
        return found;
    SlotRun run(bindings_, *registry);
    for (std::int32_t index = 0; index < registry->header.num_elements; ++index) {
        const auto slot = run.at(index);
        if (!slot || !slot->object || slot->flags & (slot_flag::unreachable | slot_flag::pending_kill))
            continue;
        const auto record = bindings_.object(slot->object);

        if (record && record->index == index && record->flags & object_flag::made_from &&
            !(record->flags &
              (object_flag::need_initialization | object_flag::need_load | object_flag::need_postload)))
            found.push_back({slot->object, *record, origin_class(*record)});
    }
    return found;
}

bool InheritedValues::pass_on() {
    bool any{}, searched{};
    std::vector<Copy> all;
    while (!pending_.empty())
        for (auto* const object : std::exchange(pending_, {})) {
            const auto known = changes_.find(object);
            if (known == changes_.end())
                continue;
            auto& changes = known->second;
            const auto record = bindings_.object(object);
            if (!record || changes.empty() || !there(changes.front().object)) {
                drop(changes);
                changes_.erase(object);
                continue;
            }

            const bool ready = !(record->flags & object_flag::need_postload);
            for (auto& change : changes) {
                if (!std::exchange(change.pending, false))
                    continue;
                const auto from = std::move(change.from);
                if (!ready)
                    continue;
                if (!std::exchange(searched, true))
                    all = copies();
                const void* const before = from.data() ? from.data() : change.first.data();
                for (const auto& copy : all)
                    if (copy.klass == change.object.klass && operations_.archetype(copy.object) == object)
                        any |= give(change, before, copy, false);
            }
            if (ready && record->flags & object_flag::class_default) {
                const auto klass = bindings_.object(record->klass);
                if (klass && base_class(bindings_, klass->klass, "/Script/Engine.BlueprintGeneratedClass"))
                    operations_.refresh_defaults(record->klass);
            }
            std::erase_if(changes, [&](const Change& change) {
                return bridge_.identical_property(change.property, change.first.data(),
                                                  at(object, change.offset));
            });
            if (changes.empty())
                changes_.erase(object);
        }
    return any;
}

}
