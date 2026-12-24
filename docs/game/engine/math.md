# Maths

Positions, turns, colours and smooth movement, under `unreal.math`. Many of these functions exist only because a Blueprint has no operators. A script writes `a + b` itself, about a hundred times faster than a call. The ones worth a call are those for turns and transforms, colours, and movement that eases in and out.

What the values are:

| Value | A table such as | |
| --- | --- | --- |
| Vector | `{ X = 100, Y = 0, Z = 50 }` | A place or a direction. One unit is a centimetre. X points forward, Y to the right, Z up |
| Vector2D | `{ X = 0, Y = 0 }` | A place on the screen or in a menu, from the top left corner |
| Rotator | `{ Pitch = 0, Yaw = 90, Roll = 0 }` | A turn in degrees: Yaw to the right, Pitch up, Roll to the side |
| Transform | `{ Translation = {…}, Rotation = {…}, Scale3D = {…} }` | Place, turn and size together. `Rotation` is a quaternion, so make one with `MakeTransform`, which takes a Rotator |
| LinearColor | `{ R = 1, G = 0.5, B = 0, A = 1 }` | 0 to 1; above 1 glows. `A` is how solid it is |

What a table leaves out is 0. A size of 0 makes a thing vanish, so write the scale.

```lua
-- A place 3 metres in front of the player.
infinifusion.tick.on(function()
    local player = unreal.gameplay_statics.GetPlayerPawn(0)
    if not player then return end
    local at, ahead = unreal.object.call(player, "K2_GetActorLocation"), unreal.object.call(player, "GetActorForwardVector")
    local place = { X = at.X + ahead.X * 300, Y = at.Y + ahead.Y * 300, Z = at.Z }
end)
```

## KismetMathLibrary

