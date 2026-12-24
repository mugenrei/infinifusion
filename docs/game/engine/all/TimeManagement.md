# TimeManagement

Every function of Unreal's module `TimeManagement` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## TimeManagementBlueprintLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.time_management`. [Explained](../scenes.md#timemanagementblueprintlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/TimeManagement/UTimeManagementBlueprintLibrary?application_version=4.27).

```lua
Add_FrameNumberFrameNumber(A: FrameNumber, B: FrameNumber) -> FrameNumber
Add_FrameNumberInteger(A: FrameNumber, B: integer) -> FrameNumber
Conv_FrameNumberToInteger(InFrameNumber: FrameNumber) -> integer
Conv_FrameRateToSeconds(InFrameRate: FrameRate) -> number
Conv_QualifiedFrameTimeToSeconds(InFrameTime: QualifiedFrameTime) -> number  --
Conv_TimecodeToString(InTimecode: Timecode, bForceSignDisplay: boolean) -> string
Divide_FrameNumberInteger(A: FrameNumber, B: integer) -> FrameNumber
GetTimecode() -> Timecode
GetTimecodeFrameRate() -> FrameRate
IsValid_Framerate(InFrameRate: FrameRate) -> boolean
IsValid_MultipleOf(InFrameRate: FrameRate, OtherFramerate: FrameRate) -> boolean
Multiply_FrameNumberInteger(A: FrameNumber, B: integer) -> FrameNumber
Multiply_SecondsFrameRate(TimeInSeconds: number, FrameRate: FrameRate) -> FrameTime
SnapFrameTimeToRate(SourceTime: FrameTime, SourceRate: FrameRate, SnapToRate: FrameRate) -> FrameTime
Subtract_FrameNumberFrameNumber(A: FrameNumber, B: FrameNumber) -> FrameNumber
Subtract_FrameNumberInteger(A: FrameNumber, B: integer) -> FrameNumber
TransformTime(SourceTime: FrameTime, SourceRate: FrameRate, DestinationRate: FrameRate) -> FrameTime
```

Values: [`FrameNumber`](../values.md#framenumber), [`FrameRate`](../values.md#framerate), [`FrameTime`](../values.md#frametime), [`QualifiedFrameTime`](../values.md#qualifiedframetime), [`Timecode`](../values.md#timecode).
