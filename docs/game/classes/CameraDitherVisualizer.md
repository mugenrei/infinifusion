# Shows what can become see-through

`/Script/Project.CameraDitherVisualizer`, a kind of `Actor`.

A help for the makers: colours the things that fade when they stand before the camera.

| Function | What it does |
| --- | --- |
| [`FindValidDitherTargets`](#findvaliddithertargets) | Finds them. |
| [`UnvisualizeMaskableMeshes`](#unvisualizemaskablemeshes) | Takes the colour off. |
| [`VisualizeMaskableMeshes`](#visualizemaskablemeshes) | Colours them. |

### FindValidDitherTargets

Finds them.

```lua
FindValidDitherTargets()
```

**Called by** 1 function of the game's Blueprints, in `BP_Console_CameraDitherDebugView`.

*From the game's own Blueprints that use it.*

### UnvisualizeMaskableMeshes

Takes the colour off.

```lua
UnvisualizeMaskableMeshes()
```

**Called by** 1 function of the game's Blueprints, in `BP_Console_CameraDitherDebugView`.

*From the game's own Blueprints that use it.*

### VisualizeMaskableMeshes

Colours them.

```lua
VisualizeMaskableMeshes()
```

**Called by** 1 function of the game's Blueprints, in `BP_Console_CameraDitherDebugView`.

*From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `MaskedCollisionChannel` | [ECollisionChannel](../engine/values.md#ecollisionchannel) | the kind of collision it checks |  |
| `LevelGoodMaskedSMActorComponents` | list of StaticMeshComponent | the meshes of the level that can fade, and those that cannot |  |
| `LevelBadMaskedSMActorComponents` | list of StaticMeshComponent | the meshes of the level that can fade, and those that cannot |  |
| `InstanceOverridenMaterials` | map of integer to MaterialInterface | the materials they had before it coloured them |  |
| `GoodMaterial` | MaterialInterface | the colours for the two |  |
| `BadMaterial` | MaterialInterface | the colours for the two |  |
