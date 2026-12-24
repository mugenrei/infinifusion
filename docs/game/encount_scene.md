# The way into a battle

`smtvv.encount_scene`, the game's `BPL_EncountScene`, a Blueprint the game loads when it needs it.

A Blueprint.

| Function | What it does |
| --- | --- |
| [`BPL_GetEncountScene`](#bpl_getencountscene) | Gives the object that shows the way into a battle. |
| [`BPL_ReadyEncountSceneFade`](#bpl_readyencountscenefade) | Tells whether the screen is ready for the battle. |

### BPL_GetEncountScene

Gives the object that shows the way into a battle.

```lua
smtvv.encount_scene.BPL_GetEncountScene() -> Actor: Actor
```

**Gives** `Actor` (Actor)

**Called by** 4 functions of the game's Blueprints, in `BeginRenzokuEncount`, `MapCommonCtrl`, `EncountActor_New`, `BPL_EncountScene`.

*From the game's own Blueprints that use it.*

### BPL_ReadyEncountSceneFade

Tells whether the screen is ready for the battle.

```lua
smtvv.encount_scene.BPL_ReadyEncountSceneFade() -> Ready: boolean
```

**Gives** `Ready` (boolean)

In the game: `BPL_ReadyEncountSceneFade()` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_EventBase`, `MapCommonCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*
