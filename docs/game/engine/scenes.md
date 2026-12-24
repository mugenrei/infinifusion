# Scenes and timelines

A scene of the story is a *sequence*: cameras, figures, sounds and lights on one line of time. An actor on the map plays it. Small movements in a Blueprint, such as a door, have a *timeline*.

```lua
-- Tells which sequence begins.
unreal.class("/Script/MovieScene.MovieSceneSequencePlayer").Play.on("post", function(call)
    infinifusion.log("scene:", unreal.object.get(call.self, "Sequence"))
end)
```

And this plays one and tidies up after it:

```lua
local actor, player
infinifusion.tick.on(function()
    local object, world = unreal.object, unreal.gameplay_statics
    if not actor then
        if not world.GetPlayerPawn(0) then return end
        local place = unreal.math.MakeTransform({}, {}, { X = 1, Y = 1, Z = 1 })
        actor = world.BeginDeferredActorSpawnFromClass("/Script/LevelSequence.LevelSequenceActor", place, "AlwaysSpawn", nil)
        world.FinishSpawningActor(actor, place)
        object.call(actor, "SetSequence", unreal.system.LoadAsset_Blocking("/Game/Design/Event/Common/Sequencer/SEQ_KeyFreeEvent.SEQ_KeyFreeEvent"))
        player = object.call(actor, "GetSequencePlayer")
        object.call(player, "Play")
    elseif player and not object.call(player, "IsPlaying") then
        object.call(actor, "K2_DestroyActor")
        player = nil
    end
end)
```

## LevelSequenceActor

What plays a scene on the map. [All its 18 functions](all/LevelSequence.md#levelsequenceactor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/LevelSequence/ALevelSequenceActor?application_version=4.27). It has the functions of [`Actor`](actors.md#actor) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `GetSequencePlayer() -> LevelSequencePlayer` | Its player, for the functions below. | 236 |
| `SetSequence(InSequence: LevelSequence)`<br>`GetSequence() -> LevelSequence` | Which sequence it plays. | 229 |
| `AddBinding(Binding: MovieSceneObjectBindingID, Actor: Actor, bAllowBindingsFromAsset: boolean)` | Puts an actor of the map into a role of the sequence. `Binding` is the role; with `bAllowBindingsFromAsset` false only this actor has it. | 230 |

Values: [`MovieSceneObjectBindingID`](values.md#moviesceneobjectbindingid).

## MovieSceneSequencePlayer

The player of a sequence. [All its 42 functions](all/MovieScene.md#moviescenesequenceplayer). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MovieScene/UMovieSceneSequencePlayer?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `Play()` | Plays it from where it is. | 230 |
| `PlayLooping(NumLoops: integer)` | The same so many times more; -1 is for ever. | 228 |
| `Pause()` | Stops it where it is. | 9 |
| `Stop()` | Ends it and goes to its end. | 231 |
| `IsPlaying() -> boolean` | Whether it plays. | 18 |
| `SetPlayRate(PlayRate: number)` | How fast: 1 is normal, below 0 backwards. | 2 |
| `GetDuration() -> QualifiedFrameTime` | How long it is, in frames and how many of them make a second. | 3 |
| `SetPlaybackPosition(PlaybackParams: MovieSceneSequencePlaybackParams)` | Goes to a place in it, and does what lies on the way. | 1 |

Values: [`MovieSceneSequencePlaybackParams`](values.md#moviescenesequenceplaybackparams), [`QualifiedFrameTime`](values.md#qualifiedframetime).

## TimeManagementBlueprintLibrary

Frames and seconds, `unreal.time_management`. [All its 17 functions](all/TimeManagement.md#timemanagementblueprintlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/TimeManagement/UTimeManagementBlueprintLibrary?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `Conv_QualifiedFrameTimeToSeconds(InFrameTime: QualifiedFrameTime) -> number` | What `GetDuration` gives, in seconds. | 3 |

Values: [`QualifiedFrameTime`](values.md#qualifiedframetime).

## TimelineComponent

A value that changes over time. [All its 23 functions](all/Engine.md#timelinecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UTimelineComponent?application_version=4.27). It has the functions of [`ActorComponent`](actors.md#actorcomponent) too.

It runs the curves of a Blueprint and calls the Blueprint in each frame with their values.

| Function | What it does | Used |
| --- | --- | ---: |
| `PlayFromStart()`<br>`Play()` | Plays it from the start, or from where it is. | 205 |
| `ReverseFromEnd()`<br>`reverse()` | Plays it backwards from its end, or from where it is. | 38 |
| `Stop()` | Stops it where it is. | 35 |
| `IsPlaying() -> boolean`<br>`IsReversing() -> boolean` | Whether it plays, and whether backwards. | 7 |
| `SetPlayRate(NewRate: number)` | How fast: 1 is normal. | 83 |
| `SetNewTime(NewTime: number)` | Goes to a second of it, without calling anybody. | 13 |
| `SetPlaybackPosition(NewPosition: number, bFireEvents: boolean, bFireUpdate: boolean)` | The same; the last two inputs say whether marks on the way and the new values are told. | 1 |
| `GetPlaybackPosition() -> number` | Where it is, in seconds. | 2 |
| `SetTimelineLength(NewLength: number)`<br>`GetTimelineLength() -> number` | How long it is, in seconds. | 19 |
| `SetFloatCurve(NewFloatCurve: CurveFloat, FloatTrackName: name)`<br>`SetVectorCurve(NewVectorCurve: CurveVector, VectorTrackName: name)`<br>`SetLinearColorCurve(NewLinearColorCurve: CurveLinearColor, LinearColorTrackName: name)` | Another curve for one of its tracks, by the track's name. | 8 |

## CurveBase

A curve. [All its 2 functions](all/Engine.md#curvebase). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Curves/UCurveBase?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `GetTimeRange() -> MinTime: number, maxTime: number` | Where it begins and ends. | 18 |

## CurveFloat

A curve of a number. [What it takes and gives](all/Engine.md#curvefloat). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Curves/UCurveFloat?application_version=4.27). It has the functions of [`CurveBase`](scenes.md#curvebase) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `GetFloatValue(InTime: number) -> number` | Its value at a time. | 21 |

## CurveVector

A curve of three numbers. [What it takes and gives](all/Engine.md#curvevector). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Curves/UCurveVector?application_version=4.27). It has the functions of [`CurveBase`](scenes.md#curvebase) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `GetVectorValue(InTime: number) -> Vector` | Its value at a time. | 11 |

Values: [`Vector`](values.md#vector).

## CurveLinearColor

A curve of a colour. [All its 3 functions](all/Engine.md#curvelinearcolor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Curves/UCurveLinearColor?application_version=4.27). It has the functions of [`CurveBase`](scenes.md#curvebase) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `GetLinearColorValue(InTime: number) -> LinearColor` | Its value at a time. | 7 |

Values: [`LinearColor`](values.md#linearcolor).

## SceneCaptureComponent2D

A camera that paints into a picture. [All its 3 functions](all/Engine.md#scenecapturecomponent2d). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USceneCaptureComponent2D?application_version=4.27). It has the functions of [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `CaptureScene()` | Paints it now. | 1 |
