# Blueprints: Map / Gimic

What the player finds on the map.

How to call or watch them is under [the game's classes](../classes.md).

### BP_MapGimmickTrigger_C

Follows whether an [Abscess](../words.md) was found, and which demons of it are dead.

`/Game/Blueprints/Map/Gimic/BP_MapGimmickTrigger.BP_MapGimmickTrigger_C`, a kind of `Actor`.

```lua
EvtDis_EncountReset_Event()
Enter_MagatsukaNotDiscovery(Enter: boolean)
Enter_MagatsukaChangeUndiscovery(Enter: boolean)
Check_MagatsukaCanDiscovery() -> CanDiscovery: boolean
CalcSpSymbolDead()
Pause()
Unpause()
```

### BP_CoasterGimmick_C

The end of a Magatsu Rail, where the player gets on.

`/Game/Blueprints/Map/Gimic/Common/BP_CoasterGimmick.BP_CoasterGimmick_C`, a kind of `BP_CoasterGimmickBase_C`.

```lua
OnEvtDis_CallVisible(Visible: boolean)
OnEvtDis_StartMoveSpline()
_EvtDis_EndShowSpline_()
EvtDis_Show_WalkedIn_(WalkedIn: boolean)
EvtDis_Hide_()
OnEvtDis_EndMoveSpline()
CheckExist() -> Exist: boolean
CalcNaviPosition() -> NaviPosition: Vector
GetMinimapDataID() -> DataID: integer
CheckStartGimmick() -> StartGimmick: boolean
CheckNaviPositionEnable(Index: integer) -> Enable: boolean
```

### BP_CoasterRelayPoint_C

A point between two rails.

`/Game/Blueprints/Map/Gimic/Common/BP_CoasterRelayPoint.BP_CoasterRelayPoint_C`, a kind of `Actor`.

```lua
SetVisible(Visible: boolean)
SetAroundCollision(Enable: boolean)
MakeDMI()
SetVisible_FromRiding(Visible: boolean) -> OutVisible: boolean
```

### BP_CoasterSpline_C

The rail itself.

`/Game/Blueprints/Map/Gimic/Common/BP_CoasterSpline.BP_CoasterSpline_C`, a kind of `BP_CoasterSplineBase_C`.

```lua
OnEndFadeOut_ForSkip()
MovePlayerEventTrigger()
ProcSkip()
OnEvtDis_MapStart()
Stop_PlayerStartPositionSetting()
PlayerStartPositionSetting()
_EndActiveSpline_OUT()
EvtDis_EndActiveSpline_IN()
EvtDis_Stop_(ThisComponent: BPC_CharaSplineMover_C)
OnArriveSplineEnd(ThisComponent: BPC_CharaSplineMover_C)
GetSplineMeshs() -> SplineMeshs: list of SplineMeshComponent
GetSplineUpVec(Distance: number) -> UpVec: Vector
GetSplineForward(Distance: number, Reverse: boolean) -> Forward: Vector
CalcPlayerCameraRot(PrevCameraRot: Rotator, PrevPlayerRot: Rotator, NextPlayerRot: Rotator) -> NextPlayerCameraRot: Rotator
MakeDMI()
CalcAddSplinePoint()
CalcSplineForMove()
GetSpline() -> Spline: SplineComponent
CalcSaveID()
GetGlobalSaveID() -> SaveID: integer
CalcCoasterCameraPos() -> Location: Vector, Rotate: Rotator, FOV: number
DebugOpen(Open: boolean)
GetNaviComponent() -> Valid: boolean, Comp: ActorComponent
TraseGround(Pos: Vector) -> OutPos: Vector
```

### BP_FindItem_C

An item to pick up, and how it looks.

`/Game/Blueprints/Map/Gimic/Common/BP_FindItem.BP_FindItem_C`, a kind of `MapEventHit_Type_AAction_C`.

```lua
OnEndAction()
EvtDis_Show_()
EvtDis_Hide_()
CustomEvent()
CheckExist() -> Exist: boolean
```

### BP_Gimic_Chest_Piece_C

A piece of it to walk over: HP, MP, Magatsuhi or Glory.

`/Game/Blueprints/Map/Gimic/Common/BP_Gimic_Chest_Piece.BP_Gimic_Chest_Piece_C`, a kind of `MapEventHit_Type_SHitSphere_C`.

```lua
ParticleStopCheck()
GetGodPointPiece(Get: boolean, Info: boolean)
GetHpCurePiece()
GetMpCurePiece()
GetMagatsuhiPiece()
DecalFadeIn()
DecalFadeOut()
SilentMoon()
WaitSilentMoon()
CallUnPause_()
EvtDis_EndNotInfo_Event()
EvtDis_EndInfo_Event()
EvtDis_Hide_()
EvtDis_Show_()
EndCollectEffect()
StartCollectEffect()
OverlapPiece()
OpenNotHaveItemInfo()
GetMakkaPiece(Get: boolean, Info: boolean)
GetItemPiece(Get: boolean, Info: boolean)
InitEffect()
RebornPiece()
EndPiece()
CureHp()
CureMp()
SpawnCureEffect(PieceType: E_PIECE_TYPE)
GetTargetLocation() -> Location: Vector
GetPlayerHPMPMax(playerType: E_PLAYER_TYPE) -> HPMax: integer, MPMax: integer
GetNkmHPMPMax(NkmIndex: integer) -> HPMax: integer, MPMax: integer
SetPieceData(PieceData: PieceData)
TriggerSilentMoon()
CheckHaveLimitOver(PieceData: PieceData) -> LimitOver: boolean, GetNum: integer
ShowDecal(Show: boolean, Execution: boolean)
Stop_MovePiece()
InitDecal()
ShowMainParticle(Show: boolean)
ShowLineParticle(Show: boolean)
```

### BP_MapGimmickArea_C

Hides what is far away and shows it as the player comes near. It also has the functions of [`MapGimmickArea`](../classes/MapGimmickArea.md).

`/Game/Blueprints/Map/Gimic/Common/BP_MapGimmickArea.BP_MapGimmickArea_C`, a kind of `MapGimmickArea`.

```lua
EndOverlap()
BeginOverlap()
CalcEntry()
CheckWalkedIn() -> WalkedIn: boolean
```

### BP_MapRelic_C

A place with a relic, what the player gets from it, and its look.

`/Game/Blueprints/Map/Gimic/Common/BP_MapRelic.BP_MapRelic_C`, a kind of `MapEventHit_Type_AAction_C`.

```lua
UpdateActive()
EvtDis_Result_(Success: boolean)
EvtDis_Hide_()
EvtDis_Show_()
CalcSave()
GetRealSaveID() -> SaveID: integer
DebugTextView(View: boolean)
GetStaticMesh() -> StaticMesh: StaticMeshComponent
GetParticle() -> ParticleSystem: ParticleSystemComponent
GetRelicAppearance() -> RelicApearance: BP_RelicAppearanceBase_C
```

### BP_MapShinsei_C

An Amalgam, which gives Glory, and the effect as it is taken.

`/Game/Blueprints/Map/Gimic/Common/BP_MapShinsei.BP_MapShinsei_C`, a kind of `MapEventHit_Type_AAction_C`.

```lua
EvtDis_Show_WalkedIn_(WalkedIn: boolean)
MoveEnd()
ProcMiitsuGetEvent()
AnimOut()
CallTaskEnd_()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EvtDis_Hide_()
OnSystemFinished_(PSystem: ParticleSystemComponent)
CalcSave()
CheckExist() -> Exist: boolean
ShowParticle(Show: boolean, WalkedIn: boolean)
```

### BP_Ryuketsu_C

A Leyline Fount, and what happens as the player uses it.

`/Game/Blueprints/Map/Gimic/Common/BP_Ryuketsu.BP_Ryuketsu_C`, a kind of `BP_RyuketsuBase_C`.

```lua
Evt_ShowObjects_WhenReturnMap()
Evt_HideObjects_WhenExitMap()
```

### BP_CoasterGimmickBase_C

The end of a Magatsu Rail, where the player gets on.

`/Game/Blueprints/Map/Gimic/Common/Base/BP_CoasterGimmickBase.BP_CoasterGimmickBase_C`, a kind of `MapEventHit_Type_AAction_C`.

```lua
Init()
FoundGimmick()
SetMeshParam(Open: boolean, Animation: boolean)
MakeDMI()
GetOtherGimmick() -> Gimmick: BP_CoasterGimmickBase_C
CheckActive() -> Active: boolean
CheckView() -> View: boolean
CalcIconDataID()
OpenIcon()
ProcRelay(RideOn: boolean)
```

### BP_CoasterSplineBase_C

The rail itself.

`/Game/Blueprints/Map/Gimic/Common/Base/BP_CoasterSplineBase.BP_CoasterSplineBase_C`, a kind of `Actor`.

```lua
ShowSpline(Show: boolean, Anim: boolean)
ActiveSplineAnim(Active: boolean, Anim: boolean)
MoveSpline(FromStartGimmick: boolean)
SetOpen(Open: boolean, StartGimmick: boolean, EndGimmick: boolean, UpdateIcon: boolean, UpdateNaviDeactive: boolean, UpdateChain: boolean)
GetStartGimmick() -> Actor: Actor
GetEndGimmick() -> Actor: Actor
CalcOpen()
ChainOpen()
```

### BP_RyuketsuBase_C

A Leyline Fount, and what happens as the player uses it.

`/Game/Blueprints/Map/Gimic/Common/Base/BP_RyuketsuBase.BP_RyuketsuBase_C`, a kind of `MapEventHit_Type_AAction_C`.

```lua
EndMapInit_イベント_0()
CalcRyuketsuData()
Evt_AogamiTalk()
ProcDistanceView()
```

### Gimic_Chest_Base_C

A treasure chest, which breaks into pieces.

`/Game/Blueprints/Map/Gimic/Common/Base/Gimic_Chest_Base.Gimic_Chest_Base_C`, a kind of `MapEventHit_Type_SHit_C`.

```lua
OnStartBattle()
OnEndAreaInit()
OnEndBattle(BtlEndType: E_BTL_END, ChainEncountNum: integer)
AfterLoad()
CallWhenClearedMesh()
EvtDis_Hide_()
EvtDis_Show_()
IsLimitCore(Enable: integer, StrT: integer, MgiT: integer, VitT: integer, AgiT: integer, LucT: integer) -> IsLimit: boolean, Log: string
GetPieceSpawnPos() -> Pos: Transform
ResetMesh() -> NewParam: boolean
CalcSuichoku()
CalcKatamukeru()
SaveOpenFlag(sw: boolean) -> NewParam: boolean
CheckOpenFlag() -> Exist: boolean
PlayBreakSE() -> NewParam: boolean
CalcPiece()
Can Open Check Room Rotate() -> Original: boolean
InitIcon()
CalcCeiling()
EndIcon()
```

### BPC_MapGimmickAreaEntry_C

Hides what is far away and shows it as the player comes near.

`/Game/Blueprints/Map/Gimic/Common/Component/BPC_MapGimmickAreaEntry.BPC_MapGimmickAreaEntry_C`, a kind of `ActorComponent`.

```lua
InitArea()
ExitArea()
EnterArea(WalkedIn: boolean)
CheckView() -> View: boolean
```

### BP_ShinseiGetEffect_C

An Amalgam, which gives Glory, and the effect as it is taken.

`/Game/Blueprints/Map/Gimic/Common/Effect/BP_ShinseiGetEffect.BP_ShinseiGetEffect_C`, a kind of `Actor`.

```lua
Finish(PSystem: ParticleSystemComponent)
```

### BPI_CoasterGimmick_C

Answered by `BP_CoasterGimmick`.

`/Game/Blueprints/Map/Gimic/Common/Interface/BPI_CoasterGimmick.BPI_CoasterGimmick_C`, a kind of `Interface`.

```lua
BPI_CallAfterNaviFound()
BPI_CheckExist() -> Exist: boolean
BPI_CheckActive_WhenFlag() -> Active: boolean
BPI_GetMinimapDataID() -> DataID: integer
```

### BPI_CoasterSpline_C

Answered by `BP_CoasterSpline`.

`/Game/Blueprints/Map/Gimic/Common/Interface/BPI_CoasterSpline.BPI_CoasterSpline_C`, a kind of `Interface`.

```lua
BPI_UpdateCoasterFlag()
BPI_GetGlobalSaveID() -> SaveID: integer
BPI_GetIsOpen() -> StartGimmickOpen: boolean, EndGimmickOpen: boolean
```

### BPI_GimicChestTakara_C

Answered by `Gimic_Chest_Base`.

`/Game/Blueprints/Map/Gimic/Common/Interface/BPI_GimicChestTakara.BPI_GimicChestTakara_C`, a kind of `Interface`.

```lua
BPI_GetTakaraId() -> TakaraId: integer
BPI_ChangeTakaraFlag(sw: boolean) -> NewParam1: boolean
BPI_GetDebugMemo() -> Memo: text
BPI_SetTakaraPiece(MovePiece: Actor)
BPI_DestroyTakara_ByPiece()
BPI_CalledInfo_ByPiece()
BPI_DestroyPiece()
BPI_ChangeTakaraBreakFlag(sw: boolean) -> NewParam: boolean
BPI_GetMovePiece() -> MovePiece: Actor
```

### BPI_MapGimmick_C

Answered by `BP_AogamiDebris`, `BP_CoasterGimmick`, `BP_FindItem`, `BP_Gimic_Chest_Piece`, `BP_MapRelic`, `BP_MapShinsei`, `BP_RyuketsuBase`, `Gimic_Chest_Base`.

`/Game/Blueprints/Map/Gimic/Common/Interface/BPI_MapGimmick.BPI_MapGimmick_C`, a kind of `Interface`.

```lua
BPI_ShowGimmick(HideReason: E_MapGimmickHideReason)
BPI_HideGimmick(HideReason: E_MapGimmickHideReason)
```

### BPI_MapGimmickAffectedByTimeStop_C

Answered by `BP_EncountAreaBase`, `BP_Gimic_Chest_Piece`.

`/Game/Blueprints/Map/Gimic/Common/Interface/BPI_MapGimmickAffectedByTimeStop.BPI_MapGimmickAffectedByTimeStop_C`, a kind of `Interface`.

```lua
BPI_SetStopTime(StopTime: boolean)
```

### BPI_Ryuketsu_C

Answered by `BP_RyuketsuBase`.

`/Game/Blueprints/Map/Gimic/Common/Interface/BPI_Ryuketsu.BPI_Ryuketsu_C`, a kind of `Interface`.

```lua
BPI_GetRyuketsuIndex() -> RyuketsuIndex: integer
BPI_CallRyuketsu()
```

### BPI_MovePiece_C

A piece that flies away, to run after. Answered by `BP_MovePiece`.

`/Game/Blueprints/Map/Gimic/Common/MovePiece/BPI_MovePiece.BPI_MovePiece_C`, a kind of `Interface`.

```lua
BPI_InitMovePiece(PieceData: PieceData, IsBtlResult: boolean, IsForceGet: boolean, InfoOnly: boolean, PrevNum: integer)
BPI_GetMovePieceCollision() -> Collision: BoxComponent
BPI_MissedTakara(SaveID: integer, TakaraActor: Actor, AfterFlag: integer, HaveLimitOver: boolean)
BPI_ShowAgainMovePiece()
BPI_HideMovePiece()
BPI_CallWhenRoomRotateStart()
BPI_CallWhenRoomRotateEnd()
```

### BP_MovePiece_C

A piece that flies away, to run after.

`/Game/Blueprints/Map/Gimic/Common/MovePiece/BP_MovePiece.BP_MovePiece_C`, a kind of `Actor`.

```lua
Evt_End()
ForceStop()
EvtDis_StartCollect_イベント_0()
Evt_CallPause()
Evt_CallUnPause()
AddImpulse(Impulse: Vector)
SetPieceData(PieceData: PieceData)
SetResultPiece(IsResult: boolean)
```

### BP_CoasterCamera_C

The camera on the ride.

`/Game/Blueprints/Map/Gimic/Common/Sub/BP_CoasterCamera.BP_CoasterCamera_C`, a kind of `Actor`.

```lua
Update(DeltaSec: number)
Setting(FOV: number, RInterpSpeed: number, IgnoreCameraCollision: boolean)
RInterp(CurrentRot: Rotator, TargetRor: Rotator, DeltaSec: number, InterpSpeed: number) -> Result: Rotator
CalcCameraUpVec() -> UpVec: Vector
SettingSpline(SplineComp: SplineComponent, SplineMover: BPC_CharaSplineMover_C)
UpdateCamera(DeltaSec: number)
```

### BP_FindItemObject_C

An item to pick up, and how it looks.

`/Game/Blueprints/Map/Gimic/Common/Sub/BP_FindItemObject.BP_FindItemObject_C`, a kind of `Actor`.

```lua
Action()
DecalFadeOut()
SetMainParticleVisible(Visible: boolean)
```

### BP_RelicAppearanceBase_C

A place with a relic, what the player gets from it, and its look.

`/Game/Blueprints/Map/Gimic/Common/Sub/BP_RelicAppearanceBase.BP_RelicAppearanceBase_C`, a kind of `Actor`.

```lua
Finished(PSystem: ParticleSystemComponent)
HideParticle(Immediate: boolean)
ShowParticle(Immediate: boolean)
```

### MEC_MapRelic_C

A place with a relic, what the player gets from it, and its look.

`/Game/Blueprints/Map/Gimic/Common/Task/MEC_MapRelic.MEC_MapRelic_C`, a kind of `MEC_BaseTask_C`.

```lua
AfterGetPiece()
LotItem()
CheckHaveLimit(ItemID: integer, Add: integer) -> CanHave: boolean
CureHpMp() -> NkmIndexList: list of integer, HPCureList: list of integer, MPCureList: list of integer
CureMagatsuhi() -> PrevMagatsuhi: integer, AddMagatsuhi: integer
EffectCureHpMp(NkmIndexList: list of integer, HPCureList: list of integer, MPCureList: list of integer) -> NkmIndexList: list of integer, HPCureList: list of integer, MPCureList: list of integer
EffectCureMagatsuhi(PrevMagatsuhi: integer, AddMagatsuhi: integer)
```

### MEC_Ryuketsu_C

A Leyline Fount, and what happens as the player uses it.

`/Game/Blueprints/Map/Gimic/Common/Task/MEC_Ryuketsu.MEC_Ryuketsu_C`, a kind of `MEC_BaseTask_C`.

```lua
StartTutorialAnnounce(OnFlag: name, TitleLabel: name, MsgLabel: name)
StartDialogAnnounce(OnFlag: name, MessageLabel: name, ValueParam: integer)
StartDLCItemProc()
Evt_Exit()
EvtDis_EnterGarden_()
Evt_Warp(RyuketsuID: integer)
EndAogamiTalk()
FinishFadeIn()
Ryuketsu_Or_DLCAnnounce()
WarpEffectEnd(DestroyedActor: Actor)
RyuketsuStart()
GetRyuketsuName() -> Text: text
AutoOpenAndClose()
CheckSecondDialog() -> OpenDialog: boolean
CheckOpenCount(Count: integer) -> Open: boolean
CheckDLCAnnounce() -> DLCType: integer, OnFlag: name
CheckThirdFlag()
AddGardenPoint()
ResetMouseCursor()
GetGotDLCItemFlag() -> GotFlag: name
ConditionalAddGardenPoint(RyuketsuID: integer, AutoCloseFlag: integer)
CheckNewSystemAnnounce() -> Enable: boolean, OnFlag: name, DialogLabel: name, ValuParam: integer
```

### BP_AogamiDebris_C

An Aogami Husk, which gives an Essence.

`/Game/Blueprints/Map/Gimic/Daath/BP_AogamiDebris.BP_AogamiDebris_C`, a kind of `MapEventHit_Type_AAction_C`.

```lua
SetEffectVisible(Visible: boolean, Anim: boolean)
SetMeshVisibility(Visible: boolean)
AfterGetPiece()
UpdateActive()
EvtDis_Hide_()
EvtDis_Show_()
DebugTextView(View: boolean)
GetSkeletalMesh_Soft() -> Mesh: SkeletalMesh
GetAnimation_Soft() -> Anim: AnimSequence
SettingScale()
GetDefaultScale() -> Scale: number
```

### BP_NaviDevilBlock_C

A place the navigator does not enter.

`/Game/Blueprints/Map/Gimic/Daath/BP_NaviDevilBlock.BP_NaviDevilBlock_C`, a kind of `Actor`.

```lua
CheckHitIN(Location: Vector, OffsetSize: Vector) -> In: boolean
```

### BP_NaviDevilGimmick_IgnorePause_C

A hidden thing only the navigator finds.

`/Game/Blueprints/Map/Gimic/Daath/BP_NaviDevilGimmick_IgnorePause.BP_NaviDevilGimmick_IgnorePause_C`, a kind of `MapEventHit_Type_INOUT_C`.

```lua
EndOverlap_FollowHit()
BeginOverlap_FollowHit()
Evt_WarpBasePos(Target: Actor, This: BPC_CharaFollower_C)
EvtDis_EndEvent_()
EvtDis_LeaveTarget_(Target: Actor, This: BPC_CharaFollower_C)
EvtDis_GoalGimmick_(Target: Actor, This: BPC_CharaFollower_C)
EvtDis_EndOverlap_()
EvtDis_BeginOverlap_()
CalcExistNum()
CalcSave()
DebugText()
CheckIgnoreBox() -> Lock: boolean
ShowIcon()
HideIcon()
GetNaviParam() -> Param: NaviDevilParam_st
CallOuterTutorial()
CallInnerTutorial()
CallInnerMovedTutorial()
LineTrace(Start: Vector, End: Vector, DrawDebugType: EDrawDebugTrace) -> OutHit: HitResult, Hit: boolean
GetAroundLocation(BaseLocation: Vector, BaseDir: Vector, Distance: number, LocationNum: integer) -> LocationList: list of Vector
CalcSmallSpace()
GetNaviMovePoint() -> Actor: Actor
```

### BP_NaviDevilGimmick_Option_C

A hidden thing only the navigator finds.

`/Game/Blueprints/Map/Gimic/Daath/BP_NaviDevilGimmick_Option.BP_NaviDevilGimmick_Option_C`, a kind of `Actor`.

```lua
CheckOverlap() -> Overlap: boolean
```

### BP_NaviDevilGimmick_Tutorial_C

The first of them, which explains it.

`/Game/Blueprints/Map/Gimic/Daath/BP_NaviDevilGimmick_Tutorial.BP_NaviDevilGimmick_Tutorial_C`, a kind of `BP_NaviDevilGimmick_IgnorePause_C`.

```lua
ForceMovedInnerTutorial()
```

### BP_NaviGimmickLot_C

Draws what such a place holds.

`/Game/Blueprints/Map/Gimic/Daath/BP_NaviGimmickLot.BP_NaviGimmickLot_C`, a kind of `Actor`.

```lua
CheckHitIN(Location: Vector, OffsetSize: Vector) -> In: boolean
CalcInfo()
CalcCanLotCategoryList() -> CategoryList: list of integer
```

### BP_Butto_C

A fire that a quest lights, one on each of the five maps of Da'at.

`/Game/Blueprints/Map/Gimic/Daath/Butto/BP_Butto.BP_Butto_C`, a kind of `Actor`.

```lua
HideFire(Anim: boolean)
ShowFire(Anim: boolean)
StartAnimation(View: boolean, Time: number)
SetAlwaysView()
SetDefault()
IsAlwaysView() -> IsAlwaysView: boolean
```

### BPI_AogamiDebris_C

Answered by `BP_AogamiDebris`.

`/Game/Blueprints/Map/Gimic/Daath/Interface/BPI_AogamiDebris.BPI_AogamiDebris_C`, a kind of `Interface`.

```lua
BPI_AogamiDebrisCameraInside(CameraPos: Vector)
```

### BPI_Magatsuka_C

Answered by `MapDaathEnemyBase`.

`/Game/Blueprints/Map/Gimic/Daath/Interface/BPI_Magatsuka.BPI_Magatsuka_C`, a kind of `Interface`.

```lua
BPI_GetComeRangeInfo() -> View: boolean, LocalLocation: Vector, LocalRotation: Rotator, Size: Vector
BPI_ReleaseMagatsukaGaze()
BPI_RecalcMagatsukaGaze()
BPI_ShowMagatsuka(Show: boolean)
BPI_ShowIconRange(Show: boolean) -> NewParam: boolean
```

### BP_IshtarObject_C

Ishtar's figure in one scene of map 63.

`/Game/Blueprints/Map/Gimic/Daath/Ishtar/BP_IshtarObject.BP_IshtarObject_C`, a kind of `Actor`.

```lua
MoveIshtar(Move: boolean, Immediately: boolean)
```

### BPI_MagatsukaFoundEffect_C

Answered by `BP_MagatsukaFoundEffect`.

`/Game/Blueprints/Map/Gimic/Daath/Magatsuka/BPI_MagatsukaFoundEffect.BPI_MagatsukaFoundEffect_C`, a kind of `Interface`.

```lua
BPI_PauseFoundEffect()
BPI_RestartFoundEffect()
```

### BP_MagatsukaFoundEffect_C

The effect as an Abscess is found.

`/Game/Blueprints/Map/Gimic/Daath/Magatsuka/BP_MagatsukaFoundEffect.BP_MagatsukaFoundEffect_C`, a kind of `Actor`.

```lua
End()
Start()
OnSystemFinished_(PSystem: ParticleSystemComponent)
```

### MapDaathEnemyBase_C

An Abscess on the map, which begins its battle, and its motion.

`/Game/Blueprints/Map/Gimic/Daath/MapDaathEnemyBase.MapDaathEnemyBase_C`, a kind of `MapEventHit_Type_INOUT_C`.

```lua
OnComponentBeginOverlap(OverlappedComponent: PrimitiveComponent, OtherActor: Actor, OtherComp: PrimitiveComponent, OtherBodyIndex: integer, bFromSweep: boolean, SweepResult: HitResult)
InitIconChecker()
EvtDis_ChangeMagatsukaUndiscovery_()
HideDiscoveryEffect()
ShowDiscoveryEffect()
EvtDis_SpawnDevil_(Devil: CustomPawn)
StartEncount(HitMapAttack: boolean)
DiscoveryEye(First: boolean)
Evt_EndBattle(BtlEndType: E_BTL_END, ChainEncountNum: integer)
OnDestroyed_(DestroyedActor: Actor)
NotDiscovery()
Discovery()
Evt_CheckBattleEscape(Escape: boolean)
Reset()
Dummy(OverrunSec: number)
CallEndCamera(OverrunSec: number)
ProcGodParamGetEvent()
KillMagatsuka(FirstChange: boolean)
CheckMagatsukaBroken() -> Broken: boolean
SetLookAtEnable(Enable: boolean)
DeadMotion()
GetEyeAngle() -> Angle: number
GetPlayerDistance() -> Distance: number
InitParamTable()
ViewRouteNode()
HideRouteNode()
CheckWall() -> Wall: boolean
GetPlayerTrigger() -> Actor: Actor
ProcDistanceView()
GetEncountArea() -> EncountArea: BP_EncountArea_Magatsuka_C
GetNoCollisionTime() -> Time: number
LotDeadCamera() -> CameraAnimationAsset
MinimapOpenMaskEffect()
AddGardenPoint()
GetIconSaveUniqueID() -> UniqueID: integer
```

### MapDaathEnemyBase_AnimBP_C

An Abscess on the map, which begins its battle, and its motion.

`/Game/Blueprints/Map/Gimic/Daath/MapDaathEnemyBase_AnimBP.MapDaathEnemyBase_AnimBP_C`, a kind of `AnimInstance`.

```lua
ConvertR(In: Rotator) -> Out: Rotator
```

### BPI_NaviDevilGimmick_C

Answered by `BP_NaviDevilGimmick_IgnorePause`.

`/Game/Blueprints/Map/Gimic/Daath/NaviDevil/BPI_NaviDevilGimmick.BPI_NaviDevilGimmick_C`, a kind of `Interface`.

```lua
BPI_GetNaviGimmickCategory() -> Category: integer
BPI_GetNaviGimmickExistNum() -> Num: integer
BPI_GetNaviGimmickSaveID() -> SaveID: integer
BPI_SetNaviGimmickActive(Active: boolean)
BPI_SetNaviGimmickDebugView(View: boolean)
BPI_CanExistNaviGimmick() -> CanExist: boolean
BPI_IsCheckObstacle_WhenGotoGimmick() -> CheckObstacle_WhenGotoGimmick: boolean
BPI_IsCheckGotoGimmickMoving() -> CheckGotoGimmickMoving: boolean
```

### BP_EventNaviDevil_C

Going there with the navigator, and what is found.

`/Game/Blueprints/Map/Gimic/Daath/NaviDevil/BP_EventNaviDevil.BP_EventNaviDevil_C`, a kind of `BP_EventMissionBase_C`.

```lua
SetPixieUpdateIK(Update: boolean)
EndNaviTick()
StartNaviTick()
EvtDis_EndFadeOut_FoundGimmick_()
Event_EndStep()
EvtDis_EndFoundGimmick_()
OnDestroyed_イベント_0(DestroyedActor: Actor)
OnDestroyed_(DestroyedActor: Actor)
Evt_EndBattle(BtlEndType: E_BTL_END, ChainEncountNum: integer)
LotItem() -> IsItem: boolean, IsMakka: boolean, ItemID: integer, Num: integer, OnFlag: integer
ItemInfo(HaveOver: boolean)
MakkaInfo()
GetEncountID() -> EncountID: integer, PackData: PackEncount
GodInfo()
OnlySaveLog()
Lot_ItemOrEncount() -> ItemGet: boolean
SaveUniqueGimmick()
CalcChainEncountInfo() -> Info: ChainEncountInfo
DebugLog(Str: string)
GetMsgAsset(NaviType: E_NAVI_DEVIL) -> MsgAsset: ScriptMessageAsset
GetGazeTargetSocket() -> Socket: name
CalcMitama(PackData: PackEncount) -> MitamaType: E_MITAMA_ENCOUNT, OutPackData: PackEncount
CalcMagatsuhi(PackData: PackEncount, EnemyIDｓ: list of integer) -> EnemyIDｓ: list of integer, Magatsuhi: boolean
```

### BP_NaviDevilCollision_C

Keeps the player from walking through the navigator.

`/Game/Blueprints/Map/Gimic/Daath/NaviDevil/BP_NaviDevilCollision.BP_NaviDevilCollision_C`, a kind of `Actor`.

```lua
OnEndPlay_(Actor: Actor, EndPlayReason: EEndPlayReason)
```

### BP_NaviDevilCtrl_C

The demon navigator: which demon it is, and which of the hidden things exist.

`/Game/Blueprints/Map/Gimic/Daath/NaviDevil/BP_NaviDevilCtrl.BP_NaviDevilCtrl_C`, a kind of `BP_NaviDevilCtrlBase_C`.

```lua
ClearNaviDevil_Once()
CalcNaviGimmickExist_Random(Gimmicks: list of Actor) -> Gimmicks: list of Actor
CalcNaviGimmickExist_ForSaveData()
CalcNaviGimmickExist_Core(NaviDevilGimmickInfo: NaviDevilGimmickActors, Index: integer)
InitNaviGimmickInfo()
DestroyNPCCollision()
CheckDebugLot() -> CanLot: boolean
GetDevilID_FromEnum(naviDevil: E_NAVI_DEVIL) -> DevilID: integer
GetFollowerComp_Soft(NaviDevil: E_NAVI_DEVIL) -> Comp: class of BPC_CharaFollower_C
```

### BP_NaviDevilCtrlBase_C

The demon navigator: which demon it is, and which of the hidden things exist.

`/Game/Blueprints/Map/Gimic/Daath/NaviDevil/BP_NaviDevilCtrlBase.BP_NaviDevilCtrlBase_C`, a kind of `Actor`.

```lua
ChangeNaviDevil_FromEnum(NaviDevil: E_NAVI_DEVIL, CalcOnGround: boolean)
ClearNaviDevil()
ChangeNaviDevil_FromPawn(Pawn: Pawn, NaviDevil: E_NAVI_DEVIL)
CalcNaviGimmickExist_FromCategory(CategoryList: list of integer) -> CategoryList: list of integer, NewParam: boolean
GetGimmickInfoList() -> List: list of NaviDevilGimmickActors
CalcNaviGimmickExist_Other()
RespawnNaviDevil_AfterEvent()
DestroyNaviDevil_BeforeEvent()
```
