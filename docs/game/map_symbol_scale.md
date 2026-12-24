# The size of demons on the map

`smtvv.map_symbol_scale`, the game's `BPL_MapSymbolScale`, a Blueprint the game loads when it needs it.

A Blueprint.

| Function | What it does |
| --- | --- |
| [`BPL_AdjustMapSymbolScale`](#bpl_adjustmapsymbolscale) | Gives a figure the size a kind of demon has on the map. |

### BPL_AdjustMapSymbolScale

Gives a figure the size a kind of demon has on the map.

```lua
smtvv.map_symbol_scale.BPL_AdjustMapSymbolScale(Pawn: Actor, DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Pawn` | Actor | the figure |
| `DevilID` | integer | the kind of demon, by its number |

**Called by** 143 functions of the game's Blueprints, among them `MM_M016_E0892`, `MM_M016_E0893`, `MM_M062_EM0126`, `MM_M063_EM0061`.

*From the game's own Blueprints that use it.*
