#pragma once

#include <cstdint>

namespace infinifusion::unreal {

class ObjectBindings;

class ObjectDiscovery;

class ObjectOperations {
public:

    struct Outcome {
        bool entered{}, returned{};
        std::int32_t index{-1}, serial{};
    };
    virtual ~ObjectOperations() = default;
    virtual Outcome assign(void* object, std::int32_t expected_index) noexcept = 0;

    virtual void* archetype(void* ) noexcept { return nullptr; }

    virtual bool refresh_defaults(void* ) noexcept { return false; }
};

struct SerialAdmission {
    bool admitted{}, uncertain{};
};
SerialAdmission certify_owned_object_serial(ObjectDiscovery&, ObjectOperations&, void* object);

}
