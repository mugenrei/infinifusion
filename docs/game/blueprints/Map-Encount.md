# Blueprints: Map / Encount

Where demons walk on the map, how they behave, and how a battle begins. The rules are in [demons on the map](../rules/map-demons.md).

How to call or watch them is under [the game's classes](../classes.md).

### BPI_EncountActor_New_C

Answered by `EncountActor_New`.

`/Game/Blueprints/Map/Encount/BPI_EncountActor_New.BPI_EncountActor_New_C`, a kind of `Interface`.

```lua
BI_SetEncountID(EncountID: integer) -> NoUse: boolean
BI_LoadEventSubLevel() -> NoUse: boolean
BI_CheckType() -> Type: E_BTL_ENCOUNT_SPAWN
BI_NoLoadMakeEnemy() -> NoUse: boolean
BI_CallEncountCamera() -> NoUse: boolean
BI_SetBossRoomBattle(IsBossRoom: boolean) -> NoUse: boolean
BI_UnloadPreviousEventSubLevel() -> NoUse: boolean
```

### EncountActor_New_C

Leads from the map into a battle: the field, the figures, the camera, the music, and the way back.

`/Game/Blueprints/Map/Encount/EncountActor_New.EncountActor_New_C`, a kind of `Actor`.

```lua
Evt_StartHalfLessEncountSequence()
Evt_Destroy()
Evt_FieldFailed()
Evt_StartDefaultEncountSequence()
Evt_PlayerSideEndSetUp(PlayerUnitArray: list of CharaBase_C) -> PlayerUnitArray: list of CharaBase_C
Evt_EnemySideEndSetUp(EnemyUnitArray: list of CharaBase_C, EnemyPos: list of Transform) -> EnemyUnitArray: list of CharaBase_C, EnemyPos: list of Transform
UnLoadBattleSubLevel()
Evt_LoadBattleSubLevel()
Evt_BattleStart()
ExistSublevelUnload()
Evt_StartManual()
Evt_StartMap()
Evt_StartEvent()
Evt_ReturnMap()
CheckType() -> retValue: E_BTL_ENCOUNT_SPAWN
SpawnBattleCameraSeamless(Enemys: list of CharaBase_C, EnemyPos: list of Transform, MPA_MapDark: MaterialParameterApplier) -> Enemys: list of CharaBase_C, EnemyPos: list of Transform
StartBattlePrevCamera(Enemys: list of CharaBase_C, EnemyPos: list of Transform) -> Enemys: list of CharaBase_C, EnemyPos: list of Transform
SetBattleBGM()
Step1Func()
HoldMapCameraParam()
Step4Func()
StepFunc()
Step2Func()
Step3Func()
NoLoadMakeEnemy()
EventSeparete(Name: name, Name2: name) -> true: boolean
NextEventSelect(1_ONflag: name, 1_OFFFlag: name, 2_ONFlag: name, 2_OFFFlag: name, 1_Map: integer, 1_Area: integer, 1_Point: integer, 2_Map: integer, 2_Area: integer, 2_Point: integer) -> NextMap: integer, NextArea: integer, NextPoint: integer
LoadEventSubLevel()
FIndBattleMapDarkSetting(MapDarkID: integer) -> MapDarkSetting: BattleMapDark_T
GetOriginTrans() -> Trans: Transform
BattleFieldBeforeBattle(BattleFieldPoint: integer) -> IsBattleFieldLevel: boolean
BattleFieldAfterBattle()
EnableChangeMotion()
GetBattleFinishedState() -> BattleFinishedState: E_BTL_FINISHED_STATE, BattleContinueSaveSlot: integer
DestroyActors()
PlayerPause(Pause: boolean)
SwapBattleAreaParticle(Particle: ParticleSystem)
ChainEncountLog()
Is Time Attack Battle() -> IsTimeAttack: boolean
IsInAgratField() -> inside: boolean
IsBattleAreaHideUnload() -> IsUnload: boolean
IsEnv(levelName: string) -> IsEnv: boolean
GetBattleHideLevel() -> BattleHideLevel: list of PrimaryAssetId
RecordNaviPawnClass()
```

### BP_EncountAreaDaath_Spline_C

The same, with a border drawn as a curve.

`/Game/Blueprints/Map/Encount/EncountArea/BP_EncountAreaDaath_Spline.BP_EncountAreaDaath_Spline_C`, a kind of `BP_EncountArea_Dungeon_C`.

```lua
CalcBoxPosSize()
```

### BP_EncountAreaDungeon_Spline_C

The same, with a border drawn as a curve.

`/Game/Blueprints/Map/Encount/EncountArea/BP_EncountAreaDungeon_Spline.BP_EncountAreaDungeon_Spline_C`, a kind of `BP_EncountArea_Dungeon_C`.

```lua
CalcBoxPosSize()
```

### BP_EncountArea_GiveUp_C

Where demons give up following the player.

`/Game/Blueprints/Map/Encount/EncountArea/BP_EncountArea_GiveUp.BP_EncountArea_GiveUp_C`, a kind of `MapEventHit_Type_SHit_C`.

```lua
Giveup(Pawn: Actor) -> Success: boolean
```

### BP_EncountArea_OptionHit_C

A further shape that belongs to such an area.

`/Game/Blueprints/Map/Encount/EncountArea/BP_EncountArea_OptionHit.BP_EncountArea_OptionHit_C`, a kind of `MapEventHit_Type_SHit_C`.

```lua
OnCapsuleComponentEndOverlap(OverlappedComponent: PrimitiveComponent, OtherActor: Actor, OtherComp: PrimitiveComponent, OtherBodyIndex: integer)
OnCapsuleComponentBeginOverlap(OverlappedComponent: PrimitiveComponent, OtherActor: Actor, OtherComp: PrimitiveComponent, OtherBodyIndex: integer, bFromSweep: boolean, SweepResult: HitResult)
OnSphereComponentEndOverlap(OverlappedComponent: PrimitiveComponent, OtherActor: Actor, OtherComp: PrimitiveComponent, OtherBodyIndex: integer)
OnSphereComponentBeginOverlap(OverlappedComponent: PrimitiveComponent, OtherActor: Actor, OtherComp: PrimitiveComponent, OtherBodyIndex: integer, bFromSweep: boolean, SweepResult: HitResult)
CalcCapsuleOverlap() -> Overlap: boolean
```

### BP_EncountArea_OptionSpline_C

A further shape that belongs to such an area.

`/Game/Blueprints/Map/Encount/EncountArea/BP_EncountArea_OptionSpline.BP_EncountArea_OptionSpline_C`, a kind of `Actor`.

```lua
GetSpline() -> Spline: SplineComponent
```

### BP_EncountGimmick_RoomGuardian_C

A demon that guards a room.

`/Game/Blueprints/Map/Encount/EncountArea/BP_EncountGimmick_RoomGuardian.BP_EncountGimmick_RoomGuardian_C`, a kind of `MapEventHit_Type_INOUT_C`.

```lua
ProcGiveupHit()
GiveupFromStopTime()
EvtDis_ImmediateryBeforeRespawn_(BlankIndex: integer)
Reset()
ProcReturnHit()
ProcSummon()
ProcSpawnHit()
ViewRouteNode()
HideRouteNode()
CalcNextWaitPoint() -> Point: EncountRoomGuardian_SpawnPoint
ChangeMainAreaData()
ChangeSummonAreaData()
GetMainSymbolComponent() -> Valid: boolean, Comp: MapSymbolBaseCompornent_C
CheckDiscoveryArea() -> AreaIN: boolean
CheckGiveupArea() -> AreaIN: boolean
Init()
CheckSpawnArea() -> AreaIN: boolean
CheckDiscovery() -> Discovery: boolean
```

### BP_EncountGimmick_SpawnNearby_C

Demons that appear close to the player, on map 64.

`/Game/Blueprints/Map/Encount/EncountArea/BP_EncountGimmick_SpawnNearby.BP_EncountGimmick_SpawnNearby_C`, a kind of `Actor`.

```lua
OnEvtDis_EndBattle(BtlEndType: E_BTL_END, ChainEncountNum: integer)
SpawnEncountArea()
CheckFlag() -> Enable: boolean
OnSpawnDevil(DevilPawn: CustomPawn)
OnDestroyDevil(Actor: Actor)
MultiLineTrace(Location: Vector, HalfHeightList: list of number, ProfileName: name) -> HalfHeightList: list of number, Results: list of HitResult
CheckSpawnHitList() -> Spawn: boolean
```

### BP_MapSymbolBlock_C

A wall for demons, away during a battle.

`/Game/Blueprints/Map/Encount/EncountArea/BP_MapSymbolBlock.BP_MapSymbolBlock_C`, a kind of `MapActorCore_C`.

```lua
OnEndBattle(BtlEndType: E_BTL_END, ChainEncountNum: integer)
OnStartBattle()
```

### BP_MapSymbol_MatchSplineMove_C

The path demons walk along.

`/Game/Blueprints/Map/Encount/EncountArea/BP_MapSymbol_MatchSplineMove.BP_MapSymbol_MatchSplineMove_C`, a kind of `Actor`.

```lua
CallStartBattle_Core()
CalcAreaIN()
WaitOnceReturn() -> OneReturn: boolean, EncountAreaIndex: integer, SymbolIndex: integer
WaitAllReturn() -> AllReturn: boolean
AllReturn()
AllRespawn()
InitSplinePosRecord()
UpdateSplinePosRecord()
ConvertIndex_FromEncountAreaIndex(EncountAreaIndex: integer, SymbolIndex: integer) -> Index: integer
CalcRespawnAddSplinePos(EncountAreaIndex: integer, SymbolIndex: integer)
AddSplineDistance(Distance1: number, Distance2: number, SplineComp: SplineComponent) -> OutDistance: number
GetSplineLocation(Spline: SplineComponent, Distance: number) -> Location: Vector, Reverse: boolean
```

### BP_SplineSymbolComeRange_C

How far demons may leave that path.

`/Game/Blueprints/Map/Encount/EncountArea/BP_SplineSymbolComeRange.BP_SplineSymbolComeRange_C`, a kind of `Actor`.

```lua
CheckAreaIN(Pos: Vector, AddHitSize: number) -> AreaIN: boolean
GetMinMaxLocation() -> MinX: number, MaxX: number, MinY: number, MaxY: number
CopySplineData(SrcSpline: SplineComponent, DstSpline: SplineComponent, PosZ_Fix: boolean, PosZ: number)
CreatePlaneSpline()
DestroyPlaneSpline()
LineView(Trace: boolean)
```

### BP_SymbolRoute_C

The path demons walk along.

`/Game/Blueprints/Map/Encount/EncountArea/BP_SymbolRoute.BP_SymbolRoute_C`, a kind of `Actor`.

```lua
CheckWithinRange(OtherNodePos: Vector) -> WithinRange: boolean
```

### BP_EncountAreaBase_C

An area where demons walk: which, how many, when they come back.

`/Game/Blueprints/Map/Encount/EncountArea/Base/BP_EncountAreaBase.BP_EncountAreaBase_C`, a kind of `MapEventHit_Type_INOUT_C`.

```lua
CallEndBattle(BattleEnd: E_BTL_END, ChainEncountNum: integer)
KillSymbol_ForBattle(SymbolIndex: integer)
Init_RoomGuardian()
EvtDis_EncountReset_()
CallEndBattle_Core(BtlEndType: E_BTL_END, ChainEncountNum: integer)
EndMapInit_イベント_0()
CallStartBattle_Core()
CallStartBattle()
Evt_SilentMoon()
OnOtherDiscoveryHit_Out()
Manual_SymbolReturn()
Manual_SymbolSpawn()
_ReturnHit()
_SpawnHit()
Tick_SymbolReturn()
Tick_SymbolSpawn()
Giv_Out()
_View()
Giv()
Reb()
OnOtherDiscoveryHit()
BeginingSpawn()
EndOverlap_SpawnHit(OverlappedComponent: PrimitiveComponent, OtherActor: Actor, OtherComp: PrimitiveComponent, OtherBodyIndex: integer)
InitOverlap()
BeginOverlap_SpawnHit(OverlappedComponent: PrimitiveComponent, OtherActor: Actor, OtherComp: PrimitiveComponent, OtherBodyIndex: integer, bFromSweep: boolean, SweepResult: HitResult)
CalcWallCheck_WhenSpawn()
EvtDis_Dead_(Symbol: Actor, Save: boolean)
EvtDis_SpawnEnd_(This: BP_EncountAreaSpawner_C)
OnDestroyedSymbol(DestroyedActor: Actor)
OnSpawnDevil(Devil: CustomPawn, This: BP_EncountAreaSpawner_C)
ReqSpawnSymbol(BlankIndex: integer, Location: Vector)
ReSpawnAllSymbols_Core()
SpawnSymbolOne_Core(Index: integer, IsManualPos: boolean, ManualPos: Transform)
SpawnAllSymbols_Core()
GetRandomSpawnPos() -> Transform: Transform
GetRandomEncountId(ArrayIndex: integer, MitamaType: E_MITAMA_ENCOUNT) -> EncountId: integer
CalcSpawnPointList_Box(Box: Vector, LineTrace: boolean)
CalcSpawnPointList(LineTrace: boolean) -> SpawnPointList: list of Transform
EndSpawnSymbol(IsEffect: boolean, IsIgnoreCome: boolean, IgnorePawn: Pawn, ReqRespawn: boolean, IsEffect_WhenNotNormalAct: boolean)
ShowSymbolDebugMemo()
GetEncountPack(ArrayIndex: integer, MitamaType: E_MITAMA_ENCOUNT) -> Pack: PackEncount, PackId: integer
SetView(IsView: boolean) -> NewParam: boolean
GetRate(TotalRate: number, Num: integer) -> Rate: number
CalcSpawnPointList_Spline(Spline: SplineComponent, LineTrace: boolean)
GetMoverData(Pos: Vector, ReSpawn: boolean) -> MoverData: SymbolMoverData
GetRandomEncountId_FromIndex(Index: integer, ArrayIndex: integer) -> EncountId: integer
Reborn(exec: boolean, Save: boolean)
GetSpawnSplinePoint() -> SplinePoints: list of integer
CheckFly() -> IsFly: boolean
AddSpawner(Spawner: BP_EncountAreaSpawner_C)
GetSplineKey_FromPos(Pos: Vector) -> Key: integer
GetSpline() -> Spline: SplineComponent
ProcSpawnOrReturn()
GetDefaultParam() -> DefaultParam: EncountArea_Default, Success: boolean
CalcDefaultParam()
GetSpawnSymbolNum() -> Num: integer
GetBlankSpawnIndex() -> Index: integer
InitRouteNode()
GetRouteNodeIndex(X: integer, Y: integer) -> Index: integer
GetRouteNodeData(X: integer, Y: integer) -> Node: MapSymbolRouteNode
ViewRouteNode()
HideRouteNode()
DebugEncountArea(DevilID: integer)
GetSymbolID(EncountID: integer, ArrayIndex: integer, MitamaType: E_MITAMA_ENCOUNT) -> SymbolId: integer
CheckRouteNodeRange(Location: Vector) -> OK: boolean
InitComeRange()
CheckDevilBlock(Start: Vector, End: Vector) -> Free: boolean
CheckCanSpawnSymbol(Pos: Vector, DevilID: integer) -> Can: boolean, SpawnerRadius: number
GetDeadSaveID() -> DeadSaveID: integer
CalcMitama() -> MitamaType: E_MITAMA_ENCOUNT
DestroyNeedless()
GetDeadSymbolNum() -> Num: integer
CheckStartEndFlag(PackID: integer) -> OK: boolean
ShowDaathSpawnHit(Show: boolean)
FailLog(Reason: string)
CheckViewSymbolBox() -> IN: boolean
ChainDeadTeam(Effect: boolean)
DiscoveryAll()
GiveupAll()
ChangeReturnPoint(Index: integer, ReturnPos: Vector)
GetSymbolComponent(Pawn: Actor) -> Valid: boolean, Comp: MapSymbolBaseCompornent_C
CalcAreaIn()
CheckMitamaGroup(DevilId: integer) -> Mitama: boolean
GetSymbolParam(DevilID: integer) -> Param: MapSymbolParam
ExtractInt_FromStr(Str: string) -> Int: integer
RecordActPattern(Pawn: Actor, Index: integer)
ActorsToLocations(Actors: list of Actor) -> Actors: list of Actor, Locations: list of Vector
InitCompData()
TraceSpawnPoint(SpawnPoint: Vector) -> OutSpawnPoint: Transform, Success: boolean
GetReqSpawnSymbolNum() -> Num: integer
SpawnAreaIN(IsSpawnEffectOFF: boolean, IgnorePauseSpawn: boolean, IsSummon: boolean, OtherHit: boolean)
SpawnAreaOut(IsReturnEffectOFF: boolean)
ClearChainEncount()
CalcTimeAttackMissionSaveID()
CalcEncountID(ManualSeed: boolean, Seed: integer, CheckMitama: boolean, OnceCalc: boolean)
CheckSpawnable_ForTimeAttack() -> Spawnable: boolean
CalcEncount_ForTimeAttack()
CalcMitamaAll()
CalcMagatsuhiDevil()
SaveSplineCompInfo()
UpdateSplineCompInfo()
UpdateGeneratorActive(DeltaSec: number)
GeneratorAreaIn()
GeneratorAreaOut()
CheckGeneratorAreaIn() -> AreaIn: boolean
CalcSpawnPoint_Generator(LineTrace: boolean)
CanSpawn_WhenGeneratorActive() -> CanSpawn: boolean
CheckSplineReverse() -> Reverse: boolean
GetOptionSplines() -> OptionSplines: list of BP_EncountArea_OptionSpline_C
ChangeOptionSpline(Index: integer)
GetBaseSpline() -> Spline: SplineComponent
CalcBoxPosSize_ForSpline()
GetOptionSplineIndex() -> Index: integer
CheckAreaIN() -> AreaIN: boolean
SetAreaIN_ForMatchSpline(AreaIN_ForMatchSpline: boolean)
SetSplineReverse(Reverse: boolean)
CheckCoasterRiding() -> CoasterRiding: boolean
SpawnDebugCylinder(Radius: number, HalfHeight: number, SideNum: integer, Offset: Vector, Color: LinearColor, MeshView: boolean)
GetComeRangeSize() -> ComeSize: Vector
DestroyDebugCylinder()
CheckNowDiscovery() -> Exist: boolean
SetSpawnSymbolEntry(Index: integer, Entry: boolean)
SetDeadSymbol(Index: integer, Dead: boolean)
SetStopSpawnSymbol(Index: integer, StopSpawn: boolean)
CalcBlankSpawnIndex()
SphereTrace(Start: Vector, End: Vector, Radius: number) -> boolean
CalcNotSpawn_WhenLevelDiffEscape(SymbolID: integer) -> Spawn: boolean
CheckLevelDiff(SymbolID: integer) -> LevelDiff: boolean
CheckFloatingIK_OFF(SpawnListIndex: integer) -> FloatingIK_OFF: boolean
CheckImmediateUpdateFloatingIK_WhenCameraIn(SpawnListIndex: integer) -> ImmediateUpdateFloatingIK: boolean
ModifySymbolID(EncountID: integer, BlankIndex: integer)
```

### BP_EncountArea_Magatsuka_C

The demons of an Abscess.

`/Game/Blueprints/Map/Encount/EncountArea/Base/BP_EncountArea_Magatsuka.BP_EncountArea_Magatsuka_C`, a kind of `BP_EncountArea_Dungeon_C`.

```lua
AllReborn()
MagatsukaSpawnOneSymbol()
AllDead()
InitMagatsukaArea(EncountPackIndex: list of MagatsukaSymbolPoint, NoEncount: boolean, RouteNodeSpace: number, RouteNode_LimitHeight: number, RouteNode_LimitSlope: number, MagatsukaCenter: boolean, DevilLocationList: list of Vector2D, SafeZoneID: integer, ManualSafeZone: boolean, AttackAlongWall: boolean, SecondActPatterns: list of SymbolActPattern) -> SecondActPatterns: list of SymbolActPattern
MagatsukaDiscovery(Discovery: boolean)
InitMagatsukaParamTable()
CalcSpawnPointList_Magatsuka(SpawnNum: integer) -> SpawnPoint: list of Transform
GetUnfixSpawnNum() -> Num: integer
```

### BP_EncountAreaSpawner_C

Finds the ground for a demon and puts it there.

`/Game/Blueprints/Map/Encount/EncountArea/Calc/BP_EncountAreaSpawner.BP_EncountAreaSpawner_C`, a kind of `MapActorCore_C`.

```lua
Debug_TraceAndSpawnSymbol(DevilID: integer, BlankIndex: integer)
DeleteSpawn()
SpawnSymbol()
TraceAndSpawnSymbol(Delay: number, IsEffect: boolean, AngleManual: boolean, Angle: number, IgnorePause: boolean, Index: integer, NotCalcAngle: boolean, SpawnMotion: boolean)
_EvtDis_EndInit(Success: boolean)
GetSuccsess() -> Sucsess: boolean
FirstReturn()
PrintSpawn()
FailLog(Reason: string)
AddExComponent()
```

### BPI_EncountArea_C

Answered by `BP_EncountAreaBase`.

`/Game/Blueprints/Map/Encount/EncountArea/Interface/BPI_EncountArea.BPI_EncountArea_C`, a kind of `Interface`.

```lua
BPI_GetEncountAreaBox() -> BoxPos: Transform, BoxSize: Vector, AddPoints: list of Vector
BPI_SpawnSymbol(Index: integer, IsManualPos: boolean, ManualPos: Transform) -> NewParam: boolean
BPI_DestroySymbol(Pawn: Pawn) -> NewParam: boolean
BPI_InComeArea(Pos: Vector, AddHitSize: number) -> In: boolean
BPI_CheckEncountAreaOverlap() -> Overlap: boolean
BPI_GetSymbolSpline() -> Spline: SplineComponent
BPI_ResetSymbolSpawn() -> NewParam: boolean
BPI_GetSymbolList(IgnorePawn: Pawn) -> PawnList: list of Pawn
BPI_Discovery_FromOutside(OutsideID: integer) -> NewParam: boolean
BPI_SpawnSymbol_FromOutside(OutsideID: integer) -> NewParam: boolean
BPI_ReturnSymbol_FromOutside(OutsideID: integer) -> NewParam: boolean
BPI_RebornSymbol_FromOutside(OutsideID: integer) -> NewParam: boolean
BPI_EncountBattleStart(SymbolPawn: Pawn)
BPI_SpawnSymbols() -> Success: boolean
BPI_GiveUpSymbol_FromOutside(OutsideID: integer) -> NewParam: boolean
BPI_SummonSymbol() -> Success: boolean
BPI_GetSafeZoneID() -> ManualSafeZoneID: boolean, SafeZoneID: integer
BPI_GetEncountArea_RouteNodeList() -> NodeList: list of MapSymbolRouteNode
BPI_GetEncountArea_RouteNodeSpace() -> Space: number
BPI_GetEncountComeAreaInfo() -> Transform: Transform, HitSize: Vector
BPI_EncountArea_DestroySymbolAll(Respawn: boolean)
BPI_EncountArea_ReSpawnSymbolAll()
BPI_CheckMagatsukaEncountArea() -> Magatsuka: boolean
BPI_GetDeadSaveID() -> DeadSaveID: integer
BPI_ActSymbolWhenPause_FromOutside(OutsideID: integer) -> NewParam: boolean
BPI_CheckViewSymbol() -> View: boolean
BPI_Summon_ForRoomGuardian()
BPI_CheckAreaIN() -> AreaIN: boolean
BPI_InHitArea(Pos: Vector, AddHitSize: number) -> IN: boolean
BPI_NotOutHit() -> NotOut: boolean
BPI_ReturnSymbols(Effect: boolean) -> NewParam: boolean
BPI_GetSymbolInfo(Index: integer) -> SymbolInfo: SpawnSymbolInfo
BPI_CheckLastBattleArea() -> Last: boolean
BPI_ChangeReturnPoint(Index: integer, ReturnPoint: Vector) -> NewParam: boolean
BPI_CheckGiveupHitList() -> Hit: boolean
BPI_RecalcFlag_ForMapSymbols()
BPI_SetSpawnSymbolEffect(EffectON: boolean) -> NewParam1: boolean
BPI_StopSymbolRespawn(Pawn: Pawn, Stop: boolean) -> NewParam1: boolean
BPI_SetChainEncountList(Components: list of ActorComponent) -> Components: list of ActorComponent, NewParam: boolean
BPI_TimeAttackEncountAreaStart(CheckMission: boolean, MissionID: integer) -> NewParam: boolean
BPI_TimeAttackEncountAreaEnd(Effect: boolean, CheckMission: boolean, MissionID: integer) -> NewParam: boolean
BPI_SetMagatsuhiDevilAll(Magatsuhi: boolean) -> NewParam: boolean
BPI_ChangeSplineLocationZ(SymbolLocation: Vector, SymbolHalfHeight: number) -> NewParam: boolean
BPI_UpdateOptionSpline() -> NewParam: boolean
BPI_CheckOtherDiscoveryHit() -> Overlap: boolean
BPI_CheckEncountAreaGenerator() -> Generator: boolean
BPI_StopSpawn_FromIndex(Index: integer) -> NewParam: boolean
```

### BP_GogmagogTrapEffect_C

Gogmagog on the map, who draws the player in.

`/Game/Blueprints/Map/Encount/EncountArea/Sub/BP_GogmagogTrapEffect.BP_GogmagogTrapEffect_C`, a kind of `Actor`.

```lua
EvtDis_SpawnDevilSuccess_(Devil: CustomPawn)
EvtDis_StartInhaleEffect_()
EvtDis_EndInhaleEffect_()
CreateDecalDMI()
```

### EncountStartCamera_C

The camera at that moment.

`/Game/Blueprints/Map/Encount/EncountStartCamera.EncountStartCamera_C`, a kind of `Actor`.

```lua
DeactivatePP(BlendTime: number)
KeepOnCamera()
SetViewTargetToDie(viewTarget: Actor, blendTime: number, BlendFunc: EViewTargetBlendFunction, BlendExp: number, bLockOutgoing: boolean)
IsAutoDestroy() -> m_AutoDestroy: boolean
SetBlendables(PPMaterial: MaterialInstanceDynamic)
```

### BP_EstomaCtrl_C

[Estoma](../estoma.md): its button, its cost and its end.

`/Game/Blueprints/Map/Encount/Estoma/BP_EstomaCtrl.BP_EstomaCtrl_C`, a kind of `Actor`.

```lua
EndEstoma()
CallEndButton()
RestartEstoma_FromOtherMap()
CallStartButton()
OpenAActionWindow()
CloseAActionWindow()
GetMagatsuhi_WhenUsed() -> Magatsuhi: integer
GetMagatsuhi_WhenChangeMoon() -> Magatsuhi: integer
LogMagatsuhi()
```

### BPI_LoadBossRushField_C

Answered by `BP_LoadBossRushField`.

`/Game/Blueprints/Map/Encount/LoadBossRushField/BPI_LoadBossRushField.BPI_LoadBossRushField_C`, a kind of `Interface`.

```lua
BPI_ReadyBossRushField(BattleFieldID: integer)
BPI_FinishBossRushFieldAll(UnloadBossRushLevel: boolean, ShowBattleHideLevel: boolean)
BPI_Completed_ReadyBossRushField() -> Completed: boolean
BPI_GetBattleFieldID() -> BattleFieldID: integer
BPI_Completed_FinishBossRushField() -> Completed: boolean
BPI_GetBossRushFieldPos() -> EncountPos: Transform, LevelPos: Transform
BPI_LoadSecondBossRushField(BattleFieldID: integer)
BPI_ChangeBossRushField_FirstOrSecond(SecondLevel: boolean)
BPI_CheckLoadedBossRushField(SecondLevel: boolean) -> Loaded: boolean
BPI_CheckVisibleBossRushField(SecondLevel: boolean) -> Visible: boolean
```

### BP_LoadBossRushField_C

Loads the place of the next battle when several follow each other.

`/Game/Blueprints/Map/Encount/LoadBossRushField/BP_LoadBossRushField.BP_LoadBossRushField_C`, a kind of `Actor`.

```lua
SetVisible_BattleHideLevel(Visible: boolean)
UnloadLevel()
LoadLevel(LevelVisible: boolean, SecondLevel: boolean)
CheckLevelLoaded(SecondLevel: boolean) -> Loaded: boolean
GetBattleFieldData(SecondLevel: boolean) -> LevelAssetIDs: list of PrimaryAssetId, LevelTransform: Transform, EncountTransform: Transform, BattleFieldTable: BattleFieldTableItem_ST
CheckLevelVisible(SecondLevel: boolean) -> Visible: boolean
ResetSecondLevelInfo()
```

### BPI_MapSymbol_C

Answered by `MapSymbolBaseCompornent`.

`/Game/Blueprints/Map/Encount/Mover/BPI_MapSymbol.BPI_MapSymbol_C`, a kind of `Interface`.

```lua
BPI_GetEncountArea() -> EncountArea: Actor
BPI_UpdateSymbolPause()
BPI_ActSymbolWhenPause()
```

### BP_MapSymbolCollision_C

What touches first: the player's blow or the demon.

`/Game/Blueprints/Map/Encount/Mover/BP_MapSymbolCollision.BP_MapSymbolCollision_C`, a kind of `Actor`.

```lua
OnComponentBeginOverlap_AttackCollision2(OverlappedComponent: PrimitiveComponent, OtherActor: Actor, OtherComp: PrimitiveComponent, OtherBodyIndex: integer, bFromSweep: boolean, SweepResult: HitResult)
ChangeAttackCollision(Attack: boolean)
InitSymbolParam()
UpdateSymbolParam() -> Changed: boolean
SetCollision(sw: boolean)
SetTouchEncountEnable(TouchEncountEnable: boolean)
SetAttackEncountEnable(AttackEncountEnable: boolean)
GetBaseLocation() -> Location: Vector
GetStopCollisionSize() -> Size: Vector
```

### BP_PlayerInhaleCtrl_C

Gogmagog on the map, who draws the player in.

`/Game/Blueprints/Map/Encount/Mover/BP_PlayerInhaleCtrl.BP_PlayerInhaleCtrl_C`, a kind of `Actor`.

```lua
AddInhaleMesh(Mesh: MeshComponent, Socket: name)
RemoveInhaleMesh(Mesh: Object)
SetInhaleForce(Mesh: MeshComponent, Force: number)
GetInhaleVector() -> Force: Vector
```

### BPC_MapSymbolEx_Cherub_C

The blow from afar of this demon on the map.

`/Game/Blueprints/Map/Encount/Mover/Effect/BPC_MapSymbolEx_Cherub.BPC_MapSymbolEx_Cherub_C`, a kind of `ActorComponent`.

```lua
OnEvtDis_AttackMotion()
```

### BPC_MapSymbolEx_Cironnup_C

The blow from afar of this demon on the map.

`/Game/Blueprints/Map/Encount/Mover/Effect/BPC_MapSymbolEx_Cironnup.BPC_MapSymbolEx_Cironnup_C`, a kind of `ActorComponent`.

```lua
OnEvtDis_AttackMotion()
```

### BPC_MapSymbolEx_Shikiouji_C

The blow from afar of this demon on the map.

`/Game/Blueprints/Map/Encount/Mover/Effect/BPC_MapSymbolEx_Shikiouji.BPC_MapSymbolEx_Shikiouji_C`, a kind of `ActorComponent`.

```lua
OnEvtDis_AttackMotion()
```

### BP_MapSymbolEffect_CherubAttack_C

What that blow throws.

`/Game/Blueprints/Map/Encount/Mover/Effect/BP_MapSymbolEffect_CherubAttack.BP_MapSymbolEffect_CherubAttack_C`, a kind of `Actor`.

```lua
OnBeginOverlap_BombCollision(OverlappedComponent: PrimitiveComponent, OtherActor: Actor, OtherComp: PrimitiveComponent, OtherBodyIndex: integer, bFromSweep: boolean, SweepResult: HitResult)
CheckCollisionViewDebug() -> View: boolean
```

### BP_MapSymbolEffect_CironnupAttack_C

What that blow throws.

`/Game/Blueprints/Map/Encount/Mover/Effect/BP_MapSymbolEffect_CironnupAttack.BP_MapSymbolEffect_CironnupAttack_C`, a kind of `Actor`.

```lua
OnDestroyed_(DestroyedActor: Actor)
OnComponentBeginOverlap(OverlappedComponent: PrimitiveComponent, OtherActor: Actor, OtherComp: PrimitiveComponent, OtherBodyIndex: integer, bFromSweep: boolean, SweepResult: HitResult)
CheckCollisionViewDebug() -> View: boolean
SpawnHitEffect(Location: Vector)
GetArrowLocation() -> Location: Vector
SetEncountCollisionLocation()
CheckArrowReturn() -> Return: boolean
InitArrowHistory()
UpdateArrowHistory()
GetArrowLateLocation() -> Location: Vector
```

### BP_MapSymbolEffect_ShikioujiAttack_C

What that blow throws.

`/Game/Blueprints/Map/Encount/Mover/Effect/BP_MapSymbolEffect_ShikioujiAttack.BP_MapSymbolEffect_ShikioujiAttack_C`, a kind of `Actor`.

```lua
EvtDis_Overlap_(MapAttackEncount: boolean, AttackDamage: E_MapAttackDamage, AttackComponent: PrimitiveComponent)
OnDestroyed_(DestroyedActor: Actor)
SpawnHitEffect(Location: Vector)
```

### BPI_EncountScene_C

Answered by `BP_EncountSceneMainCtrl`.

`/Game/Blueprints/Map/Encount/Mover/EncountScene/BPI_EncountScene.BPI_EncountScene_C`, a kind of `Interface`.

```lua
BPI_EncountSceneFadeIn(Time: number)
BPI_ReadyEncountSceneFade() -> Ready: boolean
```

### BP_EncountSceneCtrl_C

The picture as a battle begins: the last one of the map, blurred and faded.

`/Game/Blueprints/Map/Encount/Mover/EncountScene/BP_EncountSceneCtrl.BP_EncountSceneCtrl_C`, a kind of `Actor`.

```lua
EvtDis_ReadyEncount_イベント_0()
```

### BP_EncountSceneMainCtrl_C

The picture as a battle begins: the last one of the map, blurred and faded.

`/Game/Blueprints/Map/Encount/Mover/EncountScene/BP_EncountSceneMainCtrl.BP_EncountSceneMainCtrl_C`, a kind of `Actor`.

```lua
GetPostProcessVolume() -> Post: PostProcessVolume
```

### WB_EncountScene_C

The picture as a battle begins: the last one of the map, blurred and faded.

`/Game/Blueprints/Map/Encount/Mover/EncountScene/WB_EncountScene.WB_EncountScene_C`, a kind of `UserWidget`.

```lua
SetAlpha(Alpha: number)
UpdateBlur(Stride: number, Amount: number, CenterX: number, CenterY: number)
```

### MapSymbolBaseCompornent_C

How a demon on the map behaves: walking, noticing, following, fleeing, striking. It also has the functions of [`MapSymbolComponentCPP`](../classes/MapSymbolComponentCPP.md).

`/Game/Blueprints/Map/Encount/Mover/MapSymbolBaseCompornent.MapSymbolBaseCompornent_C`, a kind of `MapSymbolComponentCPP`.

```lua
OnEvtDis_highSpeedCamera()
_ProcEncount(MapAttackEncount: boolean, AttackDamage: E_MapAttackDamage, AttackComponent: PrimitiveComponent)
ReflectsMermaidMotion_OutScreen(WaitUp: boolean)
StopTime_AfterSpawn()
CalcDebugMenu()
OnDestroyed_(DestroyedActor: Actor)
Destroy()
SetStopTime(TimeStop: boolean)
OtherSymbolHit(OtherActor: Actor, OtherComponent: PrimitiveComponent, NormalImpulse: Vector, Hit: HitResult)
OnComponentHit_イベント_0(HitComponent: PrimitiveComponent, OtherActor: Actor, OtherComp: PrimitiveComponent, NormalImpulse: Vector, Hit: HitResult)
Evt_EndBattle()
EndEncountArea(Actor: Actor, EndPlayReason: EEndPlayReason)
Init(EncountArea: Actor)
ProcEncount(MapAttackEncount: boolean, AttackDamage: E_MapAttackDamage, AttackComponent: PrimitiveComponent)
ActEnd_Stop()
ActTick_Stop()
ActStart_Stop()
ActEnd_DaathWalk()
ActTick_DaathWalk()
ActStart_DaathWalk()
CallSplineHeightChange()
Hit_WhenSplineMove(OtherActor: Actor, OtherComponent: PrimitiveComponent, ThroughWhenCross: boolean)
OnHit(SelfActor: Actor, OtherActor: Actor, NormalImpulse: Vector, Hit: HitResult)
ActEnd_Spline()
ActTick_Spline()
ActStart_Spline()
ActReStart_Attack()
ActEnd_Attack()
ActTick_Attack()
ActStart_Attack()
DaathAttack_CalcAttack()
DaathAttackSlowStart(Stamina: boolean)
ActEnd_DaathAttack()
ActTick_DaathAttack()
ActStart_DaathAttack()
ActEnd_Summon()
ActTick_Summon()
ActStart_Summon()
ActEnd_Turn()
ActTick_Turn()
ActStart_Turn()
ActEnd_Return()
ActTick_Return()
ActStart_Return()
ActEnd_WalkReturn()
ActTick_WalkReturn()
ActStart_WalkReturn()
ActReStart_AttackMotion()
ActEnd_AttackMotion()
ActTick_AttackMotion()
ActStart_AttackMotion()
ActEnd_Chase()
ActTick_Chase()
ActStart_Chase()
ActEnd_Escape()
ActTick_Escape()
ActStart_Escape()
ActEnd_GiveUp()
ActTick_GiveUp()
ActStart_GiveUp()
ActEnd_LookPlayer()
ActTick_LookPlayer()
ActStart_LookPlayer()
ActEnd_NormalAct()
ActTick_NormalAct()
ActStart_NormalAct()
EndAct_RandomWalk()
ActTick_RandomWalk()
ActStart_RandomWalk()
ActEnd_RandomWalkOrTurn()
ActTick_RandomWalkOrTurn()
ActStart_RandomWalkOrTurn()
ActStart_Inhale()
ActTick_Inhale()
ActEnd_Inhale()
ProcInhale()
ActEnd_AfterSpawn()
ActTick_AfterSpawn()
ActStart_AfterSpawn()
ActEnd_LookPlayer_DaathWalk()
ActTick_LookPlayer_DaathWalk()
ActStart_LookPlayer_DaathWalk()
ActEnd_ExMotion()
ActStart_ExMotion()
Tick_ExMotion()
ActEnd_ExMotionAndLookPlayer()
ActTick_ExMotionAndLookPlayer()
ActStart_ExMotionAndLookPlayer()
ActEnc_SplineAttack()
ActTick_SplineAttack()
ActStart_SplineAttack()
ActEnd_WalkSplineEnd()
ActTick_WalkSplineEnd()
ActStart_WalkSplineEnd()
ActEnd_SplineEndStop()
ActTick_SplineEndStop()
ActStart_SplineEndStop()
ActEnd_SplineReturn()
ActTick_SplineReturn()
ActStart_SplineReturn()
ActEnd_DamagePlayer()
ActTick_DamagePlayer()
ActStart_DamagePlayer()
UpdateGogmagogStep()
ActReStart_Inhale()
ActEnd_Inhale_Old()
ActTick_Inhale_Old()
ActStart_Inhale_Old()
UpdateEyeSite() -> NotDiscovery: boolean
LookRollPlayer(TaleRange: number, InterpSpeed: number, ForwardOffset: number)
GetEncountAreaInterface() -> BPI: BPI_EncountArea_C, bSuccess: boolean
CheckInEncountBox(Point: Vector) -> In: boolean
CheckGroundAndBlock(Goal: Vector, IsGround: boolean, IsBlock: boolean, IsDevil: boolean) -> OK: boolean, RetGoal: Vector
GetMotionLength(Motion: E_CHARA_MOTION_ID) -> Length: number
GetComeSpeedAlpha() -> Alpha: number
UpdateOldPlayerDir()
GetOldPlayerDir() -> Dir: Vector
GetHosei(SecList: list of number, ValueList: list of number, NowSec: number) -> SecList: list of number, ValueList: list of number, Alpha: number
UpdateComeAngle()
SetSpreadCome(IsRight: boolean, IsLeft: boolean)
InitDevilParam()
MoveWorldOffset(DeltaLocation: Vector, Rotation: Rotator, ChangeRotation: boolean, CalledFromUpdateMove: boolean)
PlayMotion(MotionID: E_CHARA_MOTION_ID, IsUseDuration: boolean, Duration: number, IsUseBlendTimeOverride: boolean, BlendTimeOverride: number, NotMotionReset: boolean)
TraceObj_EyeSite(Start: Vector, End: Vector, ActorsToIgnore: list of Actor, CheckBlockArea: boolean) -> ok: boolean
TracePlayer_EyeSite() -> hit: boolean
ProcDiscovery(StartActIndex: integer, ManualActIndex: boolean, IgnoreTimeStop: boolean)
GetCurActPattern() -> ActPattern: SymbolActPattern
GetSplinePointAct(Index: integer) -> Act: list of SymbolActPattern
GiveUp() -> Success: boolean
CheckArriveSplineEndPoint() -> EndPoint: boolean
StartStep_ChaseCore()
StartStep_EscapeCore()
GetCharaFootPos(Pawn: CustomPawn) -> Pos: Vector
StartNoRoute()
SpawnDebugText()
UpdateDebugText()
DestroyDebugText()
CalcRoute(Start: Vector, Goal: Vector) -> Success: boolean
CreateMiddleNodeList()
InitRouteNodeData(Node: MapSymbolRouteNode) -> Node: MapSymbolRouteNode
SettingStartAndGoalNode(Start: Vector, Goal: Vector)
ProcConnectNode(Node1: MapSymbolRouteNode, Node2: MapSymbolRouteNode, Index1: integer, Index2: integer, Radius: number) -> Node1: MapSymbolRouteNode, Node2: MapSymbolRouteNode
GetCharaPos_FromFootPos(FootPos: Vector) -> Pos: Vector
CheckObstacle(StartPos: Vector, GoalPos: Vector) -> Obstacle: boolean, OutHit: HitResult
StartComeEffect()
StopComeEffect()
GetIdleMotion() -> Motion: E_CHARA_MOTION_ID
CheckFly() -> IsFly: boolean
GetHeightDegree() -> Degree: number
GetGoDir(Curve: boolean) -> Dir: Vector
DestroyOption(EndPlay: boolean)
GetNextSec(Pattern: SymbolActPattern) -> NextSec: number
CheckStraddleSplineKeyPoint() -> Straddle: boolean, KeyPoint: integer
DecideWalkSpeed(SpeedType: E_MapSymbol_WalkSpeed)
SetActPattern(ActPatterns: list of SymbolActPattern, ActIndex: integer) -> ActPatterns: list of SymbolActPattern
ChangeAssultView(Assult: boolean)
GetBlendTimeOverride() -> BlendTimeOverride: number
GetTurnBlendTimeOverride() -> BlendTimeOverride: number
GetRInterpSpeed() -> Speed: number
CalcComeRange()
CanMoveEX() -> CanMove: boolean
CheckSpawnMotion() -> SpawnMotion: boolean
CanStopEX() -> CanStop: boolean
CanReturnEX() -> CanReturn: boolean
GetMoveAlpha() -> Alpha: number
ConvertConnectNodeData(Index: list of integer, Cost: list of number) -> Index: list of integer, Cost: list of number, ConnectList: list of MapSymbolConnectNode
KeepDistance() -> Success: boolean, Fail_Near: boolean, Fail_NotGround: boolean, Fail_Slope: boolean, Fail_NearDevil: boolean
CheckChangeActPattern() -> OK: boolean
GetTestVoicePath() -> Path: string
GetSymbolEncountType() -> SymbolEncountType: E_BTL_SYMBOL_ENCOUNT
UpdateDebugScale()
InitDebugScale()
GetMovingRInterpSpeed() -> Speed: number
CheckPlayVoice(DevilVoiceType: EDevilVoiceType) -> Play: boolean
GetCharaForward(Target: Vector) -> Forward: Vector
CalcCurActPattern() -> Act: SymbolActPattern
UpdateSymbolParam_Debug()
CheckActCounterOver() -> Over: boolean
NextActPattern()
GetRandomWalkPoint(DecideTime: boolean, Time: number) -> Pos: Vector, CanMove: boolean
AttackMotion()
ChangeActPattern(ActPattern: SymbolActPattern, SymbolState: E_MapSymbolState)
GetWalkReturnPoint() -> Goal: Vector
UpdateAct_WalkReturn() -> EndAct: boolean
CheckReturn_NextAct() -> NextReturn: boolean
UpdateAct_Chase() -> NextSlow: boolean, NextAttack: boolean
UpdateAct_Escape()
ChangeSymbolState(SymbolState: E_MapSymbolState, ManualActList: boolean, ActIndex: integer)
GetNearSpline(CompPos: Vector) -> Pos: Vector, Length: number
ShowDebugEye(View: boolean)
InitDebugEye()
UpdateDebugEye()
GetEyeBoxInfo() -> Location: Vector, Rotation: Rotator, BoxSize: Vector
GetNearestSymbolLocation() -> Location: Vector, Length: number, Symbol: CustomPawn, IsValid: boolean
CheckEncountGiveupArea() -> Giveup: boolean
CheckEstoma() -> Estoma: boolean
CheckEstomaDevil() -> EstomaEnable: boolean
SetURO(On: boolean)
CheckMermaid() -> Mermaid: boolean
CheckEqual_VectorList(Array: list of Vector) -> Array: list of Vector, Equal: boolean
CreateDebugNodeView()
SpawnDebugNodeView(Pos1: Vector, Pos2: Vector)
DestroyDebugNodeView()
ActCountUp()
MoveWorldOffset_Adjust(DeltaLocation: Vector, AdjustMin: number, AdjustMax: number, Rotation: Rotator, ChangeRotation: boolean, CalledFromUpdateMove: boolean)
UpdateURO()
UpdateCollision()
CheckDiscovery_FromLevel() -> Discovery: boolean
UpdateSomeTimes()
CheckUniqueSymbol() -> Unique: boolean
CanDiscovery(IgnoreLevelDiff: boolean, IgnoreDash: boolean, IgnoreAfterSpawn: boolean) -> OK: boolean
PrintSpawn()
ReqMoveOffset(DeltaLocation: Vector, NextRotation: Rotator, ChangeRotation: boolean)
UpdateMove()
Call_WhenStickWall(TargetDir: Vector, WallLocation: Vector, Trace: boolean)
CheckSomeTimes() -> Check: boolean
GetEventEncountPos() -> pos: Transform
GetDevilCollisionProfile() -> Profile: name
PlayDiscoveryVoice()
SetDiscoveryPopup()
SetGiveupPopup()
UpdatePrioGaze()
UpdateViewDistance(SureToCheck: boolean)
RecordIK()
CheckComeEffectSP() -> Sp: boolean
UpdateComeEffectSP()
ShowComeEffect()
HideComeEffect()
RequestDiscovery()
MinimapDiscovery()
MiimapNormal()
CheckNextReturn() -> Return: boolean
CalcTickInterval()
PrintDestroy()
CheckBlockDevil(Location: Vector) -> IN: boolean
GetHitEffectPos() -> Location: Vector, Rotation: Rotator
CalcUpdateAnimation()
GetSplineDir() -> Dir: Vector, IsSpline: boolean
ShouldStop_WhenSplineHit(OtherActor: Actor, OtherComponent: PrimitiveComponent, ThroughWhenCross: boolean) -> ShouldStop: boolean
ReturnSummonSymbols(Effect: boolean)
CheckLevelDiffEscape() -> NotEscape: boolean
SetManualTurnSpeed(CheckManualTurnSpeed_WhenFirstAct: boolean, ManualTurnSpeed_WhenFirstAct: number, ManualMovingTurnSpeed_WhenFirstAct: number)
GetExMotionID(ActPattern: E_Symbol_ActPattern, Value: number) -> MotionID: E_CHARA_MOTION_ID, IsExMotion: boolean
PlayEscapeVoice()
CheckEscapeAct(ActPatterns: list of SymbolActPattern) -> ActPatterns: list of SymbolActPattern, Escape: boolean
GetDiscoveryMotion(NowMotionID: E_CHARA_MOTION_ID) -> ExMotion: boolean, NextMotionID: E_CHARA_MOTION_ID, LookPlayer: boolean
CheckExMotion(MotionID: E_CHARA_MOTION_ID) -> ExMotion: boolean
ExMotionID_To_Value(MotionID: E_CHARA_MOTION_ID) -> Value: number
GetEyeDirection() -> Direction: Vector
CheckFafnir() -> Fafnir: boolean
CheckDaemon() -> Daemon: boolean
GetFirstExMotionID() -> MotionID: E_CHARA_MOTION_ID, IsExMotion: boolean
CheckNearSymbol_WhenSpawn(Pos: Vector) -> Near: boolean
CalcPos_WhenKeepDistance() -> Points: list of Vector
CheckHangDaemon() -> Daemon: boolean
CheckSplineEndPoint() -> StartPoint: boolean, EndPoint: boolean
CheckCanMoveLocation(Pos: Vector) -> CanMove: boolean, OutComeArea: boolean
GetMermaidIdleLoopMotion() -> Motion: E_CHARA_MOTION_ID
GetMermaidRunLoopMotion() -> Motion: E_CHARA_MOTION_ID
GetDevilName() -> Name: string
GetBlendTime_WhenPause() -> BlendTime: number
StopTime_WhenBeginPlay()
CheckMitamaChange() -> MitamaType: E_MITAMA_ENCOUNT
CalcChainEncountInfo() -> Info: ChainEncountInfo, CompList: list of MapSymbolBaseCompornent_C
CanEntry_ChainEncount(IgnoreDiscoveryCheck: boolean) -> CanEntry: boolean, Fail_EventEncount: boolean, Fail_NotDiscovery: boolean, Fail_NotEntry: boolean, Fail_Distance: boolean, Distance: number
UpdateEstoma()
GetPlayerInhaleActor() -> Actor: BP_PlayerInhaleCtrl_C
GetChainEncountRange() -> Inner: number, Outer: number
SetMagatsuhiDevil(Magatsuhi: boolean)
MoveAlongWall(Speed: number, WallLocation: Vector, IgnoreAngle: number) -> Success: boolean
ChangeMotion_WhenPauseOrKeyfree()
CalcInhaleEffectRotate()
GetInhaleMotionAnim() -> InAnim: AnimSequenceBase, LoopAnim: AnimSequenceBase, OutAnim: AnimSequenceBase
SetSplineComp(Spline: SplineComponent)
CheckWall_ForEncount() -> NotWall: boolean, HitLocation: Vector
RequestGiveup()
CalcRequestGiveup()
ReturnIK()
DisableIK()
CalcUpdateAnimationDistance()
CheckForceUpdateAnimation() -> Update: boolean
CalcDebugMenu_PushMode()
ChangePushMode()
```

### WB_MapSymbolBackMarker_C

The mark at the screen's edge for a demon behind the player.

`/Game/Blueprints/Map/Encount/Mover/Widget/WB_MapSymbolBackMarker.WB_MapSymbolBackMarker_C`, a kind of `UserWidget`.

```lua
SetSymbolLocation(SymbolLocation: Vector)
GetCrossPoint(Line1: Vector2D, Line2: Vector2D, Line3: Vector2D, Line4: Vector2D) -> Cross: Vector2D, Success: boolean
```

### NkmPlaceInFieldActor_C

Puts one demon of the party on the ground.

`/Game/Blueprints/Map/Encount/NkmPlaceInField/NkmPlaceInFieldActor.NkmPlaceInFieldActor_C`, a kind of `Actor`.

```lua
Evt_BackStep()
Evt_NkmSpawn()
FlipColor(index: integer, sw: boolean)
```

### MapDevilSpawnerCtrl_C

Makes the figures of the demons on the map.

`/Game/Blueprints/Map/Encount/Spawner/MapDevilSpawnerCtrl.MapDevilSpawnerCtrl_C`, a kind of `Actor`.

```lua
GetPlayerUnit(type: E_BTL_CHAR_TYPE) -> retValue: CharaBase_C
```

### BPI_MapEncountSafeZonePoint_C

Answered by `MapEncountSafeZonePoint`.

`/Game/Blueprints/Map/Encount/safe/BPI_MapEncountSafeZonePoint.BPI_MapEncountSafeZonePoint_C`, a kind of `Interface`.

```lua
BPI_GetSafeZoneID() -> SafeZoneID: integer
```

### MapEncountSafeZonePoint_C

A place where a battle fits, for spots where it does not.

`/Game/Blueprints/Map/Encount/safe/MapEncountSafeZonePoint.MapEncountSafeZonePoint_C`, a kind of `Actor`.

```lua
GetBattleFieldInfo() -> Transform: Transform, BattleFieldID: integer
```
