#pragma once

#include "platform/native_module.hpp"
#include <memory>

namespace infinifusion::platform {

std::unique_ptr<NativeModuleLoader> make_native_module_loader();

}
