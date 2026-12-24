# AssetRegistry

Every function of Unreal's module `AssetRegistry` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## AssetRegistry

A kind of `Interface`. [Explained](../system.md#assetregistry). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AssetRegistry/AssetRegistry/UAssetRegistry?application_version=4.27).

```lua
GetAllAssets(bIncludeOnlyOnDiskAssets: boolean) -> boolean, OutAssetData: list of AssetData
GetAllCachedPaths() -> OutPathList: list of string
GetAssetByObjectPath(ObjectPath: name, bIncludeOnlyOnDiskAssets: boolean) -> AssetData
GetAssets(Filter: ARFilter) -> boolean, OutAssetData: list of AssetData
GetAssetsByClass(ClassName: name, bSearchSubClasses: boolean) -> boolean, OutAssetData: list of AssetData  --
GetAssetsByPackageName(PackageName: name, bIncludeOnlyOnDiskAssets: boolean) -> boolean, OutAssetData: list of AssetData
GetAssetsByPath(PackagePath: name, bRecursive: boolean, bIncludeOnlyOnDiskAssets: boolean) -> boolean, OutAssetData: list of AssetData
GetSubPaths(InBasePath: string, bInRecurse: boolean) -> OutPathList: list of string  --
HasAssets(PackagePath: name, bRecursive: boolean) -> boolean
IsLoadingAssets() -> boolean  --
K2_GetDependencies(PackageName: name, DependencyOptions: AssetRegistryDependencyOptions) -> boolean, OutDependencies: list of name
K2_GetReferencers(PackageName: name, ReferenceOptions: AssetRegistryDependencyOptions) -> boolean, OutReferencers: list of name
PrioritizeSearchPath(PathToPrioritize: string)
RunAssetsThroughFilter(AssetDataList: list of AssetData, Filter: ARFilter) -> AssetDataList: list of AssetData
ScanFilesSynchronous(InFilePaths: list of string, bForceRescan: boolean)
ScanModifiedAssetFiles(InFilePaths: list of string)
ScanPathsSynchronous(InPaths: list of string, bForceRescan: boolean)
SearchAllAssets(bSynchronousSearch: boolean)
UseFilterToExcludeAssets(AssetDataList: list of AssetData, Filter: ARFilter) -> AssetDataList: list of AssetData
WaitForCompletion()
```

Values: [`ARFilter`](../values.md#arfilter), [`AssetData`](../values.md#assetdata), [`AssetRegistryDependencyOptions`](../values.md#assetregistrydependencyoptions).

## AssetRegistryHelpers

A kind of [`Object`](CoreUObject.md#object). [Explained](../system.md#assetregistryhelpers). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AssetRegistry/AssetRegistry/UAssetRegistryHelpers?application_version=4.27).

```lua
CreateAssetData(InAsset: Object, bAllowBlueprintClass: boolean) -> AssetData
GetAsset(InAssetData: AssetData) -> Object  --
GetAssetRegistry() -> Interface  --
GetClass(InAssetData: AssetData) -> class of Object
GetExportTextName(InAssetData: AssetData) -> string
GetFullName(InAssetData: AssetData) -> string
GetTagValue(InAssetData: AssetData, InTagName: name) -> boolean, OutTagValue: string
IsAssetLoaded(InAssetData: AssetData) -> boolean
IsRedirector(InAssetData: AssetData) -> boolean
IsUAsset(InAssetData: AssetData) -> boolean
IsValid(InAssetData: AssetData) -> boolean
SetFilterTagsAndValues(InFilter: ARFilter, InTagsAndValues: list of TagAndValue) -> ARFilter
ToSoftObjectPath(InAssetData: AssetData) -> SoftObjectPath
```

Values: [`ARFilter`](../values.md#arfilter), [`AssetData`](../values.md#assetdata), [`SoftObjectPath`](../values.md#softobjectpath), [`TagAndValue`](../values.md#tagandvalue).
