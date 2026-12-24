# Faces in menus

`smtvv.devil_ui_graphics_data`, the game's `BPL_DevilUIGraphicsData`.

| Function | What it does |
| --- | --- |
| [`GetDevilUIFaceId`](#getdeviluifaceid) | Tells whose face a demon shows in menus. |

### GetDevilUIFaceId

Tells whose face a demon shows in menus.

```lua
smtvv.devil_ui_graphics_data.GetDevilUIFaceId(InDevilId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the kind of demon, by its number |

**Gives** integer

In the game: `GetDevilUIFaceId(31)` gave `31` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_ShopUtsusemiInfo`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*
