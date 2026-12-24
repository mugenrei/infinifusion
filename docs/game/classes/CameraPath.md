# A flight along a path

`/Script/Project.CameraPath`, a kind of `Actor`.

Moves the camera along a line of points.

| Function | What it does |
| --- | --- |
| [`LookAt`](#lookat) | Lets it look at something all the time. |
| [`ResetInterp`](#resetinterp) | Starts the flight anew. |

### LookAt

Lets it look at something all the time.

```lua
LookAt(Point: SceneComponent, Socket: name)
```

| Takes | Type | |
| --- | --- | --- |
| `Point` | SceneComponent | what to look at |
| `Socket` | name | a point of it |

**Called by** 1 function of the game's Blueprints, in `BP_CameraPathCtrlSet`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetInterp

Starts the flight anew.

```lua
ResetInterp()
```

**Called by** 1 function of the game's Blueprints, in `BP_Change_CameraPath`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `CurrentPositionOnPath` | number | where on the path the camera is: 0 its beginning, 1 its end |  |
| `PathInputKeyMode` | [E_CAMERA_PATH_INPUT_KEY_MODE](../enums.md#e_camera_path_input_key_mode) | what the position means for the path, the rail and the target: a time, a length or a point |  |
| `RailInputKeyMode` | [E_CAMERA_PATH_INPUT_KEY_MODE](../enums.md#e_camera_path_input_key_mode) | what the position means for the path, the rail and the target: a time, a length or a point |  |
| `TargetInputKeyMode` | [E_CAMERA_PATH_INPUT_KEY_MODE](../enums.md#e_camera_path_input_key_mode) | what the position means for the path, the rail and the target: a time, a length or a point |  |
| `bEnableLookAtTracking` | boolean | whether the camera looks at the target |  |
| `DefaultUpVector` | [Vector](../engine/values.md#vector) | which way is up |  |
| `bUsePathUpVector` | boolean | whether the path says which way is up |  |
| `bUsePathFieldOfView` | boolean | whether the path says how wide the camera sees |  |
| `RailInterpSpeed` | number | how fast the camera and its target follow; 0 at once |  |
| `TargetInterpSpeed` | number | how fast the camera and its target follow; 0 at once |  |
| `Param1Cache` | number | the path's 8 free values where the camera is |  |
| `Param2Cache` | number | the path's 8 free values where the camera is |  |
| `Param3Cache` | number | the path's 8 free values where the camera is |  |
| `Param4Cache` | number | the path's 8 free values where the camera is |  |
| `Param5Cache` | number | the path's 8 free values where the camera is |  |
| `Param6Cache` | number | the path's 8 free values where the camera is |  |
| `Param7Cache` | number | the path's 8 free values where the camera is |  |
| `Param8Cache` | number | the path's 8 free values where the camera is |  |
| `TransformComponent` | SceneComponent | its parts: the root, the path, the rail, what the camera hangs on, and the line of the target |  |
| `PathComponent` | PathComponent | its parts: the root, the path, the rail, what the camera hangs on, and the line of the target |  |
| `RailSplineComponent` | SplineComponent | its parts: the root, the path, the rail, what the camera hangs on, and the line of the target |  |
| `RailCameraMount` | SceneComponent | its parts: the root, the path, the rail, what the camera hangs on, and the line of the target |  |
| `TargetSplineComponent` | SplineComponent | its parts: the root, the path, the rail, what the camera hangs on, and the line of the target |  |
