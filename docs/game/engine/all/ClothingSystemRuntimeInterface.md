# ClothingSystemRuntimeInterface

Every function of Unreal's module `ClothingSystemRuntimeInterface` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## ClothingSimulationInteractor

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/ClothingSystemRuntimeInterface/UClothingSimulationInteractor?application_version=4.27).

```lua
ClothConfigUpdated()
DisableGravityOverride()
EnableGravityOverride(InVector: Vector)
GetClothingInteractor(ClothingAssetName: string) -> ClothingInteractor
GetNumCloths() -> integer
GetNumDynamicParticles() -> integer
GetNumIterations() -> integer
GetNumKinematicParticles() -> integer
GetNumSubsteps() -> integer
GetSimulationTime() -> number
PhysicsAssetUpdated()
SetAnimDriveSpringStiffness(InStiffness: number)
SetNumIterations(NumIterations: integer)
SetNumSubsteps(NumSubsteps: integer)
```

Values: [`Vector`](../values.md#vector).
