# GeometryCache

Every function of Unreal's module `GeometryCache` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## GeometryCacheActor

A kind of [`Actor`](Engine.md#actor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/GeometryCache/AGeometryCacheActor?application_version=4.27).

```lua
GetGeometryCacheComponent() -> GeometryCacheComponent
```

## GeometryCacheComponent

A kind of [`MeshComponent`](Engine.md#meshcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/GeometryCache/UGeometryCacheComponent?application_version=4.27).

```lua
GetAnimationTime() -> number
GetDuration() -> number
GetMotionVectorScale() -> number
GetNumberOfFrames() -> integer
GetPlaybackDirection() -> number
GetPlaybackSpeed() -> number
GetStartTimeOffset() -> number
IsExtrapolatingFrames() -> boolean
IsLooping() -> boolean
IsPlaying() -> boolean
IsPlayingReversed() -> boolean
Pause()
Play()
PlayFromStart()
PlayReversed()
PlayReversedFromEnd()
SetExtrapolateFrames(bNewExtrapolating: boolean)
SetGeometryCache(NewGeomCache: GeometryCache) -> boolean
SetLooping(bNewLooping: boolean)
SetMotionVectorScale(NewMotionVectorScale: number)
SetPlaybackSpeed(NewPlaybackSpeed: number)
SetStartTimeOffset(NewStartTimeOffset: number)
Stop()
TickAtThisTime(Time: number, bInIsRunning: boolean, bInBackwards: boolean, bInIsLooping: boolean)
```

## GeometryCacheTrack_FlipbookAnimation

A kind of `GeometryCacheTrack`.

```lua
AddMeshSample(MeshData: GeometryCacheMeshData, SampleTime: number)
```

Values: [`GeometryCacheMeshData`](../values.md#geometrycachemeshdata).

## GeometryCacheTrack_TransformAnimation

A kind of `GeometryCacheTrack`.

```lua
SetMesh(NewMeshData: GeometryCacheMeshData)
```

Values: [`GeometryCacheMeshData`](../values.md#geometrycachemeshdata).

## GeometryCacheTrack_TransformGroupAnimation

A kind of `GeometryCacheTrack`.

```lua
SetMesh(NewMeshData: GeometryCacheMeshData)
```

Values: [`GeometryCacheMeshData`](../values.md#geometrycachemeshdata).
