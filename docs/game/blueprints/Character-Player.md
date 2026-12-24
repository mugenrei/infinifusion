# Blueprints: Character / Player

What the player steers, and the camera behind it.

How to call or watch them is under [the game's classes](../classes.md).

### BPI_CameraDither_C

Answered by `BP_CameraDitherComponent`.

`/Game/Blueprints/Character/Player/BPI_CameraDither.BPI_CameraDither_C`, a kind of `Interface`.

```lua
BPI_TempToggleDitherState_Immediate(ForceDitherOff: boolean) -> dummy: boolean
```

### BPI_ProjectPlayerCameraManager_C

Answered by `ProjectPlayerCameraManager`.

`/Game/Blueprints/Character/Player/BPI_ProjectPlayerCameraManager.BPI_ProjectPlayerCameraManager_C`, a kind of `Interface`.

```lua
MapCameraDush_IN()
MapCameraDush_OUT()
MapCameraAttack_IN()
MapCameraAttack_OUT()
MapCameraAttack_IN_FADE()
MapCameraSlide_IN()
MapCAmeraSlide_OUT()
MapCameraGrip_IN()
MapCameraGrip_OUT()
MapCameraForce_IN(FOV: number, Distance: number, Height: number)
MapCameraForce_OUT()
IsRequestFinishCameraUpdateDone() -> Done: boolean
RequestFinishCameraUpdate()
SetForceKeepMeshesVisible(ForceKeepVisible: boolean)
GetDefaultFOV() -> DefaultFOV: number
Player Camera Manual Tick() -> dummy: boolean
Player Camera Root Init() -> dummy: boolean
DoManual_PlayerCameraInside()
```

### BPI_ProjectPlayerController_C

Answered by `ProjectPlayerController`.

`/Game/Blueprints/Character/Player/BPI_ProjectPlayerController.BPI_ProjectPlayerController_C`, a kind of `Interface`.

```lua
GetInitRotation() -> InitRotation: Rotator
CalcCameraSpeed(CameraAxis: E_AXIS_MAPPING_TYPE, InputSpeed: number, IsMouseInput: boolean) -> CameraSpeed: number
```

### BP_CameraDitherComponent_C

Makes what stands between the camera and the player see-through. It also has the functions of [`CameraDitherComponent`](../classes/CameraDitherComponent.md).

`/Game/Blueprints/Character/Player/BP_CameraDitherComponent.BP_CameraDitherComponent_C`, a kind of `CameraDitherComponent`.

```lua
ManualTick()
BP Trace For Masking Objects() -> boolean, OutHits: list of HitResult
Initialize Dither Component(CameraBoom: SpringArmComponent, CapsuleComponent: CapsuleComponent, FollowCamera: CameraComponent)
DebugTraceForDitherArea(IsDithering: boolean)
BP CalcHitlocation() -> Vector
SetVariables()
Set Trace Collisions(TraceHeight: number, TraceWidth: number, TraceHeightOffset: number)
TempToggleDitherState(ForceDitherOff: boolean)
Mask Foliage()
TempToggleDitherState_Immediate(ForceDitherOff: boolean)
```

### BP_PlayerPawnEventTrigger_C

The part of the player that sets off what the map has waiting.

`/Game/Blueprints/Character/Player/BP_PlayerPawnEventTrigger.BP_PlayerPawnEventTrigger_C`, a kind of `Actor`.

```lua
EnableEventTrigger()
DisableEventTrigger()
```

### Pla038_C

It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Player/Pla038/Pla038.Pla038_C`, a kind of `PlayerDevilBase_C`.

```lua
DeleteExpressionTable()
LoadExpressionTable()
SetupParam()
```

### Pla059_C

It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Player/Pla059/Pla059.Pla059_C`, a kind of `PlayerDevilBase_C`.

```lua
SetupParam()
```

### Pla060_C

It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Player/Pla060/Pla060.Pla060_C`, a kind of `PlayerDevilBase_C`.

```lua
SetupParam()
```

### Pla128_C

It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Player/Pla128/Pla128.Pla128_C`, a kind of `PlayerDevilBase_C`.

```lua
SetupParam()
```

### Pla289_C

It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Player/Pla289/Pla289.Pla289_C`, a kind of `PlayerDevilBase_C`.

```lua
SetupParam()
```

### Pla355_C

It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Player/Pla355/Pla355.Pla355_C`, a kind of `PlayerDevilBase_C`.

```lua
SetupParam()
```

### Pla601_C

It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Player/Pla601/Pla601.Pla601_C`, a kind of `PlayerBase_C`.

```lua
EndMapAction()
PlayMapAction(Action: E_MapAction_Pla601)
TickBrake()
IsMapActionPlaying() -> bPlaying: boolean
```

### Pla601_AnimBP_C

Moves the figure of the same number.

`/Game/Blueprints/Character/Player/Pla601/Pla601_AnimBP.Pla601_AnimBP_C`, a kind of `AnimInstance`.

```lua
BeginPlay_Blink()
EndMapAction()
ResetMapAction()
PlayMapAction(Action: E_MapAction_Pla601)
```

### Pla601_AnimBP_Garden_C

Moves the figure of the same number.

`/Game/Blueprints/Character/Player/Pla601/Pla601_AnimBP_Garden.Pla601_AnimBP_Garden_C`, a kind of `AnimInstance`.

```lua
BeginPlay_Blink()
EndMapAction()
ResetMapAction()
PlayMapAction(Action: E_MapAction_Pla601)
```

### Pla602_C

It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Player/Pla602/Pla602.Pla602_C`, a kind of `PlayerBase_C`.

```lua
TickBrake()
```

### Pla602_AnimBP_C

Moves the figure of the same number.

`/Game/Blueprints/Character/Player/Pla602/Pla602_AnimBP.Pla602_AnimBP_C`, a kind of `AnimInstance`.

```lua
BeginPlay_Blink()
```

### BPI_Pla603_C

Answered by `Pla603`.

`/Game/Blueprints/Character/Player/Pla603/BPI_Pla603.BPI_Pla603_C`, a kind of `Interface`.

```lua
ForceCancelAttack()
BeginEstoma(bPlaySE: boolean)
EndEstoma(bPlaySE: boolean)
Play_OOMAGATOKI_Voice()
BeginRiberama(PlaySE: boolean)
EndRiberama(PlaySE: boolean)
FormChange(Tsukuyomi: boolean) -> NewParam: boolean
IsTsukuyomiForm() -> TsukuyomiForm: boolean
SetRideCoasterSlopeAngle(Angle: number) -> NewParam: boolean
ResetAir()
EndMapAction_CoasterSkip()
CheckIdleAnimBP() -> Idle: boolean
```

### Pla603_C

It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Player/Pla603/Pla603.Pla603_C`, a kind of `PlayerBase_C`.

```lua
SettingDashEffect(Tsukuyomi: boolean)
EndMapAction()
PlayMapAction(Action: E_MapAction_Pla603)
TickBrakeTurn()
TickAttack()
BeginPlay_Attack()
ResetHairPhysics()
SetEnableHairPhysics(bEnable: boolean, bReset: boolean)
BeginPlayHair()
TickHair(DeltaSeconds: number)
TickSliding(DeltaSeconds: number)
ShowWeapon(Show: boolean, Weapon: E_Pla603_Weapon)
TickMovement(DeltaSeconds: number)
TickEdgeGrip(DeltaSeconds: number)
TickHairForce(DeltaSeconds: number)
TickHairPhysicsRate(DeltaSecods: number)
SpawnSlidingDecal(Location: Vector, Rotation: Rotator) -> DecalComponent: DecalComponent
TickCamraEffect()
AddIgnoreMeshAttachedParticles()
IsMapActionPlaying() -> bPlaying: boolean
InitWeapon()
TickWeapon()
CheckWeaponView(PrevCurveValue: number, NextCurveValue: number) -> View: boolean
InitFormChange()
```

### Pla603_AnimBP_C

Moves the figure of the same number.

`/Game/Blueprints/Character/Player/Pla603/Pla603_AnimBP.Pla603_AnimBP_C`, a kind of `AnimInstance`.

```lua
CancelDownView()
DownView()
TeleportReset()
SetKawaiiHairParameter(InParam: RuntimeKawaiiHairParameter)
ForceCancelAttack()
BeginPlay_Blink()
OnGimmickBlow()
ResetSliding()
EdgeGrip_Catch()
JumpTrigger()
TickMapAction(DeltaSeconds: number)
ResetMapAction()
EndMapAction()
PlayMapAction(Action: E_MapAction_Pla603)
GetHairPhysicsWeight() -> PhysicsRate: number
CheckIdle() -> Idle: boolean
```

### Pla630_C

It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Player/Pla630/Pla630.Pla630_C`, a kind of `PlayerBase_C`.

```lua
EndBattle_イベント_0()
StartBattle_イベント_0()
TickAttack()
BeginPlay_Attack()
```

### Pla630_AnimBP_C

Moves the figure of the same number.

`/Game/Blueprints/Character/Player/Pla630/Pla630_AnimBP.Pla630_AnimBP_C`, a kind of `AnimInstance`.

```lua
ForceCancelAttack()
```

### Pla901_C

It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Player/Pla901/Pla901.Pla901_C`, a kind of `PlayerBase_C`.

```lua
SetJumpParam(N_JumpVelocity: number, N_JumpGravity: number, N_JumpPower: number, N_JumpCharge: number, H_JumpVelocity: number, H_JumpGravity: number, DyingPer: number, OverheatTime: number, OverheatCharge: number)
EndBattle_イベント_0()
StartBattle_イベント_0()
BeginPlay_Attack()
TickAttack()
```

### Pla901_AnimBP_C

Moves the figure of the same number.

`/Game/Blueprints/Character/Player/Pla901/Pla901_AnimBP.Pla901_AnimBP_C`, a kind of `AnimInstance`.

```lua
SetDyingMotion(IsDying: boolean, BlendVal: number)
JumpTrigger()
ForceCancelAttack()
```

### ProjectPlayerCameraManager_C

The camera on the map: its distance and height as the player runs, slides, strikes or hangs on an edge. It also has the functions of [`CustomPlayerCameraManager`](../classes/CustomPlayerCameraManager.md).

`/Game/Blueprints/Character/Player/ProjectPlayerCameraManager.ProjectPlayerCameraManager_C`, a kind of `CustomPlayerCameraManager`.

```lua
SetNowCameraPos()
GetNowCameraPos() -> Now_FOV: number, Now_Distance: number, Now_Height: number
InitNowCameraPos()
UpdateDistance(DeltaTime: number)
UpdateFOV(DeltaTime: number)
UpdateHeight(DeltaTime: number)
PlayerCameraInside()
NPC_MobCameraInside()
InitializeCamera()
SetCameraTrace(EnableCameraTraceLag: boolean)
```

### ProjectPlayerController_C

The buttons on the map: jump, dash, strike, menu. It also has the functions of [`CustomPlayerController`](../classes/CustomPlayerController.md).

`/Game/Blueprints/Character/Player/ProjectPlayerController.ProjectPlayerController_C`, a kind of `CustomPlayerController`.

```lua
ActPadEvt_Map_ActionJump_K2Node_ActionPadEvent_0(Key: Key)
ActPadEvt_Map_Dash_K2Node_ActionPadEvent_1(Key: Key)
ActPadEvt_Map_Dash_K2Node_ActionPadEvent_2(Key: Key)
ActPadEvt_Map_Dash_K2Node_ActionPadEvent_3(Key: Key)
ActPadEvt_Map_Dash_R_K2Node_ActionPadEvent_4(Key: Key)
ActPadEvt_Map_Dash_R_K2Node_ActionPadEvent_5(Key: Key)
ActPadEvt_Map_Dash_R_K2Node_ActionPadEvent_6(Key: Key)
ActPadEvt_Map_ToggleAutoRun_K2Node_ActionPadEvent_7(Key: Key)
ActPadEvt_Map_CameraReset_K2Node_ActionPadEvent_8(Key: Key)
ActPadEvt_Map_ViewDown_K2Node_ActionPadEvent_9(Key: Key)
ActPadEvt_Utl_Cancel_K2Node_ActionPadEvent_10(Key: Key)
ActPadEvt_Map_Attack_K2Node_ActionPadEvent_11(Key: Key)
Look Up(Value: number, IsMouse: boolean)
Look Right(Value: number, IsMouse: boolean)
ClampCameraInput(Value: number) -> ClampValue: number
DebugcameraSpeed_LR() -> return: number
DebugcameraSpeed_UD() -> return: number
Use Garden Tribute() -> ShouldUse: boolean
NewFunction_0(CalcInput: number) -> Final: number
```
