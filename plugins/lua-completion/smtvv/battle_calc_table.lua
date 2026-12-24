---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---How the Magatsuhi gauge fills
---@class smtvv.battle_calc_table
---@field BattleGetCommonMess GameFunction
---@field GetRandUpliftingType GameFunction
---@field GetRateUpliftingType GameFunction
smtvv.battle_calc_table = {}

---Gives one of the battle's words and lines in the player's language, such as "Attack" for 4 and "Guard" for 5.
---@param Index integer the line's number, 0 to 40 and more
---@return string
function smtvv.battle_calc_table.BattleGetCommonMess(Index) end

---Tells how much more can be drawn by chance.
---@param Type E_BTL_UPLIFTING_TYPE what, such as `"E_BTL_UPLIFTING_TYPE_TURNEND"`
---@return integer
function smtvv.battle_calc_table.GetRandUpliftingType(Type) end

---Tells by how much something fills the Magatsuhi gauge.
---@param Type E_BTL_UPLIFTING_TYPE what, such as `"E_BTL_UPLIFTING_TYPE_TURNEND"`
---@return integer
function smtvv.battle_calc_table.GetRateUpliftingType(Type) end
