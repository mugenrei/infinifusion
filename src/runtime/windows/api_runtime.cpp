#include "runtime/windows/api_runtime.hpp"

#include "platform/windows/native_module.hpp"
#include "runtime/windows/engine_bindings.hpp"
#include "runtime/windows/log.hpp"

namespace infinifusion::runtime::windows {

std::atomic<ApiRuntime*> g_api{};

ApiRuntime::ApiRuntime(std::uint8_t* image, std::uint64_t game_thread, bool script_bodies)
    : objects(std::make_shared<ObjectAccess>(image, game_thread, script_bodies)),
      module_loader(platform::make_native_module_loader()) {
    attach_engine(objects, make_value_operations(image, game_thread),
                  make_engine_allocator(image, game_thread), make_object_serial_operation(image, game_thread),
                  make_function_dispatcher(image), log_line);
}

}
