# MovieSceneCapture

Every function of Unreal's module `MovieSceneCapture` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## MovieSceneCapture

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MovieSceneCapture/UMovieSceneCapture?application_version=4.27).

```lua
GetAudioCaptureProtocol() -> MovieSceneCaptureProtocolBase
GetImageCaptureProtocol() -> MovieSceneCaptureProtocolBase
SetAudioCaptureProtocolType(ProtocolType: class of MovieSceneCaptureProtocolBase)
SetImageCaptureProtocolType(ProtocolType: class of MovieSceneCaptureProtocolBase)
```

## MovieSceneCaptureEnvironment

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MovieSceneCapture/UMovieSceneCaptureEnvironment?application_version=4.27).

```lua
FindAudioCaptureProtocol() -> MovieSceneAudioCaptureProtocolBase
FindImageCaptureProtocol() -> MovieSceneImageCaptureProtocolBase
GetCaptureElapsedTime() -> number
GetCaptureFrameNumber() -> integer
IsCaptureInProgress() -> boolean
```

## MovieSceneCaptureProtocolBase

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MovieSceneCapture/UMovieSceneCaptureProtocolBase?application_version=4.27).

```lua
GetState() -> EMovieSceneCaptureProtocolState
IsCapturing() -> boolean
```

Values: [`EMovieSceneCaptureProtocolState`](../values.md#emoviescenecaptureprotocolstate).

## UserDefinedCaptureProtocol

A kind of `MovieSceneImageCaptureProtocolBase`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MovieSceneCapture/Protocols/UUserDefinedCaptureProtocol?application_version=4.27).

```lua
GenerateFilename(InFrameMetrics: FrameMetrics) -> string
GetCurrentFrameMetrics() -> FrameMetrics
OnBeginFinalize()
OnCanFinalize() -> boolean
OnCaptureFrame()
OnFinalize()
OnPauseCapture()
OnPixelsReceived(Pixels: CapturedPixels, ID: CapturedPixelsID, FrameMetrics: FrameMetrics)
OnPreTick()
OnSetup() -> boolean
OnStartCapture()
OnTick()
OnWarmUp()
ResolveBuffer(Buffer: Texture, BufferID: CapturedPixelsID)
StartCapturingFinalPixels(StreamID: CapturedPixelsID)
StopCapturingFinalPixels()
```

Values: [`CapturedPixels`](../values.md#capturedpixels), [`CapturedPixelsID`](../values.md#capturedpixelsid), [`FrameMetrics`](../values.md#framemetrics).

## UserDefinedImageCaptureProtocol

A kind of [`UserDefinedCaptureProtocol`](MovieSceneCapture.md#userdefinedcaptureprotocol). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MovieSceneCapture/Protocols/UUserDefinedImageCaptureProtocol?application_version=4.27).

```lua
GenerateFilenameForBuffer(Buffer: Texture, StreamID: CapturedPixelsID) -> string
GenerateFilenameForCurrentFrame() -> string
WriteImageToDisk(PixelData: CapturedPixels, StreamID: CapturedPixelsID, FrameMetrics: FrameMetrics, bCopyImageData: boolean)
```

Values: [`CapturedPixels`](../values.md#capturedpixels), [`CapturedPixelsID`](../values.md#capturedpixelsid), [`FrameMetrics`](../values.md#framemetrics).
