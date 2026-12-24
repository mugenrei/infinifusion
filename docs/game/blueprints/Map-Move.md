# Blueprints: Map / Move

How somebody follows the player.

How to call or watch them is under [the game's classes](../classes.md).

### BPC_CharaFollower_C

Follows the player: the demon navigator, or a person of the story.

`/Game/Blueprints/Map/Move/BPC_CharaFollower.BPC_CharaFollower_C`, a kind of `ActorComponent`.

```lua
Test_MovingTraceScale(Scale: number)
Tick_FromEventNaviDevil()
Tick_DecideState()
Hide_ForSomeReason(Hide: boolean, Reason: E_NaviDevilHideReason)
PlayIdleMotion()
Tick_DecideMotion()
Tick_DecideNextPos()
Tick_DecideTargetRotate()
TickDebug()
Tick_DecideTargetPos()
Tick_DecideVelocity()
SettingMeshOffset()
StartMoveEffect()
EndMoveEffect()
StartGimmickEffect()
EndGimmickEffect(Immediately: boolean)
EvtDis_LeaveTarget_Event(Target: Actor, This: BPC_CharaFollower_C)
EvtDis_StoppedTarget_Event(Target: Actor, This: BPC_CharaFollower_C)
OnEndMoveEffect(PSystem: ParticleSystemComponent)
Tick_CalcWarp()
OnSystemFinished_イベント_0(PSystem: ParticleSystemComponent)
Tick_ProcMove()
Tick_CalcCamera()
AddTargetActor(Target: Actor, IsCoaster: boolean, Gimmick: Actor)
RemoveTargetActor(Target: Actor)
PlayerLook(Look: boolean)
TraceGround(NextPos: Vector) -> OutPos: Vector, Hit: boolean
GetIdleMotionID() -> MotionID: E_CHARA_MOTION_ID
GetRunMotionID() -> MotionID: E_CHARA_MOTION_ID
Trace_CanClimb(StartPos: Vector, Move: Vector, Upper: number) -> CanClimb: boolean, DetourRight: boolean, Normal: Vector
CalcDir_AlongWall(Hit: HitResult) -> Dir: Vector
CapsureTrace(Start: Vector, End: Vector, Radius: number, HalfHeight: number, DrawDebugType: EDrawDebugTrace) -> OutHit: HitResult, Hit: boolean, HitNPC: boolean
LineTrace(Start: Vector, End: Vector, DrawDebugType: EDrawDebugTrace) -> OutHit: HitResult, Hit: boolean
GetNaviParam() -> Param: NaviDevilParam_st
GetNaviBasePosition() -> Location: Vector, Rotation: Rotator
DebugLog(InString: string)
GetGimmickMotionID() -> MotionID: E_CHARA_MOTION_ID
CheckEnableChangeMotion() -> Enable: boolean
UpdateHitCount()
AddHitCount()
ClearHitCount()
GetNaviWarpPosition() -> Location: Vector, Rotation: Rotator
CheckIdleMotion_AfterGimmickMotion() -> Enable: boolean
UpdatePerticle()
CheckInsideCamera() -> Inside: boolean
ChangeFollowerState(State: E_CharaFollowerState, TargetActor: Actor)
CalcGimmickRoute()
CheckFrontNavi_ThanPlayer() -> FrontNavi: boolean
SetURO(URO: boolean)
ResetMoveParam()
CompareDistance(Pos1: Vector, Pos2: Vector, FlatDistance: number, HeightDistance: number) -> Inner: boolean
UpdateNaviScale()
AfterWarp()
GetMotionBlendTime() -> BlendTime: number
CalcRecordGimmickDistance() -> Warp: boolean
GetNaviWarpPosition_ForGimmick() -> Location: Vector, Rotation: Rotator
IsCheckGotoGimmickMoving() -> CheckGotoGimmickMoving: boolean
ConvertCapsuleTraceLocation(Start: Vector, Target: Vector, HitLocation: Vector) -> Margin: Vector
SetFromLoad(FromLoad: boolean)
CheckMermaidDivingHit() -> Diving: boolean
BoxTrace(Start: Vector, End: Vector, HalfSize: Vector, Orientation: Rotator, DrawDebugType: EDrawDebugTrace) -> OutHit: HitResult, Hit: boolean, HitNPC: boolean
TickSound()
GetFionnRunMotion() -> MotionID: E_CHARA_MOTION_ID
```

### BPC_CharaFollower_Flying_C

The same for one that flies.

`/Game/Blueprints/Map/Move/BPC_CharaFollower_Flying.BPC_CharaFollower_Flying_C`, a kind of `BPC_CharaFollower_C`.

```lua
CheckGroundType() -> GroundType: boolean
CalcOnGround(InLocation: Vector) -> OutLocation: Vector
CalcFall_ForGroundType(InLocation: Vector) -> OutLocation: Vector
CheckLoopMotion() -> Loop: boolean
UpdateDashEffect()
IsCheckObstacle_WhenGotoGimmick() -> CheckObstacle_WhenGotoGimmick: boolean
CalcGiveupFollowing_ForGroundType() -> Giveup: boolean
CalcMovingTraceSize() -> OffsetZ: number, Radius: number, HalfHeight: number
CalcSlopeNormal()
GetStopDistance() -> Distance: number
IsTurningTypeWhileWalking() -> IsWalking: boolean
CanTurningWhenGimmickStopping() -> CanTurn: boolean
```

### BPC_CharaFollower_Mermaid_C

The same for the Mermaid, who swims through the ground.

`/Game/Blueprints/Map/Move/BPC_CharaFollower_Mermaid.BPC_CharaFollower_Mermaid_C`, a kind of `BPC_CharaFollower_C`.

```lua
ReadyView_AfterDive()
Tick_CalcVisible()
CheckLoopMotion() -> Loop: boolean
CheckMovableMotion() -> Movable: boolean
CheckFlatGround(Location: Vector, CheckPlayerToThis: boolean, SearchGround: boolean) -> Enable: boolean, OutLocation: Vector
TraceGround_ForMermaidMove(In_NowPos: Vector, In_NextPos: Vector, In_TargetPos: Vector) -> ResultPos: Vector, HitGround: boolean, GroundNormal: Vector, HitWater: boolean
GetAroundLocation(BaseLocation: Vector, BaseDir: Vector, Distance: number, LocationNum: integer) -> LocationList: list of Vector
InitEffect()
UpdateEffect()
CheckFireEffect_WhenCameraOutside(Hide: boolean, Reason: E_NaviDevilHideReason) -> NewVisible: boolean
OnActived_IdleEffect(Comp: ActorComponent, Reset: boolean)
LineTrace_GroundAndNPC(Start: Vector, End: Vector, DrawDebugType: EDrawDebugTrace) -> OutHit: HitResult, Hit: boolean
```

### BPC_CharaSplineMover_C

Moves a figure along a curve.

`/Game/Blueprints/Map/Move/BPC_CharaSplineMover.BPC_CharaSplineMover_C`, a kind of `ActorComponent`.

```lua
SetSplinePos(SplinePos: number, Move: boolean)
TickManual(DeltaSec: number)
Destroy()
StartWalk()
StopWalk()
SetSpeed(MovePerSec: number, AccelPerSec: number)
CalcSplinePos()
CalcNextSplinePos() -> NextPos: number
SetSplineComponent(SplineComponent: SplineComponent)
SetFly(IsFly: boolean)
SetSpeedLimit(MovePerSec_Min: number, MovePerSec_Max: number)
SetCapsuleTraceParam(TraceRadius: number, TraceHalfHeight: number, TraceLocalLocation: Vector)
SetWalkReverse(IsWalkReverse: boolean)
GetDistanceAlongSplineFromWolrdLocation(WorldLocation: Vector) -> Distance: number
NotRotation(NotRotation: boolean)
SetOffsetZ(OffsetZ: number)
SetSweep(Sweep: boolean)
SetManualTick(Manual: boolean)
SetTickEnable(Enable: boolean)
```

### BPI_CharaFollower_C

Answered by `BPC_CharaFollower`.

`/Game/Blueprints/Map/Move/BPI_CharaFollower.BPI_CharaFollower_C`, a kind of `Interface`.

```lua
BPI_WarpNaviDevilBasePos(CalcOnGround: boolean) -> NewParam: boolean
BPI_SetVisibility(Visible: boolean)
BPI_TeleportNaviLocationAndRotation(Location: Vector, Rotation: Rotator, StopUntilPlayerMove: boolean)
BPI_ChangeDecalAnimNotify(Decal: DecalComponent, Visible: boolean)
BPI_RideCoaster_ForNaviDevil()
BPI_GetOffCoaster_ForNaviDevl()
BPI_ProcMermaid_WhenFoundCoaster()
BPI_SetVisible_NaviGimmickEffect(Visible: boolean)
BPI_DiveMermaid()
BPI_SetVisible_NaviMoveEffect(Visible: boolean)
```
