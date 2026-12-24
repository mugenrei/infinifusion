# What plants do when they are touched

`/Script/Project.FoliageHitEffect`, a kind of `Object`.




## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `MoveHitEffect` | map of StaticMesh to [FoliageMoveEffectData](../structs.md#foliagemoveeffectdata) | the effect for each kind of plant the player walks through |  |
| `AttackHitEffect` | map of StaticMesh to [FoliageHitEffectData](../structs.md#foliagehiteffectdata) | the effect for each kind of plant the player strikes |  |
