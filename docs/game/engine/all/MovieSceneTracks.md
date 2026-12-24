# MovieSceneTracks

Every function of Unreal's module `MovieSceneTracks` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## MovieScene3DConstraintSection

A kind of [`MovieSceneSection`](MovieScene.md#moviescenesection). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MovieSceneTracks/Sections/UMovieScene3DConstraintSection?application_version=4.27).

```lua
GetConstraintBindingID() -> MovieSceneObjectBindingID
SetConstraintBindingID(InConstraintBindingID: MovieSceneObjectBindingID)
```

Values: [`MovieSceneObjectBindingID`](../values.md#moviesceneobjectbindingid).

## MovieSceneAudioSection

A kind of [`MovieSceneSection`](MovieScene.md#moviescenesection). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MovieSceneTracks/Sections/UMovieSceneAudioSection?application_version=4.27).

```lua
GetSound() -> SoundBase
GetStartOffset() -> FrameNumber
SetSound(InSound: SoundBase)
SetStartOffset(InStartOffset: FrameNumber)
```

Values: [`FrameNumber`](../values.md#framenumber).

## MovieSceneCameraCutSection

A kind of [`MovieSceneSection`](MovieScene.md#moviescenesection). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MovieSceneTracks/Sections/UMovieSceneCameraCutSection?application_version=4.27).

```lua
GetCameraBindingID() -> MovieSceneObjectBindingID
SetCameraBindingID(InCameraBindingID: MovieSceneObjectBindingID)
```

Values: [`MovieSceneObjectBindingID`](../values.md#moviesceneobjectbindingid).

## MovieSceneCinematicShotSection

A kind of [`MovieSceneSubSection`](MovieScene.md#moviescenesubsection). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MovieSceneTracks/Sections/UMovieSceneCinematicShotSection?application_version=4.27).

```lua
GetShotDisplayName() -> string
SetShotDisplayName(InShotDisplayName: string)
```

## MovieSceneLevelVisibilitySection

A kind of [`MovieSceneSection`](MovieScene.md#moviescenesection).

```lua
GetLevelNames() -> list of name
GetVisibility() -> ELevelVisibility
SetLevelNames(InLevelNames: list of name)
SetVisibility(InVisibility: ELevelVisibility)
```

Values: [`ELevelVisibility`](../values.md#elevelvisibility).

## MovieSceneParameterSection

A kind of [`MovieSceneSection`](MovieScene.md#moviescenesection). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MovieSceneTracks/Sections/UMovieSceneParameterSection?application_version=4.27).

```lua
AddBoolParameterKey(InParameterName: name, InTime: FrameNumber, InValue: boolean)
AddColorParameterKey(InParameterName: name, InTime: FrameNumber, InValue: LinearColor)
AddScalarParameterKey(InParameterName: name, InTime: FrameNumber, InValue: number)
AddTransformParameterKey(InParameterName: name, InTime: FrameNumber, InValue: Transform)
AddVector2DParameterKey(InParameterName: name, InTime: FrameNumber, InValue: Vector2D)
AddVectorParameterKey(InParameterName: name, InTime: FrameNumber, InValue: Vector)
GetParameterNames() -> ParameterNames: set of name
RemoveBoolParameter(InParameterName: name) -> boolean
RemoveColorParameter(InParameterName: name) -> boolean
RemoveScalarParameter(InParameterName: name) -> boolean
RemoveTransformParameter(InParameterName: name) -> boolean
RemoveVector2DParameter(InParameterName: name) -> boolean
RemoveVectorParameter(InParameterName: name) -> boolean
```

Values: [`FrameNumber`](../values.md#framenumber), [`LinearColor`](../values.md#linearcolor), [`Transform`](../values.md#transform), [`Vector`](../values.md#vector), [`Vector2D`](../values.md#vector2d).

## MovieSceneTransformOrigin

A kind of `Interface`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MovieSceneTracks/Tracks/UMovieSceneTransformOrigin?application_version=4.27).

```lua
BP_GetTransformOrigin() -> Transform
```

Values: [`Transform`](../values.md#transform).
