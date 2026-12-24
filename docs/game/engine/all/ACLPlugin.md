# ACLPlugin

Every function of Unreal's module `ACLPlugin` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## AnimationCompressionLibraryDatabase

A kind of [`Object`](CoreUObject.md#object).

```lua
GetVisualFidelity(DatabaseAsset: AnimationCompressionLibraryDatabase) -> ACLVisualFidelity
SetVisualFidelity(LatentInfo: LatentActionInfo, DatabaseAsset: AnimationCompressionLibraryDatabase, VisualFidelity: ACLVisualFidelity) -> result: ACLVisualFidelityChangeResult
```

Values: [`ACLVisualFidelity`](../values.md#aclvisualfidelity), [`ACLVisualFidelityChangeResult`](../values.md#aclvisualfidelitychangeresult), [`LatentActionInfo`](../values.md#latentactioninfo).
