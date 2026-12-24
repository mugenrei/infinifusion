---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `AudioMixerBlueprintLibrary`
---@class unreal.audio_mixer
---@field AddMasterSubmixEffect GameFunction
---@field AddSourceEffectToPresetChain GameFunction
---@field AddSubmixEffect GameFunction
---@field ClearMasterSubmixEffects GameFunction
---@field ClearSubmixEffectChainOverride GameFunction
---@field ClearSubmixEffects GameFunction
---@field GetMagnitudeForFrequencies GameFunction
---@field GetNumberOfEntriesInSourceEffectChain GameFunction
---@field GetPhaseForFrequencies GameFunction
---@field IsAudioBusActive GameFunction
---@field MakeFullSpectrumSpectralAnalysisBandSettings GameFunction
---@field MakeMusicalSpectralAnalysisBandSettings GameFunction
---@field MakePresetSpectralAnalysisBandSettings GameFunction
---@field PauseRecordingOutput GameFunction
---@field PrimeSoundCueForPlayback GameFunction
---@field PrimeSoundForPlayback GameFunction
---@field RemoveMasterSubmixEffect GameFunction
---@field RemoveSourceEffectFromPresetChain GameFunction
---@field RemoveSubmixEffect GameFunction
---@field RemoveSubmixEffectAtIndex GameFunction
---@field RemoveSubmixEffectPreset GameFunction
---@field RemoveSubmixEffectPresetAtIndex GameFunction
---@field ReplaceSoundEffectSubmix GameFunction
---@field ReplaceSubmixEffect GameFunction
---@field ResumeRecordingOutput GameFunction
---@field SetBypassSourceEffectChainEntry GameFunction
---@field SetSubmixEffectChainOverride GameFunction
---@field StartAnalyzingOutput GameFunction
---@field StartAudioBus GameFunction
---@field StartRecordingOutput GameFunction
---@field StopAnalyzingOutput GameFunction
---@field StopAudioBus GameFunction
---@field StopRecordingOutput GameFunction
---@field TrimAudioCache GameFunction
unreal.audio_mixer = {}

---@param SubmixEffectPreset string
function unreal.audio_mixer.AddMasterSubmixEffect(SubmixEffectPreset) end

---@param PresetChain string
---@param Entry table
function unreal.audio_mixer.AddSourceEffectToPresetChain(PresetChain, Entry) end

---@param SoundSubmix string
---@param SubmixEffectPreset string
---@return integer
function unreal.audio_mixer.AddSubmixEffect(SoundSubmix, SubmixEffectPreset) end

function unreal.audio_mixer.ClearMasterSubmixEffects() end

---@param SoundSubmix string
---@param FadeTimeSec number
function unreal.audio_mixer.ClearSubmixEffectChainOverride(SoundSubmix, FadeTimeSec) end

---@param SoundSubmix string
function unreal.audio_mixer.ClearSubmixEffects(SoundSubmix) end

---@param Frequencies number[]
---@param SubmixToAnalyze string
---@return number[] Magnitudes
function unreal.audio_mixer.GetMagnitudeForFrequencies(Frequencies, SubmixToAnalyze) end

---@param PresetChain string
---@return integer
function unreal.audio_mixer.GetNumberOfEntriesInSourceEffectChain(PresetChain) end

---@param Frequencies number[]
---@param SubmixToAnalyze string
---@return number[] Phases
function unreal.audio_mixer.GetPhaseForFrequencies(Frequencies, SubmixToAnalyze) end

---@param AudioBus string
---@return boolean
function unreal.audio_mixer.IsAudioBusActive(AudioBus) end

---@param InNumBands integer
---@param InMinimumFrequency number
---@param InMaximumFrequency number
---@param InAttackTimeMsec integer
---@param InReleaseTimeMsec integer
---@return table[]
function unreal.audio_mixer.MakeFullSpectrumSpectralAnalysisBandSettings(InNumBands, InMinimumFrequency, InMaximumFrequency, InAttackTimeMsec, InReleaseTimeMsec) end

---@param InNumSemitones integer
---@param InStartingMusicalNote EMusicalNoteName
---@param InStartingOctave integer
---@param InAttackTimeMsec integer
---@param InReleaseTimeMsec integer
---@return table[]
function unreal.audio_mixer.MakeMusicalSpectralAnalysisBandSettings(InNumSemitones, InStartingMusicalNote, InStartingOctave, InAttackTimeMsec, InReleaseTimeMsec) end

