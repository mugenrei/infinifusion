# Which parts of a map are drawn

`/Script/Project.SubLevelVisibilityManager`, a kind of `ActorComponent`.

A map is made of several levels. This shows those near the player.

| Function | What it does |
| --- | --- |
| [`Init`](#init) | Makes it ready. |
| [`ProcessVisibilityVolume`](#processvisibilityvolume) | Shows the parts near a place and hides the others. |
| [`RegisterVibilityVolume`](#registervibilityvolume) | Notes a part. |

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

**Called by** 2 functions of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### RegisterVibilityVolume

Notes a part.

```lua
RegisterVibilityVolume(InSubLevelVisibilityVolume: SubLevelVisibilityVolume)
```

| Takes | Type | |
| --- | --- | --- |
| `InSubLevelVisibilityVolume` | SubLevelVisibilityVolume | the part |

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `bEnabled` | boolean | whether levels are hidden at all | `MapCommonCtrl` |
| `VisibilityVolumes` | list of SubLevelVisibilityVolume | the boxes of the map |  |
| `LevelInfos` | list of [LevelInfo](../structs.md#levelinfo) | the levels and whether each is shown |  |
