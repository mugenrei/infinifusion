# A part of a dungeon that can be hidden

`/Script/Project.DG_ActorVisibilityVolume`, a kind of `Actor`.

Holds what stands in it, so that the game draws only the parts the player can see.

| Function | What it does |
| --- | --- |
| [`CollectObjects`](#collectobjects) | Finds what stands in it. |
| [`CollectStaticMeshActors`](#collectstaticmeshactors) | Finds its walls. |
| [`RemoveAllObjects`](#removeallobjects) | Forgets what stands in it. |
| [`RemoveAllStaticMesh`](#removeallstaticmesh) | Forgets its walls. |
| [`UpdateHitBox`](#updatehitbox) | Fits the box around it. |

### CollectObjects

Finds what stands in it.

```lua
CollectObjects()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### CollectStaticMeshActors

Finds its walls.

```lua
CollectStaticMeshActors()
```

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### RemoveAllObjects

Forgets what stands in it.

```lua
RemoveAllObjects()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### RemoveAllStaticMesh

Forgets its walls.

```lua
RemoveAllStaticMesh()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateHitBox

Fits the box around it.

```lua
UpdateHitBox()
```

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `TransformComponent` | SceneComponent | its parts: the root and the two boxes |  |
| `StaticMeshList` | list of StaticMeshActor | the meshes and actors it hides |  |
| `ObjectList` | list of Actor | the meshes and actors it hides |  |
| `ModelHitSize` | [Vector](../engine/values.md#vector) | how large the box is that finds them, in centimetres |  |
| `ModelHitBox` | BoxComponent | its parts: the root and the two boxes |  |
| `VisibilityHitSize` | [Vector](../engine/values.md#vector) | how large the box is in which the player must be to see them |  |
| `VisibilityHitBox` | BoxComponent | its parts: the root and the two boxes |  |
