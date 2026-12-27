# Which battles there are

`smtvv.encount_data`, the game's `BPL_EncountData`.

The game has 3,001 battles, each with its enemies and music, and 2,082 packs a place on the map draws from. How that goes is in [the rules of the demons on the map](rules/map-demons.md).

| Function | What it does |
| --- | --- |
| [`GetEncountData`](#getencountdata) | Gives a battle: its up to 8 enemies, its music and which battle can follow. [Every field](../assets/battle/EncountData.md#table-battles) |
| [`GetEncountDataNum`](#getencountdatanum) | Tells how many battles there are: 3,001. |
| [`GetEncountPackData`](#getencountpackdata) | Gives a pack: battles with how often each is drawn, and when the pack counts. [Every field](../assets/battle/EncountData.md#table-packs) |
| [`GetEncountPackData_Dungeon`](#getencountpackdata_dungeon) | Gives the pack of a place on a map, and its number. |
| [`GetEncountPackDataNum`](#getencountpackdatanum) | Tells how many packs there are: 2,082. |
| [`GetRandomEncountId`](#getrandomencountid) | Draws a battle from a pack, by how often each is drawn. |
| [`GetRandomEncountId_Dungeon`](#getrandomencountid_dungeon) | Draws a battle for a place on a map, or gives -1. A hook can choose another. |
| [`ReleaseEncountDataRandomStream`](#releaseencountdatarandomstream) | Lets the drawing be random again. |
| [`SettingEncountDataRandomStream`](#settingencountdatarandomstream) | Lets the drawing follow a row of random numbers, so that it can be the same again. |

### GetEncountData

Gives a battle: its up to 8 enemies, its music and which battle can follow. [Every field](../assets/battle/EncountData.md#table-battles)

```lua
smtvv.encount_data.GetEncountData(ID: integer) -> OneEncountData
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the battle's number |

**Gives** [OneEncountData](structs.md#oneencountdata)

```lua
local battle = smtvv.encount_data.GetEncountData(6)
infinifusion.log(battle.m_EnemyID)
```

In the game: `GetEncountData(1)` gave `{m_BGM = 0, m_EnemyID = {318, 69, 345, 0, 0, 0, 0, 0}, m_EnemyNotAutoUplifting = 0, m_IsDummy = false, …` on the map and in a battle

**Called by** 21 functions of the game's Blueprints, among them `BattleField`, `BPL_BattleBGM`, `BattleMain`, `BPL_MapEncount`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetEncountDataNum

Tells how many battles there are: 3,001.

```lua
smtvv.encount_data.GetEncountDataNum() -> integer
```

**Gives** integer

In the game: `GetEncountDataNum()` gave `3001` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BPL_BattleDebug`, `WB_CallDebugBattle`, `WB_DebugEncountInfo`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetEncountPackData

Gives a pack: battles with how often each is drawn, and when the pack counts. [Every field](../assets/battle/EncountData.md#table-packs)

```lua
smtvv.encount_data.GetEncountPackData(ID: integer) -> PackEncount
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the pack's number |

**Gives** [PackEncount](structs.md#packencount)

In the game: `GetEncountPackData(1)` gave `{m_AllSymbolKill = false, m_ChainEncountRate = 0, m_ChainEncount_NotEntry = false, m_EndFlag = 0, …` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `WB_MapDebug_OneSymbolView`, `BP_EncountAreaBase`, `BP_EncountAreaSpawner`, `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetEncountPackData_Dungeon

Gives the pack of a place on a map, and its number.

```lua
smtvv.encount_data.GetEncountPackData_Dungeon(mapId: integer, Index: integer) -> PackEncount, packId: integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `Index` | integer | the place's number on that map |

**Gives** [PackEncount](structs.md#packencount), `packId` (integer)

In the game: `GetEncountPackData_Dungeon(60, 1)` gave `{m_AllSymbolKill = false, m_ChainEncountRate = 0, m_ChainEncount_NotEntry = false, m_EndFlag = 0, …` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, in `WB_ManualWarp_NaviGimmick2`, `BP_EncountAreaBase`, `BP_EncountArea_Magatsuka`, `BP_EventNaviDevil`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetEncountPackDataNum

Tells how many packs there are: 2,082.

```lua
smtvv.encount_data.GetEncountPackDataNum() -> integer
```

**Gives** integer

In the game: `GetEncountPackDataNum()` gave `2082` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetRandomEncountId

Draws a battle from a pack, by how often each is drawn.

```lua
smtvv.encount_data.GetRandomEncountId(pack_id: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pack_id` | integer | the pack's number |

**Gives** integer

In the game: `GetRandomEncountId(1)` gave `4` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetRandomEncountId_Dungeon

Draws a battle for a place on a map, or gives -1. A hook can choose another.

```lua
smtvv.encount_data.GetRandomEncountId_Dungeon(mapId: integer, Index: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `Index` | integer | the place's number on that map |

**Gives** integer

In the game: `GetRandomEncountId_Dungeon(60, 1)` gave `-1` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, in `BP_EncountAreaBase`, `BP_EncountArea_Magatsuka`, `BP_EventNaviDevil`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ReleaseEncountDataRandomStream

Lets the drawing be random again.

```lua
smtvv.encount_data.ReleaseEncountDataRandomStream()
```

**Called by** 1 function of the game's Blueprints, in `BP_EncountAreaBase`.

*Read in its code. From the game's own Blueprints that use it.*

### SettingEncountDataRandomStream

Lets the drawing follow a row of random numbers, so that it can be the same again.

```lua
smtvv.encount_data.SettingEncountDataRandomStream(RandomStream: RandomStream)
```

| Takes | Type | |
| --- | --- | --- |
| `RandomStream` | [RandomStream](engine/values.md#randomstream) | the row |

**Called by** 1 function of the game's Blueprints, in `BP_EncountAreaBase`.

*Read in its code. From the game's own Blueprints that use it.*