The maths library, `unreal.math`. [All its 672 functions](all/Engine.md#kismetmathlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetMathLibrary?application_version=4.27).

### Movement that eases
Call these each frame with the frame's seconds, and give them back their last answer:

```lua
local shown = 0
infinifusion.tick.on(function(frame)
    shown = unreal.math.FInterpTo(shown, 100, frame.seconds, 5) -- About a second to get near 100.
end)
```

| Function | What it does | Used |
| --- | --- | ---: |
| `FInterpTo(Current: number, target: number, DeltaTime: number, InterpSpeed: number) -> number`<br>`VInterpTo(Current: Vector, target: Vector, DeltaTime: number, InterpSpeed: number) -> Vector`<br>`Vector2DInterpTo(Current: Vector2D, target: Vector2D, DeltaTime: number, InterpSpeed: number) -> Vector2D`<br>`RInterpTo(Current: Rotator, target: Rotator, DeltaTime: number, InterpSpeed: number) -> Rotator` | Goes from `Current` towards `target`: fast while far away, slower as it comes near. `InterpSpeed` 5 is nearly there after a second, 10 after half of one. 0 jumps to the target. | 411 |
| `FInterpTo_Constant(Current: number, target: number, DeltaTime: number, InterpSpeed: number) -> number`<br>`VInterpTo_Constant(Current: Vector, target: Vector, DeltaTime: number, InterpSpeed: number) -> Vector`<br>`Vector2DInterpTo_Constant(Current: Vector2D, target: Vector2D, DeltaTime: number, InterpSpeed: number) -> Vector2D`<br>`RInterpTo_Constant(Current: Rotator, target: Rotator, DeltaTime: number, InterpSpeed: number) -> Rotator` | The same at an even pace: `InterpSpeed` is how much it moves in a second, in units or degrees. | 13 |
| `Lerp(A: number, B: number, Alpha: number) -> number`<br>`VLerp(A: Vector, B: Vector, Alpha: number) -> Vector`<br>`LinearColorLerp(A: LinearColor, B: LinearColor, Alpha: number) -> LinearColor` | The mix of `A` and `B`: `Alpha` 0 is all `A`, 0.5 the middle, 1 all `B`. | 53 |
| `RLerp(A: Rotator, B: Rotator, Alpha: number, bShortestPath: boolean) -> Rotator` | The same for two turns. With `bShortestPath` it takes the shorter way round. | 11 |
| `TLerp(A: Transform, B: Transform, Alpha: number, InterpMode: ELerpInterpolationMode) -> Transform` | The same for place, turn and size together. `InterpMode` says how the turn goes: `"QuatInterp"` the shortest way, `"EulerInterp"` angle by angle. | 4 |
| `Ease(A: number, B: number, Alpha: number, EasingFunc: EEasingFunc, BlendExp: number, Steps: integer) -> number`<br>`VEase(A: Vector, B: Vector, Alpha: number, EasingFunc: EEasingFunc, BlendExp: number, Steps: integer) -> Vector`<br>`REase(A: Rotator, B: Rotator, Alpha: number, bShortestPath: boolean, EasingFunc: EEasingFunc, BlendExp: number, Steps: integer) -> Rotator`<br>`TEase(A: Transform, B: Transform, Alpha: number, EasingFunc: EEasingFunc, BlendExp: number, Steps: integer) -> Transform` | Like `Lerp`, but not evenly: `EasingFunc` gives the curve, such as `"SinusoidalInOut"`, `"EaseOut"` or `"ExpoIn"`. *In* starts slowly, *Out* ends slowly. `BlendExp` is how strong `"EaseIn"`, `"EaseOut"` and `"EaseInOut"` are (2 is usual); `Steps` counts only for `"Step"`. | 146 |
| `FInterpEaseInOut(A: number, B: number, Alpha: number, Exponent: number) -> number` | `Ease` with `"EaseInOut"`. | 1 |
| `MapRangeClamped(Value: number, InRangeA: number, InRangeB: number, OutRangeA: number, OutRangeB: number) -> number` | Where `Value` lies between `InRangeA` and `InRangeB`, laid on the range from `OutRangeA` to `OutRangeB`: `MapRangeClamped(5, 0, 10, 0, 1)` is 0.5. What lies outside gives the nearer end. | 2 |
| `MapRangeUnclamped(Value: number, InRangeA: number, InRangeB: number, OutRangeA: number, OutRangeB: number) -> number` | The same, but a value outside goes on in a straight line. | 2 |

### Places and directions

| Function | What it does | Used |
| --- | --- | ---: |
| `Vector_Distance(v1: Vector, v2: Vector) -> number` | How far two places are from each other, in centimetres. | 30 |
| `Vector_DistanceSquared(v1: Vector, v2: Vector) -> number` | The square of it. Enough to compare two distances. | 4 |
| `VSize(A: Vector) -> number`<br>`VSize2D(A: Vector2D) -> number` | How long a vector is. | 89 |
| `VSizeXY(A: Vector) -> number` | How long it is on the ground, without its height. | 17 |
| `VSizeSquared(A: Vector) -> number` | The square of its length. | 8 |
| `Normal(A: Vector, Tolerance: number) -> Vector`<br>`Normal2D(A: Vector2D) -> Vector2D`<br>`NormalSafe2D(A: Vector2D, Tolerance: number) -> Vector2D` | The same direction with length 1. A vector shorter than `Tolerance` gives 0. | 131 |
| `Vector_Normal2D(A: Vector, Tolerance: number) -> Vector` | The direction on the ground, with length 1 and `Z` 0. | 7 |
| `Vector_NormalUnsafe(A: Vector) -> Vector` | `Normal` without its check: a vector of length 0 gives no usable number. | 2 |
| `Dot_VectorVector(A: Vector, B: Vector) -> number`<br>`DotProduct2D(A: Vector2D, B: Vector2D) -> number` | The dot product. For two directions of length 1: 1 when they are the same, 0 at a right angle, -1 when they are opposite. `DegAcos` makes the angle of it. | 92 |
| `Cross_VectorVector(A: Vector, B: Vector) -> Vector`<br>`CrossProduct2D(A: Vector2D, B: Vector2D) -> number` | The cross product: the direction at a right angle to both. In 2D its sign tells whether `B` lies on one side of `A` or on the other. | 15 |
| `FindLookAtRotation(Start: Vector, target: Vector) -> Rotator` | The turn with which something at `Start` looks at `target`. | 76 |
| `Conv_VectorToRotator(InVec: Vector) -> Rotator` | The turn that points along a direction. Its Roll is 0. | 4 |
| `Conv_RotatorToVector(InRot: Rotator) -> Vector`<br>`GetForwardVector(InRot: Rotator) -> Vector` | The direction a turn points to: its front. | 58 |
| `GetRightVector(InRot: Rotator) -> Vector`<br>`GetUpVector(InRot: Rotator) -> Vector` | The right side and the top of a turn. | 54 |
| `GetAxes(A: Rotator) -> X: Vector, Y: Vector, Z: Vector` | All three at once: front, right, up. | 26 |
| `RotateAngleAxis(InVect: Vector, AngleDeg: number, Axis: Vector) -> Vector` | Turns a vector by `AngleDeg` degrees around `Axis`. | 16 |
| `GreaterGreater_VectorRotator(A: Vector, B: Rotator) -> Vector` | Turns a vector: `{ X = 100 }` becomes 100 to the front of that turn. | 44 |
| `LessLess_VectorRotator(A: Vector, B: Rotator) -> Vector` | Turns it back: what is the vector, seen from something with that turn? | 7 |
| `ProjectPointOnToPlane(Point: Vector, PlaneBase: Vector, PlaneNormal: Vector) -> Vector` | The nearest place on a plane, which is given by one of its places and the direction that stands on it. | 6 |
| `ProjectVectorOnToPlane(V: Vector, PlaneNormal: Vector) -> Vector` | What is left of a direction along a plane. | 1 |
| `LinePlaneIntersection_OriginNormal(LineStart: Vector, LineEnd: Vector, PlaneOrigin: Vector, PlaneNormal: Vector) -> boolean, T: number, Intersection: Vector` | Whether a line meets a plane, how far along the line (0 to 1), and where. | 1 |
| `IsPointInBoxWithTransform(Point: Vector, BoxWorldTransform: Transform, BoxExtent: Vector) -> boolean` | Whether a place is inside a box that stands somewhere, turned. `BoxExtent` is half its size. | 11 |
| `GetMaxElement(A: Vector) -> number`<br>`GetMinElement(A: Vector) -> number` | The largest or smallest of the three numbers. | 13 |
| `Vector_GetAbs(A: Vector) -> Vector` | The vector without minus signs. | 2 |
| `Vector_IsNearlyZero(A: Vector, Tolerance: number) -> boolean` | Whether all three numbers are nearly 0. | 2 |
| `Vector_Up() -> Vector`<br>`Vector_Down() -> Vector`<br>`Vector_One() -> Vector` | `{ Z = 1 }`, `{ Z = -1 }` and `{ X = 1, Y = 1, Z = 1 }`. | 8 |

### Turns

| Function | What it does | Used |
| --- | --- | ---: |
| `MakeRotator(Roll: number, Pitch: number, Yaw: number) -> Rotator`<br>`BreakRotator(InRot: Rotator) -> Roll: number, Pitch: number, Yaw: number` | A turn from its three angles, and the angles of a turn. Mind the order: Roll, Pitch, Yaw. | 178 |
| `ComposeRotators(A: Rotator, B: Rotator) -> Rotator` | Both turns one after the other, first `A`, then `B`. Adding the angles is not the same. | 42 |
| `NormalizedDeltaRotator(A: Rotator, B: Rotator) -> Rotator` | How far to turn from `B` to `A`, each angle from -180 to 180. | 6 |
| `NegateRotator(A: Rotator) -> Rotator` | The turn that undoes this one. | 13 |
| `Multiply_RotatorFloat(A: Rotator, B: number) -> Rotator` | The turn with its three angles multiplied. | 4 |
| `NormalizeAxis(Angle: number) -> number` | An angle as one from -180 to 180: 270 is -90. | 2 |
| `ClampAngle(AngleDegrees: number, MinAngleDegrees: number, MaxAngleDegrees: number) -> number` | Keeps an angle between two others, by the nearer one. | 1 |
| `RotatorFromAxisAndAngle(Axis: Vector, Angle: number) -> Rotator` | The turn by so many degrees around an axis. | 14 |
| `MakeRotFromXY(X: Vector, Y: Vector) -> Rotator`<br>`MakeRotFromXZ(X: Vector, Z: Vector) -> Rotator`<br>`MakeRotFromYX(Y: Vector, X: Vector) -> Rotator`<br>`MakeRotFromYZ(Y: Vector, Z: Vector) -> Rotator`<br>`MakeRotFromZX(Z: Vector, X: Vector) -> Rotator`<br>`MakeRotFromZY(Z: Vector, Y: Vector) -> Rotator` | The turn of a thing by two of its directions: X is its front, Y its right, Z its top. The first one is kept exactly, the second as well as it can be. To stand something on a slope, take `MakeRotFromZX(slope, front)`. | 110 |
| `MakeRotFromZ(Z: Vector) -> Rotator` | The turn whose top points this way. Where its front points is not said. | 1 |
| `MakeRotationFromAxes(Forward: Vector, Right: Vector, Up: Vector) -> Rotator` | The turn by all three. | 1 |

### Place, turn and size together

| Function | What it does | Used |
| --- | --- | ---: |
| `MakeTransform(Location: Vector, Rotation: Rotator, Scale: Vector) -> Transform`<br>`BreakTransform(InTransform: Transform) -> Location: Vector, Rotation: Rotator, Scale: Vector` | One from the three, and the three from one. The second gives a Rotator. | 1408 |
| `ComposeTransforms(A: Transform, B: Transform) -> Transform` | Both one after the other: what `A` is inside `B`. For a thing held by a hand, `A` is how it lies in the hand and `B` where the hand is. | 36 |
| `MakeRelativeTransform(A: Transform, RelativeTo: Transform) -> Transform` | The other way round: `A`, seen from `RelativeTo`. | 1 |
| `ConvertTransformToRelative(Transform: Transform, ParentTransform: Transform) -> Transform` | Unreal's inputs are the wrong way round here: it gives `ParentTransform`, seen from `Transform`. Take `MakeRelativeTransform`. | 1 |
| `InvertTransform(T: Transform) -> Transform` | The transform that undoes this one. | 14 |
| `TransformLocation(T: Transform, Location: Vector) -> Vector`<br>`TransformDirection(T: Transform, Direction: Vector) -> Vector`<br>`TransformRotation(T: Transform, Rotation: Rotator) -> Rotator` | A place, a direction or a turn given from something's point of view, in the world. A direction does not change its length. | 29 |
| `InverseTransformLocation(T: Transform, Location: Vector) -> Vector`<br>`InverseTransformDirection(T: Transform, Direction: Vector) -> Vector` | A place or a direction of the world, from something's point of view: `Y` above 0 is to its right. | 17 |
| `Conv_VectorToTransform(InLocation: Vector) -> Transform` | A transform at this place, not turned, in its normal size. | 1 |

### Colours

| Function | What it does | Used |
| --- | --- | ---: |
| `MakeColor(R: number, G: number, B: number, A: number) -> LinearColor`<br>`BreakColor(InColor: LinearColor) -> R: number, G: number, B: number, A: number` | A colour from red, green, blue and alpha, and back. | 18 |
| `HSVToRGB(H: number, S: number, V: number, A: number) -> LinearColor` | A colour by hue (0 to 360), saturation and brightness. | 1 |
| `Conv_ColorToLinearColor(InColor: Color) -> LinearColor`<br>`Conv_LinearColorToColor(InLinearColor: LinearColor, InUseSRGB: boolean) -> Color` | Between a LinearColor and the kind with whole numbers from 0 to 255 (`Color`). `InUseSRGB` true is what a screen shows. | 8 |
| `Conv_VectorToLinearColor(InVec: Vector) -> LinearColor`<br>`Conv_LinearColorToVector(InLinearColor: LinearColor) -> Vector` | A vector's three numbers as red, green and blue, and back. | 25 |
| `Add_LinearColorLinearColor(A: LinearColor, B: LinearColor) -> LinearColor`<br>`Multiply_LinearColorFloat(A: LinearColor, B: number) -> LinearColor`<br>`Multiply_LinearColorLinearColor(A: LinearColor, B: LinearColor) -> LinearColor` | Each part by itself. | 9 |

### Chance
Lua's own `math.random` does it as well.

| Function | What it does | Used |
| --- | --- | ---: |
| `RandomInteger(Max: integer) -> integer` | A whole number from 0 to `Max` - 1. 0 for a `Max` of 0. | 178 |
| `RandomIntegerInRange(Min: integer, Max: integer) -> integer` | A whole number from `Min` to `Max`, both included. | 107 |
| `RandomFloat() -> number` | A number from 0 to 1. | 2 |
| `RandomFloatInRange(Min: number, Max: number) -> number` | A number between the two. | 45 |
| `RandomBool() -> boolean` | True half of the time. | 25 |
| `RandomBoolWithWeight(Weight: number) -> boolean` | True so often: 0.3 is 30%. | 3 |
| `RandomUnitVector() -> Vector` | A direction by chance. | 1 |
| `RandomPointInBoundingBox(Origin: Vector, BoxExtent: Vector) -> Vector` | A place in a box. `Origin` is its middle, `BoxExtent` half its size. | 1 |
| `MakeRandomStream(InitialSeed: integer) -> RandomStream`<br>`RandomFloatInRangeFromStream(Min: number, Max: number, Stream: RandomStream) -> number` | Numbers that come in the same order each time, by a starting number. A script keeps no stream: each call would start again from the one it is given. | 4 |

### Date and time

| Function | What it does | Used |
| --- | --- | ---: |
| `Now() -> DateTime` | The computer's date and time, as text: `2026.12.23-15.44.39`. | 1 |
| `BreakDateTime(InDateTime: DateTime) -> Year: integer, Month: integer, Day: integer, Hour: integer, Minute: integer, second: integer, Millisecond: integer` | Year, month, day, hour, minute, second and millisecond of it. | 3 |
| `Greater_DateTimeDateTime(A: DateTime, B: DateTime) -> boolean` | Whether `A` is later than `B`. | 1 |
| `GetTotalSeconds(A: Timespan) -> number` | A length of time in seconds. | 7 |

### Rounding and limits

| Function | What it does | Used |
| --- | --- | ---: |
| `FTrunc(A: number) -> integer` | Drops what is behind the point: -1.6 becomes -1. | 80 |
| `FFloor(A: number) -> integer`<br>`FCeil(A: number) -> integer` | The next whole number down, or up: Lua's `math.floor` and `math.ceil`. | 13 |
| `Round(A: number) -> integer` | The nearest whole number. | 19 |
| `Clamp(Value: integer, Min: integer, Max: integer) -> integer`<br>`FClamp(Value: number, Min: number, Max: number) -> number` | Keeps a number between `Min` and `Max`. | 209 |
| `Max(A: integer, B: integer) -> integer`<br>`FMax(A: number, B: number) -> number`<br>`Min(A: integer, B: integer) -> integer`<br>`FMin(A: number, B: number) -> number` | The larger or the smaller one: Lua's `math.max` and `math.min`. | 219 |
| `MaxOfFloatArray(FloatArray: list of number) -> IndexOfMaxValue: integer, MaxValue: number`<br>`MinOfFloatArray(FloatArray: list of number) -> IndexOfMinValue: integer, MinValue: number`<br>`MinOfIntArray(IntArray: list of integer) -> IndexOfMinValue: integer, MinValue: integer` | The place of the largest or smallest number in a list, counted from 0, and the number. | 8 |
| `InRange_FloatFloat(Value: number, Min: number, Max: number, InclusiveMin: boolean, InclusiveMax: boolean) -> boolean`<br>`InRange_IntInt(Value: integer, Min: integer, Max: integer, InclusiveMin: boolean, InclusiveMax: boolean) -> boolean` | Whether a number lies between two others. The last two inputs say whether the ends count. | 7 |
| `Abs(A: number) -> number`<br>`Abs_Int(A: integer) -> integer` | Without its minus sign: Lua's `math.abs`. | 59 |
| `Square(A: number) -> number`<br>`Sqrt(A: number) -> number`<br>`MultiplyMultiply_FloatFloat(Base: number, Exp: number) -> number` | `a * a`, `math.sqrt(a)` and `a ^ b`. | 13 |
| `FMod(Dividend: number, Divisor: number) -> integer, Remainder: number` | How often one number goes into the other, and what is left. | 2 |

### Angles

| Function | What it does | Used |
| --- | --- | ---: |
| `Sin(A: number) -> number`<br>`Cos(A: number) -> number`<br>`Acos(A: number) -> number`<br>`Atan2(Y: number, X: number) -> number` | With radians, as Lua's `math.sin` and the others. | 11 |
| `DegSin(A: number) -> number`<br>`DegCos(A: number) -> number`<br>`DegTan(A: number) -> number`<br>`DegAsin(A: number) -> number`<br>`DegAcos(A: number) -> number`<br>`DegAtan(A: number) -> number`<br>`DegAtan2(Y: number, X: number) -> number` | The same with degrees. | 77 |
| `RadiansToDegrees(A: number) -> number` | Lua's `math.deg`. | 4 |
| `GetPI() -> number` | Lua's `math.pi`. | 5 |

### What a script writes itself

| Function | What it does | Used |
| --- | --- | ---: |
| `Add_IntInt(A: integer, B: integer) -> integer`<br>`Add_FloatFloat(A: number, B: number) -> number`<br>`Add_ByteByte(A: integer, B: integer) -> integer`<br>`Subtract_IntInt(A: integer, B: integer) -> integer`<br>`Subtract_FloatFloat(A: number, B: number) -> number`<br>`Subtract_ByteByte(A: integer, B: integer) -> integer`<br>`Multiply_IntInt(A: integer, B: integer) -> integer`<br>`Multiply_FloatFloat(A: number, B: number) -> number`<br>`Multiply_IntFloat(A: integer, B: number) -> number`<br>`Divide_FloatFloat(A: number, B: number) -> number` | `a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0. | 5220 |
| `Divide_IntInt(A: integer, B: integer) -> integer`<br>`Divide_ByteByte(A: integer, B: integer) -> integer` | `a // b`. Unreal rounds towards 0, Lua down: they differ below 0. | 92 |
| `Percent_IntInt(A: integer, B: integer) -> integer`<br>`Percent_ByteByte(A: integer, B: integer) -> integer`<br>`Percent_FloatFloat(A: number, B: number) -> number` | `a % b`, the rest of a division. Below 0, Unreal's rest is below 0 too and Lua's is not. | 124 |
| `Add_VectorVector`, `Add_VectorFloat`, `Subtract_VectorVector`, `Subtract_VectorFloat`, `Multiply_VectorVector`, `Multiply_VectorFloat`, `Multiply_VectorInt`, `Divide_VectorVector`, `Divide_VectorFloat`, `Divide_VectorInt` | Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`. | 521 |
| `Add_Vector2DVector2D(A: Vector2D, B: Vector2D) -> Vector2D`<br>`Subtract_Vector2DVector2D(A: Vector2D, B: Vector2D) -> Vector2D`<br>`Multiply_Vector2DVector2D(A: Vector2D, B: Vector2D) -> Vector2D`<br>`Multiply_Vector2DFloat(A: Vector2D, B: number) -> Vector2D`<br>`Divide_Vector2DFloat(A: Vector2D, B: number) -> Vector2D` | The same with two numbers. | 37 |
| `NegateVector(A: Vector) -> Vector` | The opposite direction: `{ X = -a.X, Y = -a.Y, Z = -a.Z }`. | 3 |
| `MakeVector(X: number, Y: number, Z: number) -> Vector`<br>`MakeVector2D(X: number, Y: number) -> Vector2D`<br>`MakeVector4(X: number, Y: number, Z: number, W: number) -> Vector4`<br>`Set2D(A: Vector2D, X: number, Y: number) -> A: Vector2D`<br>`Conv_FloatToVector(InFloat: number) -> Vector` | A table: `{ X = 1, Y = 2, Z = 3 }`. | 644 |
| `BreakVector(InVec: Vector) -> X: number, Y: number, Z: number`<br>`BreakVector2D(InVec: Vector2D) -> X: number, Y: number` | `v.X, v.Y, v.Z`. | 475 |
| `MakeBox(Min: Vector, Max: Vector) -> Box` | A box by its lowest and its highest corner: `{ Min = …, Max = …, IsValid = 1 }`. | 3 |
| `EqualEqual_IntInt(A: integer, B: integer) -> boolean`<br>`EqualEqual_FloatFloat(A: number, B: number) -> boolean`<br>`EqualEqual_ByteByte(A: integer, B: integer) -> boolean`<br>`EqualEqual_BoolBool(A: boolean, B: boolean) -> boolean`<br>`EqualEqual_NameName(A: name, B: name) -> boolean`<br>`EqualEqual_ObjectObject(A: Object, B: Object) -> boolean`<br>`EqualEqual_ClassClass(A: class of Object, B: class of Object) -> boolean` | `a == b`. Objects and classes are paths in a script, so this is a comparison of texts. A name has no case in Unreal, but has in Lua. | 3093 |
| `NotEqual_IntInt(A: integer, B: integer) -> boolean`<br>`NotEqual_FloatFloat(A: number, B: number) -> boolean`<br>`NotEqual_ByteByte(A: integer, B: integer) -> boolean`<br>`NotEqual_BoolBool(A: boolean, B: boolean) -> boolean`<br>`NotEqual_NameName(A: name, B: name) -> boolean`<br>`NotEqual_ObjectObject(A: Object, B: Object) -> boolean` | `a ~= b`. | 3109 |
| `Less_IntInt`, `Less_FloatFloat`, `Less_ByteByte`, `LessEqual_IntInt`, `LessEqual_FloatFloat`, `LessEqual_ByteByte`, `Greater_IntInt`, `Greater_FloatFloat`, `Greater_ByteByte`, `GreaterEqual_IntInt`, `GreaterEqual_FloatFloat`, `GreaterEqual_ByteByte` | `a < b`, `a <= b`, `a > b`, `a >= b`. | 5418 |
| `NearlyEqual_FloatFloat(A: number, B: number, ErrorTolerance: number) -> boolean`<br>`EqualEqual_VectorVector(A: Vector, B: Vector, ErrorTolerance: number) -> boolean`<br>`EqualEqual_Vector2DVector2D(A: Vector2D, B: Vector2D, ErrorTolerance: number) -> boolean`<br>`EqualEqual_RotatorRotator(A: Rotator, B: Rotator, ErrorTolerance: number) -> boolean`<br>`NearlyEqual_TransformTransform(A: Transform, B: Transform, LocationTolerance: number, RotationTolerance: number, Scale3DTolerance: number) -> boolean` | Whether two are the same but for a small difference, `ErrorTolerance`. | 57 |
| `NotEqual_VectorVector(A: Vector, B: Vector, ErrorTolerance: number) -> boolean`<br>`NotEqual_Vector4Vector4(A: Vector4, B: Vector4, ErrorTolerance: number) -> boolean`<br>`NotEqual_RotatorRotator(A: Rotator, B: Rotator, ErrorTolerance: number) -> boolean` | Whether they differ by more than that. | 13 |
| `EqualExactly_VectorVector(A: Vector, B: Vector) -> boolean`<br>`EqualEqual_TransformTransform(A: Transform, B: Transform) -> boolean` | Whether two are the same to the last digit. | 5 |
| `BooleanAND(A: boolean, B: boolean) -> boolean`<br>`BooleanOR(A: boolean, B: boolean) -> boolean`<br>`BooleanXOR(A: boolean, B: boolean) -> boolean`<br>`BooleanNAND(A: boolean, B: boolean) -> boolean`<br>`BooleanNOR(A: boolean, B: boolean) -> boolean`<br>`Not_PreBool(A: boolean) -> boolean` | `a and b`, `a or b`, `a ~= b`, `not (a and b)`, `not (a or b)`, `not a`. | 2887 |
| `And_IntInt(A: integer, B: integer) -> integer`<br>`Or_IntInt(A: integer, B: integer) -> integer`<br>`Xor_IntInt(A: integer, B: integer) -> integer`<br>`Not_Int(A: integer) -> integer` | The bits of whole numbers: `a & b`, `a \| b`, `a ~ b`, `~a`. | 22 |
| `SelectInt`, `SelectFloat`, `SelectString`, `SelectVector`, `SelectRotator`, `SelectTransform`, `SelectColor`, `SelectClass` | One of two: `pick and a or b`. | 758 |
| `Conv_IntToFloat(inInt: integer) -> number`<br>`Conv_ByteToFloat(InByte: integer) -> number`<br>`Conv_ByteToInt(InByte: integer) -> integer`<br>`Conv_IntToByte(inInt: integer) -> integer`<br>`Conv_IntToBool(inInt: integer) -> boolean`<br>`Conv_BoolToInt(InBool: boolean) -> integer`<br>`Conv_BoolToByte(InBool: boolean) -> integer`<br>`Conv_BoolToFloat(InBool: boolean) -> number` | Between kinds of numbers. A script needs none of them: a call takes the number and makes it fit. | 1155 |

Values: [`Box`](values.md#box), [`Color`](values.md#color), [`DateTime`](values.md#datetime), [`EEasingFunc`](values.md#eeasingfunc), [`ELerpInterpolationMode`](values.md#elerpinterpolationmode), [`LinearColor`](values.md#linearcolor), [`RandomStream`](values.md#randomstream), [`Rotator`](values.md#rotator), [`Timespan`](values.md#timespan), [`Transform`](values.md#transform), [`Vector`](values.md#vector), [`Vector2D`](values.md#vector2d), [`Vector4`](values.md#vector4).
