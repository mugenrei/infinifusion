# Changing the map

`smtvv.map_common`, the game's `BPL_MapCommon`, a Blueprint the game loads when it needs it.

Moves the player to another map, and puts them onto it. A Blueprint.

| Function | What it does |
| --- | --- |
| [`GetPersistentName_Common`](#getpersistentname_common) | Tells the name of a map's main level, or "None". |
| [`LoadMapData`](#loadmapdata) | Writes a text on the screen. A help for the makers. |
| [`MapChange`](#mapchange) | Moves the player to a place on any map, with the game's loading screen. |
| [`MapEffectSupport`](#mapeffectsupport) | Gives an effect the light and colours of the place, as for the dust under the feet. |
| [`MapFlagCh`](#mapflagch) | Tells whether the story is between two flags: the first is set and the second is not. |
| [`MapOpen`](#mapopen) | Opens a map's level without what `MapChange` does around it. |
| [`SaveMapData`](#savemapdata) | Writes the player's place into a text on the screen. A help for the makers. |
| [`SetDevelopmentAreaID`](#setdevelopmentareaid) | Tells the game which area a map opened by itself is. The makers' levels use it. |
| [`SetPlayer`](#setplayer) | Gives the player's keys to a figure on the map. |
| [`SetPlayerDef`](#setplayerdef) | Gives the player's keys to a figure on the map, as at the start. |
| [`SetPlayerDefPos`](#setplayerdefpos) | Puts the player where the map starts. |
| [`SetPlayerEvent`](#setplayerevent) | Gives the player's keys to a figure while the story is between two flags. |
| [`SpawnSymbol_EncID`](#spawnsymbol_encid) | Works out the demon that stands for a battle: which one, its figure, its size. |
| [`SpawnSymbol_Event`](#spawnsymbol_event) | Works out the demon that stands for the battle of a story event: which one, its figure, its size. |
| [`SymbolLookPlayer`](#symbollookplayer) | Turns a demon's part to the player. |

### GetPersistentName_Common

Tells the name of a map's main level, or "None".

```lua
smtvv.map_common.GetPersistentName_Common(MapID: integer) -> PersistentName: name
```

| Takes | Type | |
| --- | --- | --- |
| `MapID` | integer | the map's number, such as 60 (Minato) or 61 |

**Gives** `PersistentName` (name)

In the game: `GetPersistentName_Common(1)` gave `"None"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_MapCommon`.

*From the game's own Blueprints that use it. Seen in the running game.*

### LoadMapData

Writes a text on the screen. A help for the makers.

```lua
smtvv.map_common.LoadMapData()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### MapChange

Moves the player to a place on any map, with the game's loading screen.

```lua
smtvv.map_common.MapChange(map_id: integer, area_id: integer, m_WarpPoint: integer, FromEvent_: integer, OtherMapReturn_: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `map_id` | integer | the map's number, such as 60 (Minato) or 61 |
| `area_id` | integer | the area's number on that map, from 0 |
| `m_WarpPoint` | integer | the place's number on that map |
| `FromEvent_` | integer | the number of the story event it comes from, or 0 |
| `OtherMapReturn_` | integer | 0 in most of the game's calls |

> [!WARNING]
> It changes the map at once. Call it only while the player walks on the map.

```lua
smtvv.map_common.MapChange(60, 0, 0, 0, 0)
```

**Called by** 133 functions of the game's Blueprints, among them `BP_DebugGameSetUp_Chaos_Start`, `BP_DebugGameSetUp_Daath1_Start`, `BP_DebugGameSetUp_Daath2_Start`, `BP_DebugGameSetUp_Daath3_Start`.

*From the game's own Blueprints that use it.*

### MapEffectSupport

Gives an effect the light and colours of the place, as for the dust under the feet.

```lua
smtvv.map_common.MapEffectSupport(ターゲット: ParticleSystemComponent)
```

| Takes | Type | |
| --- | --- | --- |
| `ターゲット` | ParticleSystemComponent |  |

**Called by** 11 functions of the game's Blueprints, among them `CharaFootStamp`, `PlayerBase`, `Pla603`, `Pla630`.

*From the game's own Blueprints that use it.*

### MapFlagCh

Tells whether the story is between two flags: the first is set and the second is not.

```lua
smtvv.map_common.MapFlagCh(StFlag: name, EnFlag: name) -> OK: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `StFlag` | name | the first flag's name |
| `EnFlag` | name | the second flag's name |

**Gives** `OK` (boolean)

In the game: `MapFlagCh("EV0001", "EV0001")` gave `false` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BPL_MapCommon`, `BPL_MapLevelCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MapOpen

Opens a map's level without what `MapChange` does around it.

```lua
smtvv.map_common.MapOpen(map_id: integer, area_id: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `map_id` | integer | the map's number |
| `area_id` | integer | not used by the game's calls: 0 |

**Called by** 2 functions of the game's Blueprints, in `BPL_MapCommon`, `MapCommonCtrl`.

**See** [`MapChange`](#mapchange)

*From the game's own Blueprints that use it.*

### SaveMapData

Writes the player's place into a text on the screen. A help for the makers.

```lua
smtvv.map_common.SaveMapData()
```

**Called by** 2 functions of the game's Blueprints, in `BP_DebugSaveCreat`, `BP_DebugSaveOverwrite`.

*From the game's own Blueprints that use it.*

### SetDevelopmentAreaID

Tells the game which area a map opened by itself is. The makers' levels use it.

```lua
smtvv.map_common.SetDevelopmentAreaID(AreaID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `AreaID` | integer | the area's number on that map, from 0 |

**Called by** 15 functions of the game's Blueprints, among them `LV_m035_Persistent`, `LV_m036_Persistent`, `LV_DungeonTest_Develop_zzz`, `LV_m038_dun_kaiten_1F_develop`.

*From the game's own Blueprints that use it.*

### SetPlayer

Gives the player's keys to a figure on the map.

```lua
smtvv.map_common.SetPlayer(InPawn: Pawn)
```

| Takes | Type | |
| --- | --- | --- |
| `InPawn` | Pawn | the figure |

**Called by** 4 functions of the game's Blueprints, in `BPL_PlayerManager`, `PlayerManager`, `BPL_MapCommon`.

*From the game's own Blueprints that use it.*

### SetPlayerDef

Gives the player's keys to a figure on the map, as at the start.

```lua
smtvv.map_common.SetPlayerDef(InPawn: Pawn)
```

| Takes | Type | |
| --- | --- | --- |
| `InPawn` | Pawn | the figure |

**Called by** 6 functions of the game's Blueprints, among them `BPL_PlayerManager`, `PlayerManager`, `BP_ChangeOtherPlayer`, `BP_EventPlayerChange`.

*From the game's own Blueprints that use it.*

### SetPlayerDefPos

Puts the player where the map starts.

```lua
smtvv.map_common.SetPlayerDefPos(FirstPos: Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `FirstPos` | Actor | a place that counts instead, or `nil` |

**Called by** 5 functions of the game's Blueprints, among them `PlayerManager`, `LV_m083_Develop`, `monitort_movie_test_Develop`, `LV_m204_Develop`.

*From the game's own Blueprints that use it.*

### SetPlayerEvent

Gives the player's keys to a figure while the story is between two flags.

```lua
smtvv.map_common.SetPlayerEvent(StFlag: name, EnFlag: name, InPawn: Pawn)
```

| Takes | Type | |
| --- | --- | --- |
| `StFlag` | name | the first flag's name |
| `EnFlag` | name | the second flag's name |
| `InPawn` | Pawn | the figure |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### SpawnSymbol_EncID

Works out the demon that stands for a battle: which one, its figure, its size.

```lua
smtvv.map_common.SpawnSymbol_EncID(in encount_id: integer) -> EnemyIdList: list of integer, Encount Id: integer, ClassAssetID: class of CustomPawn, SymbolID: integer
```

| Takes | Type | |
| --- | --- | --- |
| `in encount_id` | integer | the battle's number |

**Gives** `EnemyIdList` (list of integer), `Encount Id` (integer), `ClassAssetID` (class of CustomPawn), `SymbolID` (integer)

**Called by** 1 function of the game's Blueprints, in `DebugBattleLevel`.

*From the game's own Blueprints that use it.*

### SpawnSymbol_Event

Works out the demon that stands for the battle of a story event: which one, its figure, its size.

```lua
smtvv.map_common.SpawnSymbol_Event(id: integer) -> EnemyIdList: list of integer, Encount Id: integer, ClassAssetID: class of CustomPawn, SymbolID: integer, IsAfterEvent: boolean, M After Event ID: integer
```

| Takes | Type | |
| --- | --- | --- |
| `id` | integer | the event's number |

**Gives** `EnemyIdList` (list of integer), `Encount Id` (integer), `ClassAssetID` (class of CustomPawn), `SymbolID` (integer), `IsAfterEvent` (boolean), `M After Event ID` (integer)

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### SymbolLookPlayer

Turns a demon's part to the player.

```lua
smtvv.map_common.SymbolLookPlayer(ターゲット: Actor, ターゲット1: SceneComponent) -> Rotator
```

| Takes | Type | |
| --- | --- | --- |
| `ターゲット` | Actor |  |
| `ターゲット1` | SceneComponent |  |

**Gives** [Rotator](engine/values.md#rotator)

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*
