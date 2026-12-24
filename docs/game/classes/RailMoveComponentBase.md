# Moving along a rail

`/Script/Project.RailMoveComponentBase`, a kind of `ActorComponent`.

Moves a figure or the camera along a [rail](CustomCameraRig_Rail.md).

| Function | What it does |
| --- | --- |
| [`CalcTargetLocationWithOffset_Inner`](#calctargetlocationwithoffset_inner) | Works out what the camera looks at. |

### CalcTargetLocationWithOffset_Inner

Works out what the camera looks at.

```lua
CalcTargetLocationWithOffset_Inner(TargetLocation: Vector, SocketLocation: Vector, IsUseTargetLocation: boolean, OriginTargetLocation: Vector, IsLockTarget: boolean, ActorRotation: Rotator, TargetOffset: Vector) -> TargetLocation: Vector, SocketLocation: Vector, OriginTargetLocation: Vector, ActorRotation: Rotator, TargetOffset: Vector, OutVec: Vector
```

| Takes | Type | |
| --- | --- | --- |
| `TargetLocation` | [Vector](../engine/values.md#vector) | a place |
| `SocketLocation` | [Vector](../engine/values.md#vector) | a point of the figure |
| `IsUseTargetLocation` | boolean | true for the place, false for the point |
| `OriginTargetLocation` | [Vector](../engine/values.md#vector) | where it looked at the start |
| `IsLockTarget` | boolean | true to stay there |
| `ActorRotation` | [Rotator](../engine/values.md#rotator) | how the figure is turned |
| `TargetOffset` | [Vector](../engine/values.md#vector) | how far beside it |

**Gives** the place

**Called by** 1 function of the game's Blueprints, in `BP_RailMoveComponent`.

*Read in its code. From the game's own Blueprints that use it.*
