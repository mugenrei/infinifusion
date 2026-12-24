# The cards of the PlayStation 5

`/Script/Project.ActivityManager`, a kind of `Object`.

Remembers which story the player chose on the console's own screen.

| Function | What it does |
| --- | --- |
| [`Get`](#get) | Gives it. |
| [`GetCardType`](#getcardtype) | Tells which was chosen. |
| [`ResetCardType`](#resetcardtype) | Forgets it. |

### Get

Gives it.

```lua
Get() -> ActivityManager
```

**Gives** ActivityManager

**Called by** no Blueprint of the game.

*Read in its code.*

### GetCardType

Tells which was chosen.

```lua
GetCardType() -> EActivityType
```

**Gives** [EActivityType](../enums.md#eactivitytype)

**Called by** no Blueprint of the game.

*Read in its code.*

### ResetCardType

Forgets it.

```lua
ResetCardType()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*
