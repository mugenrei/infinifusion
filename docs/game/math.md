# Places, rotations and numbers

`smtvv.math`, the game's `BPL_Math`.

Sums the game's Blueprints share. The engine's own are in `unreal.class("/Script/Engine.KismetMathLibrary")`.

| Function | What it does |
| --- | --- |
| [`BreakRotToAxisAndAngle`](#breakrottoaxisandangle) | Splits a rotation into an axis and an angle in degrees. |
| [`CalcCloserValue`](#calccloservalue) | Moves a number a step to another. |
| [`CalcNearestPointOnLineSegment`](#calcnearestpointonlinesegment) | Finds the point of a line that is nearest to a place, and how far it is. |
| [`CalcNearestPointOnSpline`](#calcnearestpointonspline) | Finds the point of a curve that is nearest to a place. |
| [`GetDigitLength`](#getdigitlength) | Tells how many digits a number has. |
| [`GetWeightedRandom`](#getweightedrandom) | Draws from a list by weights, and gives the place of the one drawn, from 0. |
| [`IsInsideOrientedBox2D`](#isinsideorientedbox2d) | Tells whether a point is inside a turned rectangle. |
| [`IsInsideOrientedBox3D`](#isinsideorientedbox3d) | Tells whether a place is inside a turned box. |
| [`IsLeft2D`](#isleft2d) | Tells whether a point lies ahead in the direction of a line: above 0 ahead, 0 beside its start, below 0 behind. |
| [`LineToLineIntersection`](#linetolineintersection) | Tells whether two lines cross on the ground, and where. |
| [`MakeNormalFromTrianglePoints`](#makenormalfromtrianglepoints) | Tells which way a triangle faces. |
| [`MakeRelativeTransform`](#makerelativetransform) | Gives a place as seen from another. |
| [`MakeRotFromAtoB`](#makerotfromatob) | Gives the rotation that turns one direction into another. |
| [`QuadraticFormula`](#quadraticformula) | Solves a · x² + b · x + c = 0. |
| [`SortActorsByKey`](#sortactorsbykey) | Sorts objects by a number for each. If the two lists are not equally long, it gives an empty list. |
| [`SplitDigit`](#splitdigit) | Splits a number into its digits. |

### BreakRotToAxisAndAngle

Splits a rotation into an axis and an angle in degrees.

```lua
smtvv.math.BreakRotToAxisAndAngle(Rotator: Rotator) -> Axis: Vector, Angle: number
```

| Takes | Type | |
| --- | --- | --- |
| `Rotator` | [Rotator](engine/values.md#rotator) | the rotation |

**Gives** `Axis` ([Vector](engine/values.md#vector)), `Angle` (number)

In the game: `BreakRotToAxisAndAngle({Pitch = 0, Roll = 0, Yaw = 90})` gave `{X = 0, Y = -0, Z = 1}, 90` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`, `CharaLegComponent`, `CharaSlopeAdapterComponent`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CalcCloserValue

Moves a number a step to another.

```lua
smtvv.math.CalcCloserValue(CurrentValue: number, TargetValue: number, DeltaValue: number) -> OutValue: number, bMatched: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `CurrentValue` | number | the number now |
| `TargetValue` | number | the number it goes to |
| `DeltaValue` | number | the step |

**Gives** the new number, and whether it is there

In the game: `CalcCloserValue(0.5, 0.5, 0.5)` gave `0.5, true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CalcNearestPointOnLineSegment

Finds the point of a line that is nearest to a place, and how far it is.

```lua
smtvv.math.CalcNearestPointOnLineSegment(Point: Vector, SegmentPoint0: Vector, SegmentPoint1: Vector) -> OutPoint: Vector, OutDistance: number
```

| Takes | Type | |
| --- | --- | --- |
| `Point` | [Vector](engine/values.md#vector) | the place |
| `SegmentPoint0` | [Vector](engine/values.md#vector) | the line's start |
| `SegmentPoint1` | [Vector](engine/values.md#vector) | the line's end |

**Gives** `OutPoint` ([Vector](engine/values.md#vector)), `OutDistance` (number)

In the game: `CalcNearestPointOnLineSegment({X = 1, Y = 2, Z = 3}, {X = 1, Y = 2, Z = 3}, {X = 1, …)` gave `{X = 1, Y = 2, Z = 3}, 0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CalcNearestPointOnSpline

Finds the point of a curve that is nearest to a place.

```lua
smtvv.math.CalcNearestPointOnSpline(Spline: SplineComponent, Point: Vector) -> Vector
```

| Takes | Type | |
| --- | --- | --- |
| `Spline` | SplineComponent | the curve |
| `Point` | [Vector](engine/values.md#vector) | the place |

**Gives** [Vector](engine/values.md#vector)

**Called by** 1 function of the game's Blueprints, in `BP_LineGraphSE`.

*From the game's own Blueprints that use it.*

### GetDigitLength

Tells how many digits a number has.

```lua
smtvv.math.GetDigitLength(Num: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Num` | integer | the number |

**Gives** integer

In the game: `GetDigitLength(1)` gave `1` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_BtlNumericalValue`, `WB_MakkaWindowNumber`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetWeightedRandom

Draws from a list by weights, and gives the place of the one drawn, from 0.

```lua
smtvv.math.GetWeightedRandom(WeightArray: list of integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `WeightArray` | list of integer | the weights, such as `{70, 20, 10}` |

**Gives** integer

```lua
local which = smtvv.math.GetWeightedRandom({70, 20, 10})
```

In the game: `GetWeightedRandom({1, 2})` gave `1` on the map; `GetWeightedRandom({1, 2})` gave `0` in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsInsideOrientedBox2D

Tells whether a point is inside a turned rectangle.

```lua
smtvv.math.IsInsideOrientedBox2D(Center: Vector2D, Extent: Vector2D, RotateZ: number, target: Vector2D) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Center` | [Vector2D](engine/values.md#vector2d) | its middle |
| `Extent` | [Vector2D](engine/values.md#vector2d) | half its size |
| `RotateZ` | number | its turn in degrees |
| `target` | [Vector2D](engine/values.md#vector2d) | the point |

**Gives** boolean

In the game: `IsInsideOrientedBox2D({X = 1, Y = 2}, {X = 1, Y = 2}, 0.5, {X = 1, Y = 2})` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsInsideOrientedBox3D

Tells whether a place is inside a turned box.

```lua
smtvv.math.IsInsideOrientedBox3D(Transform: Transform, Extent: Vector, target: Vector) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Transform` | [Transform](engine/values.md#transform) | the box's middle and turn |
| `Extent` | [Vector](engine/values.md#vector) | half its size |
| `target` | [Vector](engine/values.md#vector) | the place |

**Gives** boolean

In the game: `IsInsideOrientedBox3D({Rotation = {W = 1, X = 0, Y = 0, Z = 0}, Scale3D = {X = 1, …)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsLeft2D

Tells whether a point lies ahead in the direction of a line: above 0 ahead, 0 beside its start, below 0 behind.

```lua
smtvv.math.IsLeft2D(v1: Vector2D, v2: Vector2D, target: Vector2D) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `v1` | [Vector2D](engine/values.md#vector2d) | the line's start |
| `v2` | [Vector2D](engine/values.md#vector2d) | the line's end |
| `target` | [Vector2D](engine/values.md#vector2d) | the point |

**Gives** number

In the game: `IsLeft2D({X = 1, Y = 2}, {X = 1, Y = 2}, {X = 1, Y = 2})` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### LineToLineIntersection

Tells whether two lines cross on the ground, and where.

```lua
smtvv.math.LineToLineIntersection(fromA: Vector, fromB: Vector, toA: Vector, toB: Vector) -> boolean, outIntersection: Vector
```

| Takes | Type | |
| --- | --- | --- |
| `fromA` | [Vector](engine/values.md#vector) | the first line's start |
| `fromB` | [Vector](engine/values.md#vector) | the first line's end |
| `toA` | [Vector](engine/values.md#vector) | the second line's start |
| `toB` | [Vector](engine/values.md#vector) | the second line's end |

**Gives** boolean, `outIntersection` ([Vector](engine/values.md#vector))

In the game: `LineToLineIntersection({X = 1, Y = 2, Z = 3}, {X = 1, Y = 2, Z = 3}, {X = 1, …)` gave `false, {X = 0, Y = 0, Z = 0}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### MakeNormalFromTrianglePoints

Tells which way a triangle faces.

```lua
smtvv.math.MakeNormalFromTrianglePoints(A: Vector, B: Vector, C: Vector) -> Vector
```

| Takes | Type | |
| --- | --- | --- |
| `A` | [Vector](engine/values.md#vector) | its first corner |
| `B` | [Vector](engine/values.md#vector) | its second corner |
| `C` | [Vector](engine/values.md#vector) | its third corner |

**Gives** [Vector](engine/values.md#vector)

In the game: `MakeNormalFromTrianglePoints({X = 1, Y = 2, Z = 3}, {X = 1, Y = 2, Z = 3}, {X = 1, …)` gave `{X = 0, Y = 0, Z = 0}` on the map and in a battle

**Called by** 7 functions of the game's Blueprints, among them `CharaFloatingComponent`, `CharaSlopeAdapterComponent`, `CharaStepSmootherComponent`, `BP_NaviDevilGimmick_IgnorePause`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### MakeRelativeTransform

Gives a place as seen from another.

```lua
smtvv.math.MakeRelativeTransform(A: Transform, B: Transform) -> Transform
```

| Takes | Type | |
| --- | --- | --- |
| `A` | [Transform](engine/values.md#transform) | the place |
| `B` | [Transform](engine/values.md#transform) | the other |

**Gives** [Transform](engine/values.md#transform)

In the game: `MakeRelativeTransform({Rotation = {W = 1, X = 0, Y = 0, Z = 0}, Scale3D = {X = 1, …)` gave `{Rotation = {W = 1, X = 0, Y = 0, Z = 0}, Scale3D = {X = 1, Y = 1, Z = 1}, Translation = {X = 0, Y = 0, …` on the map and in a battle

**Called by** 7 functions of the game's Blueprints, in `BattleCamActorFactory`, `CharaEyeComponent`, `CharaFloatingComponent`, `CharaSlopeAdapterComponent`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### MakeRotFromAtoB

Gives the rotation that turns one direction into another.

```lua
smtvv.math.MakeRotFromAtoB(A: Vector, B: Vector) -> Rotator
```

| Takes | Type | |
| --- | --- | --- |
| `A` | [Vector](engine/values.md#vector) | the first direction |
| `B` | [Vector](engine/values.md#vector) | the second direction |

**Gives** [Rotator](engine/values.md#rotator)

In the game: `MakeRotFromAtoB({X = 1, Y = 2, Z = 3}, {X = 1, Y = 2, Z = 3})` gave `{Pitch = 0, Roll = 0, Yaw = 0}` on the map and in a battle

**Called by** 10 functions of the game's Blueprints, among them `CharaBodyComponent`, `CharaEyeComponent`, `CharaFloatingComponent`, `CharaHeadComponent`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### QuadraticFormula

Solves a · x² + b · x + c = 0.

```lua
smtvv.math.QuadraticFormula(A: number, B: number, C: number) -> boolean, x0: number, x1: number
```

| Takes | Type | |
| --- | --- | --- |
| `A` | number |  |
| `B` | number |  |
| `C` | number |  |

**Gives** whether there is an answer, and the two answers

In the game: `QuadraticFormula(0.5, 0.5, 0.5)` gave `false, 0, 0` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, among them `CharaBodyComponent`, `CharaFloatingComponent`, `CharaHeadComponent`, `CharaSlopeAdapterComponent`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### SortActorsByKey

Sorts objects by a number for each. If the two lists are not equally long, it gives an empty list.

```lua
smtvv.math.SortActorsByKey(InActors: list of Actor, InKeys: list of integer, Accending: boolean) -> list of Actor
```

| Takes | Type | |
| --- | --- | --- |
| `InActors` | list of Actor | the objects |
| `InKeys` | list of integer | the number of each |
| `Accending` | boolean | true from the lowest up |

**Gives** list of Actor

**Called by** no Blueprint of the game.

*Read in its code.*

### SplitDigit

Splits a number into its digits.

```lua
smtvv.math.SplitDigit(Num: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `Num` | integer | the number |

**Gives** list of integer

In the game: `SplitDigit(1)` gave `{1}` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, in `WB_BtlTargetDevil_HitCombo`, `WB_ShopItemPrice`, `WB_KamuiWindowPanelNum`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*
