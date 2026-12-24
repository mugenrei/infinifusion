# Messages on the map

`smtvv.map_info_win_ctrl`, the game's `BPL_MapInfoWinCtrl`, a Blueprint the game loads when it needs it.

The lines at the edge of the screen on the map, such as "You got …", and the counters of Macca and Glory. A Blueprint.

| Function | What it does |
| --- | --- |
| [`CancelMissionMapInfo`](#cancelmissionmapinfo) | Takes the lines of a quest away. |
| [`ClearMapInfo`](#clearmapinfo) | Takes a line away. |
| [`NextMapMiitsuWindow`](#nextmapmiitsuwindow) | Lets the waiting counter of Glory go up. |
| [`OpenMapInfo`](#openmapinfo) | Shows a line. |
| [`OpenMapInfo_AndMakkaWindow`](#openmapinfo_andmakkawindow) | Shows the line about found Macca and the counter going up. It only shows it. |
| [`OpenMapInfo_RemoveSameInfo`](#openmapinfo_removesameinfo) | Shows a line, and takes away one with the same number that is still there. |
| [`OpenMapItemEraseInfo`](#openmapitemeraseinfo) | Shows that an item is gone. |
| [`OpenMapItemGetInfo`](#openmapitemgetinfo) | Shows that the player got an item. It only shows it: the item comes from [`item_data`](item_data.md). |
| [`OpenMapItemGetInfo_Mission`](#openmapitemgetinfo_mission) | Shows that the player got an item of a quest. |
| [`OpenMapItemNotGetInfo`](#openmapitemnotgetinfo) | Shows that the player cannot carry more of an item. |
| [`OpenMapMakkaWindow`](#openmapmakkawindow) | Shows the counter of Macca going up. It only shows it. |
| [`OpenMapMiitsuWindow`](#openmapmiitsuwindow) | Shows the counter of Glory going up. It only shows it. |
| [`OpenMapMiitsuWindow_ManualNext`](#openmapmiitsuwindow_manualnext) | Shows the counter of Glory and waits before it goes up. |
| [`OpenWaitingMapInfo`](#openwaitingmapinfo) | Shows the lines that had to wait, such as during a scene. |
| [`SetLock_MapInfo_MapMakkaWin`](#setlock_mapinfo_mapmakkawin) | Holds back the lines and counters, as during a scene. |

### CancelMissionMapInfo

Takes the lines of a quest away.

```lua
smtvv.map_info_win_ctrl.CancelMissionMapInfo(MissionID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionID` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*From the game's own Blueprints that use it.*

### ClearMapInfo

Takes a line away.

```lua
smtvv.map_info_win_ctrl.ClearMapInfo(Label: name)
```

| Takes | Type | |
| --- | --- | --- |
| `Label` | name | the message's label |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### NextMapMiitsuWindow

Lets the waiting counter of Glory go up.

```lua
smtvv.map_info_win_ctrl.NextMapMiitsuWindow()
```

**Called by** 3 functions of the game's Blueprints, in `BP_EventMiman`, `MM_M062_EM2430`, `BP_MapShinsei`.

*From the game's own Blueprints that use it.*

### OpenMapInfo

Shows a line.

```lua
smtvv.map_info_win_ctrl.OpenMapInfo(Label: name, TagParam: list of integer, OpenSE: SoundAtomCue) -> TagParam: list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `Label` | name | the message's label in `SystemMess`, such as "SYS_MESS_MIMAN_FOUND_INFO" |
| `TagParam` | list of integer | the numbers that go into the message |
| `OpenSE` | SoundAtomCue | the sound, or `nil` |

**Gives** `TagParam` (list of integer)

**Called by** 13 functions of the game's Blueprints, among them `BP_EventMiman`, `MM_M063_EM2561`, `BP_EstomaCtrl`, `BPL_GardenInfo`.

*From the game's own Blueprints that use it.*

### OpenMapInfo_AndMakkaWindow

Shows the line about found Macca and the counter going up. It only shows it.

```lua
smtvv.map_info_win_ctrl.OpenMapInfo_AndMakkaWindow(PrevMakka: integer, AddMakka: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `PrevMakka` | integer | the Macca before |
| `AddMakka` | integer | what is added |

**Called by** 3 functions of the game's Blueprints, in `BP_FindItem`, `BP_Gimic_Chest_Piece`, `BP_EventNaviDevil`.

*From the game's own Blueprints that use it.*

### OpenMapInfo_RemoveSameInfo

Shows a line, and takes away one with the same number that is still there.

```lua
smtvv.map_info_win_ctrl.OpenMapInfo_RemoveSameInfo(Label: name, TagParam: list of integer, OpenSE: SoundAtomCue, RemoveID: integer) -> TagParam: list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `Label` | name | the message's label in `SystemMess`, such as "SYS_MESS_START_ESTOMA" |
| `TagParam` | list of integer | the numbers that go into the message |
| `OpenSE` | SoundAtomCue | the sound, or `nil` |
| `RemoveID` | integer | the line's number, from the one who shows it |

**Gives** `TagParam` (list of integer)

**Called by** 2 functions of the game's Blueprints, in `BP_EstomaCtrl`, `BPL_MissionInfo`.

*From the game's own Blueprints that use it.*

### OpenMapItemEraseInfo

Shows that an item is gone.

```lua
smtvv.map_info_win_ctrl.OpenMapItemEraseInfo(ItemID: integer, Num: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ItemID` | integer | the item's number |
| `Num` | integer | how many |

**Called by** 1 function of the game's Blueprints, in `BP_EventScript`.

*From the game's own Blueprints that use it.*

### OpenMapItemGetInfo

Shows that the player got an item. It only shows it: the item comes from [`item_data`](item_data.md).

```lua
smtvv.map_info_win_ctrl.OpenMapItemGetInfo(ItemID: integer, Num: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ItemID` | integer | the item's number |
| `Num` | integer | how many |

```lua
smtvv.map_info_win_ctrl.OpenMapItemGetInfo(1, 3)
```

**Called by** 4 functions of the game's Blueprints, in `BP_EventScript`, `BP_FindItem`, `BP_Gimic_Chest_Piece`, `BP_EventNaviDevil`.

*From the game's own Blueprints that use it.*

### OpenMapItemGetInfo_Mission

Shows that the player got an item of a quest.

```lua
smtvv.map_info_win_ctrl.OpenMapItemGetInfo_Mission(ItemID: integer, Num: integer, MissionID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ItemID` | integer | the item's number |
| `Num` | integer | how many |
| `MissionID` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Called by** 3 functions of the game's Blueprints, in `MM_M060_EM2331`, `MM_M061_EM2221`, `MM_M064_EM2551`.

*From the game's own Blueprints that use it.*

### OpenMapItemNotGetInfo

Shows that the player cannot carry more of an item.

```lua
smtvv.map_info_win_ctrl.OpenMapItemNotGetInfo(ItemID: integer, Num: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ItemID` | integer | the item's number |
| `Num` | integer | how many |

**Called by** 5 functions of the game's Blueprints, among them `BP_FindItem`, `BP_Gimic_Chest_Piece`, `MEC_MapRelic`, `BP_AogamiDebris`.

*From the game's own Blueprints that use it.*

### OpenMapMakkaWindow

Shows the counter of Macca going up. It only shows it.

```lua
smtvv.map_info_win_ctrl.OpenMapMakkaWindow(PrevMakka: integer, AddMakka: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `PrevMakka` | integer | the Macca before |
| `AddMakka` | integer | what is added |

**Called by** 2 functions of the game's Blueprints, in `BP_Gimic_Chest_Piece`, `BP_MapInfoWinCtrl`.

*From the game's own Blueprints that use it.*

### OpenMapMiitsuWindow

Shows the counter of Glory going up. It only shows it.

```lua
smtvv.map_info_win_ctrl.OpenMapMiitsuWindow(PrevMiitsu: integer, AddMiitsu: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `PrevMiitsu` | integer | the Glory before |
| `AddMiitsu` | integer | what is added |

**Called by** 2 functions of the game's Blueprints, in `BP_Gimic_Chest_Piece`, `BP_EventNaviDevil`.

*From the game's own Blueprints that use it.*

### OpenMapMiitsuWindow_ManualNext

Shows the counter of Glory and waits before it goes up.

```lua
smtvv.map_info_win_ctrl.OpenMapMiitsuWindow_ManualNext(PrevMiitsu: integer, AddMiitsu: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `PrevMiitsu` | integer | the Glory before |
| `AddMiitsu` | integer | what is added |

**Called by** 3 functions of the game's Blueprints, in `BP_EventMiman`, `MM_M062_EM2430`, `BP_MapShinsei`.

**See** [`NextMapMiitsuWindow`](#nextmapmiitsuwindow)

*From the game's own Blueprints that use it.*

### OpenWaitingMapInfo

Shows the lines that had to wait, such as during a scene.

```lua
smtvv.map_info_win_ctrl.OpenWaitingMapInfo()
```

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### SetLock_MapInfo_MapMakkaWin

Holds back the lines and counters, as during a scene.

```lua
smtvv.map_info_win_ctrl.SetLock_MapInfo_MapMakkaWin(Lock: boolean, ReturnAreaName: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Lock` | boolean | true holds them back |
| `ReturnAreaName` | boolean | true shows the place's name again afterwards |

**Called by** 6 functions of the game's Blueprints, among them `BP_EventMiman_Answer`, `BP_StatueLvUp`, `MapCommonCtrl`, `BP_RyuketsuBase`.

*From the game's own Blueprints that use it.*