---@param InBandPresetType EAudioSpectrumBandPresetType
---@param InNumBands integer
---@param InAttackTimeMsec integer
---@param InReleaseTimeMsec integer
---@return table[]
function unreal.audio_mixer.MakePresetSpectralAnalysisBandSettings(InBandPresetType, InNumBands, InAttackTimeMsec, InReleaseTimeMsec) end

---@param SubmixToPause string
function unreal.audio_mixer.PauseRecordingOutput(SubmixToPause) end

---@param SoundCue string
function unreal.audio_mixer.PrimeSoundCueForPlayback(SoundCue) end

---@param SoundWave string
---@param OnLoadCompletion function
function unreal.audio_mixer.PrimeSoundForPlayback(SoundWave, OnLoadCompletion) end

---@param SubmixEffectPreset string
function unreal.audio_mixer.RemoveMasterSubmixEffect(SubmixEffectPreset) end

---@param PresetChain string
---@param entryIndex integer
function unreal.audio_mixer.RemoveSourceEffectFromPresetChain(PresetChain, entryIndex) end

---@param SoundSubmix string
---@param SubmixEffectPreset string
function unreal.audio_mixer.RemoveSubmixEffect(SoundSubmix, SubmixEffectPreset) end

---@param SoundSubmix string
---@param SubmixChainIndex integer
function unreal.audio_mixer.RemoveSubmixEffectAtIndex(SoundSubmix, SubmixChainIndex) end

---@param SoundSubmix string
---@param SubmixEffectPreset string
function unreal.audio_mixer.RemoveSubmixEffectPreset(SoundSubmix, SubmixEffectPreset) end

---@param SoundSubmix string
---@param SubmixChainIndex integer
function unreal.audio_mixer.RemoveSubmixEffectPresetAtIndex(SoundSubmix, SubmixChainIndex) end

---@param InSoundSubmix string
---@param SubmixChainIndex integer
---@param SubmixEffectPreset string
function unreal.audio_mixer.ReplaceSoundEffectSubmix(InSoundSubmix, SubmixChainIndex, SubmixEffectPreset) end

---@param InSoundSubmix string
---@param SubmixChainIndex integer
---@param SubmixEffectPreset string
function unreal.audio_mixer.ReplaceSubmixEffect(InSoundSubmix, SubmixChainIndex, SubmixEffectPreset) end

---@param SubmixToPause string
function unreal.audio_mixer.ResumeRecordingOutput(SubmixToPause) end

---@param PresetChain string
---@param entryIndex integer
---@param bBypassed boolean
function unreal.audio_mixer.SetBypassSourceEffectChainEntry(PresetChain, entryIndex, bBypassed) end

---@param SoundSubmix string
---@param SubmixEffectPresetChain string[]
---@param FadeTimeSec number
function unreal.audio_mixer.SetSubmixEffectChainOverride(SoundSubmix, SubmixEffectPresetChain, FadeTimeSec) end

---@param SubmixToAnalyze string
---@param FFTSize EFFTSize
---@param InterpolationMethod EFFTPeakInterpolationMethod
---@param WindowType EFFTWindowType
---@param HopSize number
---@param SpectrumType EAudioSpectrumType
function unreal.audio_mixer.StartAnalyzingOutput(SubmixToAnalyze, FFTSize, InterpolationMethod, WindowType, HopSize, SpectrumType) end

---@param AudioBus string
function unreal.audio_mixer.StartAudioBus(AudioBus) end

---@param ExpectedDuration number
---@param SubmixToRecord string
function unreal.audio_mixer.StartRecordingOutput(ExpectedDuration, SubmixToRecord) end

---@param SubmixToStopAnalyzing string
function unreal.audio_mixer.StopAnalyzingOutput(SubmixToStopAnalyzing) end

---@param AudioBus string
function unreal.audio_mixer.StopAudioBus(AudioBus) end

---@param ExportType EAudioRecordingExportType
---@param Name string
---@param Path string
---@param SubmixToRecord string
---@param ExistingSoundWaveToOverwrite string
---@return string
function unreal.audio_mixer.StopRecordingOutput(ExportType, Name, Path, SubmixToRecord, ExistingSoundWaveToOverwrite) end

---@param InMegabytesToFree number
---@return number
function unreal.audio_mixer.TrimAudioCache(InMegabytesToFree) end
