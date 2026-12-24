---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---How the Nahobino grows
---@class smtvv.char_grow
---@field GetPlayerGrowTableData GameFunction
---@field GetPlayerRace GameFunction
---@field PlayerGrowDataIsDummy GameFunction
smtvv.char_grow = {}

---Gives the Nahobino's stats at level 1, the first row of the table they grow by.
---@return table
function smtvv.char_grow.GetPlayerGrowTableData() end

---Gives the race the status screen shows for a player form, such as "Nahobino".
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@return string
function smtvv.char_grow.GetPlayerRace(playerType) end

---Meant to tell whether a row of the growth table is unused; it always says no.
---@param pData table from `GetPlayerGrowTableData`
---@return boolean
function smtvv.char_grow.PlayerGrowDataIsDummy(pData) end
