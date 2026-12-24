# Names of places that start something

`smtvv.map_event_hit_table`, the game's `BPL_MapEventHitTable`, a Blueprint the game loads when it needs it.

A Blueprint.

| Function | What it does |
| --- | --- |
| [`GetMapEventHitTableData`](#getmapeventhittabledata) | Gives the makers' name of a kind of place that starts something, such as "MEH_NEXT_AREA". |

### GetMapEventHitTableData

Gives the makers' name of a kind of place that starts something, such as "MEH_NEXT_AREA".

```lua
smtvv.map_event_hit_table.GetMapEventHitTableData(B: E_MEH_TYPE) -> Name1: string
```

| Takes | Type | |
| --- | --- | --- |
| `B` | [E_MEH_TYPE](enums.md#e_meh_type) | the kind |

**Gives** `Name1` (string)

In the game: `GetMapEventHitTableData("E_MEH_NEXT_AREA")` gave `"MEH_NEXT_AREA"` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `MapEventHit_Core`, `MapEventHit_CoreSphere`.

*From the game's own Blueprints that use it. Seen in the running game.*
