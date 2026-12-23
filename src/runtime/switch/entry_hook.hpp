#pragma once
#include "../../platform/switch/process_memory.hpp"

namespace infinifusion::runtime::switch_runtime {
platform::switch_runtime::CodePatch install_postload_hook(u64 entry);
}
