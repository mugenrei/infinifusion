# SpriteStudio6

Every function of Unreal's module `SpriteStudio6` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## Ss6Project

A kind of [`Object`](CoreUObject.md#object).

```lua
GetAnimationNames(InAnimPackName: name) -> list of name
GetAnimPackNames() -> list of name
```

## SsPlayerActor

A kind of [`Actor`](Engine.md#actor).

```lua
GetSsPlayer() -> SsPlayerComponent
OnEndPlay(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
```

## SsPlayerComponent

A kind of [`MeshComponent`](Engine.md#meshcomponent).

```lua
AddMaterialReplacement(PartName: name, InBaseMaterial: MaterialInterface)
AddMaterialReplacementByIndex(PartIndex: integer, InBaseMaterial: MaterialInterface)
AddMaterialReplacementPerBlendMode(AlphaBlendMode: EAlphaBlendType, ColorBlendMode: EColorBlendType, InBaseMaterial: MaterialInterface)
AddTextureReplacement(PartName: name, Texture: Texture)
AddTextureReplacementByIndex(PartIndex: integer, Texture: Texture)
GetFlipH() -> boolean
GetFlipV() -> boolean
GetLoopCount() -> integer
GetNumAnimations(AnimPackName: name) -> integer
GetNumAnimationsByIndex(AnimPackIndex: integer) -> integer
GetNumAnimPacks() -> integer
GetPartAttachTransform(PartIndex: integer) -> boolean, OutTransform: Transform
GetPartColorLabel(PartName: name) -> name
GetPartColorLabelByIndex(PartIndex: integer) -> name
GetPlayFrame() -> number
GetPlayingAnimationIndex() -> OutAnimPackIndex: integer, OutAnimationIndex: integer
GetPlayingAnimationName() -> OutAnimPackName: name, OutAnimationName: name
GetPlayRate() -> number
GetRenderTarget() -> Texture
IsPlaying() -> boolean
IsRoundTrip() -> boolean
Pause()
Play(AnimPackName: name, AnimationName: name, StartFrame: integer, PlayRate: number, LoopCount: integer, bRoundTrip: boolean) -> boolean
PlayByIndex(AnimPackIndex: integer, AnimationIndex: integer, StartFrame: integer, PlayRate: number, LoopCount: integer, bRoundTrip: boolean) -> boolean
RemoveMaterialReplacement(PartName: name)
RemoveMaterialReplacementAll()
RemoveMaterialReplacementAllPerBlendMode()
RemoveMaterialReplacementByIndex(PartIndex: integer)
RemoveMaterialReplacementPerBlendMode(AlphaBlendMode: EAlphaBlendType, ColorBlendMode: EColorBlendType)
RemoveTextureReplacement(PartName: name)
RemoveTextureReplacementAll()
RemoveTextureReplacementByIndex(PartIndex: integer)
Resume() -> boolean
SetFlipH(InFlipH: boolean)
SetFlipV(InFlipV: boolean)
SetLoopCount(InLoopCount: integer)
SetPlayFrame(Frame: number)
SetPlayRate(InRate: number)
SetRoundTrip(bInRoundTrip: boolean)
UpdatePlayer(DeltaSeconds: number)
```

Values: [`EAlphaBlendType`](../values.md#ealphablendtype), [`EColorBlendType`](../values.md#ecolorblendtype), [`Transform`](../values.md#transform).

## SsPlayerSlot

A kind of `PanelSlot`.

```lua
SetAttachPart(InNewPartName: name)
```

## SsPlayerWidget

A kind of [`PanelWidget`](UMG.md#panelwidget). [Explained](../menus.md#ssplayerwidget).

```lua
AddMaterialReplacement(PartName: name, InBaseMaterial: MaterialInterface)  --
AddMaterialReplacementByIndex(PartIndex: integer, InBaseMaterial: MaterialInterface)
AddMaterialReplacementPerBlendMode(AlphaBlendMode: EAlphaBlendType, ColorBlendMode: EColorBlendType, InBaseMaterial: MaterialInterface)  --
AddTextureReplacement(PartName: name, Texture: Texture)
AddTextureReplacementByIndex(PartIndex: integer, Texture: Texture)
GetCanSlateTick() -> boolean
GetFlipH() -> boolean
GetFlipV() -> boolean
GetInstancePartPlayFrame(PartName: name) -> number  --
GetLoopCount() -> integer
GetNumAnimations(AnimPackName: name) -> integer
GetNumAnimationsByIndex(AnimPackIndex: integer) -> integer
GetNumAnimPacks() -> integer
GetPartColorLabel(PartName: name) -> name
GetPartColorLabelByIndex(PartIndex: integer) -> name
GetPartIndexFromName(InPartName: name) -> integer
GetPartTransform(PartName: name) -> boolean, OutPosition: Vector2D, OutAngle: number, OutScale: Vector2D  --
GetPartTransformByIndex(PartIndex: integer) -> boolean, OutPosition: Vector2D, OutAngle: number, OutScale: Vector2D
GetPlayFrame() -> number  --
GetPlayingAnimationIndex() -> OutAnimPackIndex: integer, OutAnimationIndex: integer  --
GetPlayingAnimationName() -> OutAnimPackName: name, OutAnimationName: name  --
GetPlayRate() -> number  --
GetRenderTarget() -> Texture
IsPlaying() -> boolean  --
IsRoundTrip() -> boolean
Pause()  --
Play(AnimPackName: name, AnimationName: name, StartFrame: integer, PlayRate: number, LoopCount: integer, bRoundTrip: boolean) -> boolean  --
PlayByIndex(AnimPackIndex: integer, AnimationIndex: integer, StartFrame: integer, PlayRate: number, LoopCount: integer, bRoundTrip: boolean) -> boolean  --
RemoveMaterialReplacement(PartName: name)
RemoveMaterialReplacementAll()  --
RemoveMaterialReplacementAllPerBlendMode()
RemoveMaterialReplacementByIndex(PartIndex: integer)
RemoveMaterialReplacementPerBlendMode(AlphaBlendMode: EAlphaBlendType, ColorBlendMode: EColorBlendType)
RemoveTextureReplacement(PartName: name)
RemoveTextureReplacementAll()
RemoveTextureReplacementByIndex(PartIndex: integer)
Resume() -> boolean  --
SetCanSlateTick(bInCanTick: boolean)  --
SetFlipH(InFlipH: boolean)
SetFlipV(InFlipV: boolean)
SetInstancePartPlayFrame(PartName: name, Frame: number)  --
SetLoopCount(InLoopCount: integer)
SetPlayFrame(Frame: number)  --
SetPlayRate(InRate: number)
SetRoundTrip(bInRoundTrip: boolean)
UpdatePlayer(DeltaSeconds: number)  --
```

Values: [`EAlphaBlendType`](../values.md#ealphablendtype), [`EColorBlendType`](../values.md#ecolorblendtype), [`Vector2D`](../values.md#vector2d).

## SsStatics

A kind of `BlueprintFunctionLibrary`. `unreal.ss_statics`.

```lua
SpawnSsPlayerAtLocation(SsProject: Ss6Project, AnimPackName: name, AnimationName: name, UUPerPixel: number, Location: Vector, Rotation: Rotator, bAutoDestroy: boolean, TranslucencySortPriority: integer) -> SsPlayerActor
SpawnSsPlayerAtLocationByIndex(SsProject: Ss6Project, AnimPackIndex: integer, AnimationIndex: integer, UUPerPixel: number, Location: Vector, Rotation: Rotator, bAutoDestroy: boolean, TranslucencySortPriority: integer) -> SsPlayerActor
```

Values: [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).
