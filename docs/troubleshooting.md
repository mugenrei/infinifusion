# When things go wrong

The log knows. On Steam it is `infinifusion.log` next to `winmm.dll`, and `infinifusion.previous.log` is
the run before. On the Switch both are in `sd:/infinifusion/`. Close the game, open the log and search
for your mod's `id`.

Each mod starts with one line. These two are fine:

```text
[API] yourname.first-mod: started: 1 JSON definitions
[API] yourname.my-rules: started (version 1.0.0): 2 JSON definitions, main.lua
```

## There is no log

Infinifusion did not start.

- `winmm.dll` must be in `Project\Binaries\Win64`, next to `SMT5V-Win64-Shipping.exe`.
- On the Switch, both `subsdk9` and `main.npdm` must be in the `exefs` folder.

If there is a log and it says `This is not the game build Infinifusion supports`, your game has another
version. Only the ones on [the install page](install.md) work.

## "left out"

The whole mod is not used. The line says which file, which change and why:

| The log says | What to do |
| --- | --- |
| `expected ',' or '}' in object at line 4` | A comma or a bracket is missing, on that line or just before it. |
| `expected a string at line 4` | Usually one comma too many: `}, ]` or `, }`. |
| `unknown field "fields"; unreal.data_table takes asset, row_struct, row, from, set, expect, remove` | The service does not have that field. The line lists the ones it has. |
| `"unreal.datatable" is not a definition service` | A typo in the service's name. The line lists them all. |
| `unknown field "patches"; mod.json takes id, name, version, priority, enabled and needs, ...` | A mod for an older version. [Move it over](from-1x.md). |
| `this is a patch file for Infinifusion 1.x` | The same. |
| `... is a localized copy; name the original asset` | Never write a `/Game/L10N/...` path. [Languages](concepts/languages.md) says why. |
| `mp_cost: this takes a whole number from 0 to 255, not 300` | The number does not fit the field. |
| `Unknown TBCR field: stats.magik` | A typo in a field name of a binary table. |
| `leaves uninitialized record bytes` | A new record must write every field. See [Binary tables](concepts/tbcr-records.md#adding-a-record). |
| `$id "talk" is only referred to; nothing in this mod creates it` | The label is used, but not where the entry is made. See [New entries](concepts/new-entries.md). |
| `it needs author.overhaul 1.2 or newer, which is not here` | The mod needs another one. Get that, or a newer version of it. |
| `folder ... has the same id as folder ...` | Two folders with the same `id`, usually an old copy. Remove one. |

## "kept its previous version"

You saved a file with a mistake while the game was running. The last version that worked is still in use.
Fix the file and save again.

## It loads, but nothing changes

Look at what became of the change. The line names the file, the service and the position in its list,
counted from 0:

```text
[API] yourname.light: error: light.json: unreal.data_table[0]: state=Rejected error=ExpectationFailed row Pla603_C refused: ST_StCameraSetUp: there is no spot_intensty (DevilID, pos, rot, spot_intensity or spot_color)
```

- **`Rejected`**: the game's data did not take it, and the line says why: a field that is not there, a
  `from` row that is not there, or an `expect` that does not hold. Only that row is left out; the rest of your mod and
  other mods' changes to the same row go in.
- **`Shadowed`**: another mod changes the same thing and has a higher priority. The line names it.
  To win, raise your `priority`.
- **`WaitingForTarget`**: the game has not loaded that Blueprint yet, or the path is wrong.
- **`Applied`** for a table or text only says that the change is ready. It goes in when the game loads the
  asset, and then there is a line for the asset:

  ```text
  [INFO] TABLE asset=/Game/Blueprints/Gamedata/BinTable/Common/CharacterName.CharacterName application=1 state=Applied error=None updated=1 added=0 removed=0 fields=1 0 labels refused; elapsed_us=426
  ```

  No such line? The game has not loaded that asset yet: go where it is used. For the binary tables the
  line starts with `TBCR`.
- **`added=1`** when you only wanted to change a row: the row name has a typo, so a new row was made.
- **`Drifted`**: the game changed the value after your mod. See `persistent` on
  [Blueprint properties](concepts/blueprint-properties.md#when-the-game-changes-it-back).

If the asset's line says your change is in and the screen still shows the old thing, the game made its own
copy before that. Reopen the menu, change area, or restart. If it still doesn't show, the game may not use that table at all:
there are leftovers in it, such as [an old camera table](assets/cameras.md).

## A script

A mistake in `main.lua` that is found while it runs from top to bottom stops the whole mod, JSON included. The
line has the file and the line number:

```text
[API] yourname.my-rules: error: left out: my-rules/main.lua:2: attempt to index a number value (local 'x')
```

A mistake inside a function that runs later ends only that run, and the log has it as `callback error:`.
It is written once every ten seconds at most, however often it happens. More on
[Fast and correct](lua/timing.md).

`slow: callback at infinifusion.tick held the game for 30 ms in one frame` means that the functions of yours that run there took
too long. The game waits for them.

## Report a bug

1. Set `DebugMode=true` under `[Logging]` in `infinifusion.ini`.
2. Start the game and do what goes wrong.
3. Close the game and send me `infinifusion.log`, your list of mods and the steps, on
   [GitHub](https://github.com/mugenrei/infinifusion/issues).
4. Set `DebugMode=false` again.

The log has your folder paths in it. Have a look at it before you post it.

All states and errors: [the reference](REFERENCE.md#states-and-errors).
