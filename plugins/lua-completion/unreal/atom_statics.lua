---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `AtomStatics`
---@class unreal.atom_statics
---@field AddToAtomComponentIds GameFunction
---@field CreateRootedAtomComponent GameFunction
---@field GetForceCreateAtomComponent GameFunction
---@field LoadAtomConfig GameFunction
---@field PauseAudioOutput GameFunction
---@field PlaySoundAtLocation GameFunction
---@field PlaySoundAttached GameFunction
---@field PlaySoundForAnimNotify GameFunction
---@field SetForceCreateAtomComponent GameFunction
---@field SpawnSound2D GameFunction
---@field SpawnSoundAtLocation GameFunction
---@field SpawnSoundAttached GameFunction
---@field StopAllSounds GameFunction
---@field StopAllSoundsForKeyFromAtomComponentIds GameFunction
---@field UpdateDistanceFactorForAllSounds GameFunction
unreal.atom_statics = {}

---@param AtomPlayGateRef string
---@param SkeltalMeshComponentRef string
---@param AtomComponentID integer
function unreal.atom_statics.AddToAtomComponentIds(AtomPlayGateRef, SkeltalMeshComponentRef, AtomComponentID) end

---@param bAutoDestroy boolean
---@return string
function unreal.atom_statics.CreateRootedAtomComponent(bAutoDestroy) end

---@return boolean
function unreal.atom_statics.GetForceCreateAtomComponent() end

---@param AcfObject string
---@return boolean
function unreal.atom_statics.LoadAtomConfig(AcfObject) end

---@param bPause boolean
function unreal.atom_statics.PauseAudioOutput(bPause) end

---The same without giving one, so it cannot be stopped.
---@param Sound string
---@param Location table
---@param Rotation table
---@param VolumeMultiplier number
---@param PitchMultiplier number
---@param startTime number
---@param AttenuationSettings string
---@param ConcurrencySettings string
function unreal.atom_statics.PlaySoundAtLocation(Sound, Location, Rotation, VolumeMultiplier, PitchMultiplier, startTime, AttenuationSettings, ConcurrencySettings) end

---@param Sound string
---@param AttachToComponent string
---@param AttachPointName string
---@param Location table
---@param bStopWhenAttachedToDestroyed boolean
---@param VolumeMultiplier number
---@param PitchMultiplier number
---@param startTime number
---@param AttenuationSettings string
---@return string
function unreal.atom_statics.PlaySoundAttached(Sound, AttachToComponent, AttachPointName, Location, bStopWhenAttachedToDestroyed, VolumeMultiplier, PitchMultiplier, startTime, AttenuationSettings) end

---The same for a mark in an animation. `bFollow` lets it move along.
---@param Sound string
---@param AttachToComponent string
---@param AttachPointName string
---@param Location table
---@param bStopWhenAttachedToDestroyed boolean
---@param VolumeMultiplier number
---@param PitchMultiplier number
---@param startTime number
---@param AttenuationSettings string
---@param bFollow boolean
---@return string
function unreal.atom_statics.PlaySoundForAnimNotify(Sound, AttachToComponent, AttachPointName, Location, bStopWhenAttachedToDestroyed, VolumeMultiplier, PitchMultiplier, startTime, AttenuationSettings, bFollow) end

---The game switches it on at the start of a battle and off at its end. By its name, a player is then made for each sound.
---@param Enable boolean
function unreal.atom_statics.SetForceCreateAtomComponent(Enable) end

---Plays a sound for the player, wherever they stand, and gives its player. The game's own menus use it with `1, 0, false, true`. `PitchMultiplier` 2 is twice as high.
---@param Sound string
---@param PitchMultiplier number
---@param startTime number
---@param bPersistAcrossLevelTransition boolean
---@param bAutoDestroy boolean
---@return string
function unreal.atom_statics.SpawnSound2D(Sound, PitchMultiplier, startTime, bPersistAcrossLevelTransition, bAutoDestroy) end

---Plays it at a place of the map and gives its player.
---@param Sound string
---@param Location table
---@param Rotation table
---@param VolumeMultiplier number
---@param PitchMultiplier number
---@param startTime number
---@param AttenuationSettings string
---@param ConcurrencySettings string
---@param bAutoDestroy boolean
---@return string
function unreal.atom_statics.SpawnSoundAtLocation(Sound, Location, Rotation, VolumeMultiplier, PitchMultiplier, startTime, AttenuationSettings, ConcurrencySettings, bAutoDestroy) end

---Plays it on something that moves, such as a hand of a figure.
---@param Sound string
---@param AttachToComponent string
---@param AttachPointName string
---@param Location table
---@param Rotation table
---@param LocationType EAttachLocation
---@param bStopWhenAttachedToDestroyed boolean
---@param VolumeMultiplier number
---@param PitchMultiplier number
---@param startTime number
---@param AttenuationSettings string
---@param ConcurrencySettings string
---@param bAutoDestroy boolean
---@return string
function unreal.atom_statics.SpawnSoundAttached(Sound, AttachToComponent, AttachPointName, Location, Rotation, LocationType, bStopWhenAttachedToDestroyed, VolumeMultiplier, PitchMultiplier, startTime, AttenuationSettings, ConcurrencySettings, bAutoDestroy) end

function unreal.atom_statics.StopAllSounds() end

---@param AtomPlayGateRef string
---@param SkeltalMeshComponentRef string
function unreal.atom_statics.StopAllSoundsForKeyFromAtomComponentIds(AtomPlayGateRef, SkeltalMeshComponentRef) end

---@param ArgDistanceFactor number
function unreal.atom_statics.UpdateDistanceFactorForAllSounds(ArgDistanceFactor) end
