# Chests

`smtvv.takara_data`, the game's `BPL_TakaraData`.

What is in the chests of the maps. Which ones were opened is in `map_data`.

| Function | What it does |
| --- | --- |
| [`GetTakaraData`](#gettakaradata) | Gives a chest of a map: what is in it and the flags it depends on. |
| [`GetTakaraData_TableID`](#gettakaradata_tableid) | Gives a chest by its number in the save. |
| [`GetTakaraDataId`](#gettakaradataid) | Tells a chest's number in the save. |

### GetTakaraData

Gives a chest of a map: what is in it and the flags it depends on.

```lua
smtvv.takara_data.GetTakaraData(mapId: integer, takaraID: integer) -> TakaraData, SaveId: integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `takaraID` | integer | the chest's number on that map |

**Gives** the chest, and its number in the save

```lua
local chest, id = smtvv.takara_data.GetTakaraData(60, 1); infinifusion.log(chest.m_ItemList.m_ItemID, chest.m_ItemList.m_Num)
```

In the game: `GetTakaraData(60, 1)` gave `{m_AfterFlag = 0, m_EndFlag = 0, m_ItemList = {m_ItemID = 3, m_Makka = 0, m_Num = 10}, m_MapID = 60, …` on the map and in a battle

**Called by** 7 functions of the game's Blueprints, among them `BPL_MapDebug`, `MapCommonCtrl`, `BP_FindItem`, `BP_MapTakaraLarge`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetTakaraData_TableID

Gives a chest by its number in the save.

```lua
smtvv.takara_data.GetTakaraData_TableID(tableID: integer) -> TakaraData
```

| Takes | Type | |
| --- | --- | --- |
| `tableID` | integer | the chest's number in the save |

**Gives** [TakaraData](structs.md#takaradata)

In the game: `GetTakaraData_TableID(1)` gave `{m_AfterFlag = 0, m_EndFlag = 0, m_ItemList = {m_ItemID = 3, m_Makka = 0, m_Num = 10}, m_MapID = 60, …` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `WB_MapDebug_TakaraViewList`, `BP_MapDebugManualWarpActor`, `WB_ManualWarp_Takara`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetTakaraDataId

Tells a chest's number in the save.

```lua
smtvv.takara_data.GetTakaraDataId(mapId: integer, takaraID: integer) -> SaveId: integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `takaraID` | integer | the chest's number on that map |

**Gives** `SaveId` (integer)

In the game: `GetTakaraDataId(60, 1)` gave `1` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_FindItem`, `Gimic_Chest_Base`.

*From the game's own Blueprints that use it. Seen in the running game.*
