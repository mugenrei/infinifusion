# Who may steer

`/Script/Project.CustomPlayerController`, a kind of `PadController`.

It has what these have too: [`PadController`](PadController.md).

Shuts off the player's controls while something else happens, and turns the camera. Several reasons can shut them off at once; they come back when the last one is gone.

```lua
infinifusion.tick.on(function()
    local player = unreal.object.find { class = "/Script/Project.CustomPlayerController" }[1]
    if player and unreal.object.call(player, "IsProjectMoveInputIgnored") then infinifusion.log("the player cannot walk now") end
end)
```

| Function | What it does |
| --- | --- |
| [`CalulateCameraSpeed`](#calulatecameraspeed) | Works out how fast the camera turns, by the options. |
| [`ClampCameraInputSpeed`](#clampcamerainputspeed) | Keeps the stick between -1 and 1; the mouse may be faster. |
| [`IsProjectActionInputIgnored`](#isprojectactioninputignored) | Tells whether the buttons are off. |
| [`IsProjectLookInputIgnored`](#isprojectlookinputignored) | Tells whether the camera is off. |
| [`IsProjectMoveInputIgnored`](#isprojectmoveinputignored) | Tells whether walking is off. |
| [`LookRightCamera`](#lookrightcamera) | Turns the camera to the side. |
| [`LookUpCamera`](#lookupcamera) | Turns the camera up or down. |
| [`OnChangeIgnoreActionInput`](#onchangeignoreactioninput) | The Blueprint does what follows when the buttons go off or on. |
| [`OnChangeIgnoreLookInput`](#onchangeignorelookinput) | The Blueprint does what follows when the camera goes off or on. |
| [`OnChangeIgnoreMoveInput`](#onchangeignoremoveinput) | The Blueprint does what follows when walking goes off or on. |
| [`SetProjectIgnoreActionInput`](#setprojectignoreactioninput) | Shuts off the buttons, such as jumping, or gives them back. |
| [`SetProjectIgnoreAllInput`](#setprojectignoreallinput) | Shuts off all three, or gives them back. |
| [`SetProjectIgnoreLookInput`](#setprojectignorelookinput) | Shuts off the camera, or gives it back. |
| [`SetProjectIgnoreMasterInput`](#setprojectignoremasterinput) | Shuts off everything whatever the reasons are, or ends that. |
| [`SetProjectIgnoreMoveInput`](#setprojectignoremoveinput) | Shuts off walking, or gives it back. |
| [`SetViewTargetWithBlendCurve`](#setviewtargetwithblendcurve) | Moves the view to another camera along a curve. |
| [`SetViewTargetWithBlendQuartanion`](#setviewtargetwithblendquartanion) | Moves the view to another camera and turns on the shortest way. |

### CalulateCameraSpeed

Works out how fast the camera turns, by the options.

```lua
CalulateCameraSpeed(CameraAxis: E_AXIS_MAPPING_TYPE, InputSpeed: number, IsMouseInput: boolean) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `CameraAxis` | [E_AXIS_MAPPING_TYPE](../enums.md#e_axis_mapping_type) | up and down, or to the side |
| `InputSpeed` | number | how far the stick or the mouse moved |
| `IsMouseInput` | boolean | true for the mouse |

**Gives** number

**Called by** 4 functions of the game's Blueprints, in `ProjectPlayerController`, `BP_FreeCameraController`.

*Read in its code. From the game's own Blueprints that use it.*

### ClampCameraInputSpeed

Keeps the stick between -1 and 1; the mouse may be faster.

```lua
ClampCameraInputSpeed(InputSpeed: number, IsMouseInput: boolean) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `InputSpeed` | number | how far the stick or the mouse moved |
| `IsMouseInput` | boolean | true for the mouse |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### IsProjectActionInputIgnored

Tells whether the buttons are off.

```lua
IsProjectActionInputIgnored() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `ProjectPlayerController`, `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsProjectLookInputIgnored

Tells whether the camera is off.

```lua
IsProjectLookInputIgnored() -> boolean
```

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `ProjectPlayerController`, `MapCommonCtrl`, `BP_EncountAreaBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsProjectMoveInputIgnored

Tells whether walking is off.

```lua
IsProjectMoveInputIgnored() -> boolean
```

**Gives** boolean

**Called by** 5 functions of the game's Blueprints, among them `PlayerBase`, `ProjectPlayerCameraManager`, `ProjectPlayerController`, `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### LookRightCamera

Turns the camera to the side.

```lua
LookRightCamera(InputSpeed: number, IsMouseInput: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InputSpeed` | number | how far the stick or the mouse moved |
| `IsMouseInput` | boolean | true for the mouse |

**Called by** 1 function of the game's Blueprints, in `ProjectPlayerController`.

*Read in its code. From the game's own Blueprints that use it.*

### LookUpCamera

Turns the camera up or down.

```lua
LookUpCamera(InputSpeed: number, IsMouseInput: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InputSpeed` | number | how far the stick or the mouse moved |
| `IsMouseInput` | boolean | true for the mouse |

**Called by** 1 function of the game's Blueprints, in `ProjectPlayerController`.

*Read in its code. From the game's own Blueprints that use it.*

### OnChangeIgnoreActionInput

The Blueprint does what follows when the buttons go off or on.

```lua
OnChangeIgnoreActionInput(bNewIgnoreInput: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bNewIgnoreInput` | boolean | true to shut it off |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### OnChangeIgnoreLookInput

The Blueprint does what follows when the camera goes off or on.

```lua
OnChangeIgnoreLookInput(bNewIgnoreInput: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bNewIgnoreInput` | boolean | true to shut it off |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### OnChangeIgnoreMoveInput

The Blueprint does what follows when walking goes off or on.

```lua
OnChangeIgnoreMoveInput(bNewIgnoreInput: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bNewIgnoreInput` | boolean | true to shut it off |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SetProjectIgnoreActionInput

Shuts off the buttons, such as jumping, or gives them back.

```lua
SetProjectIgnoreActionInput(bNewIgnoreInput: boolean, InReason: EInputIgnoreReason)
```

| Takes | Type | |
| --- | --- | --- |
| `bNewIgnoreInput` | boolean | true to shut it off |
| `InReason` | [EInputIgnoreReason](../enums.md#einputignorereason) | why: a battle, a scene, an action, a gimmick or a pause |

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetProjectIgnoreAllInput

Shuts off all three, or gives them back.

```lua
SetProjectIgnoreAllInput(bNewIgnoreInput: boolean, InReason: EInputIgnoreReason)
```

| Takes | Type | |
| --- | --- | --- |
| `bNewIgnoreInput` | boolean | true to shut it off |
| `InReason` | [EInputIgnoreReason](../enums.md#einputignorereason) | why: a battle, a scene, an action, a gimmick or a pause |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetProjectIgnoreLookInput

Shuts off the camera, or gives it back.

```lua
SetProjectIgnoreLookInput(bNewIgnoreInput: boolean, InReason: EInputIgnoreReason)
```

| Takes | Type | |
| --- | --- | --- |
| `bNewIgnoreInput` | boolean | true to shut it off |
| `InReason` | [EInputIgnoreReason](../enums.md#einputignorereason) | why: a battle, a scene, an action, a gimmick or a pause |

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetProjectIgnoreMasterInput

Shuts off everything whatever the reasons are, or ends that.

```lua
SetProjectIgnoreMasterInput(bNewIgnoreInput: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bNewIgnoreInput` | boolean | true to shut it off |

**Called by** 1 function of the game's Blueprints, in `ProjectGameMode`.

*Read in its code. From the game's own Blueprints that use it.*

### SetProjectIgnoreMoveInput

Shuts off walking, or gives it back.

```lua
SetProjectIgnoreMoveInput(bNewIgnoreInput: boolean, InReason: EInputIgnoreReason)
```

| Takes | Type | |
| --- | --- | --- |
| `bNewIgnoreInput` | boolean | true to shut it off |
| `InReason` | [EInputIgnoreReason](../enums.md#einputignorereason) | why: a battle, a scene, an action, a gimmick or a pause |

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetViewTargetWithBlendCurve

Moves the view to another camera along a curve.

```lua
SetViewTargetWithBlendCurve(NewViewTarget: Actor, BlendTime: number, BlendCurve: CurveFloat, bForceOverwrite: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `NewViewTarget` | Actor | the other camera |
| `BlendTime` | number | seconds |
| `BlendCurve` | CurveFloat | how far it is at each moment |
| `bForceOverwrite` | boolean | true to replace a move that is under way |

**Called by** 1 function of the game's Blueprints, in `BPL_PlayerCamera`.

*Read in its code. From the game's own Blueprints that use it.*

### SetViewTargetWithBlendQuartanion

Moves the view to another camera and turns on the shortest way.

```lua
SetViewTargetWithBlendQuartanion(NewViewTarget: Actor, BlendTime: number, BlendFunc: EViewTargetBlendFunction, BlendExp: number, bLockOutgoing: boolean, bForceOverwrite: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `NewViewTarget` | Actor | the other camera |
| `BlendTime` | number | seconds |
| `BlendFunc` | [EViewTargetBlendFunction](../engine/values.md#eviewtargetblendfunction) | how it starts and ends |
| `BlendExp` | number | how strongly |
| `bLockOutgoing` | boolean | true to leave from where the camera was at the start, even if that moves |
| `bForceOverwrite` | boolean | true to replace a move that is under way |

**Called by** 1 function of the game's Blueprints, in `BPL_PlayerCamera`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_SwitchPlayerCameraInputCurve` | CurveFloat | how the player's hand on the stick counts while the camera changes |  |
| `m_ConstCameraSpeedLR` | number | how fast the camera turns, sideways and up or down |  |
| `m_ConstCameraSpeedUD` | number | how fast the camera turns, sideways and up or down |  |
