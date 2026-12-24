# How the player moves

`/Script/Project.PlayerMovementComponent`, a kind of `CharaMovementComponent`.

It has what these have too: [`CharaMovementComponent`](CharaMovementComponent.md).

Walks, runs, jumps and climbs the figure the player steers. The figure itself is an actor such as `Pla603_C`, whose `PlayerMovement` is this part. It builds on [`CharaMovementComponent`](CharaMovementComponent.md).

Its speeds and its jump are [variables](#what-it-holds). This lets the Nahobino jump 11 metres high instead of 3 (seen in the game; the height is `velocityJump`² / (2 × `gravityJump`)):

```json
{ "unreal.object": [
    { "object": "/Game/Blueprints/Character/Player/Pla603/Pla603.Pla603_C", "component": "PlayerMovement",
      "class": "/Script/Project.PlayerMovementComponent", "set": { "velocityJump": 3000 } } ] }
```

A change of the class counts from the next figure that is made, as after a change of the map. In Lua, `object = unreal.object.get(player, "PlayerMovement")` changes the one that is there, at once.

The story walks the player somewhere with `MoveToTarget` and its two sisters; the player cannot steer meanwhile.

| Function | What it does |
| --- | --- |
| [`AddGimmickForce`](#addgimmickforce) | Pushes the player, as a wind does. |
| [`BeginEdgeGrip`](#beginedgegrip) | Lets the player hold on to an edge. |
| [`CanDebugJump`](#candebugjump) | Always false. |
| [`CanJump`](#canjump) | Tells whether the player can jump now. |
| [`ClearFoliageActorList`](#clearfoliageactorlist) | Forgets them. |
| [`EdgeGripAdjustFinished`](#edgegripadjustfinished) | Tells whether the player has come to the edge. |
| [`EndEdgeGrip`](#endedgegrip) | Lets go. |
| [`ForceRotateActorWhileKeepingCamera`](#forcerotateactorwhilekeepingcamera) | Turns the player without the camera. |
| [`GetJumpHeight`](#getjumpheight) | Gives how high the player is above the start of the jump. |
| [`GetMovementSpeed`](#getmovementspeed) | Gives how fast the player moves over the ground. |
| [`IsAutoPilotMoving`](#isautopilotmoving) | Tells whether such a walk is under way. |
| [`IsDashing`](#isdashing) | Tells whether the player runs. |
| [`IsDashingForEffect`](#isdashingforeffect) | Tells whether the player runs fast enough for the dust and the wind. |
| [`IsEdgeGripping`](#isedgegripping) | Tells whether the player holds an edge. |
| [`IsEdgeGrippingStrictly`](#isedgegrippingstrictly) | Tells whether the hands are at the edge already. |
| [`IsJumping`](#isjumping) | Tells whether the player is in the air from a jump. |
| [`Jump`](#jump) | Lets the player jump. |
| [`JumpTakeOff`](#jumptakeoff) | The feet leave the ground: the animation calls it. |
| [`MoveToTarget`](#movetotarget) | Walks the player to an actor. Only one such walk at a time. |
| [`MoveToTargetDirection`](#movetotargetdirection) | Walks the player some way in a direction. |
| [`MoveToTargetLocation`](#movetotargetlocation) | Walks the player to a place. |
| [`PlayAttackVsFoliageEffect`](#playattackvsfoliageeffect) | Cuts the plants the player's strike meets. |
| [`ResetBrakeTurnStandby`](#resetbraketurnstandby) | Makes ready for the next quick turn. |
| [`ResetMovementInputVector`](#resetmovementinputvector) | Forgets the direction the player steers to. |
| [`ResetMovementState`](#resetmovementstate) | Ends whatever the player is doing. |
| [`ResetMovementVelocity`](#resetmovementvelocity) | Stops the player at once. |
| [`RotateToTarget`](#rotatetotarget) | Turns the player to an actor. |
| [`SetKeyFreeForce`](#setkeyfreeforce) | Pulls the player while no key is pressed, as breathing in does. |
| [`SetParamJump`](#setparamjump) | Sets how the player jumps. |
| [`TurnOnEdgeGripArrivalTrigger`](#turnonedgegriparrivaltrigger) | Notes that the player has come to the edge. |
| [`UpdateFoliageActorList`](#updatefoliageactorlist) | Notes the plants nearby that the player can cut. |

### AddGimmickForce

Pushes the player, as a wind does.

```lua
AddGimmickForce(Force: Vector, DumpingSpeed: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Force` | [Vector](../engine/values.md#vector) | the direction and strength |
| `DumpingSpeed` | number | how fast it fades |

**Called by** 1 function of the game's Blueprints, in `BP_DG_ShooterManager`.

*Read in its code. From the game's own Blueprints that use it.*

### BeginEdgeGrip

Lets the player hold on to an edge.

```lua
BeginEdgeGrip(WallRight: Vector, GripPoint: Vector) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `WallRight` | [Vector](../engine/values.md#vector) | the direction along the wall |
| `GripPoint` | [Vector](../engine/values.md#vector) | where the hands are |

**Gives** false if that is not possible now

**Called by** 1 function of the game's Blueprints, in `Pla603`.

*Read in its code. From the game's own Blueprints that use it.*

### CanDebugJump

Always false.

```lua
CanDebugJump() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### CanJump

Tells whether the player can jump now.

```lua
CanJump() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearFoliageActorList

Forgets them.

```lua
ClearFoliageActorList()
```

**Called by** 1 function of the game's Blueprints, in `Pla059`.

*Read in its code. From the game's own Blueprints that use it.*

### EdgeGripAdjustFinished

Tells whether the player has come to the edge.

```lua
EdgeGripAdjustFinished() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `Pla603`.

*Read in its code. From the game's own Blueprints that use it.*

### EndEdgeGrip

Lets go.

```lua
EndEdgeGrip() -> boolean
```

**Gives** false if the player held nothing

**Called by** 1 function of the game's Blueprints, in `Pla603`.

*Read in its code. From the game's own Blueprints that use it.*

### ForceRotateActorWhileKeepingCamera

Turns the player without the camera.

```lua
ForceRotateActorWhileKeepingCamera(InNewRotation: Rotator)
```

| Takes | Type | |
| --- | --- | --- |
| `InNewRotation` | [Rotator](../engine/values.md#rotator) | the direction |

**Called by** 1 function of the game's Blueprints, in `Pla603`.

*Read in its code. From the game's own Blueprints that use it.*

### GetJumpHeight

Gives how high the player is above the start of the jump.

```lua
GetJumpHeight() -> number
```

**Gives** number

**Called by** 1 function of the game's Blueprints, in `PlayerBase`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMovementSpeed

Gives how fast the player moves over the ground.

```lua
GetMovementSpeed() -> number
```

**Gives** number

**Called by** 5 functions of the game's Blueprints, in `PlayerBase`, `Pla603`, `BP_MapUICtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsAutoPilotMoving

Tells whether such a walk is under way.

```lua
IsAutoPilotMoving() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `PlayerBase`.

*From the game's own Blueprints that use it.*

### IsDashing

Tells whether the player runs.

```lua
IsDashing() -> boolean
```

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `PlayerBase`, `Pla603`.

*Read in its code. From the game's own Blueprints that use it.*

### IsDashingForEffect

Tells whether the player runs fast enough for the dust and the wind.

```lua
IsDashingForEffect() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `Pla603`.

*Read in its code. From the game's own Blueprints that use it.*

### IsEdgeGripping

Tells whether the player holds an edge.

```lua
IsEdgeGripping() -> boolean
```

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `PlayerBase`, `Pla603`.

*Read in its code. From the game's own Blueprints that use it.*

### IsEdgeGrippingStrictly

Tells whether the hands are at the edge already.

```lua
IsEdgeGrippingStrictly() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `Pla603`.

*Read in its code. From the game's own Blueprints that use it.*

### IsJumping

Tells whether the player is in the air from a jump.

```lua
IsJumping() -> boolean
```

**Gives** boolean

**Called by** 5 functions of the game's Blueprints, in `PlayerBase`, `Pla603`, `MM_M062_EM2060`.

*Read in its code. From the game's own Blueprints that use it.*

### Jump

Lets the player jump.

```lua
Jump() -> boolean
```

**Gives** false if that is not possible now

**Called by** 4 functions of the game's Blueprints, in `Pla603`, `Pla901`, `Pla902`, `Pla904`.

*Read in its code. From the game's own Blueprints that use it.*

### JumpTakeOff

The feet leave the ground: the animation calls it.

```lua
JumpTakeOff()
```

**Called by** 4 functions of the game's Blueprints, in `Pla603`, `Pla901`, `Pla902`, `Pla904`.

*Read in its code. From the game's own Blueprints that use it.*

### MoveToTarget

Walks the player to an actor. Only one such walk at a time.

```lua
MoveToTarget(TargetActor: Actor, MoveSpeed: number, OnArrived: function, Distance: number, TimeToGiveUp: number)
```

| Takes | Type | |
| --- | --- | --- |
| `TargetActor` | Actor | the actor |
| `MoveSpeed` | number | how fast; below 0 for the usual speed |
| `OnArrived` | function | runs at the end |
| `Distance` | number | how near is near enough; below 0 for the usual |
| `TimeToGiveUp` | number | seconds after which it ends anyway |

**Called by** 65 functions of the game's Blueprints, among them `MM_M016_E0891`, `MM_M016_E0892`, `MM_M016_E0893`, `MM_M035_E0825`.

*Read in its code. From the game's own Blueprints that use it.*

### MoveToTargetDirection

Walks the player some way in a direction.

```lua
MoveToTargetDirection(TargetDirection: Vector, Distance: number, MoveSpeed: number, OnArrived: function, TimeToGiveUp: number)
```

| Takes | Type | |
| --- | --- | --- |
| `TargetDirection` | [Vector](../engine/values.md#vector) | the direction |
| `Distance` | number | how near is near enough; below 0 for the usual |
| `MoveSpeed` | number | how fast; below 0 for the usual speed |
| `OnArrived` | function | runs at the end |
| `TimeToGiveUp` | number | seconds after which it ends anyway |

**Called by** 27 functions of the game's Blueprints, among them `MM_M030_Foothold`, `MM_M030_TrialStop`, `MM_M060_E0815`, `MM_M062_EM0030_Return`.

*Read in its code. From the game's own Blueprints that use it.*

### MoveToTargetLocation

Walks the player to a place.

```lua
MoveToTargetLocation(TargetLocation: Vector, MoveSpeed: number, OnArrived: function, Distance: number, TimeToGiveUp: number)
```

| Takes | Type | |
| --- | --- | --- |
| `TargetLocation` | [Vector](../engine/values.md#vector) | the place |
| `MoveSpeed` | number | how fast; below 0 for the usual speed |
| `OnArrived` | function | runs at the end |
| `Distance` | number | how near is near enough; below 0 for the usual |
| `TimeToGiveUp` | number | seconds after which it ends anyway |

**Called by** 2 functions of the game's Blueprints, in `MM_M062_EM0124`, `BP_GardenPlayerTalkTutorial`.

*Read in its code. From the game's own Blueprints that use it.*

### PlayAttackVsFoliageEffect

Cuts the plants the player's strike meets.

```lua
PlayAttackVsFoliageEffect(InAttackAABB: Box) -> list of ParticleSystemComponent
```

| Takes | Type | |
| --- | --- | --- |
| `InAttackAABB` | [Box](../engine/values.md#box) | the box of the strike |

**Gives** the effects it plays

**Called by** 3 functions of the game's Blueprints, in `Pla603`, `Pla630`, `Pla901`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetBrakeTurnStandby

Makes ready for the next quick turn.

```lua
ResetBrakeTurnStandby()
```

**Called by** 6 functions of the game's Blueprints, among them `Pla601`, `Pla601_AnimBP`, `Pla601_AnimBP_Garden`, `Pla602`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetMovementInputVector

Forgets the direction the player steers to.

```lua
ResetMovementInputVector()
```

**Called by** 1 function of the game's Blueprints, in `BP_DG_RotateSwitch`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetMovementState

Ends whatever the player is doing.

```lua
ResetMovementState(bResetLanding: boolean, bResetLandingValue: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bResetLanding` | boolean | true to end a landing too |
| `bResetLandingValue` | boolean | true to forget how high the fall was |

**Called by** 5 functions of the game's Blueprints, among them `PlayerBase`, `Pla603`, `BP_DG_RotateSwitch`, `BP_DG_ShooterManager`.

*From the game's own Blueprints that use it.*

### ResetMovementVelocity

Stops the player at once.

```lua
ResetMovementVelocity()
```

**Called by** 1 function of the game's Blueprints, in `PlayerBase`.

*Read in its code. From the game's own Blueprints that use it.*

### RotateToTarget

Turns the player to an actor.

```lua
RotateToTarget(TargetActor: Actor, OnArrived: function, TimeToGiveUp: number)
```

| Takes | Type | |
| --- | --- | --- |
| `TargetActor` | Actor | the actor |
| `OnArrived` | function | runs at the end |
| `TimeToGiveUp` | number | seconds after which it ends anyway |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetKeyFreeForce

Pulls the player while no key is pressed, as breathing in does.

```lua
SetKeyFreeForce(Force: Vector)
```

| Takes | Type | |
| --- | --- | --- |
| `Force` | [Vector](../engine/values.md#vector) | the direction and strength |

**Called by** 1 function of the game's Blueprints, in `BP_PlayerInhaleCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetParamJump

Sets how the player jumps.

```lua
SetParamJump(gravityJump: number, velocityJump: number)
```

| Takes | Type | |
| --- | --- | --- |
| `gravityJump` | number | how strongly the ground pulls |
| `velocityJump` | number | how fast it goes up |

**Called by** 1 function of the game's Blueprints, in `Pla901`.

*Read in its code. From the game's own Blueprints that use it.*

### TurnOnEdgeGripArrivalTrigger

Notes that the player has come to the edge.

```lua
TurnOnEdgeGripArrivalTrigger()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateFoliageActorList

Notes the plants nearby that the player can cut.

```lua
UpdateFoliageActorList()
```

**Called by** 2 functions of the game's Blueprints, in `PlayerBase`, `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `VelocityMin` | number | the slowest walk, in centimetres a second | `BP_GardenPlayerTalkTutorial`, `BP_MapShinsei`, `EM_M061_DevilTalk`, `EM_M061_MimanTutorial_Stop` and 87 more |
| `VelocityMax` | number | the fastest run: 700 for the Nahobino, 400 for the human | `PlayerBase` |
| `DashVelocityMax` | number | the fastest dash: 1400 and 700 | `PlayerBase` |
| `SlidingVelocityMax` | number | the fastest slide down a slope |  |
| `VelocityMaxFallen` | number | how fast it can move sideways in the air |  |
| `RotationSpeed` | number | how fast it turns while it walks, in degrees a second |  |
| `RotationSpeed_OnSpot` | number | how fast it turns on the spot |  |
| `TransientRotationSpeedRate` | number | a factor for turning, for a moment | `Pla603` |
| `Acceleration` | number | how fast it gets faster: running, dashing, sliding |  |
| `DashAcceleration` | number | how fast it gets faster: running, dashing, sliding |  |
| `SlidingAcceleration` | number | how fast it gets faster: running, dashing, sliding |  |
| `Deceleration` | number | how fast it stops |  |
| `StepupAngleThreshold` | number | the steepest slope it walks up, in degrees |  |
| `StepupHeightThreshold` | number | the highest step up and down, in centimetres |  |
| `StepdownHeightThreshold` | number | the highest step up and down, in centimetres |  |
| `SlopeRotationSpeed` | number | how fast it leans with a slope |  |
| `MomentRotation` | [Rotator](../engine/values.md#rotator) | where it looks now | `PlayerBase` |
| `IdealVelocity` | [Vector](../engine/values.md#vector) | how fast it would like to move | `Pla603`, `PlayerBase` |
| `ForwardMovementRatio` | number | how much of the movement counts, for its animation | `Pla603` |
| `SlopeRotation` | [Rotator](../engine/values.md#rotator) | how much it leans | `PlayerBase` |
| `WallSlipCnt` | integer | how often it has slid along a wall |  |
| `InputInterpSpeed` | number | how fast the stick's movement counts |  |
| `CV_InputMap` | CurveFloat | which speed belongs to how far the stick is pushed |  |
| `bEnableBrake` | boolean | whether it stops and turns with an animation of its own |  |
| `bEnableTurn` | boolean | whether it stops and turns with an animation of its own |  |
| `bWalkBrakeStandby` | boolean | marks for these animations | `Pla601`, `Pla602`, `Pla603` |
| `bRunBrakeStandby` | boolean | marks for these animations | `Pla601`, `Pla602`, `Pla603` |
| `bRunTurnStandby` | boolean | marks for these animations | `Pla603` |
| `bDashTurnStandby` | boolean | marks for these animations | `Pla603` |
| `bDashSharpTurn` | boolean | marks for these animations |  |
| `bAllowWalkBrakeMovement` | boolean | marks for these animations | `Pla601_AnimBP`, `Pla601_AnimBP_Garden`, `Pla602_AnimBP`, `Pla603` and 1 more |
| `bExceptionBrakeTrigger` | boolean | marks for these animations | `Pla601`, `Pla602`, `Pla603` |
| `bDashing` | boolean | whether it dashes | `Pla601`, `Pla602`, `PlayerBase` |
| `bEnableSliding` | boolean | whether it can slide; only the Nahobino |  |
| `bDisableSliding_Transient_OnWater` | boolean | whether water keeps it from sliding just now | `PlayerBase` |
| `SlidingStartSlopeAngle` | number | it slides on a slope steeper than this, in degrees, after this many seconds |  |
| `SlidingStartCheckTime` | number | it slides on a slope steeper than this, in degrees, after this many seconds |  |
| `SlidingStartDashSlopeAngle` | number | the same while it dashes |  |
| `SlidingStartDashCheckTime` | number | the same while it dashes |  |
| `SlidingFinishSlopeAngle` | number | it stops sliding on a slope flatter than this, after this many seconds |  |
| `SlidingFinishCheckTime` | number | it stops sliding on a slope flatter than this, after this many seconds |  |
| `bSliding` | boolean | whether it slides | `Pla603`, `Pla620`, `PlayerBase` |
| `bAutoRun` | boolean | whether it runs by itself | `Pla601`, `Pla602`, `Pla603`, `PlayerBase` |
| `bEnableJump` | boolean | whether it can jump; only the Nahobino |  |
| `bEnableJumpTransient` | boolean | whether it can jump just now, and right after a strike |  |
| `bEnableJumpForAttack` | boolean | whether it can jump just now, and right after a strike | `PlayerBase` |
| `gravityJump` | number | how fast it falls faster in a jump |  |
| `velocityJump` | number | how fast it leaves the ground |  |
| `OnAirTimeForForceTeleport` | number | seconds in the air. After 10 the game puts it back on the ground | `PlayerBase` |
| `bEnableEdgeGrip` | boolean | whether it can hold on to an edge |  |
| `EdgeGripBodyHeight` | number | how high it reaches for one, in centimetres | `Pla603` |
| `EdgeGripJumpVelocity` | number | how fast it pulls itself up |  |
| `FoliageHitEffectClass` | class of FoliageHitEffect | the class with the effects of plants |  |
| `FoliageCompList` | list of FoliageInstancedStaticMeshComponent | the plants of the map and their meshes |  |
| `FoliageCompMeshList` | list of StaticMesh | the plants of the map and their meshes |  |
| `AutoPilotWalkBrakeMargine` | number | how far before its goal the game's own walk slows down |  |
| `OnArrivedMoveToTarget` | function | called when it arrives there |  |
