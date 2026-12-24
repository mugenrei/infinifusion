# The demons on the map

`smtvv.map_symbol_mover`, the game's `BPL_MapSymbolMover`, a Blueprint the game loads when it needs it.

Makes the demons that walk on the map appear, stop and go. Some places can be named by an "outside number", which only the place itself knows. A Blueprint.

| Function | What it does |
| --- | --- |
| [`ActSymbolWhenPause_FromOutside`](#actsymbolwhenpause_fromoutside) | Lets the demons of a place move even while the map stands still. |
| [`Check_SymbolReturnBug`](#check_symbolreturnbug) | Always false in the retail game. |
| [`DestroyMapSymbolAll`](#destroymapsymbolall) | Takes all demons off the map, as before a scene of the story. |
| [`DestroyMapSymbolAll_NotRespawn`](#destroymapsymbolall_notrespawn) | Takes all demons off the map, and lets none come back by themselves. |
| [`DiscoverySymbol_FromOutside`](#discoverysymbol_fromoutside) | Lets the demons of a place notice the player. |
| [`EndTimeAttack_ForEncountArea`](#endtimeattack_forencountarea) | Ends the demons of a quest against the clock. |
| [`GetMapSymbolParam`](#getmapsymbolparam) | Tells how a kind of demon walks on the map: its speeds, how far it sees, when it attacks. |
| [`GiveUpSymbol_FromOutside`](#giveupsymbol_fromoutside) | Lets the demons of a place lose sight of the player. |
| [`RebornSymbol_FromOutside`](#rebornsymbol_fromoutside) | Lets the demons of a place come back after they were beaten. |
| [`RecalcFlag_ForMapSymbols`](#recalcflag_formapsymbols) | Lets every place look again at the event flags that decide which demons are there. |
| [`ReSpawnMapSymbolAll`](#respawnmapsymbolall) | Puts the demons on the map again, except where the last battle was. |
| [`ReturnSymbol_FromOutside`](#returnsymbol_fromoutside) | Lets the demons of a place walk back to where they came from. |
| [`SetEncountAreaManagerTickEnable`](#setencountareamanagertickenable) | Lets the places with demons work or rest. While they rest no demon appears. |
| [`SpawnSymbol_FromOutside`](#spawnsymbol_fromoutside) | Lets the demons of a place appear. |
| [`StartTimeAttack_ForEncountArea`](#starttimeattack_forencountarea) | Starts the demons of a quest against the clock. |
| [`StopSpawnMapSymbol_FromIndex`](#stopspawnmapsymbol_fromindex) | Lets no more demons appear at a place. |

### ActSymbolWhenPause_FromOutside

Lets the demons of a place move even while the map stands still.

```lua
smtvv.map_symbol_mover.ActSymbolWhenPause_FromOutside(OutsideID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `OutsideID` | integer | the place's outside number, which it has on the map |

**Called by** 1 function of the game's Blueprints, in `MM_M062_EM1130`.

*From the game's own Blueprints that use it.*

### Check_SymbolReturnBug

Always false in the retail game.

```lua
smtvv.map_symbol_mover.Check_SymbolReturnBug() -> BugCheck: boolean
```

**Gives** `BugCheck` (boolean)

In the game: `Check_SymbolReturnBug()` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### DestroyMapSymbolAll

Takes all demons off the map, as before a scene of the story.

```lua
smtvv.map_symbol_mover.DestroyMapSymbolAll()
```

**Called by** 216 functions of the game's Blueprints, among them `MM_M016_E0885_Direct`, `MM_M035_E0825`, `MM_M036_E0631`, `MM_M036_E0640`.

**See** [`ReSpawnMapSymbolAll`](#respawnmapsymbolall)

*From the game's own Blueprints that use it.*

### DestroyMapSymbolAll_NotRespawn

Takes all demons off the map, and lets none come back by themselves.

```lua
smtvv.map_symbol_mover.DestroyMapSymbolAll_NotRespawn()
```

**Called by** 6 functions of the game's Blueprints, among them `BP_MapDebug_Warp`, `BP_MapDebug_WarpRyuketsu`, `BP_MapDebugManualWarpActor`, `BP_Traport`.

*From the game's own Blueprints that use it.*

### DiscoverySymbol_FromOutside

Lets the demons of a place notice the player.

```lua
smtvv.map_symbol_mover.DiscoverySymbol_FromOutside(OutsideID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `OutsideID` | integer | the place's outside number, which it has on the map |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### EndTimeAttack_ForEncountArea

Ends the demons of a quest against the clock.

```lua
smtvv.map_symbol_mover.EndTimeAttack_ForEncountArea(MissionID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionID` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### GetMapSymbolParam

Tells how a kind of demon walks on the map: its speeds, how far it sees, when it attacks.

```lua
smtvv.map_symbol_mover.GetMapSymbolParam(DevilId: integer) -> Param: MapSymbolParam
```

| Takes | Type | |
| --- | --- | --- |
| `DevilId` | integer | the kind of demon, by its number |

**Gives** `Param` ([MapSymbolParam](structs.md#mapsymbolparam))

In the game: `GetMapSymbolParam(31)` gave `{AddForward_CheckWall = 0, AddWidth_CheckWall = 0, AssaultSpeed = 700, AttackChangeLength = 800, …` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, in `DevilPerformanceComponent`, `BP_EncountAreaBase`, `BP_MapSymbolCollision`, `MapSymbolBaseCompornent`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GiveUpSymbol_FromOutside

Lets the demons of a place lose sight of the player.

```lua
smtvv.map_symbol_mover.GiveUpSymbol_FromOutside(OutsideID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `OutsideID` | integer | the place's outside number, which it has on the map |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### RebornSymbol_FromOutside

Lets the demons of a place come back after they were beaten.

```lua
smtvv.map_symbol_mover.RebornSymbol_FromOutside(OutsideID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `OutsideID` | integer | the place's outside number, which it has on the map |

**Called by** 1 function of the game's Blueprints, in `MM_M063_EM1260`.

*From the game's own Blueprints that use it.*

### RecalcFlag_ForMapSymbols

Lets every place look again at the event flags that decide which demons are there.

```lua
smtvv.map_symbol_mover.RecalcFlag_ForMapSymbols()
```

**Called by** 4 functions of the game's Blueprints, in `MM_M061_EM1791`, `MM_M060_EM1460`, `MM_M062_EM1331`, `MM_M064_EM2130`.

*From the game's own Blueprints that use it.*

### ReSpawnMapSymbolAll

Puts the demons on the map again, except where the last battle was.

```lua
smtvv.map_symbol_mover.ReSpawnMapSymbolAll()
```

**Called by** 231 functions of the game's Blueprints, among them `MM_M016_E0885_Direct`, `MM_M036_E0631`, `MM_M036_E0640`, `MM_M036_E0644`.

*From the game's own Blueprints that use it.*

### ReturnSymbol_FromOutside

Lets the demons of a place walk back to where they came from.

```lua
smtvv.map_symbol_mover.ReturnSymbol_FromOutside(OutsideID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `OutsideID` | integer | the place's outside number, which it has on the map |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### SetEncountAreaManagerTickEnable

Lets the places with demons work or rest. While they rest no demon appears.

```lua
smtvv.map_symbol_mover.SetEncountAreaManagerTickEnable(Enable: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Enable` | boolean | true lets them work |

**Called by** 4 functions of the game's Blueprints, in `BPL_MapSymbolMover`, `BP_MapGimmickTrigger`, `BP_CoasterSpline`.

*From the game's own Blueprints that use it.*

### SpawnSymbol_FromOutside

Lets the demons of a place appear.

```lua
smtvv.map_symbol_mover.SpawnSymbol_FromOutside(OutsideID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `OutsideID` | integer | the place's outside number, which it has on the map |

**Called by** 1 function of the game's Blueprints, in `MM_M063_EM1260`.

*From the game's own Blueprints that use it.*

### StartTimeAttack_ForEncountArea

Starts the demons of a quest against the clock.

```lua
smtvv.map_symbol_mover.StartTimeAttack_ForEncountArea(MissionID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionID` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### StopSpawnMapSymbol_FromIndex

Lets no more demons appear at a place.

```lua
smtvv.map_symbol_mover.StopSpawnMapSymbol_FromIndex(Index: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the place's number |

**Called by** 1 function of the game's Blueprints, in `MM_M061_EM1031`.

*From the game's own Blueprints that use it.*
