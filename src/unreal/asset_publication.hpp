#pragma once

#include "core/table_patch.hpp"
#include "unreal/engine_bindings.hpp"

#include <cstdint>
#include <map>
#include <set>

namespace infinifusion::unreal {

class ManagedValueBridge;
class PublicationContext;

struct ObjectIdentity {
    void *object{}, *registry{}, *klass{}, *outer{};
    Name name{};
    std::int32_t index{-1}, serial{-1};
    std::uint32_t flags{}, slot_flags{};
    bool operator==(const ObjectIdentity&) const = default;
};
enum class AssetState {
    Loading,
    Loaded,
    Used,
};

core::Result<ObjectIdentity> identify(ReflectionBindings&, void* object, AssetState);

class Quarantine {
    std::map<void*, ObjectIdentity> objects_;

public:
    void add(const ObjectIdentity& object) { objects_.insert_or_assign(object.object, object); }

    bool holds(const ObjectIdentity& now);
};

class InUse {
    std::set<void*>& objects_;
    void* object_;

public:
    InUse(std::set<void*>& objects, void* object)
        : objects_(objects), object_(objects.insert(object).second ? object : nullptr) {}
    ~InUse() {
        if (object_)
            objects_.erase(object_);
    }
    InUse(const InUse&) = delete;
    InUse& operator=(const InUse&) = delete;
    explicit operator bool() const { return object_; }
};

std::uint32_t import_fields(ReflectionBindings&, ManagedValueBridge&, PublicationContext&,
                            const core::TablePatchProvider::Definition&, void* structure, std::int32_t size,
                            void* row, void* owner);

}
