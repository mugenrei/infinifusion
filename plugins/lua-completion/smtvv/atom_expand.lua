---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Playing sounds
---@class smtvv.atom_expand
---@field IsInCategory GameFunction
---@field IsPreparedStreamSound GameFunction
---@field PlaySound2DRooted GameFunction
---@field PrepareStreamSound GameFunction
smtvv.atom_expand = {}

---Tells whether a sound belongs to a category, such as music or voices.
---@param Cue string the sound
---@param CategoryName string the category's name
---@return boolean
function smtvv.atom_expand.IsInCategory(Cue, CategoryName) end

---Tells whether the start of a long sound is loaded.
---@param Comp string the sound's component
---@return boolean
function smtvv.atom_expand.IsPreparedStreamSound(Comp) end

---Plays a sound that goes on while the map changes.
---@param Cue string the sound
---@param bAutoDestroy boolean true lets the player of the sound go when it ends
---@return string
function smtvv.atom_expand.PlaySound2DRooted(Cue, bAutoDestroy) end

---Loads the start of a long sound, so that it can play at once.
---@param Comp string the sound's component
function smtvv.atom_expand.PrepareStreamSound(Comp) end
