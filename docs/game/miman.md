# Showing Miman on the map

`smtvv.miman`, the game's `BPL_Miman`, a Blueprint the game loads when it needs it.

A Blueprint.

| Function | What it does |
| --- | --- |
| [`OpenMimanPositionFlag`](#openmimanpositionflag) | Shows the Miman of a part of the world on the map, as a demon navigator does for a right answer. |

### OpenMimanPositionFlag

Shows the Miman of a part of the world on the map, as a demon navigator does for a right answer.

```lua
smtvv.miman.OpenMimanPositionFlag(Category: E_MimanCategory)
```

| Takes | Type | |
| --- | --- | --- |
| `Category` | [E_MimanCategory](enums.md#e_mimancategory) | the part |

**Called by** 1 function of the game's Blueprints, in `BP_EventMiman_Answer`.

*From the game's own Blueprints that use it.*
