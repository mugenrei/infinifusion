---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Difficulty and small battle rules
---@class smtvv.battle_calc_statics
---@field ActSpeedCalc GameFunction
---@field AddCount GameFunction
---@field ApplyPressIcon GameFunction
---@field CalcDrawPressIconNum GameFunction
---@field CalcPressIcon GameFunction
---@field CancelBst GameFunction
---@field CheckAishouMinus GameFunction
---@field CheckBstType GameFunction
---@field CheckDamageAttackKind GameFunction
---@field CheckDamageAttackKindPhysical GameFunction
---@field CheckHighAisyo GameFunction
---@field GetDamageEnemyRate GameFunction
---@field GetDamageTakeEnemyRate GameFunction
---@field GetDeathEnemyRate GameFunction
---@field GetDeathPlayerRate GameFunction
---@field GetDiffRate GameFunction
---@field GetEnemyBstRate GameFunction
---@field GetEscapeSuccessRate GameFunction
---@field GetHitEnemyAttack GameFunction
---@field GetHitPlayerAttackRate GameFunction
---@field GetHitPlayerBstRate GameFunction
---@field GetPlayerCriticalRate GameFunction
---@field GetPlayerFirstRate GameFunction
---@field GetRandSkillAidCounter GameFunction
smtvv.battle_calc_statics = {}

---Works out how early a unit acts.
---@param baseSpd number its agility
---@param baseLv number its level
---@return number
function smtvv.battle_calc_statics.ActSpeedCalc(baseSpd, baseLv) end

---Adds to a counter.
---@param originValue integer the counter
---@param addValue integer what is added
---@return integer
function smtvv.battle_calc_statics.AddCount(originValue, addValue) end

---Adds press turn icons to others, and keeps each kind between 0 and 8.
---@param current_press_icon table the icons there are: whole ones and blinking ones
---@param add_press_icon table what is added; negative takes away
---@return table
function smtvv.battle_calc_statics.ApplyPressIcon(current_press_icon, add_press_icon) end

---Works out how many press turn icons are drawn whole and how many blink.
---@param current_press_icon table the icons there are: whole ones and blinking ones
---@return table
function smtvv.battle_calc_statics.CalcDrawPressIconNum(current_press_icon) end

---Always gives no icons in the retail game.
---@param press_type E_BTL_PRESS_TYPE
---@param current_press_icon table the icons there are: whole ones and blinking ones
---@return table
function smtvv.battle_calc_statics.CalcPressIcon(press_type, current_press_icon) end

---Cures somebody of what they have and gives what that was.
---@return integer bst_bit
function smtvv.battle_calc_statics.CancelBst() end

---Tells whether a resistance is a weakness: above 100.
---@param targetAishou integer the resistance in percent
---@return boolean
function smtvv.battle_calc_statics.CheckAishouMinus(targetAishou) end

---Tells what kind of ailment one is: one that comes with an element (burn, freeze, shock, laceration), a usual one or another.
---@param bst E_BAD_STATUS
---@return E_BST_TYPE
function smtvv.battle_calc_statics.CheckBstType(bst) end

---Tells whether a kind of skill deals damage.
---@param Kind E_SKILL_TYPE the kind of skill
---@return boolean
function smtvv.battle_calc_statics.CheckDamageAttackKind(Kind) end

---Tells whether a kind of skill deals damage with strength.
---@param Kind E_SKILL_TYPE the kind of skill
---@return boolean
function smtvv.battle_calc_statics.CheckDamageAttackKindPhysical(Kind) end

---Tells whether a resistance protects: below 100, 0 for blocking, 999 and 1,000 for repelling and draining.
---@param aisyo integer the resistance in percent
---@return boolean
function smtvv.battle_calc_statics.CheckHighAisyo(aisyo) end

---Tells what a difficulty multiplies the damage with that the player deals.
---@param diff E_GAME_DIFFICULTY the difficulty, such as `"E_GAME_HARD"` for Normal
---@return number
function smtvv.battle_calc_statics.GetDamageEnemyRate(diff) end

---Tells what a difficulty multiplies the damage with that the player takes.
---@param diff E_GAME_DIFFICULTY the difficulty, such as `"E_GAME_HARD"` for Normal
---@return number
function smtvv.battle_calc_statics.GetDamageTakeEnemyRate(diff) end

---Tells what a difficulty multiplies the chance with that an instant kill works on an enemy.
---@param diff E_GAME_DIFFICULTY the difficulty, such as `"E_GAME_HARD"` for Normal
---@return number
function smtvv.battle_calc_statics.GetDeathEnemyRate(diff) end

---Tells what a difficulty multiplies the chance with that an instant kill works on the player.
---@param diff E_GAME_DIFFICULTY the difficulty, such as `"E_GAME_HARD"` for Normal
---@return number
function smtvv.battle_calc_statics.GetDeathPlayerRate(diff) end

---Tells what the running game's difficulty multiplies with, for one of the rows above.
---@param diff E_BTL_DIFF the row, such as `"E_DAMAGE_ENEMY"` for the damage the player deals
---@return number
function smtvv.battle_calc_statics.GetDiffRate(diff) end

---Tells what a difficulty multiplies the chance with that an ailment works on an enemy.
---@param diff E_GAME_DIFFICULTY the difficulty, such as `"E_GAME_HARD"` for Normal
---@return number
function smtvv.battle_calc_statics.GetEnemyBstRate(diff) end

---Tells what a difficulty multiplies the chance to flee with.
---@param diff E_GAME_DIFFICULTY the difficulty, such as `"E_GAME_HARD"` for Normal
---@return number
function smtvv.battle_calc_statics.GetEscapeSuccessRate(diff) end

---Tells what a difficulty multiplies the enemies' chance to hit with.
---@param diff E_GAME_DIFFICULTY the difficulty, such as `"E_GAME_HARD"` for Normal
---@return number
function smtvv.battle_calc_statics.GetHitEnemyAttack(diff) end

---Tells what a difficulty multiplies the player's chance to hit with.
---@param diff E_GAME_DIFFICULTY the difficulty, such as `"E_GAME_HARD"` for Normal
---@return number
function smtvv.battle_calc_statics.GetHitPlayerAttackRate(diff) end

---Tells what a difficulty multiplies the chance with that an ailment works on the player.
---@param diff E_GAME_DIFFICULTY the difficulty, such as `"E_GAME_HARD"` for Normal
---@return number
function smtvv.battle_calc_statics.GetHitPlayerBstRate(diff) end

---Tells what a difficulty multiplies the player's chance of a critical hit with.
---@param diff E_GAME_DIFFICULTY the difficulty, such as `"E_GAME_HARD"` for Normal
---@return number
function smtvv.battle_calc_statics.GetPlayerCriticalRate(diff) end

---Tells what a difficulty multiplies the chance with that the player's side acts first.
---@param diff E_GAME_DIFFICULTY the difficulty, such as `"E_GAME_HARD"` for Normal
---@return number
function smtvv.battle_calc_statics.GetPlayerFirstRate(diff) end

---Draws one of three counters: accuracy and evasion, defence or attack, for skills that raise something by chance.
---@return E_BTL_CNT
function smtvv.battle_calc_statics.GetRandSkillAidCounter() end
