# Miman

`smtvv.miman_data`, the game's `BPL_MimanData`.

How much Glory a Miman gives and which numbers the Miman of an area have in the save. Which ones were found is in `map_data`.

| Function | What it does |
| --- | --- |
| [`GetMimanData`](#getmimandata) | Tells how much Glory the Miman of a map give. |
| [`GetMimanSaveBufferData`](#getmimansavebufferdata) | Gives a row of the table that shares out the room in the save. |
| [`GetMimanSaveBufferDataMax`](#getmimansavebufferdatamax) | Tells how many rows that table has: 5. |
| [`GetMimanSaveBufferNum`](#getmimansavebuffernum) | Tells how many Miman of an area there is room for in the save. |
| [`GetMimanSaveBufferStart`](#getmimansavebufferstart) | Tells where in the save the Miman of an area begin, or -1. |

### GetMimanData

Tells how much Glory the Miman of a map give.

```lua
smtvv.miman_data.GetMimanData(mapId: integer) -> MimanData
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |

**Gives** [MimanData](structs.md#mimandata)

In the game: `GetMimanData(60)` gave `{m_MapID = 60, m_Miitsu = 10}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_EventMiman`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetMimanSaveBufferData

Gives a row of the table that shares out the room in the save.

```lua
smtvv.miman_data.GetMimanSaveBufferData(tableID: integer) -> MimanSaveBuffer
```

| Takes | Type | |
| --- | --- | --- |
| `tableID` | integer | the row, from 0 |

**Gives** [MimanSaveBuffer](structs.md#mimansavebuffer)

In the game: `GetMimanSaveBufferData(1)` gave `{m_AreaId = 0, m_Buffer = 50, m_MapID = 62}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_MimanFoundNum`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMimanSaveBufferDataMax

Tells how many rows that table has: 5.

```lua
smtvv.miman_data.GetMimanSaveBufferDataMax() -> integer
```

**Gives** integer

In the game: `GetMimanSaveBufferDataMax()` gave `5` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_MimanFoundNum`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMimanSaveBufferNum

Tells how many Miman of an area there is room for in the save.

```lua
smtvv.miman_data.GetMimanSaveBufferNum(mapId: integer, AreaId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `AreaId` | integer | the area's number on that map, from 0 |

**Gives** integer

In the game: `GetMimanSaveBufferNum(60, 1)` gave `0` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_MapDebug_MimanFoundNum`, `BP_MapDebug_ShinseiNum`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMimanSaveBufferStart

Tells where in the save the Miman of an area begin, or -1.

```lua
smtvv.miman_data.GetMimanSaveBufferStart(mapId: integer, AreaId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `AreaId` | integer | the area's number on that map, from 0 |

**Gives** integer

In the game: `GetMimanSaveBufferStart(60, 1)` gave `-1` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_MapDebug_MimanFoundNum`, `BP_MapDebug_ShinseiNum`, `BP_EventMiman`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*
