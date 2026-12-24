---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Demons that stand on the map once
---@class smtvv.unique_symbol_data
---@field GetUniqueSymbolData GameFunction
---@field GetUniqueSymbolDataList GameFunction
smtvv.unique_symbol_data = {}

---Gives a demon that stands on the map once: its battle, its event flag.
---@param uniqueSymbolID integer its number
---@return table
function smtvv.unique_symbol_data.GetUniqueSymbolData(uniqueSymbolID) end

---Lists all of them.
---@return table[]
function smtvv.unique_symbol_data.GetUniqueSymbolDataList() end
