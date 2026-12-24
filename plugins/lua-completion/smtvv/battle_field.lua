---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Battlefields
---@class smtvv.battle_field
---@field BattleFieldGetDataByBattleFieldID GameFunction
---@field BattleFieldGetDataByMapID GameFunction
---@field BattleFieldGetLoadArray GameFunction
---@field BattleFieldGetRandomRotationZ GameFunction
smtvv.battle_field = {}

---Gives a battlefield by its number.
---@param BattleFIeldID integer its number
---@return table RowData
---@return boolean IsValid
function smtvv.battle_field.BattleFieldGetDataByBattleFieldID(BattleFIeldID) end

---Gives the battlefield of an area.
---@param MapID integer the map's number, such as 60 (Minato) or 61
---@param AreaID integer the area's number on that map, from 0
---@return table RowData
---@return boolean IsValid
function smtvv.battle_field.BattleFieldGetDataByMapID(MapID, AreaID) end

---Lists the levels to load for an area's battles.
---@param MapID integer the map's number, such as 60 (Minato) or 61
---@param AreaID integer the area's number on that map, from 0
---@return table[] LoadArray
function smtvv.battle_field.BattleFieldGetLoadArray(MapID, AreaID) end

---Draws how the battlefield is turned.
---@param IsRandomRotate boolean false always gives 0
---@return number RotateZ
function smtvv.battle_field.BattleFieldGetRandomRotationZ(IsRandomRotate) end
