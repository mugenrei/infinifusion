# Infinifusion for Switch

Infinifusion runs JSON and Lua mods for Shin Megami Tensei V: Vengeance on a
Nintendo Switch. It needs a console running Atmosphere (it is installed under
`atmosphere/contents` on the SD card) and the game at version 1.0.3, title ID
`010069C01AB82000`. No other mod loader is needed.

Switch support is new and has been tried on one console, always in handheld mode, with JSON
and Lua mods: loading saves, the map, menus, battles, fusions and the Demon Haunt. Docked mode
and hours of play have not been checked yet.

## What goes on the SD card

```text
SD card/
  atmosphere/contents/010069C01AB82000/exefs/
    subsdk9                 the Infinifusion module
    main.npdm               the game's own NPDM, prepared to load the module
  infinifusion/
    infinifusion.ini        settings
    infinifusion-mods.ini   what you choose in your mods, written when the first such mod has run
    README.md               this page
    docs/                   how to write mods: REFERENCE.md and the service pages
    install-manifest.json   list of installed files and their hashes
    mods/                   your mods, one folder each
    plugins/                for native plugins; nothing to put here yet (see below)
    infinifusion.log        the log, written when the game runs
```

## Install

1. Close the game.
2. If `atmosphere/contents/010069C01AB82000/exefs` already has a `subsdk9` or
   `main.npdm` from another mod, stop: the two mods cannot both be installed.
3. Copy the `atmosphere` and `infinifusion` folders from the ZIP to the root of
   the SD card and let them merge. To update, do the same; keep your own
   `infinifusion/infinifusion.ini` if you changed it.

Mods made for Infinifusion 1.0, 1.1 or 1.2 do not load: get each mod's version for this release.

## Use

1. Put each mod folder (the one with `mod.json` inside) in
   `sd:/infinifusion/mods/`.
2. Start the game normally from the HOME menu.

How to write mods is described at <https://mugenrei.com/infinifusion/>, and in
`docs/REFERENCE.md`, which comes with this package.

A mod's `main.lua` is a script that reacts to the game while you play. It loads
with its mod, and runs again from the top when it changes. To turn a mod off without removing
it, set `"enabled": false` in its `mod.json`.

Some mods let you choose: a number, a switch, a difficulty. Their choices are in
`sd:/infinifusion/infinifusion-mods.ini`, a section for each mod, with what each one does and can
be. Write your value in place of `default`. What you chose stays when you update the mod.

Native plugins are not ready on the Switch. Infinifusion looks for `.nro` files in the
`plugins` folder, but there is no way yet to build one it can load, and none has been
loaded on a console. Use JSON and Lua mods.

With `HotReload=true` (the default), Infinifusion notices when a mod's files
change while the game runs and applies them. There is no reload key on Switch.
To ask for a reload yourself, even with `HotReload=false`, write any new text
(up to 4096 bytes) into `sd:/infinifusion/reload.request`. Each change of its
contents asks for one reload. Text that is already there when the game starts
does not count, and the file is never deleted.

A reload changes what Infinifusion applies. It does not rebuild what the game
has already loaded; some changes show only after you reopen a menu, enter a new
area or restart the game.

## If something goes wrong

The log is `sd:/infinifusion/infinifusion.log`; the one of the run before is
`infinifusion.previous.log`. Read it after you close the game. Each
mod change is there with its result, for example `state=Applied error=None`.

To report a problem, set `DebugMode=true` in `infinifusion/infinifusion.ini`, repeat the
problem, close the game and send the log with your mod list and the steps. Set `DebugMode`
back to `false` afterwards.

## Uninstall

Delete `subsdk9` and `main.npdm` from
`atmosphere/contents/010069C01AB82000/exefs/`. The `infinifusion` folder can
stay or be deleted.
