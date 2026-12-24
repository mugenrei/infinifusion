# Blueprints: Map

How to call or watch them is under [the game's classes](../classes.md).

### BPI_MapCommon_C

Answered by `BP_DebugDelete`, `BP_DebugLoadRom`, `BP_DebugLoad`, `BP_DebugResaveAll_Game`, `BP_DebugResaveAll_PC`, `BP_MapDebug_EncountHitDisable`, `BP_MapDebug_HideMapUI`, `BP_MapDebug_HitDisable`, `BP_MapDebug_HitOFF`, `BP_MapDebug_HitView`, `BP_MapDebug_ViewFacility`, `BP_MapDebug_ViewMapEvent`, `BP_MapDebug_ViewTakara`, `MEH_NextEventStart_Walk`, `MapCommonCtrl`, `MapEventHit_Type_SHit`, `ProjectGameInstance`.

`/Game/Blueprints/Map/BPI_MapCommon.BPI_MapCommon_C`, a kind of `Interface`.

```lua
BPI_SetMapCommon(actor: Actor)
BPI_GetMapCommon() -> rerutn: Actor
BPI_SpawnEncountActor(EnemyIdList: list of integer, EncountId: integer, SpawnTransform: Transform, EncountPawn: Actor, SymbolEncountType: E_BTL_SYMBOL_ENCOUNT, ManualWhenNotEscape: boolean, HitMapAttack: boolean, ChainEncountInfo: ChainEncountInfo, Magatsuhi: boolean)
BPI_ReturnFromBtl()
BPI_SetEncountOff()
BPI_SetEncountON()
BPI_MapPlayerStop(Stop: boolean, Hidden: boolean)
BPI_LoadMap(inFadeCancel: boolean)
BPI_AddSpawnEnemyCount()
BPI_IsSpawnSymbol() -> NewParam: boolean
BPI_DebugChangeChar(Type: E_MAP_PLAYER_TYPE)
BPI_DebugMesWindow(MesType: E_MAP_DEBUG_MES_TYPE)
BPI_MapPause(PlayerMoveEnable: boolean, PlayerCameraEnable: boolean, PlayerVisible: boolean, MoonTimeEnable: boolean, SymbolEnable: boolean, AllMapStop: boolean, AllObjectHidden: boolean, TopCamera: boolean)
BPI_MapStart(MissionCheckDisable: boolean, StartSymbolAIDisable: boolean, ReturnPlayerPosition: boolean, UI_Immediate: boolean)
BPI_CallEventEncount(EventEncountID: integer, SpawnTransform: Transform, NextEventID: integer, NowEventID: integer, Manual: boolean)
BPI_PlayerOFF()
BPI_PlayerON()
BPI_CallKokubouEvent(EventId: integer, RestarPoint: Actor, BattlePoint: Actor)
BPI_OpenSkyTerminal()
BPI_MapAttackEnd(Enable: boolean)
BPI_ForceSafeEncount(Enable: boolean)
GetIsBattle() -> IsBattle: boolean
GetcurrentLevelCustom() -> Enable: boolean
IsEventHitOff() -> Enable: boolean
GetSavingWidget() -> Widget: boolean
BPI_CheckMapPause() -> IsPause: boolean
BPI_GetBuddyPawn() -> Pawn: Pawn
BI_CheckEncountOn() -> EncountOn: boolean
BPI_SetEventReserv(MapEventID: integer)
BPI_GetEventReserv() -> MapEventID: integer
BPI_HeroChange(IsFade: boolean, Hero: E_MAP_PLAYER_TYPE)
BPI_IsEventPlay() -> IsPlay: boolean
SetNextMapAssetList(LevelList: list of PrimaryAssetId, NameList: list of name, MapID: integer, AreaID: integer)
GetNextMapAssetList() -> LevelList: list of LoadOnlyResident_ST
SetNextMapLoadStart(Enable: boolean)
IsNextMapLoadStart() -> return: boolean
SetNextMapLoadEnd(Enable: boolean)
IsNextMapLoadEnd() -> return: boolean
DeleteNextMapAssetList()
SetNextMapStartList(LevelList: list of PrimaryAssetId, LevelNameList: list of name, MapID: integer, AreaID: integer)
GetNextMapStartList() -> return: LoadOnlyResident_ST
SetMapStartLoadFlag(enable: boolean)
GetMapStartLoadFlag() -> enable: boolean
MapInit()
SetLoadLevelGame(enable: boolean)
IsLoadLevelGame() -> Enable: boolean
SetEventBattleActor(BTLActor: list of EventBattleListStruct, PlayerPos: Transform)
GetEventBattleActor() -> List: list of Actor
BPI_SetEncountActor(actor: Actor)
BPI_MakeUpLessEvent() -> retValue: boolean
StartDebugGameTrace(IsEnable: boolean)
GetDebugGameTrace() -> IsEnable: boolean
SetJsonData(Json: JsonDataCtrl)
GetJsonData() -> Json: JsonDataCtrl
GetJsonFileName() -> FileName: string
SetJsonFile(Json: string)
BPI_CallMapEvent(MapEventID_: integer, ReStartPoint: Actor, BattlePoint: Actor, InitFade: boolean, WaitEvent: boolean)
BPI_CallEncountForMagatsuka(EncountID: integer, EnemyList: list of integer, SafeZoneID: integer, ManualSafeZone: boolean, EncountType: E_BTL_SYMBOL_ENCOUNT, HitMapAttack: boolean)
BPI_GetMapGimmickTrigger() -> Actor: Actor
BPI_ReturnMapFromOutside(AutoSave: boolean, ReturnPlayerPosition: boolean, UI_Immediate: boolean)
JsonCounterAdd(EncountAdd: integer, MagatukaNum: integer)
JsonCounterGet() -> EncountNum: integer, Magatukanum: integer
BI_SetMapChange(IsMapChange: boolean, WarpPoint: integer, FromEvent: integer, OtherMapReturn: integer)
BI_GetDaathIntensityEff() -> Intensity: LinearColor
BI_IsEventView() -> IsEventView: boolean
GetGShopCamera() -> cam: CameraActor
BPI_CheckSymbolPause() -> Pause: boolean
EnvChange_Play(Next: ST_LightParam, Prev: ST_LightParam)
EnvChange_Reverse()
BPI_ChangeArea(NextAreaID: integer, WarpPoint: integer, FadeInTime: number)
BPI_SetDebugOverrideBattleMapDarkID(MapDarkID: integer) -> NoUse: boolean
BPI_GetMapTimer() -> MapTimer: number
BPI_AddMagatsukaDiscoveryCnt(Add: integer) -> NewParam1: boolean
BPI_CheckMagatsukaDiscoveryCnt() -> Discovery: boolean
BPI_SetNaviDevilPawn(Pawn: Pawn) -> NewParam1: boolean
BPI_GetNaviDevilPawn() -> Pawn: Pawn
BPI_CallEncountForNaviDevil(EncountID: integer, EnemyList: list of integer, SafeZoneID: integer, ManualSafeZone: boolean, ChainEncountInfo: ChainEncountInfo, Magatsuhi: boolean, PlayerFirst: boolean)
BPI_GetNaviDevilCtrl() -> Actor: Actor
BPI_EntryNaviDevillGimmick(Actor: Actor)
BPI_MapStart_SimpleEventEnable()
BPI_SetAActionLock(Lock: boolean, AActionActor: Actor) -> NewParam1: boolean
BPI_CheckAActionLock() -> Lock: boolean, AActionActor: Actor
EnvChangeMagatuka_Play(Alpha: number)
ResetEventBattleActor()
BPI_CheckMapEnableCamera() -> IsPause: boolean
BPI_EndTakara_ForSimpleEvent(TakaraID: integer)
BPI_ShowObjects_WhenReturnMap()
BPI_HideObjects_WhenExitMap()
Env_ChangeSpecial_Play(Index: integer, alpha: number)
BPI_IsTokyoLargeMap() -> IsTokyoLargeMap: boolean
BPI_TokyoLargeMapAddIconTalk(ActorLocation: Vector, InactiveFlag: name, Owner: Actor)
BPI_TokyoLargeMapDeleteIcon(Owner: Actor)
BPI_CallEncountForDebug(EncountID: integer, EnemyList: list of integer, SafeZoneID: integer, ManualSafeZone: boolean, EncountType: E_BTL_SYMBOL_ENCOUNT)
BPI_CallEventEncount_ForUniqueSymbol(EventEncountID: integer, SpawnTransform: Transform, ManualWhenNotEscape: boolean, HitMapAttack: boolean, EncountType: E_BTL_SYMBOL_ENCOUNT)
BPI_CallEventEncountForMagatsuka(EventEncountID: integer, SafeZoeID: integer, ManualSafeZone: boolean, HitMapAttack: boolean)
BPI_NaviGimmickTutorial_ForInner()
BPI_NaviGimmickTutorial_ForOuter()
BPI_GetMapButtonHelpType() -> out: E_BTN_HELP_SET
BPI_ShowMapButtonHelp() -> dummy: boolean
BPI_PreSystemLoad(MapID: integer, Enum: E_MAP_SYSTEMRESIDENT_ID)
BPI_EndMagatsuka_ForSimpleEvent()
BPI_RegisterMagatsuka(Actor: Actor) -> NewParam1: boolean
BPI_UnregisterMagatsuka(Actor: Actor) -> NewParam: boolean
BPI_UpdateUniqueSymbolBGM() -> NewParam: boolean
BPI_TokyoLargeMapShowPlace(DataId: integer)
BPI_TokyoLargeMapHidePlace(DataId: integer)
BPI_GetEncountAreaAll() -> Actors: list of Actor
BPI_UpdateLevelVisibility(NewLocation: Vector) -> Updated: boolean
BPI_SetStatusMode(IsStatusMode: boolean) -> NoUse: boolean
BPI_IsStatusMode() -> IsStatusMode: boolean
BPI_GardenLoad(WarpPoint: integer, FadeInTime: number)
BPI_GardenUnload(FadeInTime: number)
BPI_SetLevelVisibilityEnabled(Enable: boolean) -> dummy: boolean
BPI Tokyo Large Map Add Icon Mission(ActorLocation: Vector, MissionId: integer, Owner: Actor)
BPI_SetBossRushFieldCtrl(Actor: Actor) -> NewParam: boolean
BPI_GetBossRushFieldCtrl() -> Actor: Actor
BPI_CallEventEncount_BossRush(EventEncountID: integer, NextEventID: integer, NowEventID: integer, Manual: boolean, ChallengeMode: boolean)
BPI_AddEncountAreaList(EncountArea: Actor) -> NewParam: boolean
BPI_RemoveEncountAreaList(EncountArea: Actor) -> NewParam: boolean
BPI_GetOptionFieldBrightnessCtrl() -> Component: ActorComponent
BPI_IgnoreEstomaEffectPause(Ignore: boolean) -> NewParam: boolean
BPI_MapTopCameraOnStartTop() -> dummy: boolean
BPI_MapTopCameraOnFinishTop() -> dummy: boolean
BPI_UpdateOptionFieldBrightness() -> NewParam: boolean
BPI_CheckAfterLoaded() -> AfterLoaded: boolean
BPI_CheckHide_WhenBattleOrEvent() -> Hide: boolean
BPI_CheckAgratField() -> Inside: boolean
BPI_SetAgratField(Inside: boolean) -> NewParam: boolean
BPI_RequestNaviDevilVisible(Visible: boolean)
EnvChange_Immediate()
BPI_LoadMapBridgeMode(NextMapId: integer, NextAreaId: integer, FadeCancel: boolean)
```

### MapActorCore_C

What lies on a map and stops when the game pauses.

`/Game/Blueprints/Map/MapActorCore.MapActorCore_C`, a kind of `MapActorCoreCPP`.

```lua
CoreUnPause()
CorePause()
GetPaused() -> Pause: boolean
```
