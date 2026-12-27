cmake_minimum_required(VERSION 3.24)
project(infinifusion_switch LANGUAGES C CXX ASM)

if(NOT NINTENDO_SWITCH OR NOT NX_ELF2NSO_EXE)
    message(FATAL_ERROR "Configure with devkitPro's cmake/Switch.cmake toolchain")
endif()

get_filename_component(ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
include_directories(${ROOT}/src ${ROOT}/include)
include_directories(SYSTEM ${NX_ROOT}/include)

add_library(lua STATIC
    ${ROOT}/third_party/lua/lapi.c
    ${ROOT}/third_party/lua/lauxlib.c
    ${ROOT}/third_party/lua/lbaselib.c
    ${ROOT}/third_party/lua/lcode.c
    ${ROOT}/third_party/lua/lcorolib.c
    ${ROOT}/third_party/lua/lctype.c
    ${ROOT}/third_party/lua/ldblib.c
    ${ROOT}/third_party/lua/ldebug.c
    ${ROOT}/third_party/lua/ldo.c
    ${ROOT}/third_party/lua/ldump.c
    ${ROOT}/third_party/lua/lfunc.c
    ${ROOT}/third_party/lua/lgc.c
    ${ROOT}/third_party/lua/linit.c
    ${ROOT}/third_party/lua/liolib.c
    ${ROOT}/third_party/lua/llex.c
    ${ROOT}/third_party/lua/lmathlib.c
    ${ROOT}/third_party/lua/lmem.c
    ${ROOT}/third_party/lua/loadlib.c
    ${ROOT}/third_party/lua/lobject.c
    ${ROOT}/third_party/lua/lopcodes.c
    ${ROOT}/third_party/lua/loslib.c
    ${ROOT}/third_party/lua/lparser.c
    ${ROOT}/third_party/lua/lstate.c
    ${ROOT}/third_party/lua/lstring.c
    ${ROOT}/third_party/lua/lstrlib.c
    ${ROOT}/third_party/lua/ltable.c
    ${ROOT}/third_party/lua/ltablib.c
    ${ROOT}/third_party/lua/ltm.c
    ${ROOT}/third_party/lua/lundump.c
    ${ROOT}/third_party/lua/lutf8lib.c
    ${ROOT}/third_party/lua/lvm.c
    ${ROOT}/third_party/lua/lzio.c
)
set_target_properties(lua PROPERTIES C_STANDARD 99)
target_include_directories(lua PUBLIC ${ROOT}/third_party/lua)

add_library(services STATIC
    ${ROOT}/src/adapters/json/json_mods.cpp
    ${ROOT}/src/adapters/lua/lua_mod.cpp
    ${ROOT}/src/core/engine.cpp
    ${ROOT}/src/core/engine_pass.cpp
    ${ROOT}/src/core/provider.cpp
    ${ROOT}/src/core/suggest.cpp
    ${ROOT}/src/core/table_patch.cpp
    ${ROOT}/src/core/tbcr_patch.cpp
    ${ROOT}/src/core/value.cpp
    ${ROOT}/src/formats/id_spaces.cpp
    ${ROOT}/src/formats/json.cpp
    ${ROOT}/src/formats/tbcr.cpp
    ${ROOT}/src/formats/tbcr_schema.cpp
    ${ROOT}/src/formats/text_languages.cpp
    ${ROOT}/src/game/battle.cpp
    ${ROOT}/src/game/constants.cpp
    ${ROOT}/src/game/demon_pairs.cpp
    ${ROOT}/src/game/save_part.cpp
    ${ROOT}/src/game/unit.cpp
    ${ROOT}/src/game/unit_cap.cpp
    ${ROOT}/src/host/api_host.cpp
    ${ROOT}/src/host/callbacks.cpp
    ${ROOT}/src/host/client_session.cpp
    ${ROOT}/src/host/definitions.cpp
    ${ROOT}/src/host/event_script.cpp
    ${ROOT}/src/host/mod_client.cpp
    ${ROOT}/src/host/mod_functions.cpp
    ${ROOT}/src/host/mods.cpp
    ${ROOT}/src/host/save_data.cpp
    ${ROOT}/src/host/settings.cpp
    ${ROOT}/src/host/tbcr_service.cpp
    ${ROOT}/src/host/values.cpp
    ${ROOT}/src/platform/memory.cpp
    ${ROOT}/src/platform/switch/memory.cpp
    ${ROOT}/src/platform/switch/native_module.cpp
    ${ROOT}/src/platform/switch/worker.cpp
    ${ROOT}/src/runtime/shared/client_settings.cpp
    ${ROOT}/src/runtime/shared/engine_services.cpp
    ${ROOT}/src/runtime/shared/runtime.cpp
    ${ROOT}/src/runtime/switch/engine_allocator.cpp
    ${ROOT}/src/runtime/switch/function_dispatch.cpp
    ${ROOT}/src/runtime/switch/object_operations.cpp
    ${ROOT}/src/runtime/switch/value_operations.cpp
    ${ROOT}/src/unreal/asset_publication.cpp
    ${ROOT}/src/unreal/capture_service.cpp
    ${ROOT}/src/unreal/console_variables.cpp
    ${ROOT}/src/unreal/engine_libraries.cpp
    ${ROOT}/src/unreal/engine_text.cpp
    ${ROOT}/src/unreal/function_hooks.cpp
    ${ROOT}/src/unreal/game_services.cpp
    ${ROOT}/src/unreal/inherited_values.cpp
    ${ROOT}/src/unreal/managed_value_bridge.cpp
    ${ROOT}/src/unreal/materials.cpp
    ${ROOT}/src/unreal/message_definition_provider.cpp
    ${ROOT}/src/unreal/mmi_source_publisher.cpp
    ${ROOT}/src/unreal/object_discovery.cpp
    ${ROOT}/src/unreal/object_inspection.cpp
    ${ROOT}/src/unreal/object_operations.cpp
    ${ROOT}/src/unreal/object_property_provider.cpp
    ${ROOT}/src/unreal/object_reflection.cpp
    ${ROOT}/src/unreal/object_targets.cpp
    ${ROOT}/src/unreal/property_chain.cpp
    ${ROOT}/src/unreal/property_import.cpp
    ${ROOT}/src/unreal/property_path.cpp
    ${ROOT}/src/unreal/property_scalar.cpp
    ${ROOT}/src/unreal/property_text.cpp
    ${ROOT}/src/unreal/publication_context.cpp
    ${ROOT}/src/unreal/sparse_containers.cpp
    ${ROOT}/src/unreal/table_definition_provider.cpp
    ${ROOT}/src/unreal/value_reader.cpp
    ${ROOT}/src/unreal/widgets.cpp
)
target_link_libraries(services PUBLIC lua)
# devkitA64's C limits.h leaves out LLONG_MAX in C++; Lua's headers need it.
set_source_files_properties(${ROOT}/src/adapters/lua/lua_mod.cpp PROPERTIES COMPILE_OPTIONS "-include;climits")

add_library(module_early OBJECT
    ${ROOT}/src/bootstrap/switch/module.cpp
    ${ROOT}/src/platform/switch/cxx_runtime.cpp
    ${ROOT}/src/platform/switch/game_file_device.cpp
    ${ROOT}/src/platform/switch/game_filesystem.cpp
    ${ROOT}/src/platform/switch/process_memory.cpp
    ${ROOT}/src/runtime/switch/build_identity.cpp
    ${ROOT}/src/runtime/switch/entry_hook.cpp
    ${ROOT}/src/runtime/switch/filesystem_lifecycle.cpp
)
add_library(module_late OBJECT
    ${ROOT}/src/platform/switch/file_log.cpp
    ${ROOT}/src/platform/switch/module_heap.cpp
    ${ROOT}/src/runtime/switch/api_runtime.cpp
    ${ROOT}/src/runtime/switch/lifecycle_hooks.cpp
    ${ROOT}/src/runtime/switch/native_loader_lifecycle.cpp
    ${ROOT}/src/runtime/switch/object_access.cpp
    ${ROOT}/src/runtime/switch/tick_hook.cpp
)
add_library(module_asm OBJECT
    ${ROOT}/src/bootstrap/switch/module.S
    ${ROOT}/src/runtime/switch/lifecycle_hooks.S
)
set_target_properties(module_early module_late PROPERTIES CXX_EXTENSIONS OFF)
foreach(target module_early module_late)
    target_compile_options(${target} PRIVATE -Wall -Wextra -fno-builtin -mno-outline-atomics
        -fno-stack-protector -fno-threadsafe-statics -fvisibility=hidden)
endforeach()
target_compile_options(module_early PRIVATE
    -fno-exceptions -fno-rtti -fno-unwind-tables -fno-asynchronous-unwind-tables)
target_compile_options(module_late PRIVATE -Wno-missing-field-initializers)

set(LAYOUT ${ROOT}/src/bootstrap/switch)
add_custom_command(OUTPUT subsdk9
    COMMAND ${CMAKE_CXX_COMPILER} -nostdlib -nostartfiles -nodefaultlibs -shared -fPIC
        -Wl,-T,${LAYOUT}/module.ld -Wl,-init,infinifusion_switch_init
        -Wl,-soname,infinifusion-switch -Wl,--hash-style=sysv -Wl,--build-id=sha1
        -Wl,--no-undefined -Wl,--gc-sections -Wl,-Bsymbolic
        -Wl,--version-script,${LAYOUT}/module.exports
        $<TARGET_OBJECTS:module_early> $<TARGET_OBJECTS:module_late> $<TARGET_OBJECTS:module_asm>
        -Wl,--start-group $<TARGET_FILE:services> $<TARGET_FILE:lua> -Wl,--end-group
        -Wl,--start-group -lstdc++ -lsysbase -lc -lm -lgcc -Wl,--end-group -o subsdk9.elf
    COMMAND ${NX_ELF2NSO_EXE} subsdk9.elf subsdk9
    DEPENDS services lua module_early module_late module_asm
        $<TARGET_OBJECTS:module_early> $<TARGET_OBJECTS:module_late> $<TARGET_OBJECTS:module_asm>
        ${LAYOUT}/module.ld ${LAYOUT}/module.exports
    COMMAND_EXPAND_LISTS VERBATIM)
add_custom_target(infinifusion_switch ALL DEPENDS subsdk9)
