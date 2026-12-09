cmake_minimum_required(VERSION 3.24)
project(infinifusion VERSION 1.0.0 LANGUAGES C CXX ASM_MASM)

if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "Infinifusion builds with 64-bit MSVC only")
endif()

add_library(winmm SHARED
    src/adapters/json/json_mods.cpp
    src/adapters/json/property_values.cpp
    src/bootstrap/proxy.cpp
    src/core/engine.cpp
    src/core/provider.cpp
    src/core/table_patch.cpp
    src/core/tbcr_patch.cpp
    src/core/value.cpp
    src/formats/id_spaces.cpp
    src/formats/json.cpp
    src/formats/tbcr.cpp
    src/formats/tbcr_schema.cpp
    src/formats/text_languages.cpp
    src/host/api_host.cpp
    src/host/client_session.cpp
    src/host/tbcr_service.cpp
    src/platform/memory.cpp
    src/platform/windows/memory.cpp
    src/platform/windows/worker.cpp
    src/runtime/shared/client_settings.cpp
    src/runtime/shared/engine_services.cpp
    src/runtime/shared/runtime.cpp
    src/runtime/windows/engine_allocator.cpp
    src/runtime/windows/function_dispatch.cpp
    src/runtime/windows/object_serial.cpp
    src/runtime/windows/runtime.cpp
    src/runtime/windows/value_operations.cpp
    src/unreal/engine_text.cpp
    src/unreal/game_services.cpp
    src/unreal/managed_value_bridge.cpp
    src/unreal/message_definition_provider.cpp
    src/unreal/mmi_source_publisher.cpp
    src/unreal/object_discovery.cpp
    src/unreal/object_inspection.cpp
    src/unreal/object_property_provider.cpp
    src/unreal/object_reflection.cpp
    src/unreal/object_serial.cpp
    src/unreal/object_targets.cpp
    src/unreal/property_chain.cpp
    src/unreal/property_import.cpp
    src/unreal/property_path.cpp
    src/unreal/property_text.cpp
    src/unreal/publication_context.cpp
    src/unreal/sparse_containers.cpp
    src/unreal/table_definition_provider.cpp
    src/bootstrap/proxy_stubs.asm
    src/bootstrap/winmm.def
)
target_include_directories(winmm PRIVATE src include)
target_compile_features(winmm PRIVATE cxx_std_20)
target_compile_definitions(winmm PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE INFINIFUSION_NATIVE_API=1)
target_compile_options(winmm PRIVATE $<$<COMPILE_LANGUAGE:CXX>:/W4 /permissive- /EHa /utf-8 /Zc:__cplusplus /Zc:preprocessor>)
target_link_options(winmm PRIVATE /PDBALTPATH:winmm.pdb)
target_link_libraries(winmm PRIVATE kernel32 psapi version)
set_target_properties(winmm PROPERTIES PREFIX "" MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

add_custom_command(TARGET winmm POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/config/infinifusion.ini" "$<TARGET_FILE_DIR:winmm>/infinifusion.ini")
install(TARGETS winmm RUNTIME DESTINATION .)
install(FILES config/infinifusion.ini DESTINATION .)
