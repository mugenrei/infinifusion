# Native plugins

Most mods don't need this. JSON changes data, Lua adds rules, and both work on Steam and on the Switch. A native plugin is a DLL in
C++ that uses the same services with the same names. It makes sense when you

- need something outside the game: files, a window, the network, another program
- have a lot to calculate in every frame
- already have C++ code you want to use

> [!WARNING]
> Native plugins work on Steam only for now. They can't be built for the Switch yet. A Lua mod runs on both.

This is a whole plugin. It writes a line to the log each time you learn a Miracle:

`my-plugin.cpp`:

```cpp
#include "infinifusion/sdk.hpp"
namespace sdk = infinifusion::sdk;

static void start(sdk::Mod& mod) {
    mod.log("Hello from C++");

    mod.on("smtvv.god_parameter.GodParameterSkillLearning", "post", [&mod](sdk::Context& call) {
        mod.log("Miracle " + std::to_string(call["argSkillID"].as<int>()) + " learned");
    });
}

extern "C" IF_EXPORT uint32_t IF_CALL Infinifusion_PluginEntry(const IF_Api* api, IF_Plugin* plugin) {
    return sdk::plugin<start>(api, plugin, "yourname.my-plugin", "My plugin", 100); // ID, name, priority
}
```

If you know [Lua](lua/game.md), you know the shape: `start` is `main.lua`, `mod.on` is `on`, and `call["argSkillID"]` is
`call.argSkillID`. Everything a script can do is here too, but `wait`: battles, `mod.after`, `mod.setting`, values in the save, functions for
other mods.

## Build and install it

1. Get Infinifusion's source from [GitHub](https://github.com/mugenrei/infinifusion). You need its `include/` folder only.
2. Build a normal 64-bit DLL. A `CMakeLists.txt` that does it is in the
   [reference](REFERENCE.md#build-and-install).
3. Put the DLL into `infinifusion_plugins`, next to `winmm.dll`. Start the game.

A plugin stays loaded until the game closes, so restart after each build.

## Where to look next

- [One description, three forms](REFERENCE.md#one-description-three-forms): the same change in JSON, Lua and C++.
- [Native plugins](REFERENCE.md#native-plugins) in the reference: every call, threads, errors, versions.
- The headers themselves: `include/infinifusion/sdk.hpp`, and `api.h` for plain C.

A plugin built for 2.0 works as it is. One built for 1.x has to be rebuilt: [moving from 1.x](from-1x.md).
