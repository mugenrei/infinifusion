# Saves as loose files

`smtvv.pc_save`, the game's `BPL_PCSave`.

The makers saved and loaded with these. The player's saves are in [`save_load`](save_load.md).

| Function | What it does |
| --- | --- |
| [`PCSave_DeleteExecute`](#pcsave_deleteexecute) | Deletes a file. |
| [`PCSave_Execute`](#pcsave_execute) | Saves into a new file. |
| [`PCSave_LoadExecute`](#pcsave_loadexecute) | Loads a file. |
| [`PCSave_OverwriteExecute`](#pcsave_overwriteexecute) | Saves into a file that is there. |
| [`PCSave_PickupFilePath`](#pcsave_pickupfilepath) | Lists the files. Always gives an empty list in the retail game. |
| [`PCSave_ResaveAllInDirectory`](#pcsave_resaveallindirectory) | A help for the makers; it does nothing in the retail game. |

### PCSave_DeleteExecute

Deletes a file.

```lua
smtvv.pc_save.PCSave_DeleteExecute(Name: string, slotNo: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Name` | string | the file's name |
| `slotNo` | integer | 0 in the makers' menu |

**Gives** boolean

> [!WARNING]
> The file is gone for good.

**Called by** 1 function of the game's Blueprints, in `BP_DebugDelete`.

*From the game's own Blueprints that use it.*

### PCSave_Execute

Saves into a new file.

```lua
smtvv.pc_save.PCSave_Execute(overrideName: string, slotNo: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `overrideName` | string | the file's name, or "" for one from the date |
| `slotNo` | integer | 0 in the makers' menu |

> [!WARNING]
> Not tried. It writes a file next to the player's saves.

**Called by** 1 function of the game's Blueprints, in `BP_DebugSaveCreat`.

*From the game's own Blueprints that use it.*

### PCSave_LoadExecute

Loads a file.

```lua
smtvv.pc_save.PCSave_LoadExecute(Name: string, slotNo: integer) -> LoadedGameData: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Name` | string | the file's name |
| `slotNo` | integer | 0 in the makers' menu |

**Gives** `LoadedGameData` (boolean)

**Called by** 2 functions of the game's Blueprints, in `BP_EventView_LoadSaveData_PC`, `BP_DebugLoad`.

*From the game's own Blueprints that use it.*

### PCSave_OverwriteExecute

Saves into a file that is there.

```lua
smtvv.pc_save.PCSave_OverwriteExecute(Filename: string, slotNo: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Filename` | string | the file's name |
| `slotNo` | integer | 0 in the makers' menu |

**Called by** 1 function of the game's Blueprints, in `BP_DebugSaveOverwrite`.

*From the game's own Blueprints that use it.*

### PCSave_PickupFilePath

Lists the files. Always gives an empty list in the retail game.

```lua
smtvv.pc_save.PCSave_PickupFilePath() -> list of string
```

**Gives** list of string

**Called by** 4 functions of the game's Blueprints, in `BPL_EventViewDebugMenu`, `BPL_SaveLoadDebug`.

*Read in its code. From the game's own Blueprints that use it.*

### PCSave_ResaveAllInDirectory

A help for the makers; it does nothing in the retail game.

```lua
smtvv.pc_save.PCSave_ResaveAllInDirectory()
```

**Called by** 1 function of the game's Blueprints, in `BP_DebugResaveAll_PC`.

*Read in its code.*
