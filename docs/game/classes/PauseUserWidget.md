# A window that can go on while the game stands

`/Script/Project.PauseUserWidget`, a kind of `UserWidget`.

Some windows must move while the game is paused.

| Function | What it does |
| --- | --- |
| [`GetTickableWhenPaused`](#gettickablewhenpaused) | Tells whether it does. |
| [`SetTickableWhenPaused`](#settickablewhenpaused) | Sets whether it does. |

### GetTickableWhenPaused

Tells whether it does.

```lua
GetTickableWhenPaused() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### SetTickableWhenPaused

Sets whether it does.

```lua
SetTickableWhenPaused(bTickableWhenPaused: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bTickableWhenPaused` | boolean | true to go on |

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `bTickEvenWhenPaused` | boolean | whether it goes on while the game is paused |  |
