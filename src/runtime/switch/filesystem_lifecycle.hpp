#pragma once
#include "../../platform/switch/process_memory.hpp"
namespace infinifusion::runtime::switch_runtime {
using FilesystemMounted = void (*)(const char* mount_name);
platform::switch_runtime::CodePatch observe_rom_mount(u64 sdk_base, FilesystemMounted callback);
}
