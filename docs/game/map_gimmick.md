# Rotating rooms

`smtvv.map_gimmick`, the game's `BPL_MapGimmick`.



| Function | What it does |
| --- | --- |
| [`BPL_DgRotateFlagGet`](#bpl_dgrotateflagget) | Tells whether one of the temple's rotating rooms is turned. |
| [`BPL_DgRotateFlagReset`](#bpl_dgrotateflagreset) | Turns the temple's rotating rooms back, by their flags `dg_area_rotate_00` to `09`. |
| [`BPL_MapNaviLog`](#bpl_mapnavilog) | Writes a line about a demon navigator's finds for the makers. The retail game shows it nowhere. |

### BPL_DgRotateFlagGet

Tells whether one of the temple's rotating rooms is turned.

```lua
smtvv.map_gimmick.BPL_DgRotateFlagGet() -> boolean
```

**Gives** boolean

In the game: `BPL_DgRotateFlagGet()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_Traport`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BPL_DgRotateFlagReset

Turns the temple's rotating rooms back, by their flags `dg_area_rotate_00` to `09`.

```lua
smtvv.map_gimmick.BPL_DgRotateFlagReset()
```

**Called by** 2 functions of the game's Blueprints, in `BP_Traport`.

*Read in its code. From the game's own Blueprints that use it.*

### BPL_MapNaviLog

Writes a line about a demon navigator's finds for the makers. The retail game shows it nowhere.

```lua
smtvv.map_gimmick.BPL_MapNaviLog(Str: string, Time: number, Color: Color, bVerbose: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Str` | string |  |
| `Time` | number | the seconds it takes; 0 for at once |
| `Color` | [Color](engine/values.md#color) |  |
| `bVerbose` | boolean |  |

**Called by** 2 functions of the game's Blueprints, in `BP_NaviGimmickLot`, `BP_NaviDevilCtrl`.

*From the game's own Blueprints that use it.*
