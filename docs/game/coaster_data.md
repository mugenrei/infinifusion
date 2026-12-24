# Rails

`smtvv.coaster_data`, the game's `BPL_CoasterData`.

Which numbers the rails of a map have in the save. Which ones are open is in `map_data`.

| Function | What it does |
| --- | --- |
| [`GetCoasterSaveBufferData`](#getcoastersavebufferdata) | Gives a row of the table that shares out the room in the save. |
| [`GetCoasterSaveBufferDataMax`](#getcoastersavebufferdatamax) | Tells how many rows that table has: 5. |
| [`GetCoasterSaveBufferNum`](#getcoastersavebuffernum) | Tells how many rails of a map there is room for in the save. |
| [`GetCoasterSaveBufferStart`](#getcoastersavebufferstart) | Tells where in the save the rails of a map begin, or -1. |

### GetCoasterSaveBufferData

Gives a row of the table that shares out the room in the save.

```lua
smtvv.coaster_data.GetCoasterSaveBufferData(tableID: integer) -> CoasterSaveBuffer
```

| Takes | Type | |
| --- | --- | --- |
| `tableID` | integer | the row, from 0 |

**Gives** [CoasterSaveBuffer](structs.md#coastersavebuffer)

In the game: `GetCoasterSaveBufferData(1)` gave `{m_Buffer = 40, m_MapID = 62}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetCoasterSaveBufferDataMax

Tells how many rows that table has: 5.

```lua
smtvv.coaster_data.GetCoasterSaveBufferDataMax() -> integer
```

**Gives** integer

In the game: `GetCoasterSaveBufferDataMax()` gave `5` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetCoasterSaveBufferNum

Tells how many rails of a map there is room for in the save.

```lua
smtvv.coaster_data.GetCoasterSaveBufferNum(mapId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |

**Gives** integer

In the game: `GetCoasterSaveBufferNum(60)` gave `40` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetCoasterSaveBufferStart

Tells where in the save the rails of a map begin, or -1.

```lua
smtvv.coaster_data.GetCoasterSaveBufferStart(mapId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |

**Gives** integer

In the game: `GetCoasterSaveBufferStart(60)` gave `120` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_CoasterSpline`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*
