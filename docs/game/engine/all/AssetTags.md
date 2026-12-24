# AssetTags

Every function of Unreal's module `AssetTags` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## AssetTagsSubsystem

A kind of `EngineSubsystem`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/AssetTags/UAssetTagsSubsystem?application_version=4.27).

```lua
CollectionExists(Name: name) -> boolean
GetAssetsInCollection(Name: name) -> list of AssetData
GetCollections() -> list of name
GetCollectionsContainingAsset(AssetPathName: name) -> list of name
GetCollectionsContainingAssetData(AssetData: AssetData) -> list of name
GetCollectionsContainingAssetPtr(AssetPtr: Object) -> list of name
```

Values: [`AssetData`](../values.md#assetdata).
