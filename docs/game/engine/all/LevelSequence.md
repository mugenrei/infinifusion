# LevelSequence

Every function of Unreal's module `LevelSequence` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## LevelSequence

A kind of [`MovieSceneSequence`](MovieScene.md#moviescenesequence). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/LevelSequence/ULevelSequence?application_version=4.27).

```lua
CopyMetaData(InMetaData: Object) -> Object
FindMetaDataByClass(InClass: class of Object) -> Object
FindOrAddMetaDataByClass(InClass: class of Object) -> Object
RemoveMetaDataByClass(InClass: class of Object)
```

## LevelSequenceActor

A kind of [`Actor`](Engine.md#actor). [Explained](../scenes.md#levelsequenceactor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/LevelSequence/ALevelSequenceActor?application_version=4.27).

```lua
AddBinding(Binding: MovieSceneObjectBindingID, Actor: Actor, bAllowBindingsFromAsset: boolean)  --
AddBindingByTag(BindingTag: name, Actor: Actor, bAllowBindingsFromAsset: boolean)
FindNamedBinding(Tag: name) -> MovieSceneObjectBindingID
FindNamedBindings(Tag: name) -> list of MovieSceneObjectBindingID
GetSequence() -> LevelSequence  --
GetSequencePlayer() -> LevelSequencePlayer  --
HideBurnin()
LoadSequence() -> LevelSequence
OnLevelSequenceLoaded__DelegateSignature()
RemoveBinding(Binding: MovieSceneObjectBindingID, Actor: Actor)
RemoveBindingByTag(Tag: name, Actor: Actor)
ResetBinding(Binding: MovieSceneObjectBindingID)
ResetBindings()
SetBinding(Binding: MovieSceneObjectBindingID, Actors: list of Actor, bAllowBindingsFromAsset: boolean)
SetBindingByTag(BindingTag: name, Actors: list of Actor, bAllowBindingsFromAsset: boolean)
SetReplicatePlayback(ReplicatePlayback: boolean)
SetSequence(InSequence: LevelSequence)  --
ShowBurnin()
```

Values: [`MovieSceneObjectBindingID`](../values.md#moviesceneobjectbindingid).

## LevelSequenceBurnIn

A kind of [`UserWidget`](UMG.md#userwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/LevelSequence/ULevelSequenceBurnIn?application_version=4.27).

```lua
GetSettingsClass() -> class of LevelSequenceBurnInInitSettings
SetSettings(InSettings: Object)
```

## LevelSequenceBurnInOptions

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/LevelSequence/ULevelSequenceBurnInOptions?application_version=4.27).

```lua
SetBurnIn(InBurnInClass: SoftClassPath)
```

Values: [`SoftClassPath`](../values.md#softclasspath).

## LevelSequenceDirector

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/LevelSequence/ULevelSequenceDirector?application_version=4.27).

```lua
GetBoundActor(ObjectBinding: MovieSceneObjectBindingID) -> Actor
GetBoundActors(ObjectBinding: MovieSceneObjectBindingID) -> list of Actor
GetBoundObject(ObjectBinding: MovieSceneObjectBindingID) -> Object
GetBoundObjects(ObjectBinding: MovieSceneObjectBindingID) -> list of Object
GetSequence() -> MovieSceneSequence
OnCreated()
```

Values: [`MovieSceneObjectBindingID`](../values.md#moviesceneobjectbindingid).

## LevelSequenceMediaController

A kind of [`Actor`](Engine.md#actor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/LevelSequence/ALevelSequenceMediaController?application_version=4.27).

```lua
GetMediaComponent() -> MediaComponent
GetSequence() -> LevelSequenceActor
OnRep_ServerStartTimeSeconds()
Play()
SynchronizeToServer(DesyncThresholdSeconds: number)
```

## LevelSequencePlayer

A kind of [`MovieSceneSequencePlayer`](MovieScene.md#moviescenesequenceplayer). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/LevelSequence/ULevelSequencePlayer?application_version=4.27).

```lua
CreateLevelSequencePlayer(LevelSequence: LevelSequence, Settings: MovieSceneSequencePlaybackSettings) -> LevelSequencePlayer, OutActor: LevelSequenceActor
GetActiveCameraComponent() -> CameraComponent
```

Values: [`MovieSceneSequencePlaybackSettings`](../values.md#moviescenesequenceplaybacksettings).
