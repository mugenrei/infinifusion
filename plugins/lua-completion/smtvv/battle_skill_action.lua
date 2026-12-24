---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---How a skill is played
---@class smtvv.battle_skill_action
---@field BattleSkillActionDescAddDrainHPMP GameFunction
---@field BattleSkillActionDescAddExtendAction GameFunction
---@field BattleSkillActionDescAddTargetInfo GameFunction
---@field BattleSkillActionDescSetActorIndex GameFunction
---@field BattleSkillActionDescSetCounterOn GameFunction
---@field BattleSkillActionDescSetExtraAction GameFunction
---@field BattleSkillActionDescSetSkillID GameFunction
---@field BattleSkillActionGetSkillMasterEffectID GameFunction
---@field BattleSkillActionIsSkillMasterExec GameFunction
---@field BattleSkillActionIsTargetDead GameFunction
---@field BattleSkillActionIsTargetNum GameFunction
---@field BattleSkillActionLoadTable GameFunction
---@field BattleSkillActionTargetInfoComboOn GameFunction
---@field BattleSkillActionTargetInfoGuardOn GameFunction
---@field BattleSkillActionTargetInfoResistOn GameFunction
---@field BattleSkillActionTargetInfoSetAid GameFunction
---@field BattleSkillActionTargetInfoSetBst GameFunction
---@field BattleSkillActionTargetInfoSetCounterOn GameFunction
---@field BattleSkillActionTargetInfoSetCriticalLevel GameFunction
---@field BattleSkillActionTargetInfoSetDeadOff GameFunction
---@field BattleSkillActionTargetInfoSetDeadOn GameFunction
---@field BattleSkillActionTargetInfoSetHit GameFunction
---@field BattleSkillActionTargetInfoSetHitFull GameFunction
---@field BattleSkillActionTargetInfoSetNahobinoBreakOn GameFunction
---@field BattleSkillActionTargetInfoSetRecBst GameFunction
---@field BattleSkillActionTargetInfoSetRecHP GameFunction
---@field BattleSkillActionTargetInfoSetRecMP GameFunction
---@field BattleSkillActionTargetInfoSetTargetIndex GameFunction
smtvv.battle_skill_action = {}

---Adds HP and MP the user gets from the ones it hits.
---@param src table the description so far
---@param drainHP integer the HP
---@param drainMP integer the MP
---@return table
function smtvv.battle_skill_action.BattleSkillActionDescAddDrainHPMP(src, drainHP, drainMP) end

---Adds something that happens after the skill.
---@param src table the description so far
---@param extend table what happens
---@return table
function smtvv.battle_skill_action.BattleSkillActionDescAddExtendAction(src, extend) end

---Adds somebody the skill hits.
---@param src table the description so far
---@param Data table what happens to them
---@param isReflex boolean true when the skill was repelled onto them
---@return table
function smtvv.battle_skill_action.BattleSkillActionDescAddTargetInfo(src, Data, isReflex) end

---Sets who acts.
---@param src table the description so far
---@param partyIndex integer their place in the battle
---@return table
function smtvv.battle_skill_action.BattleSkillActionDescSetActorIndex(src, partyIndex) end

---Sets that it is a counterattack.
---@param src table the description so far
---@return table
function smtvv.battle_skill_action.BattleSkillActionDescSetCounterOn(src) end

---Sets that no skill is played but what an ailment does, such as waking up or acting on its own.
---@param src table the description so far
---@param Action E_BTL_EXTRA_ACTION what the ailment does
---@return table
function smtvv.battle_skill_action.BattleSkillActionDescSetExtraAction(src, Action) end

---Sets which skill is played.
---@param src table the description so far
---@param SkillId integer the skill's number
---@param ItemId integer the item it comes from, or 0
---@return table
function smtvv.battle_skill_action.BattleSkillActionDescSetSkillID(src, SkillId, ItemId) end

---Tells which effect an innate skill shows in it, and over whom.
---@param src table the description so far
---@return integer effectID
---@return E_SKILL_MASTER_TARGET target
function smtvv.battle_skill_action.BattleSkillActionGetSkillMasterEffectID(src) end

---Tells whether an innate skill has a part in it.
---@param src table the description so far
---@return boolean
function smtvv.battle_skill_action.BattleSkillActionIsSkillMasterExec(src) end

---Tells whether somebody the skill hits falls.
---@param src table the description so far
---@param Index integer which of them, from 0
---@return boolean
function smtvv.battle_skill_action.BattleSkillActionIsTargetDead(src, Index) end

