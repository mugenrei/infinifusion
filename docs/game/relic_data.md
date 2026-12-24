# Relics on the map

`smtvv.relic_data`, the game's `BPL_RelicData`.

The vending machines and other places on the maps that give relics, what they can give and when they are full again.

| Function | What it does |
| --- | --- |
| [`GetRelicData`](#getrelicdata) | Gives a relic place of a map: what it can give, how likely each is and when it is full again. |
| [`GetRelicData_FromTableIndex`](#getrelicdata_fromtableindex) | Gives a relic place by its row in the table of all of them. |
| [`GetRelicSaveBufferData`](#getrelicsavebufferdata) | Gives how much room an area has in the save for its relic places. |
| [`GetRelicSaveBufferDataMax`](#getrelicsavebufferdatamax) | Tells how many areas have room in the save for relic places: 5. |
| [`GetRelicSaveBufferNum`](#getrelicsavebuffernum) | Tells how many relic places an area has room for in the save. |
| [`GetRelicSaveBufferStart`](#getrelicsavebufferstart) | Tells where in the save an area's relic places begin, or -1. |
| [`GetRelicTableIndex`](#getrelictableindex) | Tells the row a map's relic place has in the table of all of them. |

### GetRelicData

Gives a relic place of a map: what it can give, how likely each is and when it is full again.

```lua
smtvv.relic_data.GetRelicData(mapId: integer, Index: integer) -> RelicData
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 |
| `Index` | integer | the place's number on that map |

**Gives** [RelicData](structs.md#relicdata)

In the game: `GetRelicData(60, 1)` gave `{m_Index = 1, m_MapID = 60, m_OnFlag = 0, m_RebornRate = 50, m_RebornTime = 20, …` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_ManualWarp_Relic`, `BP_MapRelic`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetRelicData_FromTableIndex

Gives a relic place by its row in the table of all of them.

```lua
smtvv.relic_data.GetRelicData_FromTableIndex(tableIndex: integer) -> RelicData
```

| Takes | Type | |
| --- | --- | --- |
| `tableIndex` | integer | the row |

**Gives** [RelicData](structs.md#relicdata)

In the game: `GetRelicData_FromTableIndex(1)` gave `{m_Index = 1, m_MapID = 61, m_OnFlag = 0, m_RebornRate = 50, m_RebornTime = 10, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetRelicSaveBufferData

Gives how much room an area has in the save for its relic places.

```lua
smtvv.relic_data.GetRelicSaveBufferData(tableID: integer) -> RelicSaveBuffer
```

| Takes | Type | |
| --- | --- | --- |
| `tableID` | integer | the row, from 0 |

**Gives** [RelicSaveBuffer](structs.md#relicsavebuffer)

In the game: `GetRelicSaveBufferData(1)` gave `{m_AreaId = 0, m_Buffer = 100, m_MapID = 62}` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_MapDebug_RelicTimerViewList`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetRelicSaveBufferDataMax

Tells how many areas have room in the save for relic places: 5.

```lua
smtvv.relic_data.GetRelicSaveBufferDataMax() -> integer
```

**Gives** integer

In the game: `GetRelicSaveBufferDataMax()` gave `5` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_MapDebug_RelicTimerViewList`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetRelicSaveBufferNum

Tells how many relic places an area has room for in the save.

```lua
smtvv.relic_data.GetRelicSaveBufferNum(mapId: integer, AreaId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 |
| `AreaId` | integer | the area's number on that map |

**Gives** integer

In the game: `GetRelicSaveBufferNum(60, 1)` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_MapDebug_RelicTimerViewList`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetRelicSaveBufferStart

Tells where in the save an area's relic places begin, or -1.

```lua
smtvv.relic_data.GetRelicSaveBufferStart(mapId: integer, AreaId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 |
| `AreaId` | integer | the area's number on that map |

**Gives** integer

In the game: `GetRelicSaveBufferStart(60, 1)` gave `-1` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_MapDebug_RelicTimerViewList`, `BP_MapRelic`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetRelicTableIndex

Tells the row a map's relic place has in the table of all of them.

```lua
smtvv.relic_data.GetRelicTableIndex(mapId: integer, Index: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 |
| `Index` | integer | the place's number on that map |

**Gives** integer

In the game: `GetRelicTableIndex(60, 1)` gave `71` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*
