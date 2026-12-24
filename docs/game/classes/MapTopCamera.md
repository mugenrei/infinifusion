# The look from above

`/Script/Project.MapTopCamera`, a kind of `Actor`.

The flight of the camera up over the map and back. The Blueprint is `BP_MapTopCamera_C`.

| Function | What it does |
| --- | --- |
| [`Init`](#init) | Makes it ready. |
| [`OnFinishTop`](#onfinishtop) | The Blueprint does what belongs to the end. |
| [`OnStartTop`](#onstarttop) | The Blueprint does what belongs to the start. |
| [`SetMapCamera`](#setmapcamera) | Notes where the camera on the ground is. |
| [`StartTransitionToMap`](#starttransitiontomap) | Flies back. |
| [`StartTransitionToTop`](#starttransitiontotop) | Flies up. |
| [`Update_TransitionToMap`](#update_transitiontomap) | Flies on, back. |
| [`Update_TransitionToTop`](#update_transitiontotop) | Flies on, up. |

### Init

Makes it ready.

```lua
Init(inMapCameraLocation: Vector, inMapCameraRotation: Rotator, inTargetOffsetHeight: number, inTargetCameraRotation: Rotator, inMapFOVY: number, inTopFOVY: number)
```

| Takes | Type | |
| --- | --- | --- |
| `inMapCameraLocation` | [Vector](../engine/values.md#vector) | where the camera on the ground is |
| `inMapCameraRotation` | [Rotator](../engine/values.md#rotator) | where it looks |
| `inTargetOffsetHeight` | number | how high it goes |
| `inTargetCameraRotation` | [Rotator](../engine/values.md#rotator) | where it looks from there |
| `inMapFOVY` | number | how wide the picture is on the ground |
| `inTopFOVY` | number | how wide it is up there |

**Called by** 1 function of the game's Blueprints, in `BP_MapTopCamera`.

*From the game's own Blueprints that use it.*

### OnFinishTop

The Blueprint does what belongs to the end.

```lua
OnFinishTop()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### OnStartTop

The Blueprint does what belongs to the start.

```lua
OnStartTop()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SetMapCamera

Notes where the camera on the ground is.

```lua
SetMapCamera(inMapCameraLocation: Vector, inMapCameraRotation: Rotator)
```

| Takes | Type | |
| --- | --- | --- |
| `inMapCameraLocation` | [Vector](../engine/values.md#vector) | where the camera on the ground is |
| `inMapCameraRotation` | [Rotator](../engine/values.md#rotator) | where it looks |

**Called by** 1 function of the game's Blueprints, in `BP_MapTopCamera`.

*Read in its code. From the game's own Blueprints that use it.*

### StartTransitionToMap

Flies back.

```lua
StartTransitionToMap(inTransitionStartLocation: Vector)
```

| Takes | Type | |
| --- | --- | --- |
| `inTransitionStartLocation` | [Vector](../engine/values.md#vector) | from where |

**Called by** 1 function of the game's Blueprints, in `BP_MapTopCamera`.

*Read in its code. From the game's own Blueprints that use it.*

### StartTransitionToTop

Flies up.

```lua
StartTransitionToTop()
```

**Called by** 1 function of the game's Blueprints, in `BP_MapTopCamera`.

*From the game's own Blueprints that use it.*

### Update_TransitionToMap

Flies on, back.

```lua
Update_TransitionToMap(DeltaSeconds: number)
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaSeconds` | number | seconds since the last picture |

**Called by** 1 function of the game's Blueprints, in `BP_MapTopCamera`.

*Read in its code. From the game's own Blueprints that use it.*

### Update_TransitionToTop

Flies on, up.

```lua
Update_TransitionToTop(DeltaSeconds: number)
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaSeconds` | number | seconds since the last picture |

**Called by** 1 function of the game's Blueprints, in `BP_MapTopCamera`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `CapsuleComponent` | CapsuleComponent | its parts: the root and the camera |  |
| `CameraComponent` | CameraComponent | its parts: the root and the camera | `BP_MapTopCamera` |
| `Step` | [E_MAP_TOP_CAMERA_STEP](../enums.md#e_map_top_camera_step) | what the view from above does: it rises, stays or falls | `BP_MapTopCamera` |
| `TransitionStep` | [E_MAP_TOP_CAMERA_TRANSITION_STEP](../enums.md#e_map_top_camera_transition_step) | where it is in rising or falling | `BP_MapTopCamera` |
| `MapFOVY` | number | how much it sees from top to bottom, on the ground and above, in degrees |  |
| `TopFOVY` | number | how much it sees from top to bottom, on the ground and above, in degrees |  |
| `MapCameraLocation` | [Vector](../engine/values.md#vector) | the camera on the ground | `BP_MapTopCamera` |
| `MapCameraRotation` | [Rotator](../engine/values.md#rotator) | the camera on the ground | `BP_MapTopCamera` |
| `CurrentOffsetLocation` | [Vector](../engine/values.md#vector) | how far it was moved from above the player |  |
| `CurrentCameraLocation` | [Vector](../engine/values.md#vector) | the camera now | `BP_MapTopCamera` |
| `CurrentCameraRotation` | [Rotator](../engine/values.md#rotator) | the camera now | `BP_MapTopCamera` |
| `TargetOffsetHeight` | number | how high it goes |  |
| `TargetCameraRotation` | [Rotator](../engine/values.md#rotator) | how it looks above |  |
| `TransitionSeconds` | number | how long it has been rising or falling |  |
| `TransitionStartLocation` | [Vector](../engine/values.md#vector) | where it began |  |
| `ToTop_NearMap_Param` | [MapTopCameraTransitionParam](../structs.md#maptopcameratransitionparam) | how it rises near the ground and near its height: seconds and which part of the way | `BP_MapTopCamera` |
| `ToTop_NearTop_Param` | [MapTopCameraTransitionParam](../structs.md#maptopcameratransitionparam) | how it rises near the ground and near its height: seconds and which part of the way | `BP_MapTopCamera` |
| `ToMap_NearMap_Param` | [MapTopCameraTransitionParam](../structs.md#maptopcameratransitionparam) | how it comes down | `BP_MapTopCamera` |
| `ToMap_NearTop_Param` | [MapTopCameraTransitionParam](../structs.md#maptopcameratransitionparam) | how it comes down | `BP_MapTopCamera` |
