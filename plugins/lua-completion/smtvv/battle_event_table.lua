---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Scenes inside a battle
---@class smtvv.battle_event_table
---@field BattleEventTableGetDataList GameFunction
smtvv.battle_event_table = {}

---Lists the scenes a battle can have: when each starts, on which conditions, and what follows.
---@param battleNo integer the battle's number
---@return table[]
function smtvv.battle_event_table.BattleEventTableGetDataList(battleNo) end
