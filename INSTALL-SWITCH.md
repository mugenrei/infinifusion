# Infinifusion 1.1 for Switch

Infinifusion 1.1 runs JSON and Lua mods for Shin Megami Tensei V: Vengeance on a
Nintendo Switch. It needs a console running Atmosphere (it is installed under
`atmosphere/contents` on the SD card) and the game at version 1.0.3, title ID
`010069C01AB82000`. No other mod loader is needed.

Switch support is new and has been tested on one console.

## What goes on the SD card

```text
SD card/
  atmosphere/contents/010069C01AB82000/exefs/
    subsdk9                 the Infinifusion module
    main.npdm               the game's own NPDM, prepared to load the module
  infinifusion/
    infinifusion.ini        settings
    README.md               this page
    install-manifest.json   list of installed files and their hashes
    mods/                   your mods, one folder each
    logs/                   log files
```

## Install

1. Close the game.
2. If `atmosphere/contents/010069C01AB82000/exefs` already has a `subsdk9` or
   `main.npdm` from another mod, stop: the two mods cannot both be installed.
3. Copy the `atmosphere` and `infinifusion` folders from the ZIP to the root of
   the SD card and let them merge. To update, do the same; keep your own
   `infinifusion/infinifusion.ini` if you changed it.

## Use

1. Put each mod folder (the one with `mod.json`, `main.lua` or both inside) in
   `sd:/infinifusion/mods/`.
2. Start the game normally from the HOME menu.

The JSON mod format is described in `MOD-FORMAT.md`, which comes with this package.

A mod can also come with a `main.lua` file: that part is a script that reacts to
the game while you play. It goes in the same mod folder and loads when the game
starts. Changes to a `main.lua` need a restart. To turn off a
mod's script without removing the mod, list only the scripts you want in
`LuaMods` in `infinifusion.ini`.

With `HotReload=true` (the default), Infinifusion notices when a mod's files
change while the game runs and applies them. There is no reload key on Switch.
To ask for a reload yourself, even with `HotReload=false`, write any new text
(up to 4096 bytes) into `sd:/infinifusion/reload.request`. Each change of its
contents asks for one reload. Text that is already there when the game starts
does not count, and the file is never deleted.

A reload changes what Infinifusion applies. It does not rebuild what the game
has already loaded; some changes show only after you reopen a menu, enter a new
area or restart the game.

Logs are written to `sd:/infinifusion/logs/`.

## Uninstall

Delete `subsdk9` and `main.npdm` from
`atmosphere/contents/010069C01AB82000/exefs/`. The `infinifusion` folder can
stay or be deleted.
