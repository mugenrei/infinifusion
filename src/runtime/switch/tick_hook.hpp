#pragma once
#include "platform/switch/process_memory.hpp"

namespace infinifusion::runtime::switch_runtime {

platform::switch_runtime::CodePatch install_tick_observer(u64 main_base);
}
