# Healing on the map with one button

`smtvv.map_auto_heal`, the game's `BPL_MapAutoHeal`.

| Function | What it does |
| --- | --- |
| [`BPL_CheckNeedAutoHeal`](#bpl_checkneedautoheal) | Tells whether somebody in the party needs healing. |
| [`BPL_ProcMapAutoHeal`](#bpl_procmapautoheal) | Heals the party with the party's own skills, and takes the MP. |

### BPL_CheckNeedAutoHeal

Tells whether somebody in the party needs healing.

```lua
smtvv.map_auto_heal.BPL_CheckNeedAutoHeal() -> boolean
```

**Gives** boolean

In the game: `BPL_CheckNeedAutoHeal()` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BPL_MapTaoHeal`, `BP_MapAutoHeal`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_ProcMapAutoHeal

Heals the party with the party's own skills, and takes the MP.

```lua
smtvv.map_auto_heal.BPL_ProcMapAutoHeal(Log: boolean) -> outUseHeal: boolean, outHaveRebornSkill: boolean, outHaveHPSkill: boolean, outResult: list of MapAutoHealResult
```

| Takes | Type | |
| --- | --- | --- |
| `Log` | boolean | true writes it into the makers' log |

**Gives** whether it healed, whether somebody has a skill that revives and one that heals, and everybody's HP and MP before and after

**Called by** 1 function of the game's Blueprints, in `BP_MapAutoHeal`.

*From the game's own Blueprints that use it.*
