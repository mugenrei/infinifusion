# The player's way on the 2D map

`/Script/Project.MinimapFootprintManager`, a kind of `Object`.

Remembers where the player went.

| Function | What it does |
| --- | --- |
| [`Reset`](#reset) | Forgets it. |

### Reset

Forgets it.

```lua
Reset()
```

**Called by** 1 function of the game's Blueprints, in `BP_MapUICtrl`.

*From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_Entries` | list of [MinimapFootprintEntry](../structs.md#minimapfootprintentry) | the footprints on the map |  |
