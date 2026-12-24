# The player's camera

`/Script/Project.CustomPlayerCameraManager`, a kind of `PlayerCameraManager`.

Holds where the picture is taken from.

| Function | What it does |
| --- | --- |
| [`ForceUpdateCameraCache`](#forceupdatecameracache) | Works the camera out anew at once, such as after the player was moved. |
| [`SetCameraFOV`](#setcamerafov) | Sets how wide the picture is, as in the options. |

### ForceUpdateCameraCache

Works the camera out anew at once, such as after the player was moved.

```lua
ForceUpdateCameraCache()
```

**Called by** 1 function of the game's Blueprints, in `BPL_PlayerCamera`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCameraFOV

Sets how wide the picture is, as in the options.

```lua
SetCameraFOV(FOVType: E_OPTION_CONTENT_FOV_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `FOVType` | [E_OPTION_CONTENT_FOV_TYPE](../enums.md#e_option_content_fov_type) | narrow, standard or wide |

**Called by** 1 function of the game's Blueprints, in `ProjectPlayerCameraManager`.

*Only from its name and types: a guess.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `bEnableQuartanionBlending` | boolean | whether a turn from one camera to another takes the shortest way |  |
| `BlendCurve` | CurveFloat | how the change goes over its time |  |
