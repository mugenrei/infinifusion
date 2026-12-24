# The pictures of the maps

`/Script/Project.MinimapBGTextureManager`, a kind of `Object`.

Loads the drawn maps and lets them go again.

| Function | What it does |
| --- | --- |
| [`GetLoadedEntry`](#getloadedentry) | Gives a map's picture, if it is loaded. |
| [`LoadBlocking`](#loadblocking) | Loads a map's picture at once; the game waits for it. |
| [`RegisterAll`](#registerall) | Notes all pictures of a table. |
| [`RegisterLoadedTexture`](#registerloadedtexture) | Notes a picture that is loaded. |
| [`ReleaseResourceAll`](#releaseresourceall) | Lets all of them go. |
| [`ReleaseResourceByMapId`](#releaseresourcebymapid) | Lets a map's picture go. |
| [`ReleaseResourceOther`](#releaseresourceother) | Lets all but two go. |
| [`SearchEntry`](#searchentry) | Gives a map's entry. |

### GetLoadedEntry

Gives a map's picture, if it is loaded.

```lua
GetLoadedEntry(mapId: integer, AreaId: integer) -> MinimapBGTextureEntry
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |

**Gives** MinimapBGTextureEntry

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### LoadBlocking

Loads a map's picture at once; the game waits for it.

```lua
LoadBlocking(SoftObjectReference: Object, mapId: integer, AreaId: integer) -> MinimapBGTextureEntry
```

| Takes | Type | |
| --- | --- | --- |
| `SoftObjectReference` | Object | the picture |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |

**Gives** MinimapBGTextureEntry

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*From the game's own Blueprints that use it.*

### RegisterAll

Notes all pictures of a table.

```lua
RegisterAll(AreaTable: MinimapAreaTable)
```

| Takes | Type | |
| --- | --- | --- |
| `AreaTable` | [MinimapAreaTable](../structs.md#minimapareatable) | the table |

**Called by** no Blueprint of the game.

*Read in its code.*

### RegisterLoadedTexture

Notes a picture that is loaded.

```lua
RegisterLoadedTexture(Object: Object, mapId: integer, AreaId: integer) -> MinimapBGTextureEntry
```

| Takes | Type | |
| --- | --- | --- |
| `Object` | Object | the picture |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |

**Gives** MinimapBGTextureEntry

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### ReleaseResourceAll

Lets all of them go.

```lua
ReleaseResourceAll()
```

**Called by** 1 function of the game's Blueprints, in `BP_MapUICtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ReleaseResourceByMapId

Lets a map's picture go.

```lua
ReleaseResourceByMapId(mapId: integer, AreaId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |

**Called by** no Blueprint of the game.

*Read in its code.*

### ReleaseResourceOther

Lets all but two go.

```lua
ReleaseResourceOther(KeepMapId: integer, KeepAreaId: integer, PlayerMapId: integer, PlayerAreaId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `KeepMapId` | integer | a map to keep |
| `KeepAreaId` | integer | its area |
| `PlayerMapId` | integer | the map the player is on |
| `PlayerAreaId` | integer | its area |

**Called by** 2 functions of the game's Blueprints, in `BP_MapUICtrl`, `WB_Minimap`.

*From the game's own Blueprints that use it.*

### SearchEntry

Gives a map's entry.

```lua
SearchEntry(mapId: integer, AreaId: integer) -> MinimapBGTextureEntry
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |

**Gives** MinimapBGTextureEntry

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_Entries` | list of MinimapBGTextureEntry | the pictures of the maps |  |
