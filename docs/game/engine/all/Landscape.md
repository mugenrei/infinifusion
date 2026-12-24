# Landscape

Every function of Unreal's module `Landscape` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## LandscapeBlueprintBrushBase

A kind of [`Actor`](Engine.md#actor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Landscape/ALandscapeBlueprintBrushBase?application_version=4.27).

```lua
GetBlueprintRenderDependencies() -> OutStreamableAssets: list of Object
Initialize(InLandscapeTransform: Transform, InLandscapeSize: IntPoint, InLandscapeRenderTargetSize: IntPoint)
Render(InIsHeightmap: boolean, InCombinedResult: TextureRenderTarget2D, InWeightmapLayerName: name) -> TextureRenderTarget2D
RequestLandscapeUpdate()
```

Values: [`IntPoint`](../values.md#intpoint), [`Transform`](../values.md#transform).

## LandscapeComponent

A kind of [`PrimitiveComponent`](Engine.md#primitivecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Landscape/ULandscapeComponent?application_version=4.27).

```lua
EditorGetPaintLayerWeightAtLocation(InLocation: Vector, PaintLayer: LandscapeLayerInfoObject) -> number
EditorGetPaintLayerWeightByNameAtLocation(InLocation: Vector, InPaintLayerName: name) -> number
GetMaterialInstanceDynamic(InIndex: integer) -> MaterialInstanceDynamic
```

Values: [`Vector`](../values.md#vector).

## LandscapeHeightfieldCollisionComponent

A kind of [`PrimitiveComponent`](Engine.md#primitivecomponent).

```lua
GetRenderComponent() -> LandscapeComponent
```

## LandscapeProxy

A kind of [`Actor`](Engine.md#actor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Landscape/ALandscapeProxy?application_version=4.27).

```lua
ChangeComponentScreenSizeToUseSubSections(InComponentScreenSizeToUseSubSections: number)
ChangeLODDistanceFactor(InLODDistanceFactor: number)
ChangeTessellationComponentScreenSize(InTessellationComponentScreenSize: number)
ChangeTessellationComponentScreenSizeFalloff(InUseTessellationComponentScreenSizeFalloff: number)
ChangeUseTessellationComponentScreenSizeFalloff(InComponentScreenSizeToUseSubSections: boolean)
EditorApplySpline(InSplineComponent: SplineComponent, StartWidth: number, EndWidth: number, StartSideFalloff: number, EndSideFalloff: number, StartRoll: number, EndRoll: number, NumSubdivisions: integer, bRaiseHeights: boolean, bLowerHeights: boolean, PaintLayer: LandscapeLayerInfoObject, EditLayerName: name)
EditorSetLandscapeMaterial(NewLandscapeMaterial: MaterialInterface)
LandscapeExportHeightmapToRenderTarget(InRenderTarget: TextureRenderTarget2D, InExportHeightIntoRGChannel: boolean, InExportLandscapeProxies: boolean) -> boolean
SetLandscapeMaterialScalarParameterValue(ParameterName: name, Value: number)
SetLandscapeMaterialTextureParameterValue(ParameterName: name, Value: Texture)
SetLandscapeMaterialVectorParameterValue(ParameterName: name, Value: LinearColor)
```

Values: [`LinearColor`](../values.md#linearcolor).

## LandscapeSplinesComponent

A kind of [`PrimitiveComponent`](Engine.md#primitivecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Landscape/ULandscapeSplinesComponent?application_version=4.27).

```lua
GetSplineMeshComponents() -> list of SplineMeshComponent
```
