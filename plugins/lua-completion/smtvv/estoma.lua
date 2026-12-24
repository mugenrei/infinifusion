---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Keeping demons away: Estoma
---@class smtvv.estoma
---@field BPL_BeginEstoma GameFunction
---@field BPL_BeginEstomaEffect GameFunction
---@field BPL_EndEstoma GameFunction
---@field BPL_EndEstomaEffect GameFunction
---@field BPL_UnlockEstomaLight GameFunction
smtvv.estoma = {}

---Starts Estoma, and ends Riberama.
function smtvv.estoma.BPL_BeginEstoma() end

---Shows the light around the player, without Estoma itself.
---@param bPlaySE boolean true plays the sound
function smtvv.estoma.BPL_BeginEstomaEffect(bPlaySE) end

---Ends Estoma.
function smtvv.estoma.BPL_EndEstoma() end

---Takes the light around the player away, without ending Estoma.
---@param bPlaySE boolean true plays the sound
function smtvv.estoma.BPL_EndEstomaEffect(bPlaySE) end

---Tells whether the player has learned the Miracle "Estoma Field II", with which it takes less from the Magatsuhi gauge.
---@return boolean Unlock
function smtvv.estoma.BPL_UnlockEstomaLight() end
