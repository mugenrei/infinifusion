# MediaAssets

Every function of Unreal's module `MediaAssets` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## FileMediaSource

A kind of `BaseMediaSource`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MediaAssets/UFileMediaSource?application_version=4.27).

```lua
SetFilePath(Path: string)
```

## MediaBlueprintFunctionLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.media`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MediaAssets/Misc/UMediaBlueprintFunctionLibrary?application_version=4.27).

```lua
EnumerateAudioCaptureDevices(Filter: integer) -> OutDevices: list of MediaCaptureDevice
EnumerateVideoCaptureDevices(Filter: integer) -> OutDevices: list of MediaCaptureDevice
EnumerateWebcamCaptureDevices(Filter: integer) -> OutDevices: list of MediaCaptureDevice
```

Values: [`MediaCaptureDevice`](../values.md#mediacapturedevice).

## MediaComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MediaAssets/UMediaComponent?application_version=4.27).

```lua
GetMediaPlayer() -> MediaPlayer
GetMediaTexture() -> MediaTexture
```

## MediaPlayer

A kind of [`Object`](CoreUObject.md#object). [Explained](../sound.md#mediaplayer). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MediaAssets/UMediaPlayer?application_version=4.27).

```lua
CanPause() -> boolean
CanPlaySource(MediaSource: MediaSource) -> boolean
CanPlayUrl(URL: string) -> boolean
Close()
GetAudioTrackChannels(TrackIndex: integer, FormatIndex: integer) -> integer
GetAudioTrackSampleRate(TrackIndex: integer, FormatIndex: integer) -> integer
GetAudioTrackType(TrackIndex: integer, FormatIndex: integer) -> string
GetDesiredPlayerName() -> name
GetDuration() -> Timespan
GetHorizontalFieldOfView() -> number
GetMediaName() -> text
GetNumTrackFormats(TrackType: EMediaPlayerTrack, TrackIndex: integer) -> integer
GetNumTracks(TrackType: EMediaPlayerTrack) -> integer
GetPlayerName() -> name
GetPlaylist() -> MediaPlaylist
GetPlaylistIndex() -> integer
GetRate() -> number
GetSelectedTrack(TrackType: EMediaPlayerTrack) -> integer
GetSupportedRates(Unthinned: boolean) -> OutRates: list of FloatRange
GetTime() -> Timespan
GetTimeDelay() -> Timespan
GetTimeStamp() -> MediaTimeStampInfo
GetTrackDisplayName(TrackType: EMediaPlayerTrack, TrackIndex: integer) -> text
GetTrackFormat(TrackType: EMediaPlayerTrack, TrackIndex: integer) -> integer
GetTrackLanguage(TrackType: EMediaPlayerTrack, TrackIndex: integer) -> string
GetUrl() -> string
GetVerticalFieldOfView() -> number
GetVideoTrackAspectRatio(TrackIndex: integer, FormatIndex: integer) -> number
GetVideoTrackDimensions(TrackIndex: integer, FormatIndex: integer) -> IntPoint
GetVideoTrackFrameRate(TrackIndex: integer, FormatIndex: integer) -> number
GetVideoTrackFrameRates(TrackIndex: integer, FormatIndex: integer) -> FloatRange
GetVideoTrackType(TrackIndex: integer, FormatIndex: integer) -> string
GetViewRotation() -> Rotator
HasError() -> boolean
IsBuffering() -> boolean
IsClosed() -> boolean
IsConnecting() -> boolean
IsLooping() -> boolean
IsPaused() -> boolean
IsPlaying() -> boolean
IsPreparing() -> boolean
IsReady() -> boolean
Next() -> boolean
OpenFile(FilePath: string) -> boolean
OpenPlaylist(InPlaylist: MediaPlaylist) -> boolean
OpenPlaylistIndex(InPlaylist: MediaPlaylist, Index: integer) -> boolean
OpenSource(MediaSource: MediaSource) -> boolean  --
OpenSourceLatent(LatentInfo: LatentActionInfo, MediaSource: MediaSource, options: MediaPlayerOptions) -> bSuccess: boolean
OpenSourceWithOptions(MediaSource: MediaSource, options: MediaPlayerOptions) -> boolean
OpenUrl(URL: string) -> boolean
Pause() -> boolean
Play() -> boolean
PlayAndSeek()
Previous() -> boolean
Reopen() -> boolean
Rewind() -> boolean
Seek(Time: Timespan) -> boolean
SelectTrack(TrackType: EMediaPlayerTrack, TrackIndex: integer) -> boolean
SetBlockOnTime(Time: Timespan)
SetDesiredPlayerName(PlayerName: name)
SetLooping(Looping: boolean) -> boolean
SetMediaOptions(options: MediaSource)
SetNativeVolume(Volume: number) -> boolean
SetRate(rate: number) -> boolean
SetTimeDelay(TimeDelay: Timespan)
SetTrackFormat(TrackType: EMediaPlayerTrack, TrackIndex: integer, FormatIndex: integer) -> boolean
SetVideoTrackFrameRate(TrackIndex: integer, FormatIndex: integer, FrameRate: number) -> boolean
SetViewField(horizontal: number, vertical: number, Absolute: boolean) -> boolean
SetViewRotation(Rotation: Rotator, Absolute: boolean) -> boolean
SupportsRate(rate: number, Unthinned: boolean) -> boolean
SupportsScrubbing() -> boolean
SupportsSeeking() -> boolean
```

Values: [`EMediaPlayerTrack`](../values.md#emediaplayertrack), [`FloatRange`](../values.md#floatrange), [`IntPoint`](../values.md#intpoint), [`LatentActionInfo`](../values.md#latentactioninfo), [`MediaPlayerOptions`](../values.md#mediaplayeroptions), [`Rotator`](../values.md#rotator), [`Timespan`](../values.md#timespan).

## MediaPlaylist

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MediaAssets/UMediaPlaylist?application_version=4.27).

```lua
Add(MediaSource: MediaSource) -> boolean
AddFile(FilePath: string) -> boolean
AddUrl(URL: string) -> boolean
Get(Index: integer) -> MediaSource
GetNext() -> MediaSource, InOutIndex: integer
GetPrevious() -> MediaSource, InOutIndex: integer
GetRandom() -> MediaSource, OutIndex: integer
Insert(MediaSource: MediaSource, Index: integer)
Num() -> integer
Remove(MediaSource: MediaSource) -> boolean
RemoveAt(Index: integer) -> boolean
Replace(Index: integer, Replacement: MediaSource) -> boolean
```

## MediaSoundComponent

A kind of [`SynthComponent`](AudioMixer.md#synthcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MediaAssets/UMediaSoundComponent?application_version=4.27).

```lua
BP_GetAttenuationSettingsToApply() -> boolean, OutAttenuationSettings: SoundAttenuationSettings
GetEnvelopeValue() -> number
GetMediaPlayer() -> MediaPlayer
GetNormalizedSpectralData() -> list of MediaSoundComponentSpectralData
GetSpectralData() -> list of MediaSoundComponentSpectralData
SetEnableEnvelopeFollowing(bInEnvelopeFollowing: boolean)
SetEnableSpectralAnalysis(bInSpectralAnalysisEnabled: boolean)
SetEnvelopeFollowingsettings(AttackTimeMsec: integer, ReleaseTimeMsec: integer)
SetMediaPlayer(NewMediaPlayer: MediaPlayer)
SetSpectralAnalysisSettings(InFrequenciesToAnalyze: list of number, InFFTSize: EMediaSoundComponentFFTSize)
```

Values: [`EMediaSoundComponentFFTSize`](../values.md#emediasoundcomponentfftsize), [`MediaSoundComponentSpectralData`](../values.md#mediasoundcomponentspectraldata), [`SoundAttenuationSettings`](../values.md#soundattenuationsettings).

## MediaSource

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MediaAssets/UMediaSource?application_version=4.27).

```lua
GetUrl() -> string
SetMediaOptionBool(Key: name, Value: boolean)
SetMediaOptionFloat(Key: name, Value: number)
SetMediaOptionInt64(Key: name, Value: integer)
SetMediaOptionString(Key: name, Value: string)
Validate() -> boolean
```

## MediaTexture

A kind of `Texture`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MediaAssets/UMediaTexture?application_version=4.27).

```lua
GetAspectRatio() -> number
GetHeight() -> integer
GetMediaPlayer() -> MediaPlayer
GetTextureNumMips() -> integer
GetWidth() -> integer
SetMediaPlayer(NewMediaPlayer: MediaPlayer)
```
