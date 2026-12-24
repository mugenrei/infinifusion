---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Skills in the menu
---@class smtvv.camp_skill
---@field CampSkill_GetUsedCharData GameFunction
---@field CampSkill_IsAllEffect GameFunction
---@field CampSkill_IsCureSkill GameFunction
---@field CampSkill_IsUseSkill GameFunction
---@field CampSkill_Used GameFunction
---@field CampSkill_UsedAll GameFunction
---@field CampSkill_UsedNonCost GameFunction
---@field CanBeUseSkillByScene GameFunction
---@field ExpenditureMp GameFunction
smtvv.camp_skill = {}

---Lists the ones a skill would do something for.
---@param actCharaData table who uses it
---@param SkillId integer the skill's number
---@return table[]
function smtvv.camp_skill.CampSkill_GetUsedCharData(actCharaData, SkillId) end

---Tells whether a skill works on the whole party.
---@param SkillId integer the skill's number
---@return boolean
function smtvv.camp_skill.CampSkill_IsAllEffect(SkillId) end

---Tells whether a skill heals.
---@param SkillId integer the skill's number
---@return boolean
function smtvv.camp_skill.CampSkill_IsCureSkill(SkillId) end

---Tells whether somebody can use a skill now: enough MP, and it would do something for somebody.
---@param actCharaData table who uses it
---@param SkillId integer the skill's number
---@return boolean
function smtvv.camp_skill.CampSkill_IsUseSkill(actCharaData, SkillId) end

---Uses a skill on somebody and takes the MP, or tells what it would do.
---@param actCharaData table who uses it
---@param tarCharaData table for whom it is
---@param SkillId integer the skill's number
---@param isCheck boolean true only tells
---@return table
function smtvv.camp_skill.CampSkill_Used(actCharaData, tarCharaData, SkillId, isCheck) end

---Uses a skill on the whole party, or tells whether it would do anything.
---@param actCharaData table who uses it
---@param SkillId integer the skill's number
---@param isCheck boolean true only tells
---@return boolean
function smtvv.camp_skill.CampSkill_UsedAll(actCharaData, SkillId, isCheck) end

---Uses a skill on somebody without taking MP, or tells what it would do.
---@param actCharaData table who uses it
---@param tarCharaData table for whom it is
---@param SkillId integer the skill's number
---@param IsCalcOnly boolean true only tells
---@return table
function smtvv.camp_skill.CampSkill_UsedNonCost(actCharaData, tarCharaData, SkillId, IsCalcOnly) end

---Tells whether the scene allows a skill in the menu.
---@param InSkillId integer the skill's number
---@return boolean
function smtvv.camp_skill.CanBeUseSkillByScene(InSkillId) end

---Takes the MP a skill costs.
---@param actCharaData table who uses it
---@param SkillId integer the skill's number
function smtvv.camp_skill.ExpenditureMp(actCharaData, SkillId) end
