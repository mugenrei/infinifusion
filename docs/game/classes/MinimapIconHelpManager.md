# The list of the map's icons

`/Script/Project.MinimapIconHelpManager`, a kind of `Object`.

What each icon on the 2D map means, and which of them are shown.

| Function | What it does |
| --- | --- |
| [`GetDisplayList`](#getdisplaylist) | Lists the icons a map can show. |
| [`GetMinimapIconHelpManager`](#getminimapiconhelpmanager) | Gives it. |

### GetDisplayList

Lists the icons a map can show.

```lua
GetDisplayList(mapId: integer) -> list of MinimapIconHelpEntry
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |

**Gives** list of [MinimapIconHelpEntry](../structs.md#minimapiconhelpentry)

**Called by** 1 function of the game's Blueprints, in `WB_MapIconHelpWindow`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMinimapIconHelpManager

Gives it.

```lua
GetMinimapIconHelpManager() -> MinimapIconHelpManager
```

**Gives** MinimapIconHelpManager

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_DataArray` | list of [MinimapIconHelpData](../structs.md#minimapiconhelpdata) | the lines of the map's legend, and on which maps each is there |  |
