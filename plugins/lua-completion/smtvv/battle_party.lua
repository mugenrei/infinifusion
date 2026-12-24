---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Fighters, by their data
---@class smtvv.battle_party
---@field BattleCommandSetAttack GameFunction
---@field BattleCommandSetSkill GameFunction
---@field BattlePartyAttributeHit GameFunction
---@field BattlePartyCanCounter GameFunction
---@field BattlePartyGetAidCounter GameFunction
---@field BattlePartyGetAidCounterMaxValue GameFunction
---@field BattlePartyGetAidCounterMinValue GameFunction
---@field BattlePartyGetSkillCost GameFunction
---@field BattlePartyGetSkillList GameFunction
---@field BattlePartyGetTekiseiValue GameFunction
---@field BattlePartyIsHero GameFunction
---@field BattlePartyIsItemUseableItemList GameFunction
---@field BattlePartyNkmParamSwitch GameFunction
---@field BattlePartySetAutoEruptAidCounter GameFunction
---@field BattlePartySetNowCommand GameFunction
---@field BattlePartyStockIsExistDeadAny GameFunction
smtvv.battle_party = {}

---Makes the command "attack that target".
---@param src table the description so far
---@param targetIndex integer the target's place
---@return table
function smtvv.battle_party.BattleCommandSetAttack(src, targetIndex) end

---Makes the command "use this skill on that target".
---@param src table the description so far
---@param SkillId integer the skill's number
---@param targetIndex integer the target's place
---@return table
function smtvv.battle_party.BattleCommandSetSkill(src, SkillId, targetIndex) end

---Tells whether a fighter's shield or skill blocks, drains or repels an element right now.
---@param src table the description so far
---@param attr E_ATTRIBUTE_TYPE
---@return E_BTL_REFLECT_RES_TYPE ret
---@return boolean isBarrierHit
function smtvv.battle_party.BattlePartyAttributeHit(src, attr) end

---Tells whether a fighter can strike back at another one.
---@param src table who would strike back
---@param dst table who attacked
---@return boolean
function smtvv.battle_party.BattlePartyCanCounter(src, dst) end

---Tells one of a fighter's counters: how many steps a stat is raised, how long a shield stays, …
---@param src table the description so far
---@param Type integer the counter's number
---@return integer
function smtvv.battle_party.BattlePartyGetAidCounter(src, Type) end

---Tells the highest value a counter can have.
---@param Type integer the counter's number, up to 147
---@return integer
function smtvv.battle_party.BattlePartyGetAidCounterMaxValue(Type) end

---Tells the lowest value a counter can have.
---@param Type integer the counter's number, up to 147
---@return integer
function smtvv.battle_party.BattlePartyGetAidCounterMinValue(Type) end

---Tells the MP a skill costs a fighter, with what is changed for the moment.
---@param src table the description so far
---@param SkillId integer the skill's number
---@return integer
function smtvv.battle_party.BattlePartyGetSkillCost(src, SkillId) end

---Lists the skills a fighter has in the battle.
---@param src table the description so far
---@return integer[]
function smtvv.battle_party.BattlePartyGetSkillList(src) end

---Tells a fighter's potential.
---@param src table the description so far
---@param categ E_SKILL_TEKISEI_CATEGORY
---@return integer
function smtvv.battle_party.BattlePartyGetTekiseiValue(src, categ) end

---Tells whether a fighter is the Nahobino or one of their other forms: they have no `NkmIndex`.
---@param Actor table
---@return boolean
---@return table Actor
function smtvv.battle_party.BattlePartyIsHero(Actor) end

---Tells whether the item menu offers an item for a fighter.
---@param Actor table
---@param ItemId integer the item's number
---@return boolean
function smtvv.battle_party.BattlePartyIsItemUseableItemList(Actor, ItemId) end

---Gives a demon's data back with the party's numbers in it.
---@param pNkmData table
---@param IsNahobino boolean
---@return table
function smtvv.battle_party.BattlePartyNkmParamSwitch(pNkmData, IsNahobino) end

---Gives a fighter's data back with the counters its automatic skills start with.
---@param src table the description so far
---@return table
function smtvv.battle_party.BattlePartySetAutoEruptAidCounter(src) end

---Gives a fighter's data back with a command in it.
---@param src table the description so far
---@param Cmd table what the fighter should do, from `BattleCommandSetSkill` or `BattleCommandSetAttack`
---@return table
function smtvv.battle_party.BattlePartySetNowCommand(src, Cmd) end

---Tells whether somebody among the fighters in the stock has fallen.
---@param partyArray table[] the fighters to choose from, as `GetSideIsInFieldPartyData` gives them
---@return boolean
function smtvv.battle_party.BattlePartyStockIsExistDeadAny(partyArray) end
