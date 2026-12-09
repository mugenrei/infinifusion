# Getting started

## Install

1. Close the game.
2. Go to the game folder, then `Project\Binaries\Win64`. `SMT5V-Win64-Shipping.exe` lives there.
3. If there's already a `winmm.dll` in there, it's from another mod. Move it somewhere safe.
4. Copy `winmm.dll` and `infinifusion.ini` into that folder.
5. Create `Project\Content\Paks\~mods\Infinifusion\`. Your JSON mods go there, one folder each.

Start the game once and close it. You should now have `infinifusion.log` next
to the DLL. If it's there, it's working.

To uninstall, delete `winmm.dll` (and put back the one you moved, if any).

## Your first mod

Let's rename Neko Shogun, because it's the smallest change that shows up right away.

Make a folder `~mods\Infinifusion\my-first-mod\` with two files.

`mod.json`:

```json
{
  "schema_version": 1,
  "id": "me.first-mod",
  "name": "My first mod",
  "patches": ["name.json"]
}
```

`name.json`:

```json
{
  "schema_version": 1,
  "asset_type": "script_message",
  "asset": "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName.CharacterName",
  "definitions": [
    {
      "label": "CHR_NAME_225_NEKOSHOGUN",
      "fields": { "MessageTextPages": [ { "$type": "text", "value": "Mugen" } ] }
    }
  ]
}
```

Start the game, open your demon list, and Neko Shogun is now called Mugen.

`mod.json` says what the mod is and which files belong to it. Each patch file
says which game asset it changes (`asset`) and what to change in it. That's
the whole idea. Everything else is details about specific assets.

## Editing while the game runs

Leave the game open, change `"Mugen"` to something else and save. Infinifusion
picks up the change by itself, or you can press **F6** to apply it right away.
Reopen the menu and the new name is there.

Some things only show after you reopen a menu, change area or restart, because
the game already built its own copy of the data. A reload changes what
Infinifusion applies; it can't make the game rebuild everything.

## Reading the log

`infinifusion.log` sits next to the DLL. The lines you care about:

- `publishes 4 mods: ...` at start-up lists the mods it loaded.
- `TABLE asset=... state=Applied` means a table or text asset got your changes when the game loaded it.
- `TBCR asset=... state=Applied` is the same for the binary tables.
- `left out` means a whole mod wasn't used, and the line says which file and why.
- `kept its previous version` means you broke a file during a reload, and the last good version is still running.

If you send me a bug report, set `DebugMode=true` in `infinifusion.ini` first,
reproduce it, close the game and send the log.

## Where do the paths and names come from?

You need two things for any change: the asset path and the names inside it.
I use [FModel](https://fmodel.app) to browse the game's paks. The asset path is
the package path plus the object name, like
`/Game/Blueprints/Gamedata/BinTable/Common/CharacterName.CharacterName`. Row
names, labels and field names are exactly what FModel shows, including the long
suffixes on Blueprint struct fields (`MsgAsset_2_BE129CF040410E30C604E1A9FAB1549C`).
Copy them, don't type them.

Next: pick a case from the [home page](README.md).
