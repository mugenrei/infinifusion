# MovieScene

Every function of Unreal's module `MovieScene` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## MovieSceneCustomClockSource

A kind of `Interface`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MovieScene/Evaluation/UMovieSceneCustomClockSource?application_version=4.27).

```lua
OnRequestCurrentTime(InCurrentTime: QualifiedFrameTime, InPlayRate: number) -> FrameTime
OnStartPlaying(InStartTime: QualifiedFrameTime)
OnStopPlaying(InStopTime: QualifiedFrameTime)
OnTick(DeltaSeconds: number, InPlayRate: number)
```

Values: [`FrameTime`](../values.md#frametime), [`QualifiedFrameTime`](../values.md#qualifiedframetime).

## MovieSceneEasingFunction

A kind of `Interface`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MovieScene/Generators/UMovieSceneEasingFunction?application_version=4.27).

```lua
OnEvaluate(Interp: number) -> number
```

## MovieSceneSection

A kind of `MovieSceneSignedObject`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MovieScene/UMovieSceneSection?application_version=4.27).

```lua
GetBlendType() -> OptionalMovieSceneBlendType
GetCompletionMode() -> EMovieSceneCompletionMode
GetOverlapPriority() -> integer
GetPostRollFrames() -> integer
GetPreRollFrames() -> integer
GetRowIndex() -> integer
IsActive() -> boolean
IsLocked() -> boolean
SetBlendType(InBlendType: EMovieSceneBlendType)
SetCompletionMode(InCompletionMode: EMovieSceneCompletionMode)
SetIsActive(bInIsActive: boolean)
SetIsLocked(bInIsLocked: boolean)
SetOverlapPriority(NewPriority: integer)
SetPostRollFrames(InPostRollFrames: integer)
SetPreRollFrames(InPreRollFrames: integer)
SetRowIndex(NewRowIndex: integer)
```

Values: [`EMovieSceneBlendType`](../values.md#emoviesceneblendtype), [`EMovieSceneCompletionMode`](../values.md#emoviescenecompletionmode), [`OptionalMovieSceneBlendType`](../values.md#optionalmoviesceneblendtype).

## MovieSceneSequence

A kind of `MovieSceneSignedObject`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MovieScene/UMovieSceneSequence?application_version=4.27).

```lua
FindBindingByTag(InBindingName: name) -> MovieSceneObjectBindingID
FindBindingsByTag(InBindingName: name) -> list of MovieSceneObjectBindingID
```

Values: [`MovieSceneObjectBindingID`](../values.md#moviesceneobjectbindingid).

## MovieSceneSequencePlayer

A kind of [`Object`](CoreUObject.md#object). [Explained](../scenes.md#moviescenesequenceplayer). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MovieScene/UMovieSceneSequencePlayer?application_version=4.27).

```lua
ChangePlaybackDirection()
GetBoundObjects(ObjectBinding: MovieSceneObjectBindingID) -> list of Object
GetCurrentTime() -> QualifiedFrameTime
GetDisableCameraCuts() -> boolean
GetDuration() -> QualifiedFrameTime  --
GetEndTime() -> QualifiedFrameTime
GetFrameDuration() -> integer
GetFrameRate() -> FrameRate
GetObjectBindings(InObject: Object) -> list of MovieSceneObjectBindingID
GetPlayRate() -> number
GetSequence() -> MovieSceneSequence
GetStartTime() -> QualifiedFrameTime
GoToEndAndStop()
IsPaused() -> boolean
IsPlaying() -> boolean  --
IsReversed() -> boolean
JumpToFrame(NewPosition: FrameTime)
JumpToMarkedFrame(InLabel: string) -> boolean
JumpToSeconds(TimeInSeconds: number)
Pause()  --
Play()  --
PlayLooping(NumLoops: integer)  --
PlayReverse()
PlayTo(PlaybackParams: MovieSceneSequencePlaybackParams)
PlayToFrame(NewPosition: FrameTime)
PlayToMarkedFrame(InLabel: string) -> boolean
PlayToSeconds(TimeInSeconds: number)
RestoreState()
RPC_ExplicitServerUpdateEvent(Method: EUpdatePositionMethod, RelevantTime: FrameTime)
RPC_OnStopEvent(StoppedTime: FrameTime)
Scrub()
ScrubToFrame(NewPosition: FrameTime)
ScrubToMarkedFrame(InLabel: string) -> boolean
ScrubToSeconds(TimeInSeconds: number)
SetDisableCameraCuts(bInDisableCameraCuts: boolean)
SetFrameRange(StartFrame: integer, Duration: integer, SubFrames: number)
SetFrameRate(FrameRate: FrameRate)
SetPlaybackPosition(PlaybackParams: MovieSceneSequencePlaybackParams)  --
SetPlayRate(PlayRate: number)  --
SetTimeRange(startTime: number, Duration: number)
Stop()  --
StopAtCurrentTime()
```

Values: [`EUpdatePositionMethod`](../values.md#eupdatepositionmethod), [`FrameRate`](../values.md#framerate), [`FrameTime`](../values.md#frametime), [`MovieSceneObjectBindingID`](../values.md#moviesceneobjectbindingid), [`MovieSceneSequencePlaybackParams`](../values.md#moviescenesequenceplaybackparams), [`QualifiedFrameTime`](../values.md#qualifiedframetime).

## MovieSceneSubSection

A kind of [`MovieSceneSection`](MovieScene.md#moviescenesection). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MovieScene/Sections/UMovieSceneSubSection?application_version=4.27).

```lua
GetSequence() -> MovieSceneSequence
SetSequence(Sequence: MovieSceneSequence)
```
