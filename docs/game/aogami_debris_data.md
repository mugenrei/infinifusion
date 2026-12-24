# Aogami husks

`smtvv.aogami_debris_data`, the game's `BPL_AogamiDebrisData`.

What the broken Aogami models on the maps give, and when. Which ones are empty is in `map_data`.

| Function | What it does |
| --- | --- |
| [`GetAogamiDebrisData`](#getaogamidebrisdata) | Gives a husk of a map: its item and how long it takes until it can be used again. |
| [`GetAogamiDebrisData_FromTableIndex`](#getaogamidebrisdata_fromtableindex) | Gives a husk by its number. |
| [`GetAogamiDebrisTableIndex`](#getaogamidebristableindex) | Tells a husk's number, or -1. |
| [`GetAogamiDebrisTableMax`](#getaogamidebristablemax) | Tells how many husks there are: 15. |

### GetAogamiDebrisData

Gives a husk of a map: its item and how long it takes until it can be used again.

```lua
smtvv.aogami_debris_data.GetAogamiDebrisData(mapId: integer, Index: integer) -> AogamiDebrisData
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `Index` | integer | the husk's number on that map |

**Gives** [AogamiDebrisData](structs.md#aogamidebrisdata)

In the game: `GetAogamiDebrisData(60, 1)` gave `{m_Index = 0, m_ItemID = 0, m_MapID = 0, m_RebornRate = 0, m_RebornTime = 0}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetAogamiDebrisData_FromTableIndex

Gives a husk by its number.

```lua
smtvv.aogami_debris_data.GetAogamiDebrisData_FromTableIndex(tableIndex: integer) -> AogamiDebrisData
```

| Takes | Type | |
| --- | --- | --- |
| `tableIndex` | integer | the husk's number, from 0 |

**Gives** [AogamiDebrisData](structs.md#aogamidebrisdata)

In the game: `GetAogamiDebrisData_FromTableIndex(1)` gave `{m_Index = 2, m_ItemID = 545, m_MapID = 61, m_RebornRate = 50, m_RebornTime = 60}` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `WB_MapDebug_AogamiDebrisTimerViewList`, `WB_ManualWarp_AogamiDebris`, `BP_AogamiDebris`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetAogamiDebrisTableIndex

Tells a husk's number, or -1.

```lua
smtvv.aogami_debris_data.GetAogamiDebrisTableIndex(mapId: integer, Index: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `Index` | integer | the husk's number on that map |

**Gives** integer

In the game: `GetAogamiDebrisTableIndex(60, 1)` gave `-1` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_AogamiDebris`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetAogamiDebrisTableMax

Tells how many husks there are: 15.

```lua
smtvv.aogami_debris_data.GetAogamiDebrisTableMax() -> integer
```

**Gives** integer

In the game: `GetAogamiDebrisTableMax()` gave `15` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_MapDebug_AogamiDebrisTimerSoon`, `WB_MapDebug_AogamiDebrisTimerViewList`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*
