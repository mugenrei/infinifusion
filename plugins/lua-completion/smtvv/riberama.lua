---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Calling demons: Riberama
---@class smtvv.riberama
---@field BPL_BeginRiberama GameFunction
---@field BPL_BeginRiberamaEffect GameFunction
---@field BPL_EndRiberama GameFunction
---@field BPL_EndRiberamaEffect GameFunction
smtvv.riberama = {}

---Starts Riberama.
function smtvv.riberama.BPL_BeginRiberama() end

---Shows the light around the player, without Riberama itself.
---@param PlaySE boolean true plays the sound
function smtvv.riberama.BPL_BeginRiberamaEffect(PlaySE) end

---Ends Riberama.
function smtvv.riberama.BPL_EndRiberama() end

---Takes the light around the player away, without ending Riberama.
---@param PlaySE boolean true plays the sound
function smtvv.riberama.BPL_EndRiberamaEffect(PlaySE) end
