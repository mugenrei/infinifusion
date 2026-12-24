# Keeping demons away: Estoma

`smtvv.estoma`, the game's `BPL_Estoma`, a Blueprint the game loads when it needs it.

Estoma prevents battles with the demons on the map. It takes 30 of the 100 of the Magatsuhi gauge to begin and 20 at each phase of the moon, and ends when the gauge is empty; with the Miracle Estoma Field II, 24 and 16. To begin it needs 1 more than it takes. (The text of the skill of that name says "until the next new moon"; the game does not do that.) A Blueprint. [The moon](rules/moon.md).

| Function | What it does |
| --- | --- |
| [`BPL_BeginEstoma`](#bpl_beginestoma) | Starts Estoma, and ends Riberama. |
| [`BPL_BeginEstomaEffect`](#bpl_beginestomaeffect) | Shows the light around the player, without Estoma itself. |
| [`BPL_EndEstoma`](#bpl_endestoma) | Ends Estoma. |
| [`BPL_EndEstomaEffect`](#bpl_endestomaeffect) | Takes the light around the player away, without ending Estoma. |
| [`BPL_UnlockEstomaLight`](#bpl_unlockestomalight) | Tells whether the player has learned the Miracle "Estoma Field II", with which it takes less from the Magatsuhi gauge. |

### BPL_BeginEstoma

Starts Estoma, and ends Riberama.

```lua
smtvv.estoma.BPL_BeginEstoma()
```

**Called by** 2 functions of the game's Blueprints, in `BP_MapDebug_Estoma`, `BP_EstomaCtrl`.

*From the game's own Blueprints that use it.*

### BPL_BeginEstomaEffect

Shows the light around the player, without Estoma itself.

```lua
smtvv.estoma.BPL_BeginEstomaEffect(bPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bPlaySE` | boolean | true plays the sound |

**Called by** 2 functions of the game's Blueprints, in `MapCommonCtrl`, `BPL_Estoma`.

*From the game's own Blueprints that use it.*

### BPL_EndEstoma

Ends Estoma.

```lua
smtvv.estoma.BPL_EndEstoma()
```

**Called by** 2 functions of the game's Blueprints, in `BP_MapDebug_Estoma`, `BP_EstomaCtrl`.

*From the game's own Blueprints that use it.*

### BPL_EndEstomaEffect

Takes the light around the player away, without ending Estoma.

```lua
smtvv.estoma.BPL_EndEstomaEffect(bPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bPlaySE` | boolean | true plays the sound |

**Called by** 2 functions of the game's Blueprints, in `MapCommonCtrl`, `BPL_Estoma`.

*From the game's own Blueprints that use it.*

### BPL_UnlockEstomaLight

Tells whether the player has learned the Miracle "Estoma Field II", with which it takes less from the Magatsuhi gauge.

```lua
smtvv.estoma.BPL_UnlockEstomaLight() -> Unlock: boolean
```

**Gives** `Unlock` (boolean)

In the game: `BPL_UnlockEstomaLight()` gave `false` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `MapCommonCtrl`, `BP_EstomaCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*
