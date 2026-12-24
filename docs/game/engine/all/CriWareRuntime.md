# CriWareRuntime

Every function of Unreal's module `CriWareRuntime` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## AtomAsrRack

A kind of [`Object`](CoreUObject.md#object).

```lua
ApplyDspBusSnapshot(SnapshotName: string, Milliseconds: integer)
AttachDspBusSetting(SettingName: string)
ConnectToPadSpeaker(UserIndex: integer)
DetachDspBusSetting()
GetAsrRack(AsrRackId: integer) -> AtomAsrRack
GetBusAnalyzerInfo(DspBusName: string) -> boolean, num_channels: integer, rms_levels: list of number, peak_levels: list of number, peak_hold_levels: list of number
GetDefaultAsrRack() -> AtomAsrRack
SetBusSendLevelByName(SourceBusName: string, DestBusName: string, Level: number)
SetBusVolumeByName(BusName: string, Volume: number)
SetEffectBypass(BusName: string, EffectName: string, Bypasses: boolean)
```

## AtomCategory

A kind of `BlueprintFunctionLibrary`. `unreal.atom_category`.

```lua
GetAttachedAisacInfoById(CategoryId: integer, AisacAttachedIndex: integer) -> IsSuccess: boolean, AisacInfo: AtomAisacInfo
GetAttachedAisacInfoByName(CategoryName: string, AisacAttachedIndex: integer) -> IsSuccess: boolean, AisacInfo: AtomAisacInfo
GetCurrentAisacControlValueById(CategoryId: integer, AisacControlId: integer) -> number
GetCurrentAisacControlValueByName(CategoryName: string, AisacControlName: string) -> number
GetNumAttachedAisacsById(CategoryId: integer) -> integer
GetNumAttachedAisacsByName(CategoryName: string) -> integer
GetVolumeByName(CategoryName: string) -> number
IsPausedByName(CategoryName: string) -> boolean
PauseByName(CategoryName: string, bPause: boolean)
ResetAllAisacControlById(CategoryId: integer) -> boolean
ResetAllAisacControlByName(CategoryName: string) -> boolean
SetAisacControlByName(CategoryName: string, AisacName: string, Value: number)
SetVolumeByName(CategoryName: string, Volume: number)
StopByName(CategoryName: string)
```

Values: [`AtomAisacInfo`](../values.md#atomaisacinfo).

## AtomComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Explained](../sound.md#atomcomponent).

```lua
DestroyComponentByID(TargetID: integer)
EnqueueSound(NewSound: SoundAtomCue)
FadeIn(FadeInDuration: number, FadeVolumeLevel: number, startTime: number)
FadeOut(FadeOutDuration: number, FadeVolumeLevel: number)  --
GetAtomComponentFromID(TargetID: integer) -> AtomComponent
GetAtomComponentID() -> integer
GetCueName() -> string  --
GetCurrentCullingBoundaryDistance() -> number
GetCurrentCullingMarginDistance() -> number
GetCurrentEconomicTickBoundaryDistance() -> number
GetCurrentEconomicTickFrequency() -> number
GetCurrentEconomicTickMarginDistance() -> number
GetCurrentMaxAttenuationDistance() -> number
GetDefaultAttenuationEnable() -> boolean
GetNumQueuedSounds() -> integer
GetSequencePosition() -> number
GetStatus() -> EAtomComponentStatus
GetTime() -> number
HasBeenEconomicTick() -> boolean
IsPaused() -> boolean  --
IsPlaying() -> boolean  --
OnAudioFinished__DelegateSignature()
Pause(bPause: boolean)  --
Play(startTime: number)  --
SetAisacByName(ControlName: string, ControlValue: number)  --
SetAsrRackID(asr_rack_id: integer)
SetAsrRackIdArray(AsrRackIDs: list of integer)
SetBusSendLevel(BusId: integer, Level: number)
SetBusSendLevelByName(BusName: string, Level: number)
SetBusSendLevelOffset(BusId: integer, LevelOffset: number)
SetBusSendLevelOffsetByName(BusName: string, LevelOffset: number)
SetDefaultAttenuationEnable(bEnable: boolean)
SetNextBlockIndex(BlockIndex: integer)
SetPitch(Pitch: number)
SetPitchMultiplier(NewPitchMultiplier: number)  --
SetSelectorLabel(Selector: string, Label: string)
SetSound(NewSound: SoundAtomCue)  --
SetSoundObject(SoundObject: AtomSoundObject)
SetVolume(Volume: number)  --
Stop()  --
```

Values: [`EAtomComponentStatus`](../values.md#eatomcomponentstatus).

## AtomCueSheetLoaderComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent).

```lua
GetAtomCueSheet() -> SoundAtomCueSheet
GetStatus() -> EAtomCueSheetLoaderComponentStatus
Load()
LoadAtomCueSheet(Asset: SoundAtomCueSheet, OnLoaded: function, LatentInfo: LatentActionInfo)
OnAtomCueSheetLoaded__DelegateSignature(Loaded: SoundAtomCueSheet)
OnLoadCompleted__DelegateSignature()
OnLoadError__DelegateSignature()
```

Values: [`EAtomCueSheetLoaderComponentStatus`](../values.md#eatomcuesheetloadercomponentstatus), [`LatentActionInfo`](../values.md#latentactioninfo).

## AtomDeviceWatcher

A kind of [`Object`](CoreUObject.md#object).

```lua
GetDeviceChannelCount() -> integer
GetDeviceName() -> string
OnDeviceUpdated__DelegateSignature()
```

## AtomProfileData

A kind of `BlueprintFunctionLibrary`. `unreal.atom_profile_data`.

```lua
CriWareAdx2ProfileDataSort(original_item: list of AtomProfileItem, sort_type: EAtomProfileSortType, order_type: EAtomSortOrderType) -> sorted_item: list of AtomProfileItem
CriWareAdx2ProfileDataUpdate() -> list of AtomProfileItem
```

Values: [`AtomProfileItem`](../values.md#atomprofileitem), [`EAtomProfileSortType`](../values.md#eatomprofilesorttype), [`EAtomSortOrderType`](../values.md#eatomsortordertype).

## AtomSpectrumAnalyzer

A kind of `BlueprintFunctionLibrary`. `unreal.atom_spectrum_analyzer`.

```lua
CreateDspSpectra(asr_rack: AtomAsrRack, bus_name: string, num_bands: integer)
GetLevels() -> spectra: list of number
GetLevelsDB(display_range: number) -> spectra: list of number
```

## AtomStatics

A kind of `BlueprintFunctionLibrary`. `unreal.atom_statics`. [Explained](../sound.md#atomstatics).

```lua
AddToAtomComponentIds(AtomPlayGateRef: Object, SkeltalMeshComponentRef: Object, AtomComponentID: integer)
CreateRootedAtomComponent(bAutoDestroy: boolean) -> AtomComponent
GetForceCreateAtomComponent() -> boolean
LoadAtomConfig(AcfObject: SoundAtomConfig) -> boolean
PauseAudioOutput(bPause: boolean)
PlaySoundAtLocation(Sound: SoundAtomCue, Location: Vector, Rotation: Rotator, VolumeMultiplier: number, PitchMultiplier: number, startTime: number, AttenuationSettings: SoundAttenuation, ConcurrencySettings: SoundConcurrency)  --
PlaySoundAttached(Sound: SoundAtomCue, AttachToComponent: SceneComponent, AttachPointName: name, Location: Vector, bStopWhenAttachedToDestroyed: boolean, VolumeMultiplier: number, PitchMultiplier: number, startTime: number, AttenuationSettings: SoundAttenuation) -> AtomComponent
PlaySoundForAnimNotify(Sound: SoundAtomCue, AttachToComponent: SceneComponent, AttachPointName: name, Location: Vector, bStopWhenAttachedToDestroyed: boolean, VolumeMultiplier: number, PitchMultiplier: number, startTime: number, AttenuationSettings: SoundAttenuation, bFollow: boolean) -> AtomComponent  --
SetForceCreateAtomComponent(Enable: boolean)  --
SpawnSound2D(Sound: SoundAtomCue, PitchMultiplier: number, startTime: number, bPersistAcrossLevelTransition: boolean, bAutoDestroy: boolean) -> AtomComponent  --
SpawnSoundAtLocation(Sound: SoundAtomCue, Location: Vector, Rotation: Rotator, VolumeMultiplier: number, PitchMultiplier: number, startTime: number, AttenuationSettings: SoundAttenuation, ConcurrencySettings: SoundConcurrency, bAutoDestroy: boolean) -> AtomComponent  --
SpawnSoundAttached(Sound: SoundAtomCue, AttachToComponent: SceneComponent, AttachPointName: name, Location: Vector, Rotation: Rotator, LocationType: EAttachLocation, bStopWhenAttachedToDestroyed: boolean, VolumeMultiplier: number, PitchMultiplier: number, startTime: number, AttenuationSettings: SoundAttenuation, ConcurrencySettings: SoundConcurrency, bAutoDestroy: boolean) -> AtomComponent  --
StopAllSounds()
StopAllSoundsForKeyFromAtomComponentIds(AtomPlayGateRef: Object, SkeltalMeshComponentRef: Object)
UpdateDistanceFactorForAllSounds(ArgDistanceFactor: number)
```

Values: [`EAttachLocation`](../values.md#eattachlocation), [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## AtomTriggerTableFunctionLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.atom_trigger_table`.

```lua
GetDataTableRowFromName(Table: DataTable, RowName: name) -> boolean, OutRow: AtomTriggerRow
```

Values: [`AtomTriggerRow`](../values.md#atomtriggerrow).

## CriFsBinderComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent).

```lua
Bind()
GetStatus() -> ECriFsBinderStatus
OnBindCompleted__DelegateSignature()
OnBindError__DelegateSignature()
Stop()
```

Values: [`ECriFsBinderStatus`](../values.md#ecrifsbinderstatus).

## CriFsLoaderComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent).

```lua
GetDataArray() -> list of integer
GetStatus() -> ECriFsLoaderStatus
Load()
OnLoadCompleted__DelegateSignature()
OnLoadError__DelegateSignature()
```

Values: [`ECriFsLoaderStatus`](../values.md#ecrifsloaderstatus).

## CriWareFunctionLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.cri_ware`.

```lua
SetGameVariableByName(GameVariableName: string, Value: number)
SetGlobalLabelToSelectorByName(SelectorName: string, LabelName: string)
SetSpeakerAngleArray(SpeakerSystem: ECriWareSpeakerSystem, Angles: list of number)
```

Values: [`ECriWareSpeakerSystem`](../values.md#ecriwarespeakersystem).

## DataManaMovie

A kind of [`ManaMovie`](CriWareRuntime.md#manamovie).

```lua
GetDataArray() -> list of integer
SetDataArray(InDataArray: list of integer) -> InDataArray: list of integer
```

## FileManaMovie

A kind of [`ManaMovie`](CriWareRuntime.md#manamovie).

```lua
SetFilePath(Path: string)
```

## ManaComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent). [Explained](../sound.md#manacomponent).

```lua
AdvanceTime(DeltaTime: Timespan)
ChangeSubtitlesChannel(Channel: integer)
ChangeSubtitlesEncoding(Encoding: EManaSubtitlesEncoding)
EnableSeamless(bEnable: boolean)
EnableSubtitles(bEnable: boolean)
GetExtraVolume() -> number
GetFrameNumber() -> integer  --
GetMovieTime() -> Timespan
GetPosition() -> integer
GetSource() -> ManaMovie
GetStatus() -> EManaComponentStatus  --
GetSubVolume() -> number
GetTexture() -> ManaTexture
GetTime() -> Timespan  --
GetVolume() -> number
IsLooping() -> boolean
IsPaused() -> boolean  --
IsPlaying() -> boolean  --
IsPreparing() -> boolean  --
IsReady() -> boolean
Loop(bInLoop: boolean)  --
Next() -> boolean
OnEventPoint__DelegateSignature(EventPointInfo: ManaEventPointInfo)
OnFrameOnTime__DelegateSignature(FrameNumber: integer, ManaComponent: ManaComponent)
OnMovieChanged__DelegateSignature(Movie: ManaMovie, ManaComponent: ManaComponent)
OnPlayerDestroyed__DelegateSignature(ManaComponent: ManaComponent)
OnRequestData__DelegateSignature(ManaComponent: ManaComponent)
OnSeekCompleted__DelegateSignature(FrameNumber: integer, ManaComponent: ManaComponent)
OnStatusChanged__DelegateSignature(status: EManaComponentStatus, ManaComponent: ManaComponent)
OnSubtitleChanged__DelegateSignature(Subtitle: text)
OnTrackChanged__DelegateSignature(TrackNumber: integer, ManaComponent: ManaComponent)
Pause(bPause: boolean)  --
Play()  --
Prepare()  --
PreparePlaylistIndex(Index: integer)  --
Previous() -> boolean
RemoveAudioCategory()
RemoveExtraAudioCategory()
RemoveSubAudioCategory()
Seek(Time: Timespan)
SeekToPosition(FrameNumber: integer)  --
SetAlphaTrack(Track: integer)
SetAudioCategory(CategoryName: string)
SetAudioTrack(Track: integer)
SetEndFrameAction(InFrameAction: EManaFrameAction)
SetExtraAudioCategory(CategoryName: string)
SetExtraAudioTrack(Track: integer)
SetExtraVolume(Volume: number)
SetFile(MovieFilePath: string)
SetMaxDropFrames(InMaxDropFrames: EManaMaxFrameDrop)
SetMovie(InMovie: ManaMovie)
SetPlaybackTimer(InPlaybackTimer: EManaPlaybackTimer)
SetSubAudioCategory(CategoryName: string)
SetSubAudioSendLevel(Channel: integer, SpeakerId: EAtomSpeakerID, Volume: number)
SetSubAudioTrack(Track: integer)
SetSubVolume(Volume: number)
SetTexture(Texture: ManaTexture)  --
SetVolume(Volume: number)  --
Stop()  --
ToIndex(Index: integer) -> boolean  --
```

Values: [`EAtomSpeakerID`](../values.md#eatomspeakerid), [`EManaComponentStatus`](../values.md#emanacomponentstatus), [`EManaFrameAction`](../values.md#emanaframeaction), [`EManaMaxFrameDrop`](../values.md#emanamaxframedrop), [`EManaPlaybackTimer`](../values.md#emanaplaybacktimer), [`EManaSubtitlesEncoding`](../values.md#emanasubtitlesencoding), [`ManaEventPointInfo`](../values.md#manaeventpointinfo), [`Timespan`](../values.md#timespan).

## ManaMovie

A kind of `ManaSource`.

```lua
GetUrl() -> string
Validate() -> boolean
```

## ManaPlayer

A kind of [`Object`](CoreUObject.md#object).

```lua
BindOnFrameUpdated(Event: function)
Close()
DisableTrack(TrackType: EManaPlayerTrack) -> boolean
GetDuration() -> Timespan
GetFrames() -> integer
GetMovieFrames() -> integer
GetMovieSource() -> ManaMovie
GetMovieTime() -> Timespan
GetPlaylistIndex() -> integer
GetRate() -> number
GetStatus() -> EManaComponentStatus
GetTexture() -> ManaTexture
GetTime() -> Timespan
GetVolume(TrackType: EManaPlayerTrack) -> number
HandleManaComponentFrameOnTime(InFrameNumber: integer, InManaComponent: ManaComponent)
HandleManaComponentMovieChanged(InManaMovie: ManaMovie, InManaComponent: ManaComponent)
HandleManaComponentPlayerDestroyed(InManaComponent: ManaComponent)
HandleManaComponentSeekCompleted(InFrameNumber: integer, InManaComponent: ManaComponent)
HandleManaComponentStatusChanged(status: EManaComponentStatus, InManaComponent: ManaComponent)
HasError() -> boolean
IsClosed() -> boolean
IsLooping() -> boolean
IsPaused() -> boolean
IsPlaying() -> boolean
IsPreparing() -> boolean
IsReady() -> boolean
IsSeeking() -> boolean
Next() -> boolean
OnFrameUpdatedDelegate__DelegateSignature(FrameNumber: integer)
OpenMovieSource(InManaMovie: ManaMovie)
OpenPlaylist(InPlaylist: ManaPlaylist) -> boolean
OpenPlaylistIndex(InPlaylist: ManaPlaylist, Index: integer) -> boolean
OpenSourceWithOptions(ManaSource: ManaSource, PlayerOptions: ManaPlayerOptions) -> boolean
Pause() -> boolean
Play() -> boolean
PlayAndSeek()
Previous() -> boolean
Reopen() -> boolean
Rewind() -> boolean
Seek(Time: Timespan) -> boolean
SelectTrack(TrackType: EManaPlayerTrack, TrackIndex: integer) -> boolean
SetLooping(Looping: boolean) -> boolean
SetRate(rate: number) -> boolean
SetTexture(InManaTexture: ManaTexture)
SetTimeSyncedSource(SyncedSource: AtomComponent)
SetVolume(Volume: number, TrackType: EManaPlayerTrack) -> boolean
```

Values: [`EManaComponentStatus`](../values.md#emanacomponentstatus), [`EManaPlayerTrack`](../values.md#emanaplayertrack), [`ManaPlayerOptions`](../values.md#manaplayeroptions), [`Timespan`](../values.md#timespan).

## ManaPlaylist

A kind of `ManaSource`.

```lua
Add(ManaMovie: ManaMovie)
Get(Index: integer) -> ManaMovie
GetNext() -> ManaMovie, InOutIndex: integer
GetPrevious() -> ManaMovie, InOutIndex: integer
GetRandom() -> ManaMovie, InOutIndex: integer
Insert(ManaMovie: ManaMovie, Index: integer)
IsAlpha() -> boolean
IsMixedTypes() -> boolean
IsSeamless() -> boolean
Num() -> integer
Remove(ManaMovie: ManaMovie)
RemoveAt(Index: integer)
```

## ManaTexture

A kind of `Texture`.

```lua
OnTextureUpdated__DelegateSignature(ManaTexture: ManaTexture)
SetMovieSource(InSource: ManaSource)
```

## SoundAtomConfig

A kind of [`Object`](CoreUObject.md#object).

```lua
GetCategoryInfoArray() -> list of AtomCategoryInfoParam
```

Values: [`AtomCategoryInfoParam`](../values.md#atomcategoryinfoparam).

## SoundAtomCue

A kind of [`Object`](CoreUObject.md#object). [Explained](../sound.md#soundatomcue).

```lua
GetCullingBoundaryDistanceToUse() -> number  --
GetCullingMarginDistanceToUse() -> number
GetEconomicTickBoundaryDistanceToUse() -> number
GetEconomicTickFrequencyToUse() -> number
GetEconomicTickMarginDistanceToUse() -> number
GetLength() -> integer
GetMaxAttenuationDistanceToUse() -> number
GetUserData() -> string
IsParameterPalletAssigned() -> boolean
```

## SoundAtomCueSheet

A kind of [`Object`](CoreUObject.md#object). [Explained](../sound.md#soundatomcuesheet).

```lua
ApplyDspBusSnapshot(SnapshotName: string, Milliseconds: integer)
AttachDspBusSetting(SettingName: string)
DetachDspBusSetting()
GetAtomCueById(CueId: integer) -> SoundAtomCue
GetAtomCueByIndex(CueIndex: integer) -> SoundAtomCue  --
GetAtomCueByName(CueName: string) -> SoundAtomCue
IsLoaded() -> boolean
LoadAcb(AcbName: name, bAddToLevel: boolean) -> SoundAtomCueSheet
LoadAtomCueSheet(CueSheet: SoundAtomCueSheet, bAddToLevel: boolean) -> SoundAtomCueSheet  --
ReleaseAcb(AcbName: name)
```
