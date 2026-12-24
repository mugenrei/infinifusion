# Healing by Tao

`smtvv.map_tao_heal`, the game's `BPL_MapTaoHeal`, a Blueprint the game loads when it needs it.

A Blueprint.

| Function | What it does |
| --- | --- |
| [`CanTaoHeal`](#cantaoheal) | Tells whether Tao heals the party on the map now: she is there by the story and the map, and somebody needs it. |

### CanTaoHeal

Tells whether Tao heals the party on the map now: she is there by the story and the map, and somebody needs it.

```lua
smtvv.map_tao_heal.CanTaoHeal() -> Can: boolean
```

**Gives** `Can` (boolean)

In the game: `CanTaoHeal()` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `MapCommonCtrl`, `BP_MapTaoHeal`.

*From the game's own Blueprints that use it. Seen in the running game.*
