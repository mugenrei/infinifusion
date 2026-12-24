# Which parts of a dungeon are drawn

`/Script/Project.DG_ActorVisibilityVolumeManager`, a kind of `ActorComponent`.

Works with the [parts that can be hidden](DG_ActorVisibilityVolume.md).

| Function | What it does |
| --- | --- |
| [`Init`](#init) | Makes it ready. |
| [`ProcessVisibilityVolume`](#processvisibilityvolume) | Shows the parts near a place and hides the others. |
| [`RegisterVibilityVolume`](#registervibilityvolume) | Notes a part. |
| [`ShowAll`](#showall) | Shows all. |

### Init

Makes it ready.

```lua
Init()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ProcessVisibilityVolume

Shows the parts near a place and hides the others.

```lua
ProcessVisibilityVolume(ViewLocation: Vector)
```

| Takes | Type | |
| --- | --- | --- |
| `ViewLocation` | [Vector](../engine/values.md#vector) | the place |

**Called by** no Blueprint of the game.

*Read in its code.*

### RegisterVibilityVolume

Notes a part.

```lua
RegisterVibilityVolume(InActorVisibilityVolumeVolume: DG_ActorVisibilityVolume)
```

| Takes | Type | |
| --- | --- | --- |
| `InActorVisibilityVolumeVolume` | DG_ActorVisibilityVolume | the part |

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### ShowAll

Shows all.

```lua
ShowAll()
```

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `bEnabled` | boolean | whether rooms are hidden at all | `MapCommonCtrl` |
| `VisibilityVolumes` | list of DG_ActorVisibilityVolume | the boxes of the map |  |
| `bForceShowAll` | boolean | shows or hides all of them | `MapCommonCtrl` |
| `bForceHideAll` | boolean | shows or hides all of them | `MapCommonCtrl` |
| `bForceUpdateAll` | boolean | looks at all of them again | `MapCommonCtrl` |
