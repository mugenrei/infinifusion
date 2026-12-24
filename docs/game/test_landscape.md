# How steep the ground may be

`smtvv.test_landscape`, the game's `BPL_TestLandscape`.

| Function | What it does |
| --- | --- |
| [`SetWalkableSlopeOverride`](#setwalkableslopeoverride) | Sets how steep a landscape may be for walking on it. |

### SetWalkableSlopeOverride

Sets how steep a landscape may be for walking on it.

```lua
smtvv.test_landscape.SetWalkableSlopeOverride(target: Landscape, NewOverride: WalkableSlopeOverride)
```

| Takes | Type | |
| --- | --- | --- |
| `target` | Landscape | the landscape |
| `NewOverride` | [WalkableSlopeOverride](engine/values.md#walkableslopeoverride) | the rule |

**Called by** no Blueprint of the game.

*Read in its code.*
