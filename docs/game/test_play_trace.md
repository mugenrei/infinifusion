# Left from the makers' tests

`smtvv.test_play_trace`, the game's `BPL_TestPlayTrace`.

These recorded how the game was played, and do nothing in the retail game.

| Function | What it does |
| --- | --- |
| [`GetTestTraceData`](#gettesttracedata) | Always gives an empty text in the retail game. |
| [`GetTestTraceFileName`](#gettesttracefilename) | Always gives an empty list in the retail game. |
| [`SetTestTraceData`](#settesttracedata) | Always gives false in the retail game. |

### GetTestTraceData

Always gives an empty text in the retail game.

```lua
smtvv.test_play_trace.GetTestTraceData(Filename: string) -> string
```

| Takes | Type | |
| --- | --- | --- |
| `Filename` | string | not used |

**Gives** string

In the game: `GetTestTraceData("test")` gave `""` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetTestTraceFileName

Always gives an empty list in the retail game.

```lua
smtvv.test_play_trace.GetTestTraceFileName() -> list of string
```

**Gives** list of string

In the game: `GetTestTraceFileName()` gave `{}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### SetTestTraceData

Always gives false in the retail game.

```lua
smtvv.test_play_trace.SetTestTraceData(Text: string, Filename: string) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Text` | string |  |
| `Filename` | string |  |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*
