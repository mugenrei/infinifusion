# Sharpness of textures

`smtvv.test_event_lip_sync`, the game's `BPL_TestEventLipSync`.

Left from the makers' tests. Unreal sorts textures into 49 groups; each group can be made sharper or softer.

| Function | What it does |
| --- | --- |
| [`ClampLODGroup`](#clamplodgroup) | Turns a number that is not a group's into the first or the last. |
| [`Debug_RecreateSamplerStates`](#debug_recreatesamplerstates) | Makes a group's textures sharper or softer at once. |
| [`GetAssetClass`](#getassetclass) | Always gives nothing in the retail game. |
| [`GetLODBias`](#getlodbias) | Tells how many steps a group's textures are made smaller. |
| [`GetTextureGroupName`](#gettexturegroupname) | Tells a group's name, such as "WorldNormalMap". |
| [`LogTextureLODInfo`](#logtexturelodinfo) | Writes every group into the makers' log. |
| [`SetLODBias`](#setlodbias) | Sets how many steps a group's textures are made smaller. It counts for textures loaded from then on. |

### ClampLODGroup

Turns a number that is not a group's into the first or the last.

```lua
smtvv.test_event_lip_sync.ClampLODGroup(LODGroup: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `LODGroup` | integer | the number |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### Debug_RecreateSamplerStates

Makes a group's textures sharper or softer at once.

```lua
smtvv.test_event_lip_sync.Debug_RecreateSamplerStates(LODGroup: TextureGroup, MipMapBias: number)
```

| Takes | Type | |
| --- | --- | --- |
| `LODGroup` | [TextureGroup](engine/values.md#texturegroup) | the group |
| `MipMapBias` | number | the steps; negative for sharper |

**Called by** no Blueprint of the game.

*Read in its code.*

### GetAssetClass

Always gives nothing in the retail game.

```lua
smtvv.test_event_lip_sync.GetAssetClass(Object: Object) -> class of Actor
```

| Takes | Type | |
| --- | --- | --- |
| `Object` | Object | not used |

**Gives** class of Actor

**Called by** no Blueprint of the game.

*Read in its code.*

### GetLODBias

Tells how many steps a group's textures are made smaller.

```lua
smtvv.test_event_lip_sync.GetLODBias(LODGroup: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `LODGroup` | integer | the group's number, 0 to 48 |

**Gives** integer

In the game: `GetLODBias(1)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetTextureGroupName

Tells a group's name, such as "WorldNormalMap".

```lua
smtvv.test_event_lip_sync.GetTextureGroupName(LODGroup: integer) -> string
```

| Takes | Type | |
| --- | --- | --- |
| `LODGroup` | integer | the group's number, 0 to 48 |

**Gives** string

In the game: `GetTextureGroupName(1)` gave `"WorldNormalMap"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### LogTextureLODInfo

Writes every group into the makers' log.

```lua
smtvv.test_event_lip_sync.LogTextureLODInfo()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SetLODBias

Sets how many steps a group's textures are made smaller. It counts for textures loaded from then on.

```lua
smtvv.test_event_lip_sync.SetLODBias(LODGroup: integer, LODBias: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `LODGroup` | integer | the group's number, 0 to 48 |
| `LODBias` | integer | the steps; negative for sharper |

**Called by** no Blueprint of the game.

*Read in its code.*
