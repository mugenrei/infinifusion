# Leyline Founts

`smtvv.ryuketsu_data`, the game's `BPL_RyuketsuData`.

The 98 places one can warp to: their map, their name, the levels expected there and the flags that open or close them. Which ones are open is in `map_data`.

| Function | What it does |
| --- | --- |
| [`ConvertRyuketsuNameLabel`](#convertryuketsunamelabel) | Gives the label under which the text table has a Fount's name now. Some change their name with the story. |
| [`GetRyuketsuData`](#getryuketsudata) | Gives everything about a Leyline Fount. |
| [`GetRyuketsuData_FromMapID`](#getryuketsudata_frommapid) | Gives a Leyline Fount of an area, and its number. |
| [`GetRyuketsuDataId_FromMapID`](#getryuketsudataid_frommapid) | Tells the number of a Leyline Fount of an area. |
| [`GetRyuketsuDataMax`](#getryuketsudatamax) | Tells how many Leyline Founts there are: 98. |
| [`GetRyuketsuIDList_Sorted`](#getryuketsuidlist_sorted) | Lists the Founts' numbers in the order of the warp window. |

### ConvertRyuketsuNameLabel

Gives the label under which the text table has a Fount's name now. Some change their name with the story.

```lua
smtvv.ryuketsu_data.ConvertRyuketsuNameLabel(beforeLabel: name) -> name
```

| Takes | Type | |
| --- | --- | --- |
| `beforeLabel` | name | the label in the Fount's data |

**Gives** name

**Called by** 8 functions of the game's Blueprints, among them `BP_MapDebugManualWarpActor`, `WB_ManualWarp_Ryuketsu`, `MEC_Ryuketsu`, `BP_MapUICtrl`.

*From the game's own Blueprints that use it.*

### GetRyuketsuData

Gives everything about a Leyline Fount.

```lua
smtvv.ryuketsu_data.GetRyuketsuData(ID: integer) -> RyuketsuData
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the Fount's number, from 0 |

**Gives** [RyuketsuData](structs.md#ryuketsudata)

In the game: `GetRyuketsuData(1)` gave `{m_AreaId = 0, m_AutoCloseFlag = 0, m_AutoOpenFlag = 0, m_ExpectedDevilLevel = 77, …` on the map and in a battle

**Called by** 13 functions of the game's Blueprints, among them `BPL_MapLevelCtrl`, `BPL_MapDebug`, `BP_MapDebug_WarpRyuketsu`, `BP_MapDebugManualWarpActor`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetRyuketsuData_FromMapID

Gives a Leyline Fount of an area, and its number.

```lua
smtvv.ryuketsu_data.GetRyuketsuData_FromMapID(mapId: integer, AreaId: integer, Index: integer) -> RyuketsuData, ID: integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `AreaId` | integer | the area's number on that map, from 0 |
| `Index` | integer | the Fount's number in that area |

**Gives** [RyuketsuData](structs.md#ryuketsudata), `ID` (integer)

In the game: `GetRyuketsuData_FromMapID(60, 1, 1)` gave `{m_AreaId = 0, m_AutoCloseFlag = 0, m_AutoOpenFlag = 0, m_ExpectedDevilLevel = 0, …` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `MM_M061_E0243`, `MM_M061_E0250_2`, `BP_RyuketsuBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetRyuketsuDataId_FromMapID

Tells the number of a Leyline Fount of an area.

```lua
smtvv.ryuketsu_data.GetRyuketsuDataId_FromMapID(mapId: integer, AreaId: integer, Index: integer) -> ID: integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `AreaId` | integer | the area's number on that map, from 0 |
| `Index` | integer | the Fount's number in that area |

**Gives** `ID` (integer)

In the game: `GetRyuketsuDataId_FromMapID(60, 1, 1)` gave `0` on the map and in a battle

**Called by** 13 functions of the game's Blueprints, among them `BP_MapDebug_Garden`, `MM_M060_E0767`, `MM_M060_E3004`, `MM_M062_EM0120_Direct`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetRyuketsuDataMax

Tells how many Leyline Founts there are: 98.

```lua
smtvv.ryuketsu_data.GetRyuketsuDataMax() -> integer
```

**Gives** integer

In the game: `GetRyuketsuDataMax()` gave `98` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_MapDebugManualWarpActor`, `MEC_Ryuketsu`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetRyuketsuIDList_Sorted

Lists the Founts' numbers in the order of the warp window.

```lua
smtvv.ryuketsu_data.GetRyuketsuIDList_Sorted() -> list of integer
```

**Gives** list of integer

In the game: `GetRyuketsuIDList_Sorted()` gave `{0, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 11, 12, 13, 14, 15, 16, 17, 18, 19, 78, …` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BPL_MapDebug`, `BP_MapDebugManualWarpActor`, `WB_Ryuketsu`.

*From the game's own Blueprints that use it. Seen in the running game.*
