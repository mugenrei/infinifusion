---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Who endured and who was beaten
---@class smtvv.battle_main
---@field BattleMainCheckKuishibariUsedList GameFunction
---@field BattleMainDeleteKuishibariUsedList GameFunction
---@field BattleMainSetKillEnemy GameFunction
---@field BattleMainSetKuishibariUsedList GameFunction
smtvv.battle_main = {}

---Tells whether somebody has already endured with a skill of a strength.
---@param list table[] the list
---@param src table who
---@param Level E_KUISHIBARI_LEVEL the strength
---@return boolean
function smtvv.battle_main.BattleMainCheckKuishibariUsedList(list, src, Level) end

---Takes one side off the list, so that it can endure again.
---@param list table[] the list
---@param isPlayer boolean true for the player's side
---@return table[]
function smtvv.battle_main.BattleMainDeleteKuishibariUsedList(list, isPlayer) end

---Adds an enemy that was beaten.
---@param list table[] the list
---@param enemyID integer the kind of demon, by its number
---@return table[]
function smtvv.battle_main.BattleMainSetKillEnemy(list, enemyID) end

---Adds that somebody endured.
---@param list table[] the list
---@param src table who
---@param Level E_KUISHIBARI_LEVEL the strength
---@return table[]
function smtvv.battle_main.BattleMainSetKuishibariUsedList(list, src, Level) end
