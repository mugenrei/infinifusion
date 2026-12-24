# Helpers for figures

`smtvv.chara_util`, the game's `BPL_CharaUtil`.

| Function | What it does |
| --- | --- |
| [`FindOriginalDevilIByRawMap`](#findoriginaldevilibyrawmap) | Tells the demon whose figure a kind of demon uses. |
| [`GetCalcIKLevel`](#getcalciklevel) | Tells how exactly a figure's feet follow the ground, by how simply it is drawn. |
| [`GetLODLevel`](#getlodlevel) | Tells how simply a figure is drawn now: 0 for in full, 3 without a figure. |
| [`GetSyncGroupPosition`](#getsyncgroupposition) | Tells where animations that run together are, between which two marks. |
| [`LoadDevilAssetTableRawData`](#loaddevilassettablerawdata) | Reads the table of the demons' figures. |
| [`PickUpStatus_inner`](#pickupstatus_inner) | Turns ailments into a list of them. |
| [`PickUpSurfaceStatus_inner`](#pickupsurfacestatus_inner) | Tells which ailment is shown on a figure's surface when it has several. |
| [`SetUpState_inner`](#setupstate_inner) | Turns a list of ailments into one number, with one bit for each. |

### FindOriginalDevilIByRawMap

Tells the demon whose figure a kind of demon uses.

```lua
smtvv.chara_util.FindOriginalDevilIByRawMap(DevilID: integer, RawMap: map of integer to DevilAssetTable_Raw) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `RawMap` | map of integer to [DevilAssetTable_Raw](structs.md#devilassettable_raw) | the table, as `LoadDevilAssetTableRawData` gives it |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetCalcIKLevel

Tells how exactly a figure's feet follow the ground, by how simply it is drawn.

```lua
smtvv.chara_util.GetCalcIKLevel(Mesh: SkinnedMeshComponent) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Mesh` | SkinnedMeshComponent | the figure's mesh |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`.

*Read in its code. From the game's own Blueprints that use it.*

### GetLODLevel

Tells how simply a figure is drawn now: 0 for in full, 3 without a figure.

```lua
smtvv.chara_util.GetLODLevel(Mesh: SkinnedMeshComponent) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Mesh` | SkinnedMeshComponent | the figure's mesh |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetSyncGroupPosition

Tells where animations that run together are, between which two marks.

```lua
smtvv.chara_util.GetSyncGroupPosition(AnimInstance: AnimInstance, GroupName: name) -> OutPreviousMarkerName: name, OutNextMarkerName: name, OutPositionBetweenMarkers: number
```

| Takes | Type | |
| --- | --- | --- |
| `AnimInstance` | AnimInstance | the figure's animation |
| `GroupName` | name | the group's name |

**Gives** `OutPreviousMarkerName` (name), `OutNextMarkerName` (name), `OutPositionBetweenMarkers` (number)

**Called by** no Blueprint of the game.

*Read in its code.*

### LoadDevilAssetTableRawData

Reads the table of the demons' figures.

```lua
smtvv.chara_util.LoadDevilAssetTableRawData(DataTable: DataTable, OutMap: map of integer to DevilAssetTable_Raw) -> boolean, OutMap: map of integer to DevilAssetTable_Raw
```

| Takes | Type | |
| --- | --- | --- |
| `DataTable` | DataTable | the table |
| `OutMap` | map of integer to [DevilAssetTable_Raw](structs.md#devilassettable_raw) | what is there already |

**Gives** boolean, `OutMap` (map of integer to [DevilAssetTable_Raw](structs.md#devilassettable_raw))

**Called by** 1 function of the game's Blueprints, in `DevilAssetTableInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### PickUpStatus_inner

Turns ailments into a list of them.

```lua
smtvv.chara_util.PickUpStatus_inner(State: integer) -> list of E_BAD_STATUS
```

| Takes | Type | |
| --- | --- | --- |
| `State` | integer | the ailments, one bit for each |

**Gives** list of [E_BAD_STATUS](enums.md#e_bad_status)

**Called by** 2 functions of the game's Blueprints, in `CharaBadStatus`, `CharaBadStatusBase`.

*Read in its code. From the game's own Blueprints that use it.*

### PickUpSurfaceStatus_inner

Tells which ailment is shown on a figure's surface when it has several.

```lua
smtvv.chara_util.PickUpSurfaceStatus_inner(State: integer, BeforeStatus: E_BAD_STATUS) -> ret: E_BAD_STATUS, IsNeedResetMaterial: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `State` | integer | the ailments, one bit for each |
| `BeforeStatus` | [E_BAD_STATUS](enums.md#e_bad_status) | the one shown until now |

**Gives** the ailment, and whether the materials must be set back first

**Called by** 1 function of the game's Blueprints, in `CharaBadStatusBase`.

*Read in its code. From the game's own Blueprints that use it.*

### SetUpState_inner

Turns a list of ailments into one number, with one bit for each.

```lua
smtvv.chara_util.SetUpState_inner(BadStatus: list of E_BAD_STATUS) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `BadStatus` | list of [E_BAD_STATUS](enums.md#e_bad_status) | the ailments |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `CharaBadStatus`.

*Read in its code. From the game's own Blueprints that use it.*
