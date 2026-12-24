# LoadAssetByAssetData

Every function of Unreal's module `LoadAssetByAssetData` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## AssetDataAsyncLoader

A kind of [`Object`](CoreUObject.md#object).

```lua
LoadAssetData(AssetData: AssetData, OnLoaded: function, LatentInfo: LatentActionInfo)
LoadClassAssetData(AssetData: AssetData, OnLoaded: function, LatentInfo: LatentActionInfo)
OnAssetClassDataLoaded__DelegateSignature(Loaded: class of Object)
OnAssetDataLoaded__DelegateSignature(Loaded: Object)
```

Values: [`AssetData`](../values.md#assetdata), [`LatentActionInfo`](../values.md#latentactioninfo).
