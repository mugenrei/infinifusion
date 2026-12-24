# The extras the player owns

`/Script/Project.DlcTableData`, a kind of `DataAsset`.

The list of the game's DLC. [`smtvv.dlc_check`](../dlc_check.md) is the easier way to ask.

| Function | What it does |
| --- | --- |
| [`ClearAllDlcSystemSaveFlag`](#clearalldlcsystemsaveflag) | Forgets which are installed or were announced; a help for the makers. |
| [`GetDlcNameTagList`](#getdlcnametaglist) | Lists the names of all. |
| [`GetDLCSaveId`](#getdlcsaveid) | Gives an extra's number in the save. |
| [`IsCheckDLCFlag`](#ischeckdlcflag) | Tells whether the player has an extra. |
| [`MountCheck`](#mountcheck) | Looks which are installed. |
| [`SetDLCFlag`](#setdlcflag) | Does nothing in the retail game. |
| [`UpdateDLCFlag`](#updatedlcflag) | Notes that for the game. |

### ClearAllDlcSystemSaveFlag

Forgets which are installed or were announced; a help for the makers.

```lua
ClearAllDlcSystemSaveFlag(InClearMountFlag: boolean, InClearSystemFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InClearMountFlag` | boolean | true for the installed ones |
| `InClearSystemFlag` | boolean | true for the announced ones |

**Called by** 1 function of the game's Blueprints, in `BP_DebugDLC_ClearAllSaveFlag`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDlcNameTagList

Lists the names of all.

```lua
GetDlcNameTagList() -> list of name
```

**Gives** list of name

**Called by** 3 functions of the game's Blueprints, in `BP_DLCAnnouncer`, `BPL_DebugDLC`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDLCSaveId

Gives an extra's number in the save.

```lua
GetDLCSaveId(NameTag: name) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `NameTag` | name | the extra's name |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### IsCheckDLCFlag

Tells whether the player has an extra.

```lua
IsCheckDLCFlag(NameTag: name) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NameTag` | name | the extra's name |

**Gives** boolean

**Called by** 11 functions of the game's Blueprints, among them `BPL_DlcCheck`, `BPL_DebugDLC`, `MM_M064_EM2130`, `BP_EncountAreaBase`.

*Read in its code. From the game's own Blueprints that use it.*

### MountCheck

Looks which are installed.

```lua
MountCheck()
```

**Called by** 2 functions of the game's Blueprints, in `BP_DLCAnnouncer`, `BP_DebugDLC_MountCheck`.

*Read in its code. From the game's own Blueprints that use it.*

### SetDLCFlag

Does nothing in the retail game.

```lua
SetDLCFlag(NameTag: name, isOn: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `NameTag` | name | the extra's name |
| `isOn` | boolean | true for on |

**Called by** 1 function of the game's Blueprints, in `BP_DebugDLC_SetFlag_DLC`.

*Read in its code.*

### UpdateDLCFlag

Notes that for the game.

```lua
UpdateDLCFlag()
```

**Called by** 2 functions of the game's Blueprints, in `BP_DLCAnnouncer`, `BP_DebugDLC_UpdateFlag`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `OnContentEnable` | function | called when an extra becomes usable, or not | `BP_DLCAnnouncer` |
| `OnContentDisable` | function | called when an extra becomes usable, or not | `BP_DLCAnnouncer` |
| `MountComplete` | function | called when the search for extras is done | `BP_DLCAnnouncer` |
| `DataArray` | list of [DlcTableData_One](../structs.md#dlctabledata_one) | the extras: their numbers in each shop, their name in the save, and whether they are there |  |
| `bMountCheck` | boolean | whether it is searching |  |
| `DLC_DummyData` | [DlcTableData_One](../structs.md#dlctabledata_one) | an empty answer |  |
