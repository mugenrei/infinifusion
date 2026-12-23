#pragma once

#include <cstdint>

namespace infinifusion::unreal {

class ObjectBindings;

class ObjectSerialOperation {
public:

    struct Outcome {
        bool entered{}, returned{};
        std::int32_t index{-1}, serial{};
    };
    virtual ~ObjectSerialOperation() = default;
    virtual Outcome assign(void* object, std::int32_t expected_index) noexcept = 0;
};

struct SerialAdmission {
    bool admitted{}, uncertain{};
};
SerialAdmission certify_owned_object_serial(ObjectBindings&, ObjectSerialOperation&, void* object);

}
