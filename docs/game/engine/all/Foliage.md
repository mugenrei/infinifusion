# Foliage

Every function of Unreal's module `Foliage` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## FoliageStatistics

A kind of `BlueprintFunctionLibrary`. `unreal.foliage_statistics`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Foliage/UFoliageStatistics?application_version=4.27).

```lua
FoliageOverlappingBoxCount(StaticMesh: StaticMesh, Box: Box) -> integer
FoliageOverlappingSphereCount(StaticMesh: StaticMesh, CenterPosition: Vector, Radius: number) -> integer
```

Values: [`Box`](../values.md#box), [`Vector`](../values.md#vector).

## InteractiveFoliageActor

A kind of [`StaticMeshActor`](Engine.md#staticmeshactor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Foliage/AInteractiveFoliageActor?application_version=4.27).

```lua
CapsuleTouched(OverlappedComp: PrimitiveComponent, Other: Actor, OtherComp: PrimitiveComponent, OtherBodyIndex: integer, bFromSweep: boolean, OverlapInfo: HitResult)
```

Values: [`HitResult`](../values.md#hitresult).

## ProceduralFoliageSpawner

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Foliage/UProceduralFoliageSpawner?application_version=4.27).

```lua
Simulate(NumSteps: integer)
```
