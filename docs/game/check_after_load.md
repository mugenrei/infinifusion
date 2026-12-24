# Is the player inside something?

`smtvv.check_after_load`, the game's `BPL_CheckAfterLoad`, a Blueprint the game loads when it needs it.

A Blueprint.

| Function | What it does |
| --- | --- |
| [`CheckPlayerOverlapComponent_AfterLoad`](#checkplayeroverlapcomponent_afterload) | Tells whether the player stands in one of several shapes when the map has just been loaded. |

### CheckPlayerOverlapComponent_AfterLoad

Tells whether the player stands in one of several shapes when the map has just been loaded.

```lua
smtvv.check_after_load.CheckPlayerOverlapComponent_AfterLoad(CheckComponents: list of PrimitiveComponent, IgnoreDistance: number) -> CheckComponents: list of PrimitiveComponent, OverlapComponent: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `CheckComponents` | list of PrimitiveComponent | the shapes |
| `IgnoreDistance` | number | shapes farther away than this do not count |

**Gives** `CheckComponents` (list of PrimitiveComponent), `OverlapComponent` (boolean)

**Called by** 9 functions of the game's Blueprints, among them `Gimic_Chest_Base`, `MapDaathEnemyBase`, `BP_wheel_gateA`, `BP_wheel_gateA_static`.

*From the game's own Blueprints that use it.*