---Tells how many the skill hits.
---@param src table the description so far
---@return integer
function smtvv.battle_skill_action.BattleSkillActionIsTargetNum(src) end

---Reads a table of how skills look, the scene for each.
---@param DataTable string the table
---@param OutMap table what is there already
---@return boolean
---@return table OutMap
function smtvv.battle_skill_action.BattleSkillActionLoadTable(DataTable, OutMap) end

---Sets that the hit is part of a combo.
---@param src table the description so far
---@return table
function smtvv.battle_skill_action.BattleSkillActionTargetInfoComboOn(src) end

---Sets that they guard.
---@param src table the description so far
---@return table
function smtvv.battle_skill_action.BattleSkillActionTargetInfoGuardOn(src) end

---Sets that they resist.
---@param src table the description so far
---@return table
function smtvv.battle_skill_action.BattleSkillActionTargetInfoResistOn(src) end

---Sets which raising or lowering is shown over them.
---@param src table the description so far
---@param aid E_BTL_SKILL_ACTION_AID
---@return table
function smtvv.battle_skill_action.BattleSkillActionTargetInfoSetAid(src, aid) end

---Sets which ailment they get.
---@param src table the description so far
---@param bst integer the ailments, one bit for each
---@return table
function smtvv.battle_skill_action.BattleSkillActionTargetInfoSetBst(src, bst) end

---Sets that they strike back.
---@param src table the description so far
---@return table
function smtvv.battle_skill_action.BattleSkillActionTargetInfoSetCounterOn(src) end

---Sets how strongly a critical hit is shown.
---@param src table the description so far
---@param Value integer the strength
---@return table
function smtvv.battle_skill_action.BattleSkillActionTargetInfoSetCriticalLevel(src, Value) end

---Sets that their fall is not shown.
---@param src table the description so far
---@return table
function smtvv.battle_skill_action.BattleSkillActionTargetInfoSetDeadOff(src) end

---Sets that they fall.
---@param src table the description so far
---@param deadType E_BTL_DEAD_EFFECT how
---@return table
function smtvv.battle_skill_action.BattleSkillActionTargetInfoSetDeadOn(src, deadType) end

---Adds one hit.
---@param src table the description so far
---@param Value E_BTL_REFLECT_RES_TYPE what became of it: hit, repelled, drained, blocked, missed, …
---@param damageHit E_BTL_DAMAGE_HIT_TYPE normal, critical or on a weakness
---@param Damage integer the damage that is shown
---@param damageReal integer the HP that are really lost
---@return table
function smtvv.battle_skill_action.BattleSkillActionTargetInfoSetHit(src, Value, damageHit, Damage, damageReal) end

---Adds one hit with everything it does.
---@param src table the description so far
---@param Value E_BTL_REFLECT_RES_TYPE what became of it: hit, repelled, drained, blocked, missed, …
---@param damageHit E_BTL_DAMAGE_HIT_TYPE normal, critical or on a weakness
---@param Damage integer the damage that is shown
---@param damageReal integer the HP that are really lost
---@param rec integer the HP that are healed
---@param damageMP integer the MP that are lost
---@param recMP integer the MP that are given back
---@return table
function smtvv.battle_skill_action.BattleSkillActionTargetInfoSetHitFull(src, Value, damageHit, Damage, damageReal, rec, damageMP, recMP) end

---Sets that the Nahobino's guard breaks.
---@param src table the description so far
---@return table
function smtvv.battle_skill_action.BattleSkillActionTargetInfoSetNahobinoBreakOn(src) end

---Sets which ailments they are cured of.
---@param src table the description so far
---@param bst integer the ailments, one bit for each
---@return table
function smtvv.battle_skill_action.BattleSkillActionTargetInfoSetRecBst(src, bst) end

---Sets how many HP a hit heals.
---@param src table the description so far
---@param recHP integer the HP
---@param Index integer which hit, from 0
---@return table
function smtvv.battle_skill_action.BattleSkillActionTargetInfoSetRecHP(src, recHP, Index) end

---Sets how many MP a hit gives back.
---@param src table the description so far
---@param recMP integer the MP
---@param Index integer which hit, from 0
---@return table
function smtvv.battle_skill_action.BattleSkillActionTargetInfoSetRecMP(src, recMP, Index) end

---Sets who is hit.
---@param src table the description so far
---@param partyIndex integer their place in the battle
---@param fromPartyIndex integer whose place they took, when somebody covers another
---@return table
function smtvv.battle_skill_action.BattleSkillActionTargetInfoSetTargetIndex(src, partyIndex, fromPartyIndex) end
