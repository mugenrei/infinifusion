# The spots where an event begins

`/Script/Project.MapEventManager`, a kind of `Object`.

Asks the spots of the map whether they work now.

| Function | What it does |
| --- | --- |
| [`RegisterMapEventHits`](#registermapeventhits) | Notes the spots of a map. |
| [`UnregisterMapEventHits`](#unregistermapeventhits) | Forgets them. |

### RegisterMapEventHits

Notes the spots of a map.

```lua
RegisterMapEventHits(InMapEventHits: list of Object)
```

| Takes | Type | |
| --- | --- | --- |
| `InMapEventHits` | list of Object | the spots |

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### UnregisterMapEventHits

Forgets them.

```lua
UnregisterMapEventHits()
```

**Called by** 4 functions of the game's Blueprints, in `MapCommonCtrl`, `MEH_AreaMove`, `LV_E0185`, `LV_m017_AreaChangeDebug`.

*From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `MapEventHits` | list of Object | the places on the map that start something when the player steps on them |  |
