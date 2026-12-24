# EyeTracker

Every function of Unreal's module `EyeTracker` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## EyeTrackerFunctionLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.eye_tracker`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/EyeTracker/UEyeTrackerFunctionLibrary?application_version=4.27).

```lua
GetGazeData() -> boolean, OutGazeData: EyeTrackerGazeData
GetStereoGazeData() -> boolean, OutGazeData: EyeTrackerStereoGazeData
IsEyeTrackerConnected() -> boolean
IsStereoGazeDataAvailable() -> boolean
SetEyeTrackedPlayer(PlayerController: PlayerController)
```

Values: [`EyeTrackerGazeData`](../values.md#eyetrackergazedata), [`EyeTrackerStereoGazeData`](../values.md#eyetrackerstereogazedata).
