# The World of Shadows

`smtvv.unite`, the game's `BPL_Unite`, a Blueprint the game loads when it needs it.

A Blueprint the game keeps only in the World of Shadows; elsewhere your first call loads it.

| Function | What it does |
| --- | --- |
| [`GetUniteLevelLocation`](#getunitelevellocation) | Tells where the World of Shadows stands in the level. |

### GetUniteLevelLocation

Tells where the World of Shadows stands in the level.

```lua
smtvv.unite.GetUniteLevelLocation() -> Location: Vector
```

**Gives** `Location` ([Vector](engine/values.md#vector))

In the game: `GetUniteLevelLocation()` gave `{X = 0, Y = 0, Z = -200000}` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, in `BP_UniteCtrl`.

*From the game's own Blueprints that use it.*
