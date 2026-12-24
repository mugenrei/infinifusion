# Paper2D

Every function of Unreal's module `Paper2D` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## PaperFlipbook

A kind of [`Object`](CoreUObject.md#object).

```lua
GetKeyFrameIndexAtTime(Time: number, bClampToEnds: boolean) -> integer
GetNumFrames() -> integer
GetNumKeyFrames() -> integer
GetSpriteAtFrame(FrameIndex: integer) -> PaperSprite
GetSpriteAtTime(Time: number, bClampToEnds: boolean) -> PaperSprite
GetTotalDuration() -> number
IsValidKeyFrameIndex(Index: integer) -> boolean
```

## PaperFlipbookComponent

A kind of [`MeshComponent`](Engine.md#meshcomponent). [Explained](../meshes.md#paperflipbookcomponent).

```lua
GetFlipbook() -> PaperFlipbook
GetFlipbookFramerate() -> number
GetFlipbookLength() -> number
GetFlipbookLengthInFrames() -> integer
GetPlaybackPosition() -> number
GetPlaybackPositionInFrames() -> integer
GetPlayRate() -> number
GetSpriteColor() -> LinearColor
IsLooping() -> boolean
IsPlaying() -> boolean
IsReversing() -> boolean
OnRep_SourceFlipbook(OldFlipbook: PaperFlipbook)
Play()
PlayFromStart()
reverse()
ReverseFromEnd()
SetFlipbook(NewFlipbook: PaperFlipbook) -> boolean  --
SetLooping(bNewLooping: boolean)
SetNewTime(NewTime: number)
SetPlaybackPosition(NewPosition: number, bFireEvents: boolean)
SetPlaybackPositionInFrames(NewFramePosition: integer, bFireEvents: boolean)
SetPlayRate(NewRate: number)
SetSpriteColor(NewColor: LinearColor)
Stop()
```

Values: [`LinearColor`](../values.md#linearcolor).

## PaperGroupedSpriteComponent

A kind of [`MeshComponent`](Engine.md#meshcomponent).

```lua
AddInstance(Transform: Transform, Sprite: PaperSprite, bWorldSpace: boolean, Color: LinearColor) -> integer
ClearInstances()
GetInstanceCount() -> integer
GetInstanceTransform(InstanceIndex: integer, bWorldSpace: boolean) -> boolean, OutInstanceTransform: Transform
RemoveInstance(InstanceIndex: integer) -> boolean
SortInstancesAlongAxis(WorldSpaceSortAxis: Vector)
UpdateInstanceColor(InstanceIndex: integer, NewInstanceColor: LinearColor, bMarkRenderStateDirty: boolean) -> boolean
UpdateInstanceTransform(InstanceIndex: integer, NewInstanceTransform: Transform, bWorldSpace: boolean, bMarkRenderStateDirty: boolean, bTeleport: boolean) -> boolean
```

Values: [`LinearColor`](../values.md#linearcolor), [`Transform`](../values.md#transform), [`Vector`](../values.md#vector).

## PaperSpriteBlueprintLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.paper_sprite`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/Paper2D/UPaperSpriteBlueprintLibrary?application_version=4.27).

```lua
MakeBrushFromSprite(Sprite: PaperSprite, Width: integer, Height: integer) -> SlateBrush
```

Values: [`SlateBrush`](../values.md#slatebrush).

## PaperSpriteComponent

A kind of [`MeshComponent`](Engine.md#meshcomponent).

```lua
GetSprite() -> PaperSprite
SetSprite(NewSprite: PaperSprite) -> boolean
SetSpriteColor(NewColor: LinearColor)
```

Values: [`LinearColor`](../values.md#linearcolor).

## PaperTerrainComponent

A kind of [`PrimitiveComponent`](Engine.md#primitivecomponent).

```lua
SetTerrainColor(NewColor: LinearColor)
```

Values: [`LinearColor`](../values.md#linearcolor).

## PaperTileMapComponent

A kind of [`MeshComponent`](Engine.md#meshcomponent).

```lua
AddNewLayer() -> PaperTileLayer
CreateNewTileMap(MapWidth: integer, MapHeight: integer, TileWidth: integer, TileHeight: integer, PixelsPerUnrealUnit: number, bCreateLayer: boolean)
GetLayerColor(Layer: integer) -> LinearColor
GetMapSize() -> MapWidth: integer, MapHeight: integer, NumLayers: integer
GetTile(X: integer, Y: integer, Layer: integer) -> PaperTileInfo
GetTileCenterPosition(TileX: integer, TileY: integer, LayerIndex: integer, bWorldSpace: boolean) -> Vector
GetTileCornerPosition(TileX: integer, TileY: integer, LayerIndex: integer, bWorldSpace: boolean) -> Vector
GetTileMapColor() -> LinearColor
GetTilePolygon(TileX: integer, TileY: integer, LayerIndex: integer, bWorldSpace: boolean) -> Points: list of Vector
MakeTileMapEditable()
OwnsTileMap() -> boolean
RebuildCollision()
ResizeMap(NewWidthInTiles: integer, NewHeightInTiles: integer)
SetDefaultCollisionThickness(Thickness: number, bRebuildCollision: boolean)
SetLayerCollision(Layer: integer, bHasCollision: boolean, bOverrideThickness: boolean, CustomThickness: number, bOverrideOffset: boolean, CustomOffset: number, bRebuildCollision: boolean)
SetLayerColor(NewColor: LinearColor, Layer: integer)
SetTile(X: integer, Y: integer, Layer: integer, NewValue: PaperTileInfo)
SetTileMap(NewTileMap: PaperTileMap) -> boolean
SetTileMapColor(NewColor: LinearColor)
```

Values: [`LinearColor`](../values.md#linearcolor), [`PaperTileInfo`](../values.md#papertileinfo), [`Vector`](../values.md#vector).

## TileMapBlueprintLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.tile_map`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/Paper2D/UTileMapBlueprintLibrary?application_version=4.27).

```lua
BreakTile(Tile: PaperTileInfo) -> TileIndex: integer, TileSet: PaperTileSet, bFlipH: boolean, bFlipV: boolean, bFlipD: boolean
GetTileTransform(Tile: PaperTileInfo) -> Transform
GetTileUserData(Tile: PaperTileInfo) -> name
MakeTile(TileIndex: integer, TileSet: PaperTileSet, bFlipH: boolean, bFlipV: boolean, bFlipD: boolean) -> PaperTileInfo
```

Values: [`PaperTileInfo`](../values.md#papertileinfo), [`Transform`](../values.md#transform).
