# The list of places to travel to

`/Script/Project.TransportListCtrlBase`, a kind of `Actor`.

The Blueprint is `BP_TransportListCtrl2_C`.

| Function | What it does |
| --- | --- |
| [`AddListInfo`](#addlistinfo) | Adds a place. |
| [`GetListInfo_All`](#getlistinfo_all) | Gives the whole list. |
| [`GetListInfo_InRange`](#getlistinfo_inrange) | Gives some lines of it. |
| [`ResetListInfo`](#resetlistinfo) | Empties it. |

### AddListInfo

Adds a place.

```lua
AddListInfo(InLocationName: text, InActiveSlot: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InLocationName` | text | its name |
| `InActiveSlot` | boolean | true if it can be chosen |

**Called by** 1 function of the game's Blueprints, in `BP_TransportListCtrl2`.

*From the game's own Blueprints that use it.*

### GetListInfo_All

Gives the whole list.

```lua
GetListInfo_All() -> list of TransportLocationSlotInfo
```

**Gives** list of [TransportLocationSlotInfo](../structs.md#transportlocationslotinfo)

**Called by** 13 functions of the game's Blueprints, in `BP_TransportListCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetListInfo_InRange

Gives some lines of it.

```lua
GetListInfo_InRange(StartIdx: integer, EndIdx: integer) -> list of TransportLocationSlotInfo
```

| Takes | Type | |
| --- | --- | --- |
| `StartIdx` | integer | the first line |
| `EndIdx` | integer | the last line |

**Gives** list of [TransportLocationSlotInfo](../structs.md#transportlocationslotinfo)

**Called by** 1 function of the game's Blueprints, in `BP_TransportListCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetListInfo

Empties it.

```lua
ResetListInfo()
```

**Called by** 2 functions of the game's Blueprints, in `BP_TransportListCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*
