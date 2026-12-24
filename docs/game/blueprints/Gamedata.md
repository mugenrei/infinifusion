# Blueprints: Gamedata

What lives as long as the game runs, or as long as a map does.

How to call or watch them is under [the game's classes](../classes.md).

### BPI_GameMode_C

Answered by `MapCommonCtrl`, `ProjectGameMode`.

`/Game/Blueprints/Gamedata/BPI_GameMode.BPI_GameMode_C`, a kind of `Interface`.

```lua
SetDaathAreaLock(Lock: boolean)
MapStartLoad()
MapAllResidentDelete(NextMap: integer, NextArea: integer)
MapAreaLoad(Map: integer, Area: integer, LoadAfterView: boolean)
MapAreaView(Map: integer, Area: integer)
MapAreaUnload(map: integer, Area: integer)
IsLoadMapArea() -> end: boolean
MapUnResidentLoad(MapID: integer, AreaID: integer, LoadAfterView: boolean)
MapUnResidentView(MapID: integer)
MapUnResidentUnLoad(MapId: integer)
IsLoadMapUnResident(MapID: integer) -> LoadAfterView: boolean
StartNextMapBGLoad(MapID: integer, AreaID: integer)
MapOpenLevel(old_mapID: integer, Old_AreaID: integer, New_MapID: integer, New_AreaId: integer)
MapInitEnd()
MapSystemBKLoad(MapID: integer, Type: E_MAP_SYSTEMRESIDENT_ID)
MapSystemBKUnLoad(MapID: integer, Type: E_MAP_SYSTEMRESIDENT_ID)
MapSystemBKView(MapID: integer, Type: E_MAP_SYSTEMRESIDENT_ID)
IsMapSystemBKLoadEnd(MapID: integer, type: E_MAP_SYSTEMRESIDENT_ID) -> end: boolean
IsNextMapBGLoadEnd() -> end: boolean
NextMapBGUnLoad()
MapSystem_StreamOnlyUnLoad(MapId: integer, type: E_MAP_SYSTEMRESIDENT_ID)
MapSystem_StreamOnlyLoad(MapID: integer, Type: E_MAP_SYSTEMRESIDENT_ID)
LevelChange(UnLoad: PrimaryAssetId, Load: PrimaryAssetId)
IsMapSystemOnlyLoadEnd() -> End: boolean
IsUnLoadMapArea() -> end: boolean
IsBGLoadMapArea() -> emd: boolean
InitFadeCancel()
DaathSublevelManagerInit()
DebugTraceStart()
DebugTraceStop()
DebugTraceView_Player()
DebugTraceActivePos(Action: DebugTrace_St_Action)
DebugTraceViewOFF()
IsGameStart() -> enable: boolean
EndLoadUnResident()
IsMapSystemLevelLoadEnd(MapID: integer, Type: E_MAP_SYSTEMRESIDENT_ID) -> End: boolean
SetMapEventPlaying(IsMapEventPlaying: boolean) -> Dummy: boolean
IsMapEventPlaying() -> IsMapEventPlaying: boolean
InitPause()
IsMapSystemUnloadEnd() -> End: boolean
ForceTraport()
MapSystemBKHide(MapID: integer, Type: E_MAP_SYSTEMRESIDENT_ID)
IsMapSystemHideEnd() -> End: boolean
MapAreaChange(MapId: integer, CurrentAreaId: integer, NewAreaId: integer, LoadAfterView: boolean)
IsGardenLoaded() -> end: boolean
GetGardenWarpPoint() -> WarpPoint: integer
IsGardenOpen(MapID: integer) -> IsGardenOpen: boolean
StartGardenLoad(MapID: integer, WarpPoint: integer, LoadAfterView: boolean)
StartGardenUnload(MapID: integer)
IsInGardenLevel() -> IsInGardenLevel: boolean
ApplyMissionMapBGM() -> dummy: boolean
```

### BPI_ProjectGameInstance_C

Answered by `MapSubLevelManager`, `ProjectGameInstance`.

`/Game/Blueprints/Gamedata/BPI_ProjectGameInstance.BPI_ProjectGameInstance_C`, a kind of `Interface`.

```lua
BPI_SetMapUICtrl(MapUICommon: Actor)
BPI_GetMapUICtrl() -> MapUICommon: Actor
BPI_GetPreloadLevelList() -> PreloadLevelList: list of PrimaryAssetId
BPI_SetPreloadLevelList(PreloadLevelList: list of PrimaryAssetId)
BPI_ClearPreloadLevelList()
BPI_IsScreenShot() -> return: boolean
BPI_SetEncountScene(EncountScene: Actor) -> NewParam: boolean
BPI_GetEncountScene() -> EncountScene: Actor
BPI_GetDaathLightType() -> LightType: DaathTypeList
BPI_CheckLoadMap() -> LoadMap: boolean
```

### ProjectGameInstance_C

Lives as long as the game runs. It leads into a battle and back to the map. It also has the functions of [`ProjectGameInstanceBase`](../classes/ProjectGameInstanceBase.md).

`/Game/Blueprints/Gamedata/ProjectGameInstance.ProjectGameInstance_C`, a kind of `ProjectGameInstanceBase`.

```lua
OnDestroyed_イベント_0(DestroyedActor: Actor)
IsBattleEnd() -> retValue: boolean
EncountStart(EnemyIdList: list of integer, EncountId: integer, SpawnTransform: Transform, EncountPawn: Actor, SymbolEncountType: E_BTL_SYMBOL_ENCOUNT, ManualWhenNotEscape: boolean, HitMapAttack: boolean, ChainEncountInfo: ChainEncountInfo, Magatsuhi: boolean) -> EnemyIdList: list of integer
ReturnMapFromBtl()
BattleEnd()
ReturnMapCamera(FainalCameraPos: Transform, SetBtlResultCameraPos_0: Transform)
SetMapCommon(Actor: Actor)
GetMapCommon() -> return: Actor
SetMapChange(IsMapChange: boolean, m_WarpPoint: integer, m_FromEvent: integer, m_OtherMapReturn: integer)
GetMapChange() -> IsMapChange: boolean, m_WarpPoint: integer, m_FromEvent: integer, m_OtherMapReturn: integer
GetLoadMap() -> IsLoadMap: boolean
SetLoadMap(IsLoadMap: boolean)
BattleStart(desc: BtlDescData, PrevBattleBGM: SoundAtomCue)
SetKeyFreeEvent(Actor: Actor)
StopKeyFreeEvent()
AutomationEventStart()
AutomationEventEnd()
RegisterMinimapIconTableAll()
SetMapBEffectParamType(Next: MapBEffectParamType)
```

### ProjectGameMode_C

Lives as long as a map does. It brings the map up step by step: its pieces, the player, the start. It also has the functions of [`ProjectGameModeBase`](../classes/ProjectGameModeBase.md).

`/Game/Blueprints/Gamedata/ProjectGameMode.ProjectGameMode_C`, a kind of `ProjectGameModeBase`.

```lua
OnDestroyed_AutoPause(DestroyedActor: Actor)
EndAreaInit_()
AllresidentLoadEnd_イベント_0()
Tick_ReadyMapInitStart()
OnAllresidentLoadEnd()
OtherSubLevelLoad()
GameInit()
GamePlayStart()
MapInitStart()
MapLoadStart()
PlayerLoadStart()
GameLoadStart()
DebugtraceStart()
```
