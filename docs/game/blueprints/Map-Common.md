# Blueprints: Map / Common

How to call or watch them is under [the game's classes](../classes.md).

### MapCommonCtrl_C

Runs the map: into a battle and out of it, from map to map, pause, warp, the moon.

`/Game/Blueprints/Map/Common/MapCommonCtrl.MapCommonCtrl_C`, a kind of `MapActorCore_C`.

```lua
EndFadeIn_ChangeArea()
ReturnMapFromOutside_WaitKeyFree()
TokyoLMapStart()
TokyoLMapStop()
MoonStart()
ReturnMapFromOutSide(AutoSave: boolean, ReturnPlayerPosition: boolean, UI_Immediate: boolean)
MapVisible()
MapHidden()
PauseNoUpdate()
WarpPoint(WarpPoint: integer)
MapChangeCheck()
Init()
UnPaused()
BindCallUnPause()
Paused()
BindCallPause()
InitEncount_AfterLoaded()
SettingLight_AfterBattle()
SettingLight_BeforeBattle()
EncountActor_Destroyed(DestroyedActor: Actor)
SpawnEncountActor_Core(SpawnTransform: Transform, EncountID: integer, EnemyIDList: list of integer, IsEventBattle: boolean, SymbolPawn: DevilBase_C, ExistNextEvent: boolean, NextEvtID: integer, NowEvtID: integer, Manual: boolean, ManualWhenNotEscape: boolean, BattleFieldID: integer, SymbolEncountType: E_BTL_SYMBOL_ENCOUNT, Magatsuka: boolean, MagatsukaBoss: boolean, HitMapAttack: boolean, ChainEncountInfo: ChainEncountInfo, Magatsuhi: boolean, BossRush: boolean, BossRushChallengMode: boolean, NaviEncount: boolean)
RecordEncountArea(DevilPawn: Pawn)
MakeUpLessEvent()
ActiveEncount?()
EventEndMap()
ForceEventEnd()
NextKeyFreeMap()
AfterEventCall()
MapChange FromEvent(EventId: integer)
BeforOtherMap(NextMap: integer, NextArea: integer, NextWarpPoint: integer, NextEvent: integer)
NextOtherMap()
PointSet_Player()
PointSet_Battle()
PointSetting()
ToBtl(ターゲット: DevilBase_C)
NextMap()
NextBtl()
Eventfunc()
StartEvent()
SetEvent(Name: name, ReStartPoint: Actor, BattlePoint: Actor, NextBattle: boolean, InitFade: boolean, EvtBattleID: integer, NextMapID: integer, NextAreaID: integer, NextPointID: integer, NextEventID: integer, Type: integer)
ContinueLoad()
MapLoadStart()
UpdateDebugText()
UpdateText(TextList: list of text)
InitDebugMes()
VisibleVolume()
HiddenVolume()
InitNaviDevil(FromLoad: boolean)
CallTraport()
CallAutoHeal()
CallTopCamera()
CallSaveShortcut()
Estoma_WhenBeginMap()
Tick_EstomaButtonHelpCheck()
ActPadEvt_Map_Save_K2Node_ActionPadEvent_0(Key: Key)
ActPadEvt_Map_ViewDown_K2Node_ActionPadEvent_1(Key: Key)
ActPadEvt_Map_Traport_K2Node_ActionPadEvent_2(Key: Key)
ActPadEvt_Map_AutoHeal_K2Node_ActionPadEvent_3(Key: Key)
ActPadEvt_Map_Attack_K2Node_ActionPadEvent_4(Key: Key)
ActPadEvt_Map_AutoMap_K2Node_ActionPadEvent_5(Key: Key)
ActPadEvt_Utl_Left_K2Node_ActionPadEvent_6(Key: Key)
ActPadEvt_Utl_Right_K2Node_ActionPadEvent_7(Key: Key)
ActPadEvt_Utl_Cancel_K2Node_ActionPadEvent_8(Key: Key)
ActPadEvt_Map_Action_K2Node_ActionPadEvent_9(Key: Key)
ActPadEvt_Map_Estoma_K2Node_ActionPadEvent_10(Key: Key)
ActiveBattle() -> NewParam: boolean
FindSafePoint(SafeZoneID: integer, ManualSafeZone: boolean) -> Transform: Transform, BattleFieldID: integer
MapDebugMes_ViewTakara()
MapDebugMes_ViewFacility()
MapDebugMes_ViewMapEvent()
EventSeparete(flag1: integer, flag2: integer) -> true: boolean
NextEventSelect(onFlag1: integer, offFlag1: integer, onFlag2: integer, offFlag2: integer, 1_Map: integer, 1_Area: integer, 1_point: integer, 1_Event: integer, 2_Map: integer, 2_Area: integer, 2_Point: integer, 2_Event: integer) -> NextMap: integer, NextArea: integer, NextPoint: integer, NextEvent: integer
CalcCheckBtlForceHit()
EventView_MoveStartCharaPos(MapEventId: integer) -> IsStartEvent: boolean, IsSet: boolean
ShowButtonHelp()
HideButtonHelp()
FindSafePoint_ForEncountArea() -> Transform: Transform, BattleFieldID: integer
CheckMagatsukaArea(Area: Actor) -> Magatsuka: boolean
IsTokyoLargeMap() -> IsTokyo: boolean
GetTokyoLargeMapUI() -> TokyoMapUI: BP_TokyoMapUI_C
MoonAgeCheckOpen()
CheckShowButtonHelp()
SetOcclusionSetting()
CheckUnlock_MapTraport() -> Unlock: boolean
CheckUnlock_MapAutoHeal() -> Unlock: boolean
SetBoost(Enabled: boolean)
TraceForEncount(InPos: Transform, BattleFieldID: integer) -> OutPos: Transform, Hit: boolean
CheckSaveUnlock() -> Unlock: boolean
ProcEstoma_WhenMapPause()
ProcEstoma_WhenMapStart()
CheckEnoughMagatsuhi_ForEstoma() -> Enough: boolean
ProcRiberama_WhenMapPause()
ProcRiberama_WhenMapStart()
PushMapMouseCursor()
PopMapMouseCursor()
CanUseMapTopCamera() -> CanUse: boolean
CanUseMapSave() -> CanUse: boolean
CheckGardenTribute() -> boolean
CanUseMapAttack() -> CanUse: boolean
ApplyActorVisibilityDebug()
RegisterActorVisibilityVolume()
DebugLogPlayerVisibility()
MapChangeBridgeMode(MapId: integer, AreaId: integer, WarpPoint: integer, FromEvent: integer, OtherMapReturn: integer)
```
