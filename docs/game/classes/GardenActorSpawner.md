# A help to place things in the Demon Haunt

`/Script/Project.GardenActorSpawner`, a kind of `Actor`.

The makers' tool for the places of the demons in the editor.

| Function | What it does |
| --- | --- |
| [`CheckIfLevelToGround`](#checkifleveltoground) | Tells whether a place stands on even ground, and colours it. |
| [`SnapToGround`](#snaptoground) | Puts a place on the ground. |

### CheckIfLevelToGround

Tells whether a place stands on even ground, and colours it.

```lua
CheckIfLevelToGround(ActorStaticMesh: StaticMeshComponent, GoodMaterial: MaterialInterface, BadMaterial: MaterialInterface, GroundedCheckCollisions: list of CapsuleComponent, CheckOverlap: boolean, OverlapCheckCollision: CapsuleComponent, TraceChannel: ETraceTypeQuery) -> boolean, ActorStaticMesh: StaticMeshComponent, GroundedCheckCollisions: list of CapsuleComponent, OverlapCheckCollision: CapsuleComponent
```

| Takes | Type | |
| --- | --- | --- |
| `ActorStaticMesh` | StaticMeshComponent | the model that shows it |
| `GoodMaterial` | MaterialInterface | the colour if it is right |
| `BadMaterial` | MaterialInterface | the colour if it is wrong |
| `GroundedCheckCollisions` | list of CapsuleComponent | the points that must touch the ground |
| `CheckOverlap` | boolean | true to look for things in the way |
| `OverlapCheckCollision` | CapsuleComponent | the body that must not touch anything |
| `TraceChannel` | [ETraceTypeQuery](../engine/values.md#etracetypequery) | what counts as ground |

**Gives** whether, and the parts it was given

**Called by** 1 function of the game's Blueprints, in `BP_GardenSpawner_Standing`.

*Read in its code.*

### SnapToGround

Puts a place on the ground.

```lua
SnapToGround(ActorCapsuleCollision: CapsuleComponent, ActorSpawnLocation: SceneComponent, ActorStaticMesh: StaticMeshComponent, GoodMaterial: MaterialInterface, BadMaterial: MaterialInterface, GroundedCheckCollisions: list of CapsuleComponent, CheckOverlap: boolean, TraceChannel: ETraceTypeQuery) -> ActorCapsuleCollision: CapsuleComponent, ActorSpawnLocation: SceneComponent, ActorStaticMesh: StaticMeshComponent, GroundedCheckCollisions: list of CapsuleComponent
```

| Takes | Type | |
| --- | --- | --- |
| `ActorCapsuleCollision` | CapsuleComponent | the body |
| `ActorSpawnLocation` | SceneComponent | where the demon will stand |
| `ActorStaticMesh` | StaticMeshComponent | the model that shows it |
| `GoodMaterial` | MaterialInterface | the colour if it is right |
| `BadMaterial` | MaterialInterface | the colour if it is wrong |
| `GroundedCheckCollisions` | list of CapsuleComponent | the points that must touch the ground |
| `CheckOverlap` | boolean | true to look for things in the way |
| `TraceChannel` | [ETraceTypeQuery](../engine/values.md#etracetypequery) | what counts as ground |

**Gives** the parts it was given

**Called by** 1 function of the game's Blueprints, in `BP_GardenSpawner_Standing`.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_Size` | [E_GARDEN_SPAWN_SIZE](../enums.md#e_garden_spawn_size) | whether every demon can be here, or only a small one |  |
| `m_Animation` | [E_GARDEN_SPAWN_ANIMATION](../enums.md#e_garden_spawn_animation) | whether they stand or sit | `BP_GardenManager` |
| `m_Area` | [E_GARDEN_SPAWN_AREA](../enums.md#e_garden_spawn_area) | whether this is ground or water |  |
| `m_IsPrerequisiteArea` | boolean | by its name: whether this place is filled first |  |
| `m_SkirtNGSpot` | boolean | whether demons whose clothes would get in the way stay away | `BP_GardenSpawner_Standing_Big` |
| `m_IsSitArea` | boolean | whether they sit |  |
| `m_NGDevilIDList` | list of integer | demons that never stand here |  |
