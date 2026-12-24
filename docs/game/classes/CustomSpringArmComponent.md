# The arm that holds the camera

`/Script/Project.CustomSpringArmComponent`, a kind of `SpringArmComponent`.

Holds the camera behind the player; it follows with a small delay.

| Function | What it does |
| --- | --- |
| [`SendDiscardLagRequest`](#senddiscardlagrequest) | Brings the camera to its place at once, without the delay. |

### SendDiscardLagRequest

Brings the camera to its place at once, without the delay.

```lua
SendDiscardLagRequest()
```

**Called by** 2 functions of the game's Blueprints, in `BPL_PlayerCamera`, `ProjectPlayerCameraManager`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `bEnableCameraTraceLag` | boolean | whether the camera comes closer and goes back smoothly when something is in the way | `BP_Console_ToggleCameraSpringArmMode`, `BPL_CameraLag`, `PlayerBase`, `ProjectPlayerCameraManager` |
| `CameraTraceLagSpeed` | number | how fast it comes closer and goes back | `BP_Console_EditTraceLagSpeed`, `BPL_CameraLag`, `PlayerBase` |
| `CameraTraceLagBackSpeed` | number | how fast it comes closer and goes back |  |
| `LandscapeCameraTraceLagSpeed` | number | the same for the ground; 0 at once |  |
| `bEnableCameraFallingTrace` | boolean | whether it also looks for the ground under a falling player | `BP_Console_ToggleFallingTrace`, `BPL_CameraLag` |
| `ProbeFallingHeightAdd` | number | how much higher it searches then, in centimetres | `BP_Console_EditTraceLagHeightOffset`, `BPL_CameraLag` |
| `PreviousDesiredArmlength` | number | how far away the camera wanted to be in the last frame |  |
