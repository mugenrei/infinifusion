---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The demon that stands for a battle
---@class smtvv.map_encount
---@field GetSymbolId GameFunction
---@field GetSymbolId_Event GameFunction
smtvv.map_encount = {}

---Tells which of a battle's enemies stands on the map for it, and lists all of them.
---@param in_encount_id integer the battle's number
---@param Index integer which one, from 0
---@return integer[] EnemyIdList
---@return integer out_SymbolId
---@return integer symbolindex1
function smtvv.map_encount.GetSymbolId(in_encount_id, Index) end

---Tells which enemy stands on the map for a battle of the story, and lists all of them.
---@param in_encount_id integer the battle's number
---@return integer[] EnemyIdList
---@return integer out_SymbolId
---@return integer symbolindex1
function smtvv.map_encount.GetSymbolId_Event(in_encount_id) end
