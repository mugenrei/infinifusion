# Infinifusion for Windows

Infinifusion lets you use JSON and Lua mods with Shin Megami Tensei V:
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
   Move it somewhere safe first. If it is from an older Infinifusion, replace it.
   Your `infinifusion.ini` from 1.0, 1.1 or 1.2 still works; replace the one from
   0.9, whose settings were different. Mods made for those versions do not load:
   get each mod's version for this release.
4. Copy `winmm.dll` and `infinifusion.ini` from this
   package into `Project\Binaries\Win64`.

Keep `LICENSE` and `ACKNOWLEDGEMENTS.md` with the files if you pass them on.

## Add mods

Each mod is one folder with a `mod.json` file that names it, its `.json` files
and, for a scripted mod, a `main.lua`. Put mod folders here
(create the folder if it does not exist):

```text
Project\Content\Paks\~mods\Infinifusion\
```

To use a different folder, change `ModsDirectory` in the `[Mods]` section of
`infinifusion.ini`. Some mods also come with `.pak` files; install those as the
mod's own instructions say. How to write mods is described at
<https://mugenrei.com/infinifusion/>, and in `docs/REFERENCE.md`, which comes with
this package.

A mod's `main.lua` is a script that reacts to the game while you play. It loads
with its mod, and runs again from the top when you save it. To turn a
mod off without removing it, set `"enabled": false` in its `mod.json`.

## Choose in your mods

Some mods let you choose: a number, a switch, a difficulty. Their choices are in
`infinifusion-mods.ini` beside `winmm.dll`, a section for each mod, with what each one
does and can be. Infinifusion makes the file when the first such mod has run. Write your
value in place of `default` and save the file. What you chose stays when you update the mod.

## Native plugins

Some mods come as a `.dll` file. Put it in `Project\Binaries\Win64\infinifusion_plugins`
(create the folder if it does not exist) and restart the game; remove the file to
uninstall it. A native plugin is a program that runs inside the game with full
access to your PC, so get it from its author.

## Change mods while the game runs

Infinifusion notices when you save a mod's files or `infinifusion-mods.ini` and applies the change. You
can also press **F6** to apply the current files right away. The key only works
while the game window is in front. To use another key, change `ReloadKey` in
`infinifusion.ini` (F1 to F24, Insert, Home, End, PageUp, PageDown or Pause).

Reloading changes what Infinifusion applies. It cannot rebuild everything the
game has already loaded, so some changes only show after you reopen a menu,
enter a new area or restart the game. Follow each mod's instructions.
Infinifusion never edits the save files you have. A mod can keep something of its own in a save
that you make, such as how far its quest is; the game loads that save without Infinifusion too.

## Settings

These are the contents of `infinifusion.ini`. Restart the game after changing
the file.

```ini
; Infinifusion settings. Restart the game after changing this file.

[Mods]
; Folder with your Infinifusion mods, one folder per mod. A mod folder holds
; mod.json, its .json files and, for a scripted mod, main.lua.
ModsDirectory=../../Content/Paks/~mods/Infinifusion

; Apply changes to mod files while the game is running. A changed main.lua runs
; again from the top.
HotReload=true

; Press this key to apply mod changes right away. Works while the game window is
; in front. F1 to F24, Insert, Home, End, PageUp, PageDown or Pause.
ReloadKey=F6

[API]
; Folder with native plugins, next to winmm.dll. Put a plugin's .dll here to
; install it.
PluginsDirectory=infinifusion_plugins

; * loads every plugin in that folder. Names separated by semicolons load only
; those; empty loads none.
NativePlugins=*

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
the files that begin with `infinifusion` can stay.

Infinifusion is free software under GPL-3.0-only. Copyright (c) 2026 mugenrei.
