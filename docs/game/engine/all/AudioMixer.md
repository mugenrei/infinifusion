# AudioMixer

Every function of Unreal's module `AudioMixer` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## AudioMixerBlueprintLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.audio_mixer`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AudioMixer/UAudioMixerBlueprintLibrary?application_version=4.27).

```lua
AddMasterSubmixEffect(SubmixEffectPreset: SoundEffectSubmixPreset)
AddSourceEffectToPresetChain(PresetChain: SoundEffectSourcePresetChain, Entry: SourceEffectChainEntry)
AddSubmixEffect(SoundSubmix: SoundSubmix, SubmixEffectPreset: SoundEffectSubmixPreset) -> integer
ClearMasterSubmixEffects()
ClearSubmixEffectChainOverride(SoundSubmix: SoundSubmix, FadeTimeSec: number)
ClearSubmixEffects(SoundSubmix: SoundSubmix)
GetMagnitudeForFrequencies(Frequencies: list of number, SubmixToAnalyze: SoundSubmix) -> Magnitudes: list of number
GetNumberOfEntriesInSourceEffectChain(PresetChain: SoundEffectSourcePresetChain) -> integer
GetPhaseForFrequencies(Frequencies: list of number, SubmixToAnalyze: SoundSubmix) -> Phases: list of number
IsAudioBusActive(AudioBus: AudioBus) -> boolean
MakeFullSpectrumSpectralAnalysisBandSettings(InNumBands: integer, InMinimumFrequency: number, InMaximumFrequency: number, InAttackTimeMsec: integer, InReleaseTimeMsec: integer) -> list of SoundSubmixSpectralAnalysisBandSettings
MakeMusicalSpectralAnalysisBandSettings(InNumSemitones: integer, InStartingMusicalNote: EMusicalNoteName, InStartingOctave: integer, InAttackTimeMsec: integer, InReleaseTimeMsec: integer) -> list of SoundSubmixSpectralAnalysisBandSettings
MakePresetSpectralAnalysisBandSettings(InBandPresetType: EAudioSpectrumBandPresetType, InNumBands: integer, InAttackTimeMsec: integer, InReleaseTimeMsec: integer) -> list of SoundSubmixSpectralAnalysisBandSettings
PauseRecordingOutput(SubmixToPause: SoundSubmix)
PrimeSoundCueForPlayback(SoundCue: SoundCue)
PrimeSoundForPlayback(SoundWave: SoundWave, OnLoadCompletion: function)
RemoveMasterSubmixEffect(SubmixEffectPreset: SoundEffectSubmixPreset)
RemoveSourceEffectFromPresetChain(PresetChain: SoundEffectSourcePresetChain, entryIndex: integer)
RemoveSubmixEffect(SoundSubmix: SoundSubmix, SubmixEffectPreset: SoundEffectSubmixPreset)
RemoveSubmixEffectAtIndex(SoundSubmix: SoundSubmix, SubmixChainIndex: integer)
RemoveSubmixEffectPreset(SoundSubmix: SoundSubmix, SubmixEffectPreset: SoundEffectSubmixPreset)
RemoveSubmixEffectPresetAtIndex(SoundSubmix: SoundSubmix, SubmixChainIndex: integer)
ReplaceSoundEffectSubmix(InSoundSubmix: SoundSubmix, SubmixChainIndex: integer, SubmixEffectPreset: SoundEffectSubmixPreset)
ReplaceSubmixEffect(InSoundSubmix: SoundSubmix, SubmixChainIndex: integer, SubmixEffectPreset: SoundEffectSubmixPreset)
ResumeRecordingOutput(SubmixToPause: SoundSubmix)
SetBypassSourceEffectChainEntry(PresetChain: SoundEffectSourcePresetChain, entryIndex: integer, bBypassed: boolean)
SetSubmixEffectChainOverride(SoundSubmix: SoundSubmix, SubmixEffectPresetChain: list of SoundEffectSubmixPreset, FadeTimeSec: number)
StartAnalyzingOutput(SubmixToAnalyze: SoundSubmix, FFTSize: EFFTSize, InterpolationMethod: EFFTPeakInterpolationMethod, WindowType: EFFTWindowType, HopSize: number, SpectrumType: EAudioSpectrumType)
StartAudioBus(AudioBus: AudioBus)
StartRecordingOutput(ExpectedDuration: number, SubmixToRecord: SoundSubmix)
StopAnalyzingOutput(SubmixToStopAnalyzing: SoundSubmix)
StopAudioBus(AudioBus: AudioBus)
StopRecordingOutput(ExportType: EAudioRecordingExportType, Name: string, Path: string, SubmixToRecord: SoundSubmix, ExistingSoundWaveToOverwrite: SoundWave) -> SoundWave
TrimAudioCache(InMegabytesToFree: number) -> number
```

