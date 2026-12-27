<h1>
  <picture>
    <source media="(prefers-color-scheme: light)" srcset="docs/logo-light.svg">
    <img src="docs/logo.svg" alt="Infinifusion" width="600">
  </picture>
</h1>

Infinifusion lets you use and make mods for Shin Megami Tensei V: Vengeance, on Steam and on a Switch with Atmosphere. A mod is a
folder with small text files. JSON changes the game's data: tables, text, stats, Blueprints. It can add a skill or a demon. Lua adds rules
that react to the game while you play: a battle, an enemy that decides for itself, a quest. Two mods can change the same table and both work.

**[The documentation](https://mugenrei.com/infinifusion/)** has everything: how to install it, a first mod, guides,
lists of IDs, [what the game's 2,433 functions do](https://mugenrei.com/infinifusion/#/game/), and the full reference.

This is a whole file of a mod. It renames Pixie:

```json
{ "smtvv.script_message": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName",
      "label": "CHR_NAME_059_PIXIE",
      "set": { "MessageTextPages": [ "Mugen" ] } } ] }
```

And this is a whole script. The Nahobino takes half the damage in every battle:

```lua
smtvv.battle.hit.on("post", function(hit)
    if hit.target.place == 0 then hit.damage = hit.damage / 2 end
end)
```

It works with the Steam version, build 17140961, and with version 1.0.3 on the Switch. I haven't tested other versions. It is one
`winmm.dll` and needs no other mod loader.

## You want to play with mods

- **Steam:** get the zip from the [releases](https://github.com/mugenrei/infinifusion/releases) and copy `winmm.dll` and
  `infinifusion.ini` into the game's `Project\Binaries\Win64`. Mods go into `Project\Content\Paks\~mods\Infinifusion`, one folder
  each. Every step is in [INSTALL.md](INSTALL.md).
- **Switch:** see [INSTALL-SWITCH.md](INSTALL-SWITCH.md).

Mods made for 1.0, 1.1 or 1.2 don't load any more. Get the new version of the mod, or
[move it over](https://mugenrei.com/infinifusion/#/from-1x).

## You want to make one

Start with [your first mod](https://mugenrei.com/infinifusion/#/getting-started). You need a text editor and nothing else.

If something doesn't work, `infinifusion.log` next to `winmm.dll` says why, and
[this page](https://mugenrei.com/infinifusion/#/troubleshooting) explains the usual lines. If you open an issue, add that log.

## Build it yourself

You need this only to change Infinifusion.

**Visual Studio 2022** with "Desktop development with C++": open `Infinifusion.sln`, choose **Release** and **x64**, and build. Or in a
Developer PowerShell:

```powershell
msbuild Infinifusion.sln /p:Configuration=Release /p:Platform=x64
```

`winmm.dll` and `infinifusion.ini` are then in `bin/Release/`.

**CMake** also works. The DLL is then in `build/Release/`:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

**Switch:** needs devkitPro with `switch-dev`. In its MSYS2 shell:

```sh
cmake -S switch -B build/switch -DCMAKE_TOOLCHAIN_FILE=$DEVKITPRO/cmake/Switch.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build/switch
```

That gives you `build/switch/subsdk9`. The `main.npdm` that goes with it is in the release zip.

## License

See [LICENSE](LICENSE) and [ACKNOWLEDGEMENTS.md](ACKNOWLEDGEMENTS.md). Copyright (c) 2026 mugenrei.
