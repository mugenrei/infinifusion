# The picture of one map

`/Script/Project.MinimapBGTextureEntry`, a kind of `Object`.

One of the [pictures of the maps](MinimapBGTextureManager.md).

| Function | What it does |
| --- | --- |
| [`ReleaseResource`](#releaseresource) | Lets the picture go. |
| [`Reset`](#reset) | Forgets which map it is. |

### ReleaseResource

Lets the picture go.

```lua
ReleaseResource()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### Reset

Forgets which map it is.

```lua
Reset()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_LoadState` | [E_MINIMAP_LOAD_STATE](../enums.md#e_minimap_load_state) | whether the picture is loaded |  |
| `m_BGTexture` | Texture | the picture | `WB_Minimap` |
| `m_MapID` | integer | which map and area it shows; -1 none |  |
| `m_AreaId` | integer | which map and area it shows; -1 none |  |
