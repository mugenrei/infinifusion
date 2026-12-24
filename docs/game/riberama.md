# Calling demons: Riberama

`smtvv.riberama`, the game's `BPL_Riberama`, a Blueprint the game loads when it needs it.

Riberama, by the skill or the Attract Pipe, stops demons on the map from fleeing and makes several battles in a row more likely, until the next new moon, or until Estoma begins. A Blueprint. [The moon](rules/moon.md).

| Function | What it does |
| --- | --- |
| [`BPL_BeginRiberama`](#bpl_beginriberama) | Starts Riberama. |
| [`BPL_BeginRiberamaEffect`](#bpl_beginriberamaeffect) | Shows the light around the player, without Riberama itself. |
| [`BPL_EndRiberama`](#bpl_endriberama) | Ends Riberama. |
| [`BPL_EndRiberamaEffect`](#bpl_endriberamaeffect) | Takes the light around the player away, without ending Riberama. |

### BPL_BeginRiberama

Starts Riberama.

```lua
smtvv.riberama.BPL_BeginRiberama()
```

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_Riberama`.

*From the game's own Blueprints that use it.*

### BPL_BeginRiberamaEffect

Shows the light around the player, without Riberama itself.

```lua
smtvv.riberama.BPL_BeginRiberamaEffect(PlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `PlaySE` | boolean | true plays the sound |

**Called by** 2 functions of the game's Blueprints, in `MapCommonCtrl`, `BPL_Riberama`.

*From the game's own Blueprints that use it.*

### BPL_EndRiberama

Ends Riberama.

```lua
smtvv.riberama.BPL_EndRiberama()
```

**Called by** 3 functions of the game's Blueprints, in `BP_MapDebug_Riberama`, `BPL_Estoma`, `BP_MapGimmickTrigger`.

*From the game's own Blueprints that use it.*

### BPL_EndRiberamaEffect

Takes the light around the player away, without ending Riberama.

```lua
smtvv.riberama.BPL_EndRiberamaEffect(PlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `PlaySE` | boolean | true plays the sound |

**Called by** 2 functions of the game's Blueprints, in `MapCommonCtrl`, `BPL_Riberama`.

*From the game's own Blueprints that use it.*
