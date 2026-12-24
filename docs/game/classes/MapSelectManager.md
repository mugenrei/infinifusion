# The list of maps

`/Script/Project.MapSelectManager`, a kind of `Object`.

The list on the big map from which the player picks another map: regions, and in each its areas.

| Function | What it does |
| --- | --- |
| [`GetChildItemByIndex`](#getchilditembyindex) | Gives an area of the open region. |
| [`GetDataItemByIndex`](#getdataitembyindex) | Gives one of all entries. |
| [`GetFirstChildItem`](#getfirstchilditem) | Gives the first area of a region. |
| [`GetMapSelectManager`](#getmapselectmanager) | Gives it. |
| [`getMessageList`](#getmessagelist) | Gives the names on the lines. |
| [`GetParentItemByIndex`](#getparentitembyindex) | Gives a region. |
| [`SearchChildIndexByMapId`](#searchchildindexbymapid) | Finds a map in the open region. |
| [`SearchItemByMapId`](#searchitembymapid) | Finds the entry of a map. |
| [`SearchParentIndexByMapId`](#searchparentindexbymapid) | Finds the region of a map. |
| [`SharesParent`](#sharesparent) | Tells whether two maps are in the same region. |
| [`Start`](#start) | Reads the regions and areas the player has reached. |
| [`ToChildStep`](#tochildstep) | Opens a region. |
| [`ToParentStep`](#toparentstep) | Goes back to the regions. |

### GetChildItemByIndex

Gives an area of the open region.

```lua
GetChildItemByIndex(Cursor: integer) -> MinimapMapSelectItem, OutFound: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Cursor` | integer | the line, from 0 |

**Gives** [MinimapMapSelectItem](../structs.md#minimapmapselectitem), `OutFound` (boolean)

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*From the game's own Blueprints that use it.*

### GetDataItemByIndex

Gives one of all entries.

```lua
GetDataItemByIndex(Cursor: integer) -> MinimapMapSelectItem, OutFound: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Cursor` | integer | the line, from 0 |

**Gives** [MinimapMapSelectItem](../structs.md#minimapmapselectitem), `OutFound` (boolean)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetFirstChildItem

Gives the first area of a region.

```lua
GetFirstChildItem(Cursor: integer) -> MinimapMapSelectItem, OutFound: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Cursor` | integer | the line, from 0 |

**Gives** [MinimapMapSelectItem](../structs.md#minimapmapselectitem), `OutFound` (boolean)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetMapSelectManager

Gives it.

```lua
GetMapSelectManager() -> MapSelectManager
```

**Gives** MapSelectManager

**Called by** 4 functions of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### getMessageList

Gives the names on the lines.

```lua
getMessageList() -> list of text
```

**Gives** list of text

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetParentItemByIndex

Gives a region.

```lua
GetParentItemByIndex(Cursor: integer) -> MinimapMapSelectItem, OutFound: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Cursor` | integer | the line, from 0 |

**Gives** [MinimapMapSelectItem](../structs.md#minimapmapselectitem), `OutFound` (boolean)

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### SearchChildIndexByMapId

Finds a map in the open region.

```lua
SearchChildIndexByMapId(mapId: integer, AreaId: integer) -> integer, OutFound: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |

**Gives** its line, and whether there is one

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### SearchItemByMapId

Finds the entry of a map.

```lua
SearchItemByMapId(mapId: integer, AreaId: integer) -> MinimapMapSelectItem, OutFound: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |

**Gives** the entry, and whether there is one

**Called by** no Blueprint of the game.

*Read in its code.*

### SearchParentIndexByMapId

Finds the region of a map.

```lua
SearchParentIndexByMapId(mapId: integer, AreaId: integer) -> integer, OutFound: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |

**Gives** its line, and whether there is one

**Called by** 2 functions of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### SharesParent

Tells whether two maps are in the same region.

```lua
SharesParent(MapIdA: integer, AreaIdA: integer, MapIdB: integer, AreaIdB: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `MapIdA` | integer | the first map |
| `AreaIdA` | integer | its area |
| `MapIdB` | integer | the second map |
| `AreaIdB` | integer | its area |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### Start

Reads the regions and areas the player has reached.

```lua
Start()
```

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*From the game's own Blueprints that use it.*

### ToChildStep

Opens a region.

```lua
ToChildStep(ParentIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ParentIndex` | integer | which |

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*From the game's own Blueprints that use it.*

### ToParentStep

Goes back to the regions.

```lua
ToParentStep()
```

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_ParentCursor` | integer | which map and which part of it the cursor is on; -1 none | `WB_Minimap` |
| `m_ChildCursor` | integer | which map and which part of it the cursor is on; -1 none | `WB_Minimap` |
| `m_Step` | [E_MAP_SELECT_STEP](../enums.md#e_map_select_step) | whether a map or its part is being chosen | `WB_Minimap` |
| `m_ItemArray` | list of [MinimapMapSelectItem](../structs.md#minimapmapselectitem) | all lines of the list |  |
| `m_ParentArray` | list of [MinimapMapSelectItem](../structs.md#minimapmapselectitem) | the lines shown now: the maps, and the parts of one |  |
| `m_ChildArray` | list of [MinimapMapSelectItem](../structs.md#minimapmapselectitem) | the lines shown now: the maps, and the parts of one |  |
| `m_AreaInMapArray` | list of [MinimapMapSelectItem](../structs.md#minimapmapselectitem) | the areas of the map |  |
