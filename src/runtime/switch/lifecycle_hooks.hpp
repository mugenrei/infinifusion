#pragma once

#include "platform/switch/process_memory.hpp"

namespace infinifusion::runtime::switch_runtime {

platform::switch_runtime::CodePatch install_component_copy_observer(u64 main_base);
platform::switch_runtime::CodePatch install_unite_parser_observer(u64 main_base);

platform::switch_runtime::CodePatch install_unit_cap_hook(u64 main_base);

platform::switch_runtime::CodePatch install_script_body_hook(u64 main_base);
platform::switch_runtime::CodePatch install_process_internal_hook(u64 main_base);

}
