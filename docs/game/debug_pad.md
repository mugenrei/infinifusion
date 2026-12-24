# Two keys at once

`smtvv.debug_pad`, the game's `BPL_DebugPad`.

| Function | What it does |
| --- | --- |
| [`RegisterSimultaneouslyInputEvent`](#registersimultaneouslyinputevent) | A help for the makers, meant to call a function when two keys are pressed at once. It does nothing in the retail game. |

### RegisterSimultaneouslyInputEvent

A help for the makers, meant to call a function when two keys are pressed at once. It does nothing in the retail game.

```lua
smtvv.debug_pad.RegisterSimultaneouslyInputEvent(Input1: Key, Input2: Key, Event: function)
```

| Takes | Type | |
| --- | --- | --- |
| `Input1` | [Key](engine/values.md#key) | the first key |
| `Input2` | [Key](engine/values.md#key) | the second key |
| `Event` | function | the function |

**Called by** no Blueprint of the game.

*Read in its code.*
