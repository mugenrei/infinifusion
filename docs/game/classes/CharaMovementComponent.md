# What moves a figure

`/Script/Project.CharaMovementComponent`, a kind of `PawnMovementComponent`.

The part of a figure that moves it over the ground. The player's is [`PlayerMovementComponent`](PlayerMovementComponent.md).

| Function | What it does |
| --- | --- |
| [`GetSurfaceType`](#getsurfacetype) | Tells what it stands on. |
| [`MoveLocalOffset`](#movelocaloffset) | Moves it, as seen from itself. |
| [`MoveWorldOffset`](#moveworldoffset) | Moves it, as seen from the world. |

### GetSurfaceType

Tells what it stands on.

```lua
GetSurfaceType() -> EPhysicalSurface
```

**Gives** [EPhysicalSurface](../engine/values.md#ephysicalsurface)

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### MoveLocalOffset

Moves it, as seen from itself.

```lua
MoveLocalOffset(DeltaLocation: Vector, AdjustHeightMin: number, AdjustHeightMax: number)
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaLocation` | [Vector](../engine/values.md#vector) | how far |
| `AdjustHeightMin` | number | how far down it may go to stay on the ground |
| `AdjustHeightMax` | number | how far up it may go to stay on the ground |

**Called by** no Blueprint of the game.

*Read in its code.*

### MoveWorldOffset

Moves it, as seen from the world.

```lua
MoveWorldOffset(DeltaLocation: Vector, AdjustHeightMin: number, AdjustHeightMax: number)
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaLocation` | [Vector](../engine/values.md#vector) | how far |
| `AdjustHeightMin` | number | how far down it may go to stay on the ground |
| `AdjustHeightMax` | number | how far up it may go to stay on the ground |

**Called by** 3 functions of the game's Blueprints, in `CharaBase`, `PlayerBase`, `MapSymbolBaseCompornent`.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `bDebug` | boolean | draw something about the movement, for tests |  |
| `bDebugUpVector` | boolean | draw something about the movement, for tests |  |
| `bDebugVelocity` | boolean | draw something about the movement, for tests |  |
| `bDebugFlyMovement` | boolean | draw something about the movement, for tests |  |
| `bDebugJumpTrigger` | boolean | draw something about the movement, for tests |  |
| `OnCharaMovementUpdated` | function | called after it moved |  |
