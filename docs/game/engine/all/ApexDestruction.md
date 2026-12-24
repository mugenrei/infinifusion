# ApexDestruction

Every function of Unreal's module `ApexDestruction` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## DestructibleComponent

A kind of [`SkinnedMeshComponent`](Engine.md#skinnedmeshcomponent). [Explained](../collision.md#destructiblecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/ApexDestruction/UDestructibleComponent?application_version=4.27).

```lua
ApplyDamage(DamageAmount: number, HitLocation: Vector, ImpulseDir: Vector, ImpulseStrength: number)  --
ApplyRadiusDamage(BaseDamage: number, HurtOrigin: Vector, DamageRadius: number, ImpulseStrength: number, bFullDamage: boolean)  --
GetDestructibleMesh() -> DestructibleMesh
SetDestructibleMesh(NewMesh: DestructibleMesh)  --
```

Values: [`Vector`](../values.md#vector).
