# The levels a map is made of

`smtvv.map_level_ctrl`, the game's `BPL_MapLevelCtrl`, a Blueprint the game loads when it needs it.

A map is a main level with many smaller ones, which come and go with the player's place and the story. These read the game's table of them. A Blueprint.

| Function | What it does |
| --- | --- |
| [`GetAgratEnvLevel`](#getagratenvlevel) | Tells whether the story changes a map's light now, and the levels for it. |
| [`GetAreaBattleHideLevel`](#getareabattlehidelevel) | Lists the levels that are hidden during a battle in an area. |
| [`GetAreaIdEnv`](#getareaidenv) | Tells which area counts for the light on a map. |
| [`GetAreaResidentLevel`](#getarearesidentlevel) | Lists the levels that are always there in an area. |
| [`GetGardenLevel`](#getgardenlevel) | Tells the levels of the Demon Haunt that belong to a map. |
| [`GetMinimap`](#getminimap) | Gives a map's minimap: its pictures, its size, its middle. |
| [`GetPersistentLevel`](#getpersistentlevel) | Tells a map's main level. |
| [`GetPersistentMapName`](#getpersistentmapname) | Tells the makers' name of a map, such as "M060__ダアト_上野周辺". |
| [`GetPersistentName`](#getpersistentname) | Tells the name of a map's main level, or "None". |
| [`GetResidentLevel`](#getresidentlevel) | Lists the levels that are always there on a map. |
| [`GetSystemLevel`](#getsystemlevel) | Lists a map's levels for one purpose, such as the light, the menu or the shop. |
| [`GetUnresidentLevel`](#getunresidentlevel) | Lists the levels an area has at this point of the story, and those that must go. |
| [`GetUnresidentLevel_check`](#getunresidentlevel_check) | A help for the makers to look at an area's levels. |

### GetAgratEnvLevel

Tells whether the story changes a map's light now, and the levels for it.

```lua
smtvv.map_level_ctrl.GetAgratEnvLevel(MapID: integer, Type: E_MAP_SYSTEMRESIDENT_ID) -> Enable: boolean, EnvLevels: list of PrimaryAssetId
```

| Takes | Type | |
| --- | --- | --- |
| `MapID` | integer | the map's number |
| `Type` | [E_MAP_SYSTEMRESIDENT_ID](enums.md#e_map_systemresident_id) | the purpose |

**Gives** `Enable` (boolean), `EnvLevels` (list of [PrimaryAssetId](engine/values.md#primaryassetid))

In the game: `GetAgratEnvLevel(1, "ENV")` gave `false, {}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_MapLevelCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetAreaBattleHideLevel

Lists the levels that are hidden during a battle in an area.

```lua
smtvv.map_level_ctrl.GetAreaBattleHideLevel(MapId: integer, AreaId: integer) -> BattleHideLevel: list of PrimaryAssetId
```

| Takes | Type | |
| --- | --- | --- |
| `MapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `AreaId` | integer | the area's number on that map, from 0 |

**Gives** `BattleHideLevel` (list of [PrimaryAssetId](engine/values.md#primaryassetid))

In the game: `GetAreaBattleHideLevel(60, 1)` gave `{}` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `EncountActor_New`, `BP_LoadBossRushField`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetAreaIdEnv

Tells which area counts for the light on a map.

```lua
smtvv.map_level_ctrl.GetAreaIdEnv(MapId: integer) -> AreaIdEnv: integer
```

| Takes | Type | |
| --- | --- | --- |
| `MapId` | integer | the map's number, such as 60 (Minato) or 61 |

**Gives** `AreaIdEnv` (integer)

In the game: `GetAreaIdEnv(60)` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_MapLevelCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetAreaResidentLevel

Lists the levels that are always there in an area.

```lua
smtvv.map_level_ctrl.GetAreaResidentLevel(MapId: integer, AreaId: integer) -> AreaResidentLevel: list of PrimaryAssetId
```

| Takes | Type | |
| --- | --- | --- |
| `MapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `AreaId` | integer | the area's number on that map, from 0 |

**Gives** `AreaResidentLevel` (list of [PrimaryAssetId](engine/values.md#primaryassetid))

In the game: `GetAreaResidentLevel(60, 1)` gave `{}` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `MapSubLevelManager`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetGardenLevel

Tells the levels of the Demon Haunt that belong to a map.

```lua
smtvv.map_level_ctrl.GetGardenLevel(MapId: integer) -> Garden: MapSubLevelGarden_ST
```

| Takes | Type | |
| --- | --- | --- |
| `MapId` | integer | the map's number, such as 60 (Minato) or 61 |

**Gives** `Garden` ([MapSubLevelGarden_ST](structs.md#mapsublevelgarden_st))

In the game: `GetGardenLevel(60)` gave `{GardenBGSublevel = "\"Map:/Game/Level/Map/M060/Garden/LV_m060_GardenBG\"", GardenENVSublevel = "\"\"", …` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `MapSubLevelManager`, `ProjectGameMode`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetMinimap

Gives a map's minimap: its pictures, its size, its middle.

```lua
smtvv.map_level_ctrl.GetMinimap(MapId: integer) -> Minimap: MapSubLevelMinimap_ST
```

| Takes | Type | |
| --- | --- | --- |
| `MapId` | integer | the map's number, such as 60 (Minato) or 61 |

**Gives** `Minimap` ([MapSubLevelMinimap_ST](structs.md#mapsublevelminimap_st))

In the game: `GetMinimap(60)` gave `{AreaTextures = {nil, nil, nil, nil, nil, nil, nil, nil, nil, nil}, Dimensions = 320000, …` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_MapUICtrl`, `WB_Minimap`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetPersistentLevel

Tells a map's main level.

```lua
smtvv.map_level_ctrl.GetPersistentLevel(MapId: integer) -> ResidentLevel: PrimaryAssetId
```

| Takes | Type | |
| --- | --- | --- |
| `MapId` | integer | the map's number, such as 60 (Minato) or 61 |

**Gives** `ResidentLevel` ([PrimaryAssetId](engine/values.md#primaryassetid))

In the game: `GetPersistentLevel(60)` gave `"\"Map:/Game/Level/Map/M060/Persistent/LV_m060_Persistent\""` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `MapSubLevelManager`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetPersistentMapName

Tells the makers' name of a map, such as "M060__ダアト_上野周辺".

```lua
smtvv.map_level_ctrl.GetPersistentMapName(l_mapid: integer) -> MapName: name
```

| Takes | Type | |
| --- | --- | --- |
| `l_mapid` | integer | the map's number |

**Gives** `MapName` (name)

In the game: `GetPersistentMapName(60)` gave `"M060__ダアト_上野周辺"` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, among them `MEH_MapMove_A`, `MEC_MAP_MOVE_AACTION`, `MEC_MAP_MOVE_AACTION_WithEffect`, `MEC_MAP_MOVE_SHIT_Fall`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetPersistentName

Tells the name of a map's main level, or "None".

```lua
smtvv.map_level_ctrl.GetPersistentName(MapID: integer) -> PersistentName: name
```

| Takes | Type | |
| --- | --- | --- |
| `MapID` | integer | the map's number |

**Gives** `PersistentName` (name)

In the game: `GetPersistentName(1)` gave `"None"` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `MapSubLevelManager`, `LV_EventView`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetResidentLevel

Lists the levels that are always there on a map.

```lua
smtvv.map_level_ctrl.GetResidentLevel(MapID: integer) -> ResidentLevel: list of PrimaryAssetId
```

| Takes | Type | |
| --- | --- | --- |
| `MapID` | integer | the map's number |

**Gives** `ResidentLevel` (list of [PrimaryAssetId](engine/values.md#primaryassetid))

In the game: `GetResidentLevel(1)` gave `{}` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `MapSubLevelManager`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetSystemLevel

Lists a map's levels for one purpose, such as the light, the menu or the shop.

```lua
smtvv.map_level_ctrl.GetSystemLevel(MapId: integer, Type: E_MAP_SYSTEMRESIDENT_ID, StreamOnly: boolean) -> ResidentLevel: list of PrimaryAssetId
```

| Takes | Type | |
| --- | --- | --- |
| `MapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `Type` | [E_MAP_SYSTEMRESIDENT_ID](enums.md#e_map_systemresident_id) | the purpose |
| `StreamOnly` | boolean | true only those that are loaded later |

**Gives** `ResidentLevel` (list of [PrimaryAssetId](engine/values.md#primaryassetid))

In the game: `GetSystemLevel(60, "ENV", false)` gave `{"\"Map:/Game/Level/Map/M060/Common/LV_m060_Env\""}` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `MapSubLevelManager`, `MapCommonCtrl`, `BP_UniteTaskUniteEffect`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetUnresidentLevel

Lists the levels an area has at this point of the story, and those that must go.

```lua
smtvv.map_level_ctrl.GetUnresidentLevel(MapID: integer, AreaID: integer) -> UnResidentLevel: list of PrimaryAssetId, UnLoadList: list of PrimaryAssetId
```

| Takes | Type | |
| --- | --- | --- |
| `MapID` | integer | the map's number |
| `AreaID` | integer | the area's number on that map, or -1 |

**Gives** `UnResidentLevel` (list of [PrimaryAssetId](engine/values.md#primaryassetid)), `UnLoadList` (list of [PrimaryAssetId](engine/values.md#primaryassetid))

In the game: `GetUnresidentLevel(1, 1)` gave `{}, {}` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BPL_MapLevelCtrl`, `MapSubLevelManager`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetUnresidentLevel_check

A help for the makers to look at an area's levels.

```lua
smtvv.map_level_ctrl.GetUnresidentLevel_check(MapID: integer, AreaID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MapID` | integer | the map's number |
| `AreaID` | integer | the area's number on that map |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*
