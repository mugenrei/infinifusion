# Blueprints: Map / Dungeon

What moves in the dungeons.

How to call or watch them is under [the game's classes](../classes.md).

### BPI_DGPostProcessControl_C

Answered by `BP_DGPostProcessControl`.

`/Game/Blueprints/Map/Dungeon/BPI_DGPostProcessControl.BPI_DGPostProcessControl_C`, a kind of `Interface`.

```lua
BPI_SetEnableRate(Rate: number) -> Dummy: boolean
```

### BPI_DG_ShooterManager_C

Answered by `BP_DG_ShooterManager`.

`/Game/Blueprints/Map/Dungeon/BPI_DG_ShooterManager.BPI_DG_ShooterManager_C`, a kind of `Interface`.

```lua
NotifyCancel() -> dummy: boolean
```

### BPI_SetDataId_C

Answered by `BP_AreaChange_AAction`, `BP_AreaChange_NoLoading`, `BP_CoasterGimmick`, `BP_DG_RotateSwitch`, `BP_DG_Shooter`, `BP_DG_ToMove`, `BP_DG_ToStop`, `BP_School_Classroom_Door`, `BP_chaos_gateA_v1`, `BP_konton_gateA_v1`, `BP_law_gateA_v1`, `BP_wheel_gateA`, `BP_wheel_gateA_static`, `MEC_MAP_MOVE_AACTION`, `MEC_MAP_MOVE_AACTION_CheckPlayGo`, `MEC_MAP_MOVE_AACTION_WithEffect`, `MEC_MAP_MOVE_SHIT_Fall`.

`/Game/Blueprints/Map/Dungeon/BPI_SetDataId.BPI_SetDataId_C`, a kind of `Interface`.

```lua
BPI_SetDataId(DataId: integer) -> Dummy: boolean
```

### BP_DGPostProcessControl_C

The light and the fog of a dungeon, by where the player looks.

`/Game/Blueprints/Map/Dungeon/BP_DGPostProcessControl.BP_DGPostProcessControl_C`, a kind of `Actor`.

```lua
UpdateExposure()
UpdateFog()
InitExposure()
InitFog()
UpdatePPM()
InitPPM()
InitDynamicSky()
UpdateDynamicSky()
GetCameraFowardVector() -> Foward: Vector
SetEnableRate(EnableRate: number)
EnableFixedCameraForwardVector(ForwardVector: Vector)
DisableFixedCameraForwardVector()
GetPlayerLocation() -> Location: Vector
```

### BP_DG_RoomRotator_C

A room of the Shakan that turns. It also has the functions of [`DG_RoomRotator`](../classes/DG_RoomRotator.md).

`/Game/Blueprints/Map/Dungeon/BP_DG_RoomRotator.BP_DG_RoomRotator_C`, a kind of `DG_RoomRotator`.

```lua
Init()
StartRotate_BP(RotateDirection: E_DG_ROOM_ROTATOR_STATE, RotateCount: integer, CameraActor: Actor)
EndRotate_BP()
```

### BP_DG_RotateSwitch_C

The switch that turns it.

`/Game/Blueprints/Map/Dungeon/BP_DG_RotateSwitch.BP_DG_RotateSwitch_C`, a kind of `MapEventHit_Type_AAction_C`.

```lua
InitIconEndBattle(BtlEndType: E_BTL_END, ChainEncountNum: integer)
Init()
SwitchCamera()
GetCameraComponentToUse() -> CameraComponent: CameraComponent
SetCameraState(NewState: E_DG_ROOM_ROTATOR_CAMERA_STATE)
UpdateCameraEaseIn()
Update Camera Rotating(DeltaTime: number)
UpdateCameraEaseOut(DeltaTime: number)
UpdateCameraIdle()
UpdatePlayerRotating(DeltaSeconds: number)
StartFallPlayer()
UpdateCameraFalling(DeltaTime: number)
StartEaseOut()
SetDeviceVisibility(Visibility: boolean)
StartRotate()
SetViewPitch()
ResetViewPitch()
StartFallCamera()
StartEaseInCamera()
ToKeyFreeCamera()
CheckSkipInput() -> skip: boolean
HidePlayer()
SkipRotate() -> CanSkip: boolean
ShowButtonHelp()
```

### BP_DG_RotatorVisibility_C

What is shown while it turns. It also has the functions of [`DG_RoomRotatorVisibility`](../classes/DG_RoomRotatorVisibility.md).

`/Game/Blueprints/Map/Dungeon/BP_DG_RotatorVisibility.BP_DG_RotatorVisibility_C`, a kind of `DG_RoomRotatorVisibility`.

```lua
Init()
```

### BP_DG_Shooter_C

What throws the player through the air along a curve, up or aside, in the Demon King's Castle.

`/Game/Blueprints/Map/Dungeon/BP_DG_Shooter.BP_DG_Shooter_C`, a kind of `MapEventHit_Type_SHit_C`.

```lua
GetStateFromTimer(Timer: number) -> State: E_DG_SHOOTER_STATE
LeaveState(PrevState: E_DG_SHOOTER_STATE)
EnterState(NextState: E_DG_SHOOTER_STATE)
Init(Manager: BP_DG_ShooterManager_C)
Update(MapTimer: number)
GetSpline() -> Spline: SplineComponent
GetIsUp() -> IsUp: boolean
SetDefaultData()
ActivateEffect() -> Dummy: boolean
DeactivateEffect() -> Dummy: boolean
SetPause()
SetUnpause()
```

### BP_DG_ShooterManager_C

What throws the player through the air along a curve, up or aside, in the Demon King's Castle.

`/Game/Blueprints/Map/Dungeon/BP_DG_ShooterManager.BP_DG_ShooterManager_C`, a kind of `MapActorCore_C`.

```lua
StopPlayerMove(SplineMover: BPC_CharaSplineMover_C)
StartPlayerMove()
OnArriveSplineEnd(ThisComponent: BPC_CharaSplineMover_C)
NotifyStartMove(Shooter: BP_DG_Shooter_C)
GetSpeed(Shooter: BP_DG_Shooter_C) -> MoveSpeed: number, Acceleration: number
CalcInitialSpeedUp(Shooter: BP_DG_Shooter_C, Location: Vector) -> InitialSpeed: number
CalcInitialSpeedSide(Shooter: BP_DG_Shooter_C, Location: Vector) -> InitialSpeed: number
```

### BP_DG_m038_KeyFreeParticle_C

Particles of map 38 for a moment without control.

`/Game/Blueprints/Map/Dungeon/BP_DG_m038_KeyFreeParticle.BP_DG_m038_KeyFreeParticle_C`, a kind of `Actor`.

```lua
MapStartBefore_イベント_0()
SetMyHidden(Hidden: boolean)
Update(DeltaSeconds: number)
```

### BPI_DG_MoveGate_C

Answered by `BP_law_movegateA`.

`/Game/Blueprints/Map/Dungeon/Interface/BPI_DG_MoveGate.BPI_DG_MoveGate_C`, a kind of `Interface`.

```lua
BPI_ActivateEffect() -> Dummy: boolean
```

### BPI_DG_Stopgate_C

Answered by `BP_law_stopgateA`.

`/Game/Blueprints/Map/Dungeon/Interface/BPI_DG_Stopgate.BPI_DG_Stopgate_C`, a kind of `Interface`.

```lua
BPI_ActivateEffect() -> Dummy: boolean
```

### BPI_DG_TimeStopEffect_C

Answered by `BP_law_gateA_v1`, `BP_law_movegateA`, `BP_law_stopgateA`, `LV_m035_Env_stop`, `LV_m208_Env_light`.

`/Game/Blueprints/Map/Dungeon/Interface/BPI_DG_TimeStopEffect.BPI_DG_TimeStopEffect_C`, a kind of `Interface`.

```lua
ToStopEffect(EffectDuration: number)
ToMoveEffect(EffectDuration: number)
```

### BPI_DG_TimeStopRate_C

Answered by `BP_law_movegateA`, `BP_law_stopgateA`.

`/Game/Blueprints/Map/Dungeon/Interface/BPI_DG_TimeStopRate.BPI_DG_TimeStopRate_C`, a kind of `Interface`.

```lua
SetStopRate(StopRate: number)
```

### BPI_DG_TimeStopTimeSpeed_C

Answered by `BP_chaos_kagaribiA`, `BP_chaos_kagaribiB_kado`, `BP_chaos_kagaribiC_wall`, `BP_chaos_kagaribi_gateA`, `BP_chaos_kagaribi_gateB`, `BP_konton_kagaribiA`, `BP_konton_kagaribi_gateA`, `BP_law_gateA_v1`, `BP_law_kagaribiA_tr`, `BP_law_kagaribiB_kado_tr`, `BP_law_kagaribiC_wall_tr`, `MP_law_crystal00_tr`, `MP_law_crystal01_tr`, `MP_law_crystal02_tr`, `MP_law_crystal03_tr`, `MP_law_crystal04_tr`, `MP_law_crystal05_tr`, `MP_law_crystal06_tr`, `MP_law_crystal07_tr`, `MP_law_crystal08_tr`.

`/Game/Blueprints/Map/Dungeon/Interface/BPI_DG_TimeStopTimeSpeed.BPI_DG_TimeStopTimeSpeed_C`, a kind of `Interface`.

```lua
SetTimeSpeed(inTimeSpeed: number)
```
