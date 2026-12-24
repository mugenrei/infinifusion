---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Are Estoma and Riberama there?
---@class smtvv.estoma_riberama
---@field CheckEstomaUnlock GameFunction
---@field CheckRiberamaUnlock GameFunction
smtvv.estoma_riberama = {}

---Tells whether the player can use Estoma on the map: they have learned the Miracle "Estoma Field I".
---@return boolean
function smtvv.estoma_riberama.CheckEstomaUnlock() end

---Tells whether the player can use Riberama on the map, by an event flag.
---@return boolean
function smtvv.estoma_riberama.CheckRiberamaUnlock() end
