# Battlefields

`smtvv.battle_field`, the game's `BPL_BattleField`, a Blueprint the game loads when it needs it.

The table of the places battles are fought in. A Blueprint.

| Function | What it does |
| --- | --- |
| [`BattleFieldGetDataByBattleFieldID`](#battlefieldgetdatabybattlefieldid) | Gives a battlefield by its number. |
| [`BattleFieldGetDataByMapID`](#battlefieldgetdatabymapid) | Gives the battlefield of an area. |
| [`BattleFieldGetLoadArray`](#battlefieldgetloadarray) | Lists the levels to load for an area's battles. |
| [`BattleFieldGetRandomRotationZ`](#battlefieldgetrandomrotationz) | Draws how the battlefield is turned. |

### BattleFieldGetDataByBattleFieldID

Gives a battlefield by its number.

```lua
smtvv.battle_field.BattleFieldGetDataByBattleFieldID(BattleFIeldID: integer) -> RowData: BattleFieldTableItem_ST, IsValid: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `BattleFIeldID` | integer | its number |

**Gives** the battlefield, and whether there is one

**Called by** 9 functions of the game's Blueprints, among them `EB0210_MODECHANGE_1`, `EB0210_MODECHANGE_2`, `MapCommonCtrl`, `EncountActor_New`.

*From the game's own Blueprints that use it.*

### BattleFieldGetDataByMapID

Gives the battlefield of an area.

```lua
smtvv.battle_field.BattleFieldGetDataByMapID(MapID: integer, AreaID: integer) -> RowData: BattleFieldTableItem_ST, IsValid: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `MapID` | integer | the map's number, such as 60 (Minato) or 61 |
| `AreaID` | integer | the area's number on that map, from 0 |

**Gives** the battlefield, and whether there is one

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### BattleFieldGetLoadArray

Lists the levels to load for an area's battles.

```lua
smtvv.battle_field.BattleFieldGetLoadArray(MapID: integer, AreaID: integer) -> LoadArray: list of PrimaryAssetId
```

| Takes | Type | |
| --- | --- | --- |
| `MapID` | integer | the map's number, such as 60 (Minato) or 61 |
| `AreaID` | integer | the area's number on that map, from 0 |

**Gives** `LoadArray` (list of [PrimaryAssetId](engine/values.md#primaryassetid))

**Called by** 2 functions of the game's Blueprints, in `MapSubLevelManager`.

*From the game's own Blueprints that use it.*

### BattleFieldGetRandomRotationZ

Draws how the battlefield is turned.

```lua
smtvv.battle_field.BattleFieldGetRandomRotationZ(IsRandomRotate: boolean) -> RotateZ: number
```

| Takes | Type | |
| --- | --- | --- |
| `IsRandomRotate` | boolean | false always gives 0 |

**Gives** `RotateZ` (number)

In the game: `BattleFieldGetRandomRotationZ(false)` gave `0` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `EncountActor_New`, `DebugBattleLevel`.

*From the game's own Blueprints that use it. Seen in the running game.*
