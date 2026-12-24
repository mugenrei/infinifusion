# Install

## Steam

You need the Steam version of the game, build 17140961 (the game's version 1.0.3a).

1. Close the game.
2. Download the Windows zip from the
   [releases on GitHub](https://github.com/mugenrei/infinifusion/releases).
3. Open the game's folder and go to `Project\Binaries\Win64`. `SMT5V-Win64-Shipping.exe` is there.
4. If there is already a `winmm.dll`, it belongs to another mod: move it somewhere safe. If it is an
   older Infinifusion, replace it.
5. Copy `winmm.dll` and `infinifusion.ini` from the zip's `runtime` folder into that folder.
6. Create the folder `Project\Content\Paks\~mods\Infinifusion`. Mods go there.

Start the game once and close it. `infinifusion.log` is now next to the DLL. If it is there,
Infinifusion runs.

```text
[INFO] Infinifusion 2026.NNNN (Release), plugin API 0x20000
```

## Switch

You need a console that runs Atmosphere and the game at version 1.0.3 (title ID `010069C01AB82000`).

> [!WARNING]
> On the console I have run JSON and Lua test mods and the [example quest](cases/first-request.md). A battle, a
> fusion and a long session are not checked yet.

1. Close the game.
2. Download the Switch zip from the [releases on GitHub](https://github.com/mugenrei/infinifusion/releases).
3. Look in `atmosphere/contents/010069C01AB82000/exefs` on the SD card. If another mod already has a
   `subsdk9` or `main.npdm` there, stop: the two cannot be installed together.
4. Copy the zip's `atmosphere` and `infinifusion` folders to the root of the SD card and let them merge.

Mods go in `sd:/infinifusion/mods/`. The log is `sd:/infinifusion/infinifusion.log`.

## Add a mod

A mod is one folder with a `mod.json` in it. Put the whole folder in the mods folder:

```text
Project\Content\Paks\~mods\Infinifusion\
  some-mod\
    mod.json
    names.json
    main.lua
```

- Some mods also come with `.pak` files. Put those where the mod's own instructions say.
- To turn a mod off without deleting it, set `"enabled": false` in its `mod.json`.
- A mod in the form of a `.dll` is a native plugin. It goes in
  `Project\Binaries\Win64\infinifusion_plugins`. It is a program with full access to your PC, so get it
  from its author. Plugins do not load on the Switch yet.
- Mods made for Infinifusion 1.0, 1.1 or 1.2 do not load. Get the mod's newer version, or
  [move it over yourself](from-1x.md).

## Update

Copy the new `winmm.dll` over the old one, or the new `subsdk9` and `main.npdm` on the Switch. Your
`infinifusion.ini` from 1.0 or later still works. The settings are listed in the
[reference](REFERENCE.md#settings).

Keep `infinifusion-ids.json`, the file next to `infinifusion.ini`, if you have one. It holds the
numbers that mods [asked Infinifusion to pick](concepts/new-entries.md).

## Uninstall

Close the game and delete `winmm.dll`, or `subsdk9` and `main.npdm` on the Switch. If you moved
another mod's `winmm.dll` away, put it back. Your mod folders can stay.

If a mod gave you something that only exists with it, such as a new demon in your party, go back to a
save from before.

Next: [make a first mod](getting-started.md).
