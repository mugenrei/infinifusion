#include "runtime/switch/build_descriptor.hpp"
#include "entry_hook.hpp"
#include "api_runtime.hpp"

extern "C" {
__attribute__((visibility("hidden"))) u64 infinifusion_switch_postload_resume;
__attribute__((visibility("hidden"))) void infinifusion_switch_postload_trampoline(void* object);
}

namespace infinifusion::runtime::switch_runtime {
namespace {
void conditional_postload(void* object) {
    before_object_postload(object);

    infinifusion_switch_postload_trampoline(object);
    after_object_postload(object);
}
}

platform::switch_runtime::CodePatch install_postload_hook(u64 entry) {
    static_assert(sizeof(build::Bootstrap::postload_anchor) >= 16);
    return platform::switch_runtime::hook_entry(entry, build::Bootstrap::postload_anchor,
                                                reinterpret_cast<u64>(&conditional_postload),
                                                infinifusion_switch_postload_resume);
}
}
