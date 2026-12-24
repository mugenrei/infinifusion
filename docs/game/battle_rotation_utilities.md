# Turning to look at something

`smtvv.battle_rotation_utilities`, the game's `BPL_BattleRotationUtilities`, a Blueprint the game loads when it needs it.

Works out rotations for the battle's camera and units. A Blueprint.

| Function | What it does |
| --- | --- |
| [`Find Look at Rotation with UpVec`](#find-look-at-rotation-with-upvec) | Gives the rotation that looks from one place to another. |
| [`Find Look at Rotation with UpVec Fix`](#find-look-at-rotation-with-upvec-fix) | Gives the rotation that looks from one place to another, and keeps "up" exact. |
| [`Find Look at Rotation ZOnly`](#find-look-at-rotation-zonly) | Gives the rotation that looks from one place to another, turning only to the side if wanted. |
| [`RInterp To UpVec Considered`](#rinterp-to-upvec-considered) | Turns a step from one rotation to another, with "up" turning along. |
| [`RInterp To with UpVec`](#rinterp-to-with-upvec) | Turns a step from one rotation to another. |
| [`RInterp To with UpVec Fix`](#rinterp-to-with-upvec-fix) | Turns a step from one rotation to another, and keeps "up" exact. |
| [`RotateTransformByAxisAndDeg`](#rotatetransformbyaxisanddeg) | Turns a place around an axis. |

### Find Look at Rotation with UpVec

Gives the rotation that looks from one place to another.

```lua
smtvv.battle_rotation_utilities.Find Look at Rotation with UpVec(Start: Vector, Target: Vector, UpVec: Vector) -> Rotator
```

| Takes | Type | |
| --- | --- | --- |
| `Start` | [Vector](engine/values.md#vector) | the place it looks from |
| `Target` | [Vector](engine/values.md#vector) | the place it looks at |
| `UpVec` | [Vector](engine/values.md#vector) | which way is up |

**Gives** [Rotator](engine/values.md#rotator)

**Called by** 11 functions of the game's Blueprints, among them `BPL_BattleRotationUtilities`, `BattleCamera`, `BattleCameraSeamless`, `BP_TalkCamera`.

*From the game's own Blueprints that use it.*

### Find Look at Rotation with UpVec Fix

Gives the rotation that looks from one place to another, and keeps "up" exact.

```lua
smtvv.battle_rotation_utilities.Find Look at Rotation with UpVec Fix(Start: Vector, Target: Vector, UpVec: Vector) -> Rotator
```

| Takes | Type | |
| --- | --- | --- |
| `Start` | [Vector](engine/values.md#vector) | the place it looks from |
| `Target` | [Vector](engine/values.md#vector) | the place it looks at |
| `UpVec` | [Vector](engine/values.md#vector) | which way is up |

**Gives** [Rotator](engine/values.md#rotator)

**Called by** 1 function of the game's Blueprints, in `NkmPlaceInFieldActor`.

*From the game's own Blueprints that use it.*

### Find Look at Rotation ZOnly

Gives the rotation that looks from one place to another, turning only to the side if wanted.

```lua
smtvv.battle_rotation_utilities.Find Look at Rotation ZOnly(Start: Vector, Target: Vector, UpVec: Vector, ZOnly: boolean) -> Rotator
```

| Takes | Type | |
| --- | --- | --- |
| `Start` | [Vector](engine/values.md#vector) | the place it looks from |
| `Target` | [Vector](engine/values.md#vector) | the place it looks at |
| `UpVec` | [Vector](engine/values.md#vector) | which way is up |
| `ZOnly` | boolean | true turns only to the side |

**Gives** [Rotator](engine/values.md#rotator)

**Called by** 5 functions of the game's Blueprints, in `BP_TalkCamera`, `BP_CharaChanger_Battle2`.

*From the game's own Blueprints that use it.*

### RInterp To UpVec Considered

Turns a step from one rotation to another, with "up" turning along.

```lua
smtvv.battle_rotation_utilities.RInterp To UpVec Considered(Current: Rotator, Target: Rotator, Delta Time: number, Interp Speed: number) -> Return Value: Rotator
```

| Takes | Type | |
| --- | --- | --- |
| `Current` | [Rotator](engine/values.md#rotator) | the rotation now |
| `Target` | [Rotator](engine/values.md#rotator) | the rotation it goes to |
| `Delta Time` | number | the seconds since the last step |
| `Interp Speed` | number | how fast |

**Gives** `Return Value` ([Rotator](engine/values.md#rotator))

**Called by** 2 functions of the game's Blueprints, in `BattleCamera`, `EncountStartCamera`.

*From the game's own Blueprints that use it.*

### RInterp To with UpVec

Turns a step from one rotation to another.

```lua
smtvv.battle_rotation_utilities.RInterp To with UpVec(Current: Rotator, Target: Rotator, Delta Time: number, Interp Speed: number, Up Vec: Vector) -> Return Value: Rotator
```

| Takes | Type | |
| --- | --- | --- |
| `Current` | [Rotator](engine/values.md#rotator) | the rotation now |
| `Target` | [Rotator](engine/values.md#rotator) | the rotation it goes to |
| `Delta Time` | number | the seconds since the last step |
| `Interp Speed` | number | how fast |
| `Up Vec` | [Vector](engine/values.md#vector) | which way is up |

**Gives** `Return Value` ([Rotator](engine/values.md#rotator))

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### RInterp To with UpVec Fix

Turns a step from one rotation to another, and keeps "up" exact.

```lua
smtvv.battle_rotation_utilities.RInterp To with UpVec Fix(Current: Rotator, Target: Rotator, Delta Time: number, Interp Speed: number, Up Vec: Vector) -> Return Value: Rotator
```

| Takes | Type | |
| --- | --- | --- |
| `Current` | [Rotator](engine/values.md#rotator) | the rotation now |
| `Target` | [Rotator](engine/values.md#rotator) | the rotation it goes to |
| `Delta Time` | number | the seconds since the last step |
| `Interp Speed` | number | how fast |
| `Up Vec` | [Vector](engine/values.md#vector) | which way is up |

**Gives** `Return Value` ([Rotator](engine/values.md#rotator))

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### RotateTransformByAxisAndDeg

Turns a place around an axis.

```lua
smtvv.battle_rotation_utilities.RotateTransformByAxisAndDeg(InTrans: Transform, Axis: Vector, Deg: number) -> RotatedTrans: Transform
```

| Takes | Type | |
| --- | --- | --- |
| `InTrans` | [Transform](engine/values.md#transform) | the place |
| `Axis` | [Vector](engine/values.md#vector) | the axis |
| `Deg` | number | the degrees |

**Gives** `RotatedTrans` ([Transform](engine/values.md#transform))

In the game: `RotateTransformByAxisAndDeg({Rotation = {W = 1, X = 0, Y = 0, Z = 0}, Scale3D = {X = 1, …)` gave `{Rotation = {W = 0.99999, X = 0.00116614, Y = 0.00233225, Z = 0.00349843}, Scale3D = {X = 1, Y = 1, Z = 1}, …` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_MobSplineMoveSpawner`.

*From the game's own Blueprints that use it. Seen in the running game.*
