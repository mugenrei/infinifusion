# The story's events

`smtvv.map_event_data`, the game's `BPL_MapEventData`.

The table of 701 events of the story: where each is, which event flags it needs and sets, and what follows.

| Function | What it does |
| --- | --- |
| [`GetMapEventData`](#getmapeventdata) | Gives an event's data by its row. |
| [`GetMapEventDataFromMapEventId`](#getmapeventdatafrommapeventid) | Gives an event's data by its number. |
| [`GetMapEventDataNum`](#getmapeventdatanum) | Tells how many events there are: 701. |
| [`GetMapEventIdFromIndex`](#getmapeventidfromindex) | Tells the number of the event in a row. |
| [`GetMapEventNext`](#getmapeventnext) | Tells the event that follows on one, and the map, area and place where it is. |
| [`IsMapEventActivateFlags`](#ismapeventactivateflags) | Tells whether an event can happen now: the event flags it needs are set and those it must not find are not. |
| [`IsMapEventActivateFlagsFromData`](#ismapeventactivateflagsfromdata) | Tells whether an event can happen now, by its data. |
| [`SetMapEventAfterFlag`](#setmapeventafterflag) | Sets the flag of what comes after an event. |
| [`SetMapEventEndFlag`](#setmapeventendflag) | Sets that an event is over. |
| [`SetMapEventStartFlags`](#setmapeventstartflags) | Sets the event flags an event needs, so that it can happen. |

### GetMapEventData

Gives an event's data by its row.

```lua
smtvv.map_event_data.GetMapEventData(ID: integer) -> MapEventData
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the row, 0 to 700 |

**Gives** [MapEventData](structs.md#mapeventdata)

In the game: `GetMapEventData(1)` gave `{m_AfterBattleID = 0, m_AfterEventID = 22, m_AfterEventID_2 = 256, m_AfterFlagValue = 197, m_AreaId = 0, …` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, in `BPL_EventView`, `BPL_MapDebug`, `LV_EventView`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMapEventDataFromMapEventId

Gives an event's data by its number.

```lua
smtvv.map_event_data.GetMapEventDataFromMapEventId(_mapEventID: integer) -> MapEventData
```

| Takes | Type | |
| --- | --- | --- |
| `_mapEventID` | integer | the story event's number |

**Gives** [MapEventData](structs.md#mapeventdata)

In the game: `GetMapEventDataFromMapEventId(1)` gave `{m_AfterBattleID = 0, m_AfterEventID = 0, m_AfterEventID_2 = 0, m_AfterFlagValue = 1102, m_AreaId = 0, …` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, among them `BPL_EventView`, `BP_MapDebug_MapEventBattle`, `WB_ManualWarp_Event`, `BP_EventScriptArea`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMapEventDataNum

Tells how many events there are: 701.

```lua
smtvv.map_event_data.GetMapEventDataNum() -> integer
```

**Gives** integer

In the game: `GetMapEventDataNum()` gave `701` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_MapDebug`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMapEventIdFromIndex

Tells the number of the event in a row.

```lua
smtvv.map_event_data.GetMapEventIdFromIndex(_mapEventID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `_mapEventID` | integer | the row, 0 to 700 |

**Gives** integer

In the game: `GetMapEventIdFromIndex(1)` gave `129` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BPL_MapDebug`, `WB_ManualWarp_Event`, `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMapEventNext

Tells the event that follows on one, and the map, area and place where it is.

```lua
smtvv.map_event_data.GetMapEventNext(_nowMapEventId: integer) -> nextMapId: integer, nextAreaId: integer, nextWarpPoint: integer, _nextMapEventId: integer
```

| Takes | Type | |
| --- | --- | --- |
| `_nowMapEventId` | integer | the story event's number |

**Gives** `nextMapId` (integer), `nextAreaId` (integer), `nextWarpPoint` (integer), `_nextMapEventId` (integer)

In the game: `GetMapEventNext(1)` gave `0, 0, 0, 0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `EncountActor_New`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsMapEventActivateFlags

Tells whether an event can happen now: the event flags it needs are set and those it must not find are not.

```lua
smtvv.map_event_data.IsMapEventActivateFlags(_mapEventID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `_mapEventID` | integer | the story event's number |

**Gives** boolean

```lua
infinifusion.log(smtvv.map_event_data.IsMapEventActivateFlags(91))
```

In the game: `IsMapEventActivateFlags(1)` gave `false` on the map and in a battle

**Called by** 318 functions of the game's Blueprints, among them `MM_M016_E0871`, `MM_M016_E0890_Direct`, `MM_M016_E0891`, `MM_M016_E0892`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsMapEventActivateFlagsFromData

Tells whether an event can happen now, by its data.

```lua
smtvv.map_event_data.IsMapEventActivateFlagsFromData(MapEventData: MapEventData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `MapEventData` | [MapEventData](structs.md#mapeventdata) | the event's data |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_EventScriptArea`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMapEventAfterFlag

Sets the flag of what comes after an event.

```lua
smtvv.map_event_data.SetMapEventAfterFlag(_mapEventID: integer, Value: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `_mapEventID` | integer | the story event's number |
| `Value` | boolean | true for set |

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMapEventEndFlag

Sets that an event is over.

```lua
smtvv.map_event_data.SetMapEventEndFlag(_mapEventID: integer, Value: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `_mapEventID` | integer | the story event's number |
| `Value` | boolean | true for over |

> [!WARNING]
> The story goes on from there. Try it on a save you can lose.

**Called by** 247 functions of the game's Blueprints, among them `MM_M016_E0871`, `MM_M016_E0890_Direct`, `MM_M016_E0891`, `MM_M016_E0892`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMapEventStartFlags

Sets the event flags an event needs, so that it can happen.

```lua
smtvv.map_event_data.SetMapEventStartFlags(_mapEventID: integer, Value: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `_mapEventID` | integer | the story event's number |
| `Value` | boolean | true for set |

> [!WARNING]
> The story goes on from there. Try it on a save you can lose.

**Called by** 1 function of the game's Blueprints, in `LV_EventView`.

*Read in its code. From the game's own Blueprints that use it.*
