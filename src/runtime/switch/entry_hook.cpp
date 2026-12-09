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

    const auto* expected = build::Bootstrap::postload_anchor;
    constexpr unsigned displaced_size = 16;

    u8 replacement[]{0x50, 0x00, 0x00, 0x58, 0x00, 0x02, 0x1f, 0xd6, 0, 0, 0, 0, 0, 0, 0, 0};
    const u64 callback = reinterpret_cast<u64>(&conditional_postload);
    for (unsigned i = 0; i < 8; ++i)
        replacement[8 + i] = static_cast<u8>(callback >> (i * 8));
    __atomic_store_n(&infinifusion_switch_postload_resume, entry + displaced_size, __ATOMIC_RELEASE);
    return platform::switch_runtime::replace_startup_code(entry, expected, replacement, displaced_size);
}
}
