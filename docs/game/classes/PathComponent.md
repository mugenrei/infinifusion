# A path for the camera

`/Script/Project.PathComponent`, a kind of `PrimitiveComponent`.

A curve through points, like Unreal's `SplineComponent`, with eight more numbers at each point, which change smoothly along it. The cameras that follow a path use it.

| Function | What it does |
| --- | --- |
| [`AddPoint`](#addpoint) | Adds a point. |
| [`ClearSplinePoints`](#clearsplinepoints) | Takes all points away. |
| [`FindDistanceClosestToSplineInputKey`](#finddistanceclosesttosplineinputkey) | Turns that number into a distance along the path. |
| [`FindInputKeyClosestToWorldLocation`](#findinputkeyclosesttoworldlocation) | Finds the part of the path nearest to a place, as a number between two points. |
| [`GetArriveTangentAtSplinePoint`](#getarrivetangentatsplinepoint) | Gives how the path comes to a point. |
| [`GetDistanceAlongSplineAtSplinePoint`](#getdistancealongsplineatsplinepoint) | Gives how far along the path a point is. |
| [`GetLeaveTangentAtSplinePoint`](#getleavetangentatsplinepoint) | Gives how it leaves the point. |
| [`GetLocationAtDistanceAlongSpline`](#getlocationatdistancealongspline) | Gives the place some way along the path. |
| [`GetLocationAtSplinePoint`](#getlocationatsplinepoint) | Gives the place of a point. |
| [`GetParam1AtDistanceAlongSpline`](#getparam1atdistancealongspline) | Gives the first of the eight numbers some way along the path. |
| [`GetParam2AtDistanceAlongSpline`](#getparam2atdistancealongspline) | Gives the second. |
| [`GetParam3AtDistanceAlongSpline`](#getparam3atdistancealongspline) | Gives the third. |
| [`GetParam4AtDistanceAlongSpline`](#getparam4atdistancealongspline) | Gives the fourth. |
| [`GetParam5AtDistanceAlongSpline`](#getparam5atdistancealongspline) | Gives the fifth. |
| [`GetParam6AtDistanceAlongSpline`](#getparam6atdistancealongspline) | Gives the sixth. |
| [`GetParam7AtDistanceAlongSpline`](#getparam7atdistancealongspline) | Gives the seventh. |
| [`GetParam8AtDistanceAlongSpline`](#getparam8atdistancealongspline) | Gives the eighth. |
| [`GetRotationAtDistanceAlongSpline`](#getrotationatdistancealongspline) | Gives the direction there. |
| [`GetRotationAtSplinePoint`](#getrotationatsplinepoint) | Gives the direction at a point. |
| [`GetSplineLength`](#getsplinelength) | Gives how long the path is. |
| [`GetUpVectorAtDistanceAlongSpline`](#getupvectoratdistancealongspline) | Gives what is up there. |
| [`GetUpVectorAtSplinePoint`](#getupvectoratsplinepoint) | Gives what is up at a point. |
| [`IsClosedLoop`](#isclosedloop) | Tells whether it ends where it begins. |
| [`UpdateSpline`](#updatespline) | Works the path out again after its points changed. |

### AddPoint

Adds a point.

```lua
AddPoint(Point: PathPoint, bUpdateSpline: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Point` | [PathPoint](../structs.md#pathpoint) | the point |
| `bUpdateSpline` | boolean | true to work the path out again |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearSplinePoints

Takes all points away.

```lua
ClearSplinePoints(bUpdateSpline: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bUpdateSpline` | boolean | true to work the path out again |

**Called by** no Blueprint of the game.

*Read in its code.*

### FindDistanceClosestToSplineInputKey

Turns that number into a distance along the path.

```lua
FindDistanceClosestToSplineInputKey(InKey: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `InKey` | number | the number |

**Gives** number

**Called by** 1 function of the game's Blueprints, in `CameraBlendByPath`.

*Read in its code. From the game's own Blueprints that use it.*

### FindInputKeyClosestToWorldLocation

Finds the part of the path nearest to a place, as a number between two points.

```lua
FindInputKeyClosestToWorldLocation(WorldLocation: Vector) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `WorldLocation` | [Vector](../engine/values.md#vector) | the place |

**Gives** number

**Called by** 1 function of the game's Blueprints, in `CameraBlendByPath`.

*Read in its code. From the game's own Blueprints that use it.*

### GetArriveTangentAtSplinePoint

Gives how the path comes to a point.

```lua
GetArriveTangentAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Vector
```

| Takes | Type | |
| --- | --- | --- |
| `PointIndex` | integer | the point, from 0 |
| `CoordinateSpace` | [ESplineCoordinateSpace](../engine/values.md#esplinecoordinatespace) | "Local" or "World" |

**Gives** [Vector](../engine/values.md#vector)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetDistanceAlongSplineAtSplinePoint

Gives how far along the path a point is.

```lua
GetDistanceAlongSplineAtSplinePoint(PointIndex: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `PointIndex` | integer | the point, from 0 |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### GetLeaveTangentAtSplinePoint

Gives how it leaves the point.

```lua
GetLeaveTangentAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Vector
```

| Takes | Type | |
| --- | --- | --- |
| `PointIndex` | integer | the point, from 0 |
| `CoordinateSpace` | [ESplineCoordinateSpace](../engine/values.md#esplinecoordinatespace) | "Local" or "World" |

**Gives** [Vector](../engine/values.md#vector)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetLocationAtDistanceAlongSpline

Gives the place some way along the path.

```lua
GetLocationAtDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace) -> Vector
```

| Takes | Type | |
| --- | --- | --- |
| `Distance` | number | how far along the path |
| `CoordinateSpace` | [ESplineCoordinateSpace](../engine/values.md#esplinecoordinatespace) | "Local" or "World" |

**Gives** [Vector](../engine/values.md#vector)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetLocationAtSplinePoint

Gives the place of a point.

```lua
GetLocationAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Vector
```

| Takes | Type | |
| --- | --- | --- |
| `PointIndex` | integer | the point, from 0 |
| `CoordinateSpace` | [ESplineCoordinateSpace](../engine/values.md#esplinecoordinatespace) | "Local" or "World" |

**Gives** [Vector](../engine/values.md#vector)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetParam1AtDistanceAlongSpline

Gives the first of the eight numbers some way along the path.

```lua
GetParam1AtDistanceAlongSpline(Distance: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Distance` | number | how far along the path |

**Gives** number

**Called by** 1 function of the game's Blueprints, in `CameraBlendByPath`.

*Read in its code. From the game's own Blueprints that use it.*

### GetParam2AtDistanceAlongSpline

Gives the second.

```lua
GetParam2AtDistanceAlongSpline(Distance: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Distance` | number | how far along the path |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### GetParam3AtDistanceAlongSpline

Gives the third.

```lua
GetParam3AtDistanceAlongSpline(Distance: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Distance` | number | how far along the path |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### GetParam4AtDistanceAlongSpline

Gives the fourth.

```lua
GetParam4AtDistanceAlongSpline(Distance: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Distance` | number | how far along the path |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### GetParam5AtDistanceAlongSpline

Gives the fifth.

```lua
GetParam5AtDistanceAlongSpline(Distance: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Distance` | number | how far along the path |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### GetParam6AtDistanceAlongSpline

Gives the sixth.

```lua
GetParam6AtDistanceAlongSpline(Distance: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Distance` | number | how far along the path |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### GetParam7AtDistanceAlongSpline

Gives the seventh.

```lua
GetParam7AtDistanceAlongSpline(Distance: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Distance` | number | how far along the path |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### GetParam8AtDistanceAlongSpline

Gives the eighth.

```lua
GetParam8AtDistanceAlongSpline(Distance: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Distance` | number | how far along the path |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### GetRotationAtDistanceAlongSpline

Gives the direction there.

```lua
GetRotationAtDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace) -> Rotator
```

| Takes | Type | |
| --- | --- | --- |
| `Distance` | number | how far along the path |
| `CoordinateSpace` | [ESplineCoordinateSpace](../engine/values.md#esplinecoordinatespace) | "Local" or "World" |

**Gives** [Rotator](../engine/values.md#rotator)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetRotationAtSplinePoint

Gives the direction at a point.

```lua
GetRotationAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Rotator
```

| Takes | Type | |
| --- | --- | --- |
| `PointIndex` | integer | the point, from 0 |
| `CoordinateSpace` | [ESplineCoordinateSpace](../engine/values.md#esplinecoordinatespace) | "Local" or "World" |

**Gives** [Rotator](../engine/values.md#rotator)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetSplineLength

Gives how long the path is.

```lua
GetSplineLength() -> number
```

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### GetUpVectorAtDistanceAlongSpline

Gives what is up there.

```lua
GetUpVectorAtDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace) -> Vector
```

| Takes | Type | |
| --- | --- | --- |
| `Distance` | number | how far along the path |
| `CoordinateSpace` | [ESplineCoordinateSpace](../engine/values.md#esplinecoordinatespace) | "Local" or "World" |

**Gives** [Vector](../engine/values.md#vector)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetUpVectorAtSplinePoint

Gives what is up at a point.

```lua
GetUpVectorAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Vector
```

| Takes | Type | |
| --- | --- | --- |
| `PointIndex` | integer | the point, from 0 |
| `CoordinateSpace` | [ESplineCoordinateSpace](../engine/values.md#esplinecoordinatespace) | "Local" or "World" |

**Gives** [Vector](../engine/values.md#vector)

**Called by** no Blueprint of the game.

*Read in its code.*

### IsClosedLoop

Tells whether it ends where it begins.

```lua
IsClosedLoop() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateSpline

Works the path out again after its points changed.

```lua
UpdateSpline()
```

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `SplineCurves` | [PathCurves](../structs.md#pathcurves) | the curves of the path: place, direction, size and the 8 free values |  |
| `ReparamStepsPerSegment` | integer | how finely lengths are worked out |  |
| `Duration` | number | how long the whole path takes, in seconds |  |
| `bStationaryEndpoints` | boolean | whether it starts and ends slowly |  |
| `bSplineHasBeenEdited` | boolean | for Unreal's editor |  |
| `bModifiedByConstructionScript` | boolean | for Unreal's editor |  |
| `bInputSplinePointsToConstructionScript` | boolean | for Unreal's editor |  |
| `bDrawDebug` | boolean | for Unreal's editor |  |
| `bUseCustomFindNearest` | boolean | for Unreal's editor |  |
| `bClosedLoop` | boolean | whether the end leads to the beginning |  |
