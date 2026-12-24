# The camera behind the player

`smtvv.player_camera`, the game's `BPL_PlayerCamera`, a Blueprint the game loads when it needs it.

A Blueprint. For the camera's settings see also [`camera_settings_data`](camera_settings_data.md).

| Function | What it does |
| --- | --- |
| [`ForceImmediateCameraHeightAdjust`](#forceimmediatecameraheightadjust) | Puts the camera at its height at once instead of softly. |
| [`GetDefaultPlayerCameraFOV`](#getdefaultplayercamerafov) | Tells the camera's usual angle: 60 degrees. |
| [`GetPlayerCamera`](#getplayercamera) | Gives the player's camera, or `nil`. |
| [`GetPlayerSpringArm`](#getplayerspringarm) | Gives the arm that holds the camera behind the player. Its length is the distance. |
| [`Immediate Temp Toggle Dither State`](#immediate-temp-toggle-dither-state) | Stops things before the camera from fading, or lets them fade again. |
| [`ReapplyDitherState`](#reapplyditherstate) | Lets things before the camera fade again by the usual rule. |
| [`ResetPlayerCameraRotation`](#resetplayercamerarotation) | Turns the camera behind the player, as after a scene. |
| [`SendDiscardPlayerSpringArmLagRequest`](#senddiscardplayerspringarmlagrequest) | Lets the camera catch up with the player at once instead of softly. |
| [`Set View Target with Blend Curve`](#set-view-target-with-blend-curve) | Moves the view softly to something else, along a curve. |
| [`Set View Target with Blend Quartanion`](#set-view-target-with-blend-quartanion) | Moves the view softly to something else, on the shortest turn. |
| [`SetPlayerCameraRotation`](#setplayercamerarotation) | Turns the camera. |
| [`TryForceUpdatePlayerCameraCache`](#tryforceupdateplayercameracache) | Works out the camera's place again within this frame. |

### ForceImmediateCameraHeightAdjust

Puts the camera at its height at once instead of softly.

```lua
smtvv.player_camera.ForceImmediateCameraHeightAdjust()
```

**Called by** 5 functions of the game's Blueprints, in `PlayerBase`, `BPL_PlayerCamera`, `ProjectGameMode`, `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### GetDefaultPlayerCameraFOV

Tells the camera's usual angle: 60 degrees.

```lua
smtvv.player_camera.GetDefaultPlayerCameraFOV() -> DefaultFOV: number
```

**Gives** `DefaultFOV` (number)

In the game: `GetDefaultPlayerCameraFOV()` gave `60` on the map and in a battle

**Called by** 21 functions of the game's Blueprints, among them `MM_M062_EM0120_Direct`, `MM_M063_EM0070`, `MM_M063_EM0130`, `MM_M082_E0363`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetPlayerCamera

Gives the player's camera, or `nil`.

```lua
smtvv.player_camera.GetPlayerCamera() -> PlayerCamera: CameraComponent
```

**Gives** `PlayerCamera` (CameraComponent)

```lua
local camera = smtvv.player_camera.GetPlayerCamera()
```

**Called by** 6 functions of the game's Blueprints, among them `BP_GraphicDebug_GainViewActor`, `BP_CoasterSpline`, `BPC_CharaFollower`, `BP_MapTopCamera`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetPlayerSpringArm

Gives the arm that holds the camera behind the player. Its length is the distance.

```lua
smtvv.player_camera.GetPlayerSpringArm() -> PlayerSpringArmComponent: CustomSpringArmComponent
```

**Gives** `PlayerSpringArmComponent` (CustomSpringArmComponent)

**Called by** 11 functions of the game's Blueprints, among them `BPL_PlayerCamera`, `ProjectPlayerCameraManager`, `BPL_CameraLag`, `BP_Console_EditTraceLagHeightOffset`.

*From the game's own Blueprints that use it. Seen in the running game.*

### Immediate Temp Toggle Dither State

Stops things before the camera from fading, or lets them fade again.

```lua
smtvv.player_camera.Immediate Temp Toggle Dither State(ForceDitherOff: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ForceDitherOff` | boolean | true stops it |

**Called by** 1 function of the game's Blueprints, in `LV_E0185`.

*From the game's own Blueprints that use it.*

### ReapplyDitherState

Lets things before the camera fade again by the usual rule.

```lua
smtvv.player_camera.ReapplyDitherState()
```

**Called by** 1 function of the game's Blueprints, in `LV_E0235`.

*From the game's own Blueprints that use it.*

### ResetPlayerCameraRotation

Turns the camera behind the player, as after a scene.

```lua
smtvv.player_camera.ResetPlayerCameraRotation(UseDelay: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `UseDelay` | boolean | true lets it follow softly |

**Called by** 413 functions of the game's Blueprints, among them `ProjectPlayerController`, `MapSubLevelManager`, `BP_LevelDebug_BossRushActor`, `BP_MapDebug_GimmickWarp`.

*From the game's own Blueprints that use it.*

### SendDiscardPlayerSpringArmLagRequest

Lets the camera catch up with the player at once instead of softly.

```lua
smtvv.player_camera.SendDiscardPlayerSpringArmLagRequest() -> Success: boolean
```

**Gives** `Success` (boolean)

**Called by** 5 functions of the game's Blueprints, in `PlayerBase`, `BPL_PlayerCamera`, `MM_M060_EM2351`, `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### Set View Target with Blend Curve

Moves the view softly to something else, along a curve.

```lua
smtvv.player_camera.Set View Target with Blend Curve(PlayerController: Object, NewViewTarget: Actor, BlendTime: number, BlendCurve: CurveFloat, bForceOverwrite: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `PlayerController` | Object |  |
| `NewViewTarget` | Actor | what is looked at from now on |
| `BlendTime` | number | the seconds |
| `BlendCurve` | CurveFloat | the curve |
| `bForceOverwrite` | boolean | true ends a move that still runs |

**Called by** 3 functions of the game's Blueprints, in `BP_DG_RotateSwitch`, `BP_Garden_PlayerTalk`.

*From the game's own Blueprints that use it.*

### Set View Target with Blend Quartanion

Moves the view softly to something else, on the shortest turn.

```lua
smtvv.player_camera.Set View Target with Blend Quartanion(PlayerController: Object, NewViewTarget: Actor, BlendTime: number, BlendFunc: EViewTargetBlendFunction, BlendExp: number, bLockOutgoing: boolean, bForceOverwrite: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `PlayerController` | Object |  |
| `NewViewTarget` | Actor | what is looked at from now on |
| `BlendTime` | number | the seconds |
| `BlendFunc` | [EViewTargetBlendFunction](engine/values.md#eviewtargetblendfunction) | the way it speeds up and slows down |
| `BlendExp` | number | how strongly |
| `bLockOutgoing` | boolean | true keeps the old view still meanwhile |
| `bForceOverwrite` | boolean | true ends a move that still runs |

**Called by** 3 functions of the game's Blueprints, in `MM_M060_EM2480_Start`, `MM_M062_EM2120`, `BP_GardenTutorial`.

*From the game's own Blueprints that use it.*

### SetPlayerCameraRotation

Turns the camera.

```lua
smtvv.player_camera.SetPlayerCameraRotation(UseDelay: boolean, NewRotation: Rotator)
```

| Takes | Type | |
| --- | --- | --- |
| `UseDelay` | boolean | true lets it follow softly |
| `NewRotation` | [Rotator](engine/values.md#rotator) | the direction |

**Called by** 12 functions of the game's Blueprints, among them `BPL_PlayerManager`, `BP_ChangeOtherPlayer`, `BP_EventPlayerChange`, `BP_EventMiman`.

*From the game's own Blueprints that use it.*

### TryForceUpdatePlayerCameraCache

Works out the camera's place again within this frame.

```lua
smtvv.player_camera.TryForceUpdatePlayerCameraCache()
```

**Called by** 1 function of the game's Blueprints, in `MM_M060_E0763`.

*From the game's own Blueprints that use it.*
