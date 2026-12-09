#pragma once

#include "platform/switch/process_memory.hpp"

namespace infinifusion::runtime::switch_runtime {

platform::switch_runtime::CodePatch install_component_copy_observer(u64 main_base);
platform::switch_runtime::CodePatch install_unite_parser_observer(u64 main_base);

}