Values: [`EAudioRecordingExportType`](../values.md#eaudiorecordingexporttype), [`EAudioSpectrumBandPresetType`](../values.md#eaudiospectrumbandpresettype), [`EAudioSpectrumType`](../values.md#eaudiospectrumtype), [`EFFTPeakInterpolationMethod`](../values.md#efftpeakinterpolationmethod), [`EFFTSize`](../values.md#efftsize), [`EFFTWindowType`](../values.md#efftwindowtype), [`EMusicalNoteName`](../values.md#emusicalnotename), [`SoundSubmixSpectralAnalysisBandSettings`](../values.md#soundsubmixspectralanalysisbandsettings), [`SourceEffectChainEntry`](../values.md#sourceeffectchainentry).

## QuartzClockHandle

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AudioMixer/Quartz/UQuartzClockHandle?application_version=4.27).

```lua
GetBeatsPerMinute() -> number
GetCurrentTimestamp() -> QuartzTransportTimeStamp
GetDurationOfQuantizationTypeInSeconds(QuantizationType: EQuartzCommandQuantization, Multiplier: number) -> number
GetEstimatedRunTime() -> number
GetMillisecondsPerTick() -> number
GetSecondsPerTick() -> number
GetThirtySecondNotesPerMinute() -> number
GetTicksPerSecond() -> number
IsClockRunning() -> boolean
PauseClock() -> ClockHandle: QuartzClockHandle
ResetTransport(InDelegate: function)
ResetTransportQuantized(InQuantizationBoundary: QuartzQuantizationBoundary, InDelegate: function) -> ClockHandle: QuartzClockHandle
ResumeClock() -> ClockHandle: QuartzClockHandle
SetBeatsPerMinute(QuantizationBoundary: QuartzQuantizationBoundary, Delegate: function, BeatsPerMinute: number) -> ClockHandle: QuartzClockHandle
SetMillisecondsPerTick(QuantizationBoundary: QuartzQuantizationBoundary, Delegate: function, MillisecondsPerTick: number) -> ClockHandle: QuartzClockHandle
SetSecondsPerTick(QuantizationBoundary: QuartzQuantizationBoundary, Delegate: function, SecondsPerTick: number) -> ClockHandle: QuartzClockHandle
SetThirtySecondNotesPerMinute(QuantizationBoundary: QuartzQuantizationBoundary, Delegate: function, ThirtySecondsNotesPerMinute: number) -> ClockHandle: QuartzClockHandle
SetTicksPerSecond(QuantizationBoundary: QuartzQuantizationBoundary, Delegate: function, TicksPerSecond: number) -> ClockHandle: QuartzClockHandle
StartClock() -> ClockHandle: QuartzClockHandle
StartOtherClock(OtherClockName: name, InQuantizationBoundary: QuartzQuantizationBoundary, InDelegate: function)
StopClock(CancelPendingEvents: boolean) -> ClockHandle: QuartzClockHandle
SubscribeToAllQuantizationEvents(OnQuantizationEvent: function) -> ClockHandle: QuartzClockHandle
SubscribeToQuantizationEvent(InQuantizationBoundary: EQuartzCommandQuantization, OnQuantizationEvent: function) -> ClockHandle: QuartzClockHandle
UnsubscribeFromAllTimeDivisions() -> ClockHandle: QuartzClockHandle
UnsubscribeFromTimeDivision(InQuantizationBoundary: EQuartzCommandQuantization) -> ClockHandle: QuartzClockHandle
```

