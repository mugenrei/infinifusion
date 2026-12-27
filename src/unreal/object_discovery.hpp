#pragma once

#include "core/engine.hpp"
#include "core/path_identity.hpp"
#include "unreal/engine_bindings.hpp"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace infinifusion::unreal {

constexpr std::string_view target_leaf_name(std::string_view path) noexcept {
    const auto separator = path.find_last_of(".:");
    return separator == std::string_view::npos ? path : path.substr(separator + 1);
}
std::string object_name(ObjectBindings&, const void* object);
std::string class_name(ObjectBindings&, const void* object);

std::string object_path(ObjectBindings&, const void* object);

std::string object_path(ObjectBindings&, const void* object, std::optional<ObjectRecord> record);

bool has_path(ObjectBindings&, const void* object, std::string_view path);

void* base_class(ReflectionBindings&, void* klass, std::string_view path);

class SlotRun {
public:
    SlotRun(ObjectBindings& bindings, const ObjectRegistryView& registry) noexcept
        : bindings_(bindings), registry_(registry) {}

    std::optional<ObjectSlot> at(std::int32_t index);

private:
    ObjectBindings& bindings_;
    const ObjectRegistryView& registry_;
    std::vector<ObjectSlot> slots_;
    std::int32_t first_{};
    std::size_t length_{}, wanted_{64};
};

using core::path_letter;
using core::PathEqual;
using core::PathHash;

class ObjectDiscovery {
public:
    struct Resolved {
        void* object{};
        std::int32_t index{}, serial{};
        void* klass{};
        std::uint32_t flags{};
        Name name{};
        void* outer{};
    };

    using Lookup = std::function<core::Result<void*>(const std::string& path)>;

    class Arriving {
    public:
        explicit Arriving(ObjectDiscovery& discovery)
            : arriving_(discovery.arriving_), prior_(std::exchange(arriving_, true)) {}
        ~Arriving() { arriving_ = prior_; }
        Arriving(const Arriving&) = delete;
        Arriving& operator=(const Arriving&) = delete;

    private:
        bool& arriving_;
        bool prior_;
    };

    explicit ObjectDiscovery(ObjectBindings& bindings) : bindings_(bindings) {}
    void set_lookup(Lookup lookup) { lookup_ = std::move(lookup); }

    void set_loader(Lookup loader) { loader_ = std::move(loader); }

    using Namer = std::function<core::Result<std::int64_t>(const std::string& text)>;
    void set_namer(Namer namer) { namer_ = std::move(namer); }
    core::Result<void*> load(std::string_view path);

    bool watch_target(std::string_view target);
    bool watches() const noexcept { return !targets_.empty(); }

    std::string requested_path(void* object);
    std::string loaded(void* object, bool* changed = nullptr);
    void discover(std::chrono::steady_clock::time_point deadline);
    core::Result<Resolved> find(std::string_view path);

    core::Result<Resolved> scan(std::string_view path);

    std::vector<std::string> take_found() { return std::exchange(found_, {}); }

    core::Result<Resolved> resolve(const core::ResourceLocator& locator);
    core::Result<Resolved> certify(void* object, bool require_serial = false);
    core::Result<Resolved> certify(void* object, const ObjectRegistryView& registry,
                                   bool require_serial = false);

    core::Result<Resolved> certify(const ObjectSlot& slot, std::int32_t index,
                                   const ObjectRegistryView& registry, bool require_serial = false);

    core::Result<Resolved> confirm(const Resolved& seen, const ObjectRegistryView& registry,
                                   bool require_serial = false);

    core::Result<Resolved> recertify(const Resolved& seen, const ObjectRegistryView& registry);

private:
    bool valid_registry(const ObjectRegistryView&) const noexcept;
    core::Result<Resolved> prove(void* object, const std::optional<ObjectRecord>& record,
                                 const std::optional<ObjectSlot>& slot, std::int32_t index,
                                 const ObjectRegistryView& registry, bool require_serial) const;
    std::optional<ObjectSlot> current_slot(std::int32_t index);
    bool has_target_leaf(const std::optional<ObjectRecord>& record);
    bool usable(std::uint32_t slot_flags, std::uint32_t object_flags = 0) const noexcept;

    ObjectBindings& bindings_;
    Lookup lookup_, loader_;
    Namer namer_;
    std::unordered_set<std::string, PathHash, PathEqual> targets_, leaf_names_;
    std::vector<std::string> unnamed_;
    std::unordered_set<std::int64_t> leaves_;
    std::unordered_set<std::string, PathHash, PathEqual>
        unasked_;
    std::unordered_map<std::string, Resolved, PathHash, PathEqual> known_;
    std::vector<std::string> found_;

    std::unordered_map<std::string, void*, PathHash, PathEqual> loading_;
    bool arriving_{};
};

}
