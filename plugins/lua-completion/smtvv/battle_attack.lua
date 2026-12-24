---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---What an attack is
---@class smtvv.battle_attack
---@field BtlAttackCheckAttr GameFunction
---@field BtlAttackGetTekiseiValue GameFunction
---@field BtlAttackIsHaveAtrAttr GameFunction
---@field BtlAttackIsMasicalAttack GameFunction
---@field BtlAttackIsPhysicalAttack GameFunction
---@field BtlAttackIsRecome GameFunction
---@field BtlAttackIsRecoverySkill GameFunction
---@field BtlAttackIsSummon GameFunction
---@field MakeUpBattleAttackData GameFunction
smtvv.battle_attack = {}

---Tells whether an attack has an element.
---@param pData table the attack
---@param checkAttr E_ATTRIBUTE_TYPE the element
---@return boolean
function smtvv.battle_attack.BtlAttackCheckAttr(pData, checkAttr) end

---Tells the potential that counts for an attack, and which one it is.
---@param Player table who acts, a unit of the battle
---@param pData table the attack
---@param checkType E_SKILL_TEKISEI_EFT_TYPE what for, such as the damage or the MP
---@return integer retValue
---@return E_SKILL_TEKISEI_CATEGORY retCateg
function smtvv.battle_attack.BtlAttackGetTekiseiValue(Player, pData, checkType) end

---Tells whether an attack has an element, and remembers it as the one that counts.
---@param pData table the attack
---@param inAttr E_ATTRIBUTE_TYPE the element
---@return boolean
function smtvv.battle_attack.BtlAttackIsHaveAtrAttr(pData, inAttr) end

---Tells whether an attack deals damage with magic.
---@param pData table the attack
---@return boolean
function smtvv.battle_attack.BtlAttackIsMasicalAttack(pData) end

---Tells whether an attack deals damage with strength or has the physical element.
---@param pData table the attack
---@return boolean
function smtvv.battle_attack.BtlAttackIsPhysicalAttack(pData) end

---Tells whether it is a skill that brings somebody back to life.
---@param pData table the attack
---@return boolean
function smtvv.battle_attack.BtlAttackIsRecome(pData) end

---Tells whether it is a skill that heals.
---@param pData table the attack
---@return boolean
function smtvv.battle_attack.BtlAttackIsRecoverySkill(pData) end

---Tells whether it is a skill that calls somebody.
---@param pData table the attack
---@return boolean
function smtvv.battle_attack.BtlAttackIsSummon(pData) end

---Makes the description of an attack for somebody.
---@param Player table who acts, a unit of the battle
---@return table
function smtvv.battle_attack.MakeUpBattleAttackData(Player) end