Values: [`EQuartzCommandQuantization`](../values.md#equartzcommandquantization), [`QuartzQuantizationBoundary`](../values.md#quartzquantizationboundary), [`QuartzTransportTimeStamp`](../values.md#quartztransporttimestamp).

## QuartzSubsystem

A kind of `TickableWorldSubsystem`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AudioMixer/Quartz/UQuartzSubsystem?application_version=4.27).

```lua
CreateNewClock(ClockName: name, InSettings: QuartzClockSettings, bOverrideSettingsIfClockExists: boolean, bUseAudioEngineClockManager: boolean) -> QuartzClockHandle
DeleteClockByHandle(InClockHandle: QuartzClockHandle) -> InClockHandle: QuartzClockHandle
DeleteClockByName(ClockName: name)
DoesClockExist(ClockName: name) -> boolean
GetAudioRenderThreadToGameThreadAverageLatency() -> number
GetAudioRenderThreadToGameThreadMaxLatency() -> number
GetAudioRenderThreadToGameThreadMinLatency() -> number
GetCurrentClockTimestamp(InClockName: name) -> QuartzTransportTimeStamp
GetDurationOfQuantizationTypeInSeconds(ClockName: name, QuantizationType: EQuartzCommandQuantization, Multiplier: number) -> number
GetEstimatedClockRunTime(InClockName: name) -> number
GetGameThreadToAudioRenderThreadAverageLatency() -> number
GetGameThreadToAudioRenderThreadMaxLatency() -> number
GetGameThreadToAudioRenderThreadMinLatency() -> number
GetHandleForClock(ClockName: name) -> QuartzClockHandle
GetRoundTripAverageLatency() -> number
GetRoundTripMaxLatency() -> number
GetRoundTripMinLatency() -> number
IsClockRunning(ClockName: name) -> boolean
IsQuartzEnabled() -> boolean
```

Values: [`EQuartzCommandQuantization`](../values.md#equartzcommandquantization), [`QuartzClockSettings`](../values.md#quartzclocksettings), [`QuartzTransportTimeStamp`](../values.md#quartztransporttimestamp).

## SubmixEffectDynamicsProcessorPreset

A kind of `SoundEffectSubmixPreset`.

```lua
ResetKey()
SetAudioBus(AudioBus: AudioBus)
SetExternalSubmix(Submix: SoundSubmix)
SetSettings(Settings: SubmixEffectDynamicsProcessorSettings)
```

Values: [`SubmixEffectDynamicsProcessorSettings`](../values.md#submixeffectdynamicsprocessorsettings).

## SubmixEffectReverbPreset

A kind of `SoundEffectSubmixPreset`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AudioMixer/SubmixEffects/USubmixEffectReverbPreset?application_version=4.27).

```lua
SetSettings(InSettings: SubmixEffectReverbSettings)
SetSettingsWithReverbEffect(InReverbEffect: ReverbEffect, WetLevel: number, DryLevel: number)
```

Values: [`SubmixEffectReverbSettings`](../values.md#submixeffectreverbsettings).

## SubmixEffectSubmixEQPreset

A kind of `SoundEffectSubmixPreset`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AudioMixer/SubmixEffects/USubmixEffectSubmixEQPreset?application_version=4.27).

```lua
SetSettings(InSettings: SubmixEffectSubmixEQSettings)
```

Values: [`SubmixEffectSubmixEQSettings`](../values.md#submixeffectsubmixeqsettings).

## SynthComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AudioMixer/Components/USynthComponent?application_version=4.27).

```lua
IsPlaying() -> boolean
SetLowPassFilterEnabled(InLowPassFilterEnabled: boolean)
SetLowPassFilterFrequency(InLowPassFilterFrequency: number)
SetOutputToBusOnly(bInOutputToBusOnly: boolean)
SetSubmixSend(Submix: SoundSubmixBase, SendLevel: number)
SetVolumeMultiplier(VolumeMultiplier: number)
Start()
Stop()
```
