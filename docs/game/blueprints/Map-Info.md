# Blueprints: Map / Info

The small windows at the map's edge.

How to call or watch them is under [the game's classes](../classes.md).

### BPI_MapInfoWinCtrl_C

Answered by `BP_MapInfoWinCtrl`.

`/Game/Blueprints/Map/Info/BPI_MapInfoWinCtrl.BPI_MapInfoWinCtrl_C`, a kind of `Interface`.

```lua
BPI_OpenMapInfo(Label: name, TagParams: list of integer, OpenSE: SoundAtomCue, RemoveSameInfo: boolean, RemoveSameInfoID: integer)
BPI_CheckActive() -> Active: boolean
BPI_SetLock_MapInfo(Lock: boolean)
BPI_SetShowTime(Time: number)
BPI_DefaultShowTime()
BPI_OpenMapInfo_AndMakkaWindow(PrevMakka: integer, AddMakka: integer)
BPI_OpenWaitingMapInfo()
BPI_ClearMapInfo(Label: name)
BPI_CancelMissionMapInfo(MissionID: integer)
BPI_OpenMapInfo_Mission(Label: name, TagParams: list of integer, OpenSE: SoundAtomCue, MissionID: integer)
```

### BPI_MapMakkaWinCtrl_C

Answered by `BP_MapMakkaWinCtrl`.

`/Game/Blueprints/Map/Info/BPI_MapMakkaWinCtrl.BPI_MapMakkaWinCtrl_C`, a kind of `Interface`.

```lua
BPI_OpenMapMakkaWin(PrevMakka: integer, AddMakka: integer)
BPI_SetPrevMakka_MakkaWindow(PrevMakka: integer)
BPI_SetLock_MapMakkaWin(Lock: boolean, ReturnAreaName: boolean)
BPI_OpenMapMiitsuWin(PrevMiitsu: integer, AddMiitsu: integer)
BPI_SetPrevMiitsu_MiitsuWindow(PrevMiitsu: integer)
BPI_CheckActive() -> Active: boolean
BPI_OpenMapMiitsuWin_ManualNext(PrevMiitsu: integer, AddMiitsu: integer)
BPI_NextMapMiitsuWin() -> Success: boolean
BPI_CheckNext_MapMiitsuWin() -> Next: boolean
BPI_CheckActive_Miitsu() -> Active: boolean
BPI_CheckNext_MimanMiitsu() -> Next: boolean
```

### BP_MapInfoWinCtrl_C

What was just found or reached.

`/Game/Blueprints/Map/Info/BP_MapInfoWinCtrl.BP_MapInfoWinCtrl_C`, a kind of `Actor`.

```lua
OpenInfo_Core(MapInfo: MapInfoData)
CompareMissionInfo(MissionID: integer, MapInfoData: MapInfoData) -> MapInfoData: MapInfoData, Equal: boolean
```

### BP_MapMakkaWinCtrl_C

Macca and Glory as they change, and the area's name.

`/Game/Blueprints/Map/Info/BP_MapMakkaWinCtrl.BP_MapMakkaWinCtrl_C`, a kind of `Actor`.

```lua
Tick_Miitsu()
ShowAreaName()
HideAreaName()
```
