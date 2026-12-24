# Making the table of signs on the map

`smtvv.minimap_icon_table`, the game's `BPL_MinimapIconTable`.

| Function | What it does |
| --- | --- |
| [`OutputMinimapIconTableCSV`](#outputminimapicontablecsv) | Writes the table into a file. The makers' menu used it. |
| [`SetMinimapIconTableRowFromHelper`](#setminimapicontablerowfromhelper) | Makes a row for a thing on the map. The makers built the table with it. |
| [`SetMinimapIconTableRowFromHelperLocation`](#setminimapicontablerowfromhelperlocation) | Makes a row for a place on the map. The makers built the table with it. |

### OutputMinimapIconTableCSV

Writes the table into a file. The makers' menu used it.

```lua
smtvv.minimap_icon_table.OutputMinimapIconTableCSV(mapId: integer, AreaId: integer, InObjects: list of Object, PostFix: string)
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `AreaId` | integer | the area's number on that map, from 0 |
| `InObjects` | list of Object | the things on the map |
| `PostFix` | string | what is added to the file's name |

**Called by** 3 functions of the game's Blueprints, in `BP_MinimapDebug_CreateCSV`, `BP_MinimapDebug_CreateCSV_Climb`, `BP_MinimapDebug_CreateCSV_m038_1`.

*From the game's own Blueprints that use it.*

### SetMinimapIconTableRowFromHelper

Makes a row for a thing on the map. The makers built the table with it.

```lua
smtvv.minimap_icon_table.SetMinimapIconTableRowFromHelper(Actor: Actor, Helper: MinimapIconTableHelper) -> OutRow: MinimapIconTableRow
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor | the thing |
| `Helper` | [MinimapIconTableHelper](structs.md#minimapicontablehelper) | what is known about it |

**Gives** `OutRow` ([MinimapIconTableRow](structs.md#minimapicontablerow))

**Called by** 13 functions of the game's Blueprints, among them `BP_DG_RotateSwitch`, `BP_DG_Shooter`, `BP_AreaChange_NoLoading`, `MEC_MAP_MOVE_AACTION`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMinimapIconTableRowFromHelperLocation

Makes a row for a place on the map. The makers built the table with it.

```lua
smtvv.minimap_icon_table.SetMinimapIconTableRowFromHelperLocation(Location: Vector, Helper: MinimapIconTableHelper) -> OutRow: MinimapIconTableRow
```

| Takes | Type | |
| --- | --- | --- |
| `Location` | [Vector](engine/values.md#vector) | the place |
| `Helper` | [MinimapIconTableHelper](structs.md#minimapicontablehelper) | what is known about it |

**Gives** `OutRow` ([MinimapIconTableRow](structs.md#minimapicontablerow))

**Called by** 3 functions of the game's Blueprints, in `BP_AreaChange_AAction`, `MEC_MAP_MOVE_AACTION_WithEffect`, `MEC_MAP_MOVE_SHIT_Fall`.

*Read in its code. From the game's own Blueprints that use it.*
