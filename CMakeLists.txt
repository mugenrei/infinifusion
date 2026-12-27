cmake_minimum_required(VERSION 3.24)
project(infinifusion LANGUAGES C CXX ASM_MASM)

if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "Infinifusion builds with 64-bit MSVC only")
endif()

add_library(lua STATIC
    third_party/lua/lapi.c
    third_party/lua/lauxlib.c
    third_party/lua/lbaselib.c
    third_party/lua/lcode.c
    third_party/lua/lcorolib.c
    third_party/lua/lctype.c
    third_party/lua/ldblib.c
    third_party/lua/ldebug.c
    third_party/lua/ldo.c
    third_party/lua/ldump.c
    third_party/lua/lfunc.c
    third_party/lua/lgc.c
    third_party/lua/linit.c
    third_party/lua/liolib.c
    third_party/lua/llex.c
    third_party/lua/lmathlib.c
    third_party/lua/lmem.c
    third_party/lua/loadlib.c
    third_party/lua/lobject.c
    third_party/lua/lopcodes.c
    third_party/lua/loslib.c
    third_party/lua/lparser.c
    third_party/lua/lstate.c
    third_party/lua/lstring.c
    third_party/lua/lstrlib.c
    third_party/lua/ltable.c
    third_party/lua/ltablib.c
    third_party/lua/ltm.c
    third_party/lua/lundump.c
    third_party/lua/lutf8lib.c
    third_party/lua/lvm.c
    third_party/lua/lzio.c
)
target_include_directories(lua PUBLIC third_party/lua)
set_target_properties(lua PROPERTIES C_STANDARD 99 MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

add_library(winmm SHARED
    src/adapters/json/json_mods.cpp
    src/adapters/lua/lua_mod.cpp
    src/bootstrap/proxy.cpp
    src/core/engine.cpp
    src/core/engine_pass.cpp
    src/core/provider.cpp
    src/core/suggest.cpp
    src/core/table_patch.cpp
    src/core/tbcr_patch.cpp
    src/core/value.cpp
    src/formats/id_spaces.cpp
    src/formats/json.cpp
    src/formats/tbcr.cpp
    src/formats/tbcr_schema.cpp
    src/formats/text_languages.cpp
    src/game/battle.cpp
    src/game/constants.cpp
    src/game/demon_pairs.cpp
    src/game/save_part.cpp
    src/game/unit.cpp
    src/game/unit_cap.cpp
    src/host/api_host.cpp
    src/host/callbacks.cpp
    src/host/client_session.cpp
    src/host/definitions.cpp
    src/host/event_script.cpp
    src/host/mod_client.cpp
    src/host/mod_functions.cpp
    src/host/mods.cpp
    src/host/save_data.cpp
    src/host/settings.cpp
    src/host/tbcr_service.cpp
    src/host/values.cpp
    src/platform/memory.cpp
    src/platform/windows/memory.cpp
    src/platform/windows/native_module.cpp
    src/platform/windows/worker.cpp
    src/runtime/shared/client_settings.cpp
    src/runtime/shared/engine_services.cpp
    src/runtime/shared/runtime.cpp
    src/runtime/windows/api_runtime.cpp
    src/runtime/windows/engine_allocator.cpp
    src/runtime/windows/entry_hook.cpp
    src/runtime/windows/function_dispatch.cpp
    src/runtime/windows/lifecycle_hooks.cpp
    src/runtime/windows/log.cpp
    src/runtime/windows/object_access.cpp
    src/runtime/windows/object_operations.cpp
    src/runtime/windows/rule_hooks.cpp
    src/runtime/windows/runtime.cpp
    src/runtime/windows/value_operations.cpp
    src/unreal/asset_publication.cpp
    src/unreal/capture_service.cpp
    src/unreal/console_variables.cpp
    src/unreal/engine_libraries.cpp
    src/unreal/engine_text.cpp
    src/unreal/function_hooks.cpp
    src/unreal/game_services.cpp
    src/unreal/inherited_values.cpp
    src/unreal/managed_value_bridge.cpp
    src/unreal/materials.cpp
    src/unreal/message_definition_provider.cpp
    src/unreal/mmi_source_publisher.cpp
    src/unreal/object_discovery.cpp
    src/unreal/object_inspection.cpp
    src/unreal/object_operations.cpp
    src/unreal/object_property_provider.cpp
    src/unreal/object_reflection.cpp
    src/unreal/object_targets.cpp
    src/unreal/property_chain.cpp
    src/unreal/property_import.cpp
    src/unreal/property_path.cpp
    src/unreal/property_scalar.cpp
    src/unreal/property_text.cpp
    src/unreal/publication_context.cpp
    src/unreal/sparse_containers.cpp
    src/unreal/table_definition_provider.cpp
    src/unreal/value_reader.cpp
    src/unreal/widgets.cpp
    src/bootstrap/proxy_stubs.asm
    src/bootstrap/winmm.def
)
target_include_directories(winmm PRIVATE src include)
target_compile_features(winmm PRIVATE cxx_std_20)
target_compile_definitions(winmm PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
target_compile_options(winmm PRIVATE $<$<COMPILE_LANGUAGE:CXX>:/W4 /permissive- /EHa /utf-8 /Zc:__cplusplus /Zc:preprocessor>)
target_link_options(winmm PRIVATE /PDBALTPATH:winmm.pdb)
target_link_libraries(winmm PRIVATE lua kernel32 psapi version)
set_target_properties(winmm PROPERTIES PREFIX "" MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

add_custom_command(TARGET winmm POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/config/infinifusion.ini" "$<TARGET_FILE_DIR:winmm>/infinifusion.ini")
install(TARGETS winmm RUNTIME DESTINATION .)
install(FILES config/infinifusion.ini DESTINATION .)
