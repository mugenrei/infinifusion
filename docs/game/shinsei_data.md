# Amalgams

`smtvv.shinsei_data`, the game's `BPL_ShinseiData`.

The masses of Glory on the maps, which the game's data calls shinsei. Each gives its Glory once. Which ones were used is in `map_data`.

| Function | What it does |
| --- | --- |
| [`GetShinseiData`](#getshinseidata) | Tells how much Glory an Amalgam of a size gives. |
| [`GetShinseiSaveBufferData`](#getshinseisavebufferdata) | Gives a row of the table that shares out the room in the save. |
| [`GetShinseiSaveBufferDataMax`](#getshinseisavebufferdatamax) | Tells how many rows that table has: 5. |
| [`GetShinseiSaveBufferNum`](#getshinseisavebuffernum) | Tells how many Amalgams of an area there is room for in the save. |
| [`GetShinseiSaveBufferStart`](#getshinseisavebufferstart) | Tells where in the save the Amalgams of an area begin, or -1. |

### GetShinseiData

Tells how much Glory an Amalgam of a size gives.

```lua
smtvv.shinsei_data.GetShinseiData(Kind: E_ShinseiKind) -> ShinseiData
```

| Takes | Type | |
| --- | --- | --- |
| `Kind` | [E_ShinseiKind](enums.md#e_shinseikind) |  |

**Gives** [ShinseiData](structs.md#shinseidata)

In the game: `GetShinseiData("E_ShinseiKind_XS")` gave `{m_Num = 50}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_MapShinsei`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetShinseiSaveBufferData

Gives a row of the table that shares out the room in the save.

```lua
smtvv.shinsei_data.GetShinseiSaveBufferData(tableID: integer) -> ShinseiSaveBuffer
```

| Takes | Type | |
| --- | --- | --- |
| `tableID` | integer | the row, from 0 |

**Gives** [ShinseiSaveBuffer](structs.md#shinseisavebuffer)

In the game: `GetShinseiSaveBufferData(1)` gave `{m_AreaId = 0, m_Buffer = 50, m_MapID = 62}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_ShinseiNum`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetShinseiSaveBufferDataMax

Tells how many rows that table has: 5.

```lua
smtvv.shinsei_data.GetShinseiSaveBufferDataMax() -> integer
```

**Gives** integer

In the game: `GetShinseiSaveBufferDataMax()` gave `5` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_ShinseiNum`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetShinseiSaveBufferNum

Tells how many Amalgams of an area there is room for in the save.

```lua
smtvv.shinsei_data.GetShinseiSaveBufferNum(mapId: integer, AreaId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `AreaId` | integer | the area's number on that map, from 0 |

**Gives** integer

In the game: `GetShinseiSaveBufferNum(60, 1)` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_MapDebugManualWarpActor`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetShinseiSaveBufferStart

Tells where in the save the Amalgams of an area begin, or -1.

```lua
smtvv.shinsei_data.GetShinseiSaveBufferStart(mapId: integer, AreaId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `AreaId` | integer | the area's number on that map, from 0 |

**Gives** integer

In the game: `GetShinseiSaveBufferStart(60, 1)` gave `-1` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_MapDebugManualWarpActor`, `BP_MapShinsei`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*
