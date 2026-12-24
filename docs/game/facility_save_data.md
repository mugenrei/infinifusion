# Where to return to

`smtvv.facility_save_data`, the game's `BPL_FacilitySaveData`.

| Function | What it does |
| --- | --- |
| [`GetFacilityReturnMap`](#getfacilityreturnmap) | Tells where the player comes back to after a shop: the map, the area, the place. |
| [`SetFacilityReturnMap`](#setfacilityreturnmap) | Sets where the player comes back to after a shop. |

### GetFacilityReturnMap

Tells where the player comes back to after a shop: the map, the area, the place.

```lua
smtvv.facility_save_data.GetFacilityReturnMap() -> mapId: integer, AreaId: integer, warpPoint: integer
```

**Gives** `mapId` (integer), `AreaId` (integer), `warpPoint` (integer)

In the game: `GetFacilityReturnMap()` gave `0, 0, 0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### SetFacilityReturnMap

Sets where the player comes back to after a shop.

```lua
smtvv.facility_save_data.SetFacilityReturnMap(mapId: integer, AreaId: integer, warpPoint: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `AreaId` | integer | the area's number on that map, from 0 |
| `warpPoint` | integer | the place's number on that map |

**Called by** no Blueprint of the game.

*Read in its code.*
