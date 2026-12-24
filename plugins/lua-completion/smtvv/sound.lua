---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Voices and sounds in the world
---@class smtvv.sound
---@field AddResidentSoundComponent GameFunction
---@field ForceUpdateAtomListenersImmediately GameFunction
---@field GetPlacementSeFoliageTransforms GameFunction
---@field PlayCharacterVoice GameFunction
---@field PlayDevilVoice GameFunction
smtvv.sound = {}

---Gives an object a sound that stays with it.
---@param ComponentClass string the sound's class
---@param Owner string the object
---@return string
function smtvv.sound.AddResidentSoundComponent(ComponentClass, Owner) end

---Moves the ears of the sound to the camera at once.
function smtvv.sound.ForceUpdateAtomListenersImmediately() end

---Lists where the larger plants of a kind stand, to give them a sound.
---@param TargetMesh string the plant's mesh
---@param MinScale number the smallest that counts
---@param LevelGetActor string something in the same level
---@return table[]
function smtvv.sound.GetPlacementSeFoliageTransforms(TargetMesh, MinScale, LevelGetActor) end

---Lets a figure speak a sound.
---@param Talker string the figure
---@param Cue string the sound
---@param Socket string the part of the figure the voice comes from; the game uses "Gaze_Target"
---@param bDontAttachToTalker boolean true leaves the voice where it began
---@return string
function smtvv.sound.PlayCharacterVoice(Talker, Cue, Socket, bDontAttachToTalker) end

---Lets a demon's figure speak with its own voice.
---@param Talker string the figure
---@param DevilVoiceType EDevilVoiceType what it says, such as a shout or a laugh
---@param Socket string the part of the figure the voice comes from; the game uses "Gaze_Target"
---@param bDontAttachToTalker boolean true leaves the voice where it began
---@return string
function smtvv.sound.PlayDevilVoice(Talker, DevilVoiceType, Socket, bDontAttachToTalker) end
