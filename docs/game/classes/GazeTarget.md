# What a figure can look at

`/Script/Project.GazeTarget`, a kind of `Interface`.

Everything the [player's figure looks at](GazeTargetHolder.md) answers these.

| Function | What it does |
| --- | --- |
| [`GetGazeTargetLocation`](#getgazetargetlocation) | Tells where it is. |
| [`GetGazeTargetType`](#getgazetargettype) | Tells what it is: a demon, a human, a treasure and so on. |

### GetGazeTargetLocation

Tells where it is.

```lua
GetGazeTargetLocation() -> Vector
```

**Gives** [Vector](../engine/values.md#vector)

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetGazeTargetType

Tells what it is: a demon, a human, a treasure and so on.

```lua
GetGazeTargetType() -> EGazeTargetType
```

**Gives** [EGazeTargetType](../enums.md#egazetargettype)

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*
