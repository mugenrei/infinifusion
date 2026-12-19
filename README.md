<h1>
  <picture>
    <source media="(prefers-color-scheme: light)" srcset="docs/logo-light.svg">
    <img src="docs/logo.svg" alt="Infinifusion" width="600">
  </picture>
</h1>

Standalone JSON and Lua modding for SMTV Vengeance, on Steam and Switch.

JSON mods change reflected UDataTable rows, ScriptMessageAsset entries, MMIAsset TBCR records and reflected UObject/Blueprint properties. Lua mods add rules on top: they react to the game, hook game and Blueprint functions and call them. For version 1.0.3a Steam build 17140961 and Switch 1.0.3, haven't tested on other versions.

## Build

### Visual Studio (Recommended)

1. Open `Infinifusion.sln` in Visual Studio 2022 (with Desktop development with C++).
2. Select **Release** and **x64**.
3. Build the solution (`Ctrl+Shift+B`).

The compiled `winmm.dll` and `infinifusion.ini` will be output to `bin/Release/`.

### MSBuild (Command Line)

In a Developer Command Prompt or PowerShell:

```powershell
msbuild Infinifusion.sln /p:Configuration=Release /p:Platform=x64
```

### CMake

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

### Switch

Needs devkitPro with `switch-dev`. In its MSYS2 shell:

```sh
cmake -S switch -B build/switch -DCMAKE_TOOLCHAIN_FILE=$DEVKITPRO/cmake/Switch.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build/switch
```

That gives you `build/switch/subsdk9`. The `main.npdm` that goes with it is in the release zip.

## Install

On Switch (Atmosphere), see [INSTALL-SWITCH.md](INSTALL-SWITCH.md). On Steam:

- Copy `winmm.dll` and `infinifusion.ini` to the runtime folder on `Project/Binaries/Win64`.

- Place each mod folder (containing `mod.json`, `main.lua` or both) under `Project/Content/Paks/~mods/infinifusion`.

## Tips

- F6 reloads changed definitions, some changes require a menu reopening, a fresh asset load, or restarting the
game. Lua scripts load at startup, so a changed `main.lua` needs a restart.

- For troubleshooting, set `[Logging] DebugMode=true` in `infinifusion.ini`, restart, reproduce the issue, then close the game and send `infinifusion.log` with the mod versions and reproduction steps, `infinifusion.previous.log` retains the preceding run. Set it back to false for playing normal.

- To uninstall a manual copy, close the game and remove the installed DLL.

Copyright (c) 2026 mugenrei.