#include "unreal/asset_publication.hpp"

#include "unreal/managed_value_bridge.hpp"
#include "unreal/object_discovery.hpp"
#include "unreal/property_path.hpp"
#include "unreal/publication_context.hpp"

#include <stdexcept>
#include <string>

namespace infinifusion::unreal {
namespace {
constexpr std::uint32_t unusable = object_flag::class_default | object_flag::need_initialization |
                                   object_flag::need_load | object_flag::newer_version_exists |
                                   object_flag::begin_destroyed | object_flag::finish_destroyed |
                                   object_flag::being_regenerated | object_flag::will_be_loaded;
constexpr std::uint32_t slot_unusable =
    slot_flag::unreachable | slot_flag::pending_kill | slot_flag::pending_construction;
}

core::Result<ObjectIdentity> identify(ReflectionBindings& bindings, void* object, AssetState state) {
    const auto refuse = [](std::string why) {
        return core::make_error(core::ErrorCode::NotReady, std::move(why));
    };
    const auto registry = bindings.registry();
    if (!registry || !registry->header.objects)
        return refuse("the engine's object registry is unavailable");
    const auto record = object ? bindings.object(object) : std::nullopt;
    const auto slot = record && record->klass ? bindings.slot(*registry, record->index) : std::nullopt;
    if (!slot || slot->object != object || slot->serial < 0)
        return refuse("the engine's object registry does not hold it");
    const auto described = [&] {
        return " (flags=" + std::to_string(record->flags) + " internal=" + std::to_string(slot->flags) +
               " index=" + std::to_string(record->index) + " serial=" + std::to_string(slot->serial) + ")";
    };
    const bool loaded = record->flags & object_flag::was_loaded;
    if (record->flags & unusable || slot->flags & slot_unusable || (state != AssetState::Used && !loaded))
        return refuse("it is not loaded or is being destroyed" + described());
    if (state == AssetState::Loading && !(record->flags & object_flag::need_postload))
        return refuse("its loading has already ended" + described());

    if (slot->flags & slot_flag::async_loading && (state == AssetState::Loaded || !loaded))
        return refuse("the loading thread still owns it" + described());
    if (state == AssetState::Loaded && !slot->serial)
        return refuse("it has no serial, so it cannot be told from a new object in its place" + described());
    return ObjectIdentity{object,
                          registry->header.objects,
                          record->klass,
                          record->outer,
                          record->name,
                          record->index,
                          slot->serial,
                          record->flags,
                          slot->flags & ~(slot_flag::async | slot_flag::async_loading)};
}

bool Quarantine::holds(const ObjectIdentity& now) {
    const auto found = objects_.find(now.object);
    if (found == objects_.end())
        return false;
    const auto& before = found->second;
    if (before.serial <= 0 || now.serial <= 0 || (before.index == now.index && before.serial == now.serial))
        return true;
    objects_.erase(found);
    return false;
}

std::uint32_t import_fields(ReflectionBindings& bindings, ManagedValueBridge& values,
                            PublicationContext& publication,
                            const core::TablePatchProvider::Definition& definition, void* structure,
                            std::int32_t size, void* row, void* owner) {
    std::uint32_t imported{};
    for (const auto& [name, given] : definition.fields) {
        const auto text = publication.field_text(definition.asset, definition.row, name, given);
        if (!text)
            continue;
        auto* field = values.field(structure, name);
        if (!field)
            throw std::runtime_error(object_name(bindings, structure) + ": " +
                                     no_field(bindings, structure, name));
        const auto info = bindings.property(field);
        if (info.offset < 0 || info.offset >= size || info.array_dim <= 0 || info.element_size <= 0 ||
            static_cast<std::int64_t>(info.element_size) * info.array_dim > size - info.offset)
            throw std::runtime_error("row field layout invalid: " + name);
        try {
            values.import(field, *text, static_cast<std::uint8_t*>(row) + info.offset, owner);
        } catch (const NotLoaded&) {
            throw;
        } catch (const std::exception& error) {
            throw std::runtime_error(name + ": " + error.what());
        }
        ++imported;
    }
    return imported;
}

}
