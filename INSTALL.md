# Infinifusion 1.2 for Windows

Infinifusion 1.2 lets you use JSON and Lua mods with Shin Megami Tensei V:
Vengeance. A JSON mod is a folder of text files that changes game data, such as
names, stats or camera settings; a Lua mod adds rules that react to the game.
Several mods can be active at once; if two change the same value, the one with
the higher priority wins and the log says so.

It works only with the Steam version of the game, build 17140961. No other mod
loader is needed.

## Install

1. Close the game.
2. Open the game's folder and go to `Project\Binaries\Win64`. You should see
   `SMT5V-Win64-Shipping.exe` there.
3. If a `winmm.dll` is already in that folder, it belongs to another mod.
   Move it somewhere safe first. If it is from Infinifusion 0.9.0, replace it
   and its `infinifusion.ini`: the settings have changed. If it is from 1.0.0
   or 1.1.0, replace it; your old `infinifusion.ini` still works and Lua mods load with it.
4. Copy `winmm.dll` and `infinifusion.ini` from this
   package into `Project\Binaries\Win64`.

Keep `LICENSE` and `ACKNOWLEDGEMENTS.md` with the files if you pass them on.

## Add mods

Each mod is one folder with a `mod.json` file, a `main.lua` file or both inside.
Put mod folders here
(create the folder if it does not exist):

```text
Project\Content\Paks\~mods\Infinifusion\
```

To use a different folder, change `ModsDirectory` in the `[Mods]` section of
`infinifusion.ini`. Some mods also come with `.pak` files; install those as the
mod's own instructions say. The JSON format is described in `MOD-FORMAT.md`,
which comes with this package.

A mod can also come with a `main.lua` file: that part is a script that reacts to
the game while you play. It goes in the same mod folder and loads when the game
starts. Changes to a `main.lua` need a restart; F6 does not reload it. To turn
off a mod's script without removing the mod, list only the scripts you want in
`LuaMods` (see Settings).

## Change mods while the game runs

Infinifusion notices when you save a mod's files and applies the change. You
can also press **F6** to apply the current files right away. The key only works
while the game window is in front. To use another key, change `ReloadKey` in
`infinifusion.ini` (F1 to F24, Insert, Home, End, PageUp, PageDown or Pause).

Reloading changes what Infinifusion applies. It cannot rebuild everything the
game has already loaded, so some changes only show after you reopen a menu,
enter a new area or restart the game. Follow each mod's instructions.
Infinifusion never edits your save files.

## Settings

These are the contents of `infinifusion.ini`. Restart the game after changing
the file.

```ini
; Infinifusion settings. Restart the game after changing this file.

[Mods]
; Folder with your Infinifusion mods, one folder per mod.
ModsDirectory=../../Content/Paks/~mods/Infinifusion

; Apply changes to mod files while the game is running.
HotReload=true

; Press this key to apply mod changes right away. Works while the game window is
; in front. F1 to F24, Insert, Home, End, PageUp, PageDown or Pause.
ReloadKey=F6

[API]
; Lua mods are folders in the mods folder with a main.lua; they load when the
; game starts (changes need a restart). Names separated by semicolons to load
; only those, * for all, or nothing to load none.
LuaMods=*

[Logging]
; Set to true when reporting a problem: the log then records every change
; Infinifusion makes, with its result and timing. Reproduce the problem, close
; the game and send infinifusion.log.
DebugMode=false
```

## If something goes wrong

Infinifusion writes `infinifusion.log` next to `winmm.dll`. The log of the
previous start is kept as `infinifusion.previous.log`. Each mod change is
logged with its result, for example `state=Applied error=None`.

To report a problem:

1. Set `DebugMode=true` in the `[Logging]` section of `infinifusion.ini`.
2. Start the game and repeat the problem.
3. Close the game and send `infinifusion.log` together with your mod list and
   the steps to reproduce.
4. Set `DebugMode` back to `false`.

The log can contain your folder paths and mod contents; check it before you
share it.

## Uninstall

Close the game and delete `winmm.dll` from `Project\Binaries\Win64`. Put back
any `winmm.dll` you moved away during installation. Your mod folders and
`infinifusion.ini` can stay.

Infinifusion is free software under GPL-3.0-only. Copyright (c) 2026 mugenrei.
