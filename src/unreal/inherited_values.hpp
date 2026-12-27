#pragma once

#include "unreal/managed_value_bridge.hpp"
#include "unreal/object_discovery.hpp"
#include "unreal/object_operations.hpp"
#include <cstdint>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace infinifusion::unreal {

class InheritedValues {
public:
    InheritedValues(ReflectionBindings& bindings, ManagedValueBridge& bridge, ObjectOperations& operations)
        : bindings_(bindings), bridge_(bridge), operations_(operations) {}
    ~InheritedValues();

    void changed(const ObjectDiscovery::Resolved& object, void* property, ManagedValueBridge::Scratch before);

    bool arrive(void* object, const ObjectRecord& record);

    bool pass_on();

    void forget_gone();

private:
    struct Change {
        ObjectDiscovery::Resolved object;
        void* property{};
        std::int32_t offset{};

        ManagedValueBridge::Scratch first;
        ManagedValueBridge::Scratch from;
        bool pending{true};

        std::set<std::pair<void*, void*>> own;
    };
    struct Copy {
        void* object{};
        ObjectRecord record;
        void* klass{};
    };
    bool there(const ObjectDiscovery::Resolved&);
    void* parent(void* klass);

    void* origin_class(const ObjectRecord& record);
    std::vector<Copy> copies();
    bool give(Change& change, const void* before, const Copy& to, bool arriving);
    bool follow(void* property, const std::uint8_t* before, const std::uint8_t* now, std::uint8_t* to,
                Change* own);
    static void drop(std::vector<Change>& changes);

    ReflectionBindings& bindings_;
    ManagedValueBridge& bridge_;
    ObjectOperations& operations_;
    std::unordered_map<void*, std::vector<Change>> changes_;
    std::unordered_set<void*> classes_;
    std::vector<void*> pending_;
};

}
