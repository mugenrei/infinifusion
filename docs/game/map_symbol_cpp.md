# Moving the demons on the map

`smtvv.map_symbol_cpp`, the game's `BPL_MapSymbol_CPP`.

| Function | What it does |
| --- | --- |
| [`BPL_MapSymbolLog`](#bpl_mapsymbollog) | A help for the makers: writes a line about a demon on the map. |
| [`BPL_UpdateMapSymbolAll`](#bpl_updatemapsymbolall) | Moves every demon on the map by a step. |

### BPL_MapSymbolLog

A help for the makers: writes a line about a demon on the map.

```lua
smtvv.map_symbol_cpp.BPL_MapSymbolLog(Str: string, Time: number, Color: Color, bVerbose: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Str` | string | the line |
| `Time` | number | how long it is shown |
| `Color` | [Color](engine/values.md#color) | its colour |
| `bVerbose` | boolean | true for lines that are rarely wanted |

**Called by** 16 functions of the game's Blueprints, among them `BP_EncountGimmick_SpawnNearby`, `BP_MapSymbol_MatchSplineMove`, `BP_EncountAreaBase`, `BP_EncountAreaSpawner`.

*From the game's own Blueprints that use it.*

### BPL_UpdateMapSymbolAll

Moves every demon on the map by a step.

```lua
smtvv.map_symbol_cpp.BPL_UpdateMapSymbolAll(deltaSec: number)
```

| Takes | Type | |
| --- | --- | --- |
| `deltaSec` | number | the seconds since the last step |

**Called by** no Blueprint of the game.

*Read in its code.*
