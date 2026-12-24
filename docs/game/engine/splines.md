# Paths on the map

A *spline* is a line through some points: the way a figure walks, a rail, a flight. Its points are counted from 0, a place on it is given by its distance from the start in centimetres. `CoordinateSpace` is `"World"` for places of the map, or `"Local"` as seen from the thing that has the line.

```lua
-- Walks along a line of the map, 3 metres a second.
local line, gone = nil, 0
infinifusion.tick.on(function(frame)
    local object = unreal.object
    if not line and unreal.gameplay_statics.GetPlayerPawn(0) then
        line = object.find { class = "/Script/Engine.SplineComponent" }[1] or false -- Slow, so only once.
        infinifusion.log("the line:", line)
    end
    if not line then return end
    gone = (gone + 300 * frame.seconds) % object.call(line, "GetSplineLength")
    local at = object.call(line, "GetLocationAtDistanceAlongSpline", gone, "World")
end)
```

## SplineComponent

A line through points. [All its 98 functions](all/Engine.md#splinecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USplineComponent?application_version=4.27). It has the functions of [`PrimitiveComponent`](collision.md#primitivecomponent), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

### Along the line

| Function | What it does | Used |
| --- | --- | ---: |
| `GetSplineLength() -> number` | How long it is. | 16 |
| `GetLocationAtDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace) -> Vector`<br>`GetRotationAtDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace) -> Rotator`<br>`GetTransformAtDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace, bUseScale: boolean) -> Transform` | Where it is after so many centimetres, which way it goes there, or both with its size. | 20 |
| `GetDirectionAtDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace) -> Vector` | Which way it goes there, as a direction of length 1. | 1 |
| `GetTangentAtDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace) -> Vector` | The same with its strength: how hard the line is pulled that way. | 1 |
| `GetUpVectorAtDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace) -> Vector` | Which way its top points there. | 1 |
| `GetTransformAtTime(Time: number, CoordinateSpace: ESplineCoordinateSpace, bUseConstantVelocity: boolean, bUseScale: boolean) -> Transform` | The same by time: 0 is the start, its `Duration` the end. `bUseConstantVelocity` true goes evenly. | 1 |

### Near a place

| Function | What it does | Used |
| --- | --- | ---: |
| `FindLocationClosestToWorldLocation(WorldLocation: Vector, CoordinateSpace: ESplineCoordinateSpace) -> Vector` | The place on the line that is nearest to another. | 6 |
| `FindDirectionClosestToWorldLocation(WorldLocation: Vector, CoordinateSpace: ESplineCoordinateSpace) -> Vector` | Which way the line goes there. | 1 |
| `FindInputKeyClosestToWorldLocation(WorldLocation: Vector) -> number` | Which point that is, as a number between points: 1.5 is half way from point 1 to 2. | 4 |
| `GetLocationAtSplineInputKey(InKey: number, CoordinateSpace: ESplineCoordinateSpace) -> Vector`<br>`GetDistanceAlongSplineAtSplineInputKey(InKey: number) -> number` | The place, or the distance from the start, for such a number. | 2 |

### Its points

| Function | What it does | Used |
| --- | --- | ---: |
| `GetNumberOfSplinePoints() -> integer` | How many it has. | 22 |
| `GetLocationAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Vector`<br>`GetRotationAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Rotator`<br>`GetScaleAtSplinePoint(PointIndex: integer) -> Vector`<br>`GetTransformAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace, bUseScale: boolean) -> Transform` | Where a point is, how it is turned, how large, or all three. | 14 |
| `GetDirectionAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Vector`<br>`GetUpVectorAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Vector` | Which way the line goes there, and where its top points. | 3 |
| `GetArriveTangentAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Vector`<br>`GetLeaveTangentAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Vector` | How the line comes to a point, and how it leaves it. | 3 |
| `GetDistanceAlongSplineAtSplinePoint(PointIndex: integer) -> number` | How far from the start a point is. | 6 |
| `GetSplinePointType(PointIndex: integer) -> ESplinePointType` | How the line goes from there: `"Curve"`, `"Linear"` straight, `"Constant"`, `"CurveClamped"` or `"CurveCustomTangent"`. | 3 |

### Changing it
With `bUpdateSpline` false nothing is worked out until `UpdateSpline`, which is faster for many points.

| Function | What it does | Used |
| --- | --- | ---: |
| `AddSplinePoint(Position: Vector, CoordinateSpace: ESplineCoordinateSpace, bUpdateSpline: boolean)`<br>`AddSplinePointAtIndex(Position: Vector, Index: integer, CoordinateSpace: ESplineCoordinateSpace, bUpdateSpline: boolean)` | One more point at the end, or before another. | 8 |
| `AddPoints(Points: list of SplinePoint, bUpdateSpline: boolean)` | Several at once. | 1 |
| `RemoveSplinePoint(Index: integer, bUpdateSpline: boolean)`<br>`ClearSplinePoints(bUpdateSpline: boolean)` | Takes away one, or all. | 8 |
| `SetLocationAtSplinePoint(PointIndex: integer, InLocation: Vector, CoordinateSpace: ESplineCoordinateSpace, bUpdateSpline: boolean)`<br>`SetRotationAtSplinePoint(PointIndex: integer, InRotation: Rotator, CoordinateSpace: ESplineCoordinateSpace, bUpdateSpline: boolean)`<br>`SetScaleAtSplinePoint(PointIndex: integer, InScaleVector: Vector, bUpdateSpline: boolean)`<br>`SetUpVectorAtSplinePoint(PointIndex: integer, InUpVector: Vector, CoordinateSpace: ESplineCoordinateSpace, bUpdateSpline: boolean)` | Moves or turns a point. | 7 |
| `SetTangentAtSplinePoint(PointIndex: integer, InTangent: Vector, CoordinateSpace: ESplineCoordinateSpace, bUpdateSpline: boolean)`<br>`SetTangentsAtSplinePoint(PointIndex: integer, InArriveTangent: Vector, InLeaveTangent: Vector, CoordinateSpace: ESplineCoordinateSpace, bUpdateSpline: boolean)` | How the line goes through a point; the second gives coming and leaving apart. | 4 |
| `SetSplinePointType(PointIndex: integer, Type: ESplinePointType, bUpdateSpline: boolean)` | How the line goes from there. | 3 |
| `SetClosedLoop(bInClosedLoop: boolean, bUpdateSpline: boolean)`<br>`IsClosedLoop() -> boolean` | Whether its end goes back to its start. | 10 |
| `UpdateSpline()` | Works the line out anew. | 9 |

Values: [`ESplineCoordinateSpace`](values.md#esplinecoordinatespace), [`ESplinePointType`](values.md#esplinepointtype), [`Rotator`](values.md#rotator), [`SplinePoint`](values.md#splinepoint), [`Transform`](values.md#transform), [`Vector`](values.md#vector).

## SplineMeshComponent

A mesh bent along a line. [All its 30 functions](all/Engine.md#splinemeshcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USplineMeshComponent?application_version=4.27). It has the functions of [`StaticMeshComponent`](meshes.md#staticmeshcomponent), [`MeshComponent`](meshes.md#meshcomponent), [`PrimitiveComponent`](collision.md#primitivecomponent), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetStartAndEnd(StartPos: Vector, StartTangent: Vector, EndPos: Vector, EndTangent: Vector, bUpdateMesh: boolean)` | From where to where it goes, and in which direction it starts and ends. | 1 |
| `GetStartPosition() -> Vector`<br>`GetStartTangent() -> Vector`<br>`GetEndPosition() -> Vector`<br>`GetEndTangent() -> Vector` | The same, to read. | 1 |
| `SetStartRoll(StartRoll: number, bUpdateMesh: boolean)`<br>`SetEndRoll(EndRoll: number, bUpdateMesh: boolean)` | How far it is turned around the line at both ends, in radians. | 1 |
| `SetForwardAxis(InForwardAxis: ESplineMeshAxis, bUpdateMesh: boolean)` | Which side of the mesh goes along the line. | 1 |
| `SetSplineUpDir(InSplineUpDir: Vector, bUpdateMesh: boolean)` | Where its top points. | 1 |
| `UpdateMesh()` | Works it out anew after changes with `bUpdateMesh` false. | 1 |

Values: [`ESplineMeshAxis`](values.md#esplinemeshaxis), [`Vector`](values.md#vector).
