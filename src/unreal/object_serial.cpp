#include "unreal/object_serial.hpp"
#include "unreal/object_discovery.hpp"

namespace infinifusion::unreal {

SerialAdmission certify_owned_object_serial(ObjectBindings& bindings, ObjectSerialOperation& operation,
                                            void* object) {
    ObjectDiscovery discovery(bindings);
    const auto before = discovery.certify(object);
    if (!before)
        return {};
    if (before->serial > 0)
        return {true, false};
    const auto outcome = operation.assign(object, before->index);
    if (!outcome.entered)
        return {};
    if (!outcome.returned)
        return {false, true};

    const auto after = discovery.certify(object, true);
    const bool admitted =
        after && outcome.returned && outcome.serial > 1000 && outcome.index == before->index &&
        after->index == before->index && after->serial == outcome.serial && after->klass == before->klass &&
        after->outer == before->outer && after->name == before->name && after->flags == before->flags;
    return {admitted, !admitted};
}

}
