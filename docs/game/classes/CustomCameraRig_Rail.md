# A rail

`/Script/Project.CustomCameraRig_Rail`, a kind of `Actor`.

A line in the world along which a camera or a figure moves.

| Function | What it does |
| --- | --- |
| [`GetDirectionAtDistanceAlongSpline`](#getdirectionatdistancealongspline) | Gives the direction there. |
| [`GetLocationDistanceAlongSpline`](#getlocationdistancealongspline) | Gives the place at a distance from its start. |
| [`GetRotationAtDistanceAlongSpline`](#getrotationatdistancealongspline) | Gives the rotation there. |
| [`GetSplineLength`](#getsplinelength) | Gives its length. |
| [`MakeupSpline`](#makeupspline) | Makes the line. |

### GetDirectionAtDistanceAlongSpline

Gives the direction there.

```lua
GetDirectionAtDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace) -> Vector
```

| Takes | Type | |
| --- | --- | --- |
| `Distance` | number | how far from the start |
| `CoordinateSpace` | [ESplineCoordinateSpace](../engine/values.md#esplinecoordinatespace) | in the world or from the rail |

**Gives** [Vector](../engine/values.md#vector)

**Called by** 1 function of the game's Blueprints, in `BP_RailActor`.

*Read in its code.*

### GetLocationDistanceAlongSpline

Gives the place at a distance from its start.

```lua
GetLocationDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace) -> Vector
```

| Takes | Type | |
| --- | --- | --- |
| `Distance` | number | how far from the start |
| `CoordinateSpace` | [ESplineCoordinateSpace](../engine/values.md#esplinecoordinatespace) | in the world or from the rail |

**Gives** [Vector](../engine/values.md#vector)

**Called by** 1 function of the game's Blueprints, in `BP_RailActor`.

*Read in its code. From the game's own Blueprints that use it.*

### GetRotationAtDistanceAlongSpline

Gives the rotation there.

```lua
GetRotationAtDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace) -> Rotator
```

| Takes | Type | |
| --- | --- | --- |
| `Distance` | number | how far from the start |
| `CoordinateSpace` | [ESplineCoordinateSpace](../engine/values.md#esplinecoordinatespace) | in the world or from the rail |

**Gives** [Rotator](../engine/values.md#rotator)

**Called by** 1 function of the game's Blueprints, in `BP_RailActor`.

*Read in its code.*

### GetSplineLength

Gives its length.

```lua
GetSplineLength() -> number
```

**Gives** number

**Called by** 4 functions of the game's Blueprints, in `BP_RailActor`, `BP_RailMoveComponent`, `BP_RailSightChecker`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeupSpline

Makes the line.

```lua
MakeupSpline(SplinePoint: list of CustomSplinePoint)
```

| Takes | Type | |
| --- | --- | --- |
| `SplinePoint` | list of [CustomSplinePoint](../structs.md#customsplinepoint) | its points |

**Called by** 3 functions of the game's Blueprints, in `BP_RailActor`, `BP_RailSightChecker`, `CustomRigRail`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_PlayInfo` | [RigRailPlayInfo](../structs.md#rigrailplayinfo) | how it moves along the rail: which way, how long, how it starts and stops | `BP_RailActor`, `BP_RailSightChecker`, `CustomRigRail` |
| `CurrentPositionOnRail` | number | where it is: 0 the beginning, 1 the end |  |
| `TransformComponent` | SceneComponent | its parts: the root, the rail, and what rides on it | `BattleCamActorFactory` |
| `RailSplineComponent` | SplineComponent | its parts: the root, the rail, and what rides on it | `BattleCamActorFactory`, `BP_RailActor`, `CustomRigRail` |
| `RailCameraMount` | SceneComponent | its parts: the root, the rail, and what rides on it |  |
