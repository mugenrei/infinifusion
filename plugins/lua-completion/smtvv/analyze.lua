---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---What is known about enemies
---@class smtvv.analyze
---@field Analyze_AllClearByReincarnation GameFunction
---@field Analyze_AllClearByRenewal GameFunction
---@field Analyze_CheckIsOpenAnalyze GameFunction
---@field Analyze_CheckIsOpenAnalyzeArg GameFunction
---@field Analyze_CheckIsOpenDefenceAisyou GameFunction
---@field Analyze_CheckIsOpenDefenceAisyouArg GameFunction
---@field Analyze_CheckIsOpenSkill GameFunction
---@field Analyze_CheckIsOpenSkillArg GameFunction
---@field Analyze_CheckIsOpenSkillTekisei GameFunction
---@field Analyze_CheckIsOpenSkillTekiseiArg GameFunction
---@field Analyze_CheckIsOpenUniqueSkill GameFunction
---@field Analyze_CheckIsOpenUniqueSkillArg GameFunction
---@field Analyze_Clear GameFunction
---@field Analyze_GetAnalyzeData GameFunction
---@field Analyze_IsNewIconFlagOn GameFunction
---@field Analyze_OpenAutoSkill GameFunction
---@field Analyze_OpenAutoSkillArg GameFunction
---@field Analyze_OpenDefenceAishou GameFunction
---@field Analyze_OpenDefenceAishouArg GameFunction
---@field Analyze_OpenDefenceAishouAttr GameFunction
---@field Analyze_OpenDefenceAishouAttrArg GameFunction
---@field Analyze_OpenSkill GameFunction
---@field Analyze_OpenSkillArg GameFunction
---@field Analyze_OpenSkillTekisei GameFunction
---@field Analyze_OpenSkillTekiseiArg GameFunction
---@field Analyze_OpenUniqueSkill GameFunction
---@field Analyze_OpenUniqueSkillArg GameFunction
---@field Analyze_ResetNewIconFlag GameFunction
---@field Analyze_SetNewIconFlag GameFunction
---@field Analyze_SetOpenFlag GameFunction
---@field Analyze_SetOpenFlagArg GameFunction
---@field Analyze_TakeOverDefenceAishou GameFunction
---@field Analyze_TakeOverDefenceAishouArg GameFunction
smtvv.analyze = {}

---A help for the makers; it does nothing in the retail game.
function smtvv.analyze.Analyze_AllClearByReincarnation() end

---A help for the makers; it does nothing in the retail game.
function smtvv.analyze.Analyze_AllClearByRenewal() end

---Tells whether everything about a kind of demon is known.
---@param DevilID integer the kind of demon, by its number
---@return boolean
function smtvv.analyze.Analyze_CheckIsOpenAnalyze(DevilID) end

---Tells whether everything about a demon is known, in a table a mod holds.
---@param DevilID integer the kind of demon, by its number
---@return boolean
---@return table Data
function smtvv.analyze.Analyze_CheckIsOpenAnalyzeArg(DevilID) end

---Tells whether a demon's resistance to an element is known.
---@param DevilID integer the kind of demon, by its number
---@param Type E_ATTRIBUTE_TYPE the element
---@return boolean
function smtvv.analyze.Analyze_CheckIsOpenDefenceAisyou(DevilID, Type) end

---Tells whether a demon's resistance to an element is known, in a table a mod holds.
---@param DevilID integer the kind of demon, by its number
---@param Type E_ATTRIBUTE_TYPE the element
---@return boolean
---@return table Data
function smtvv.analyze.Analyze_CheckIsOpenDefenceAisyouArg(DevilID, Type) end

---Tells whether one of a demon's skills is known.
---@param DevilID integer the kind of demon, by its number
---@param SkillId integer the skill's number
---@return boolean
function smtvv.analyze.Analyze_CheckIsOpenSkill(DevilID, SkillId) end

---Tells whether one of a demon's skills is known, in a table a mod holds.
---@param DevilID integer the kind of demon, by its number
---@param SkillId integer the skill's number
---@return boolean
---@return table Data
function smtvv.analyze.Analyze_CheckIsOpenSkillArg(DevilID, SkillId) end

---Tells whether one of a demon's potentials is known.
---@param DevilID integer the kind of demon, by its number
---@param category E_SKILL_TEKISEI_CATEGORY
---@return boolean
function smtvv.analyze.Analyze_CheckIsOpenSkillTekisei(DevilID, category) end

---Tells whether one of a demon's potentials is known, in a table a mod holds.
---@param DevilID integer the kind of demon, by its number
---@param category E_SKILL_TEKISEI_CATEGORY
---@return boolean
---@return table Data
function smtvv.analyze.Analyze_CheckIsOpenSkillTekiseiArg(DevilID, category) end

---Tells whether a demon's innate skill is known.
---@param DevilID integer the kind of demon, by its number
---@return boolean
function smtvv.analyze.Analyze_CheckIsOpenUniqueSkill(DevilID) end

---Tells whether a demon's innate skill is known, in a table a mod holds.
---@param DevilID integer the kind of demon, by its number
---@return boolean
---@return table Data
function smtvv.analyze.Analyze_CheckIsOpenUniqueSkillArg(DevilID) end

---Forgets everything about a kind of demon.
---@param DevilID integer the kind of demon, by its number
function smtvv.analyze.Analyze_Clear(DevilID) end

---Gives what is known about a kind of demon, as one table.
---@param DevilID integer the kind of demon, by its number
---@return table
function smtvv.analyze.Analyze_GetAnalyzeData(DevilID) end

---Tells whether the "new" sign of a demon's information was seen.
---@param DevilID integer the kind of demon, by its number
---@return boolean
function smtvv.analyze.Analyze_IsNewIconFlagOn(DevilID) end

---Makes one of a demon's automatic skills known.
---@param DevilID integer the kind of demon, by its number
---@param useAutoSkillId integer the skill
function smtvv.analyze.Analyze_OpenAutoSkill(DevilID, useAutoSkillId) end

---Makes one of a demon's automatic skills known, in a table a mod holds.
---@param DevilID integer the kind of demon, by its number
---@param useAutoSkillId integer the skill
---@param swapSkillID integer the skill that takes its place in this battle, or 0
---@return table Data
function smtvv.analyze.Analyze_OpenAutoSkillArg(DevilID, useAutoSkillId, swapSkillID) end

---Makes a demon's resistance to a skill's element known. The battle does it with every hit.
---@param DevilID integer the kind of demon, by its number
---@param hitSkillId integer the skill that hit it
function smtvv.analyze.Analyze_OpenDefenceAishou(DevilID, hitSkillId) end

---Makes a demon's resistance to a skill's element known, in a table a mod holds.
---@param DevilID integer the kind of demon, by its number
---@param hitSkillId integer the skill that hit it
---@return table Data
function smtvv.analyze.Analyze_OpenDefenceAishouArg(DevilID, hitSkillId) end

---Makes a demon's resistance to an element known.
---@param DevilID integer the kind of demon, by its number
---@param attr E_ATTRIBUTE_TYPE
function smtvv.analyze.Analyze_OpenDefenceAishouAttr(DevilID, attr) end

---Makes a demon's resistance to an element known, in a table a mod holds.
---@param DevilID integer the kind of demon, by its number
---@param attr E_ATTRIBUTE_TYPE
---@return table Data
function smtvv.analyze.Analyze_OpenDefenceAishouAttrArg(DevilID, attr) end

---Makes one of a demon's skills known.
---@param DevilID integer the kind of demon, by its number
---@param useSkillId integer the skill
function smtvv.analyze.Analyze_OpenSkill(DevilID, useSkillId) end

---Makes one of a demon's skills known, in a table a mod holds.
---@param DevilID integer the kind of demon, by its number
---@param useSkillId integer the skill
---@param swapSkillID integer the skill that takes its place in this battle, or 0
---@return table Data
function smtvv.analyze.Analyze_OpenSkillArg(DevilID, useSkillId, swapSkillID) end

---Makes one of a demon's potentials known.
---@param DevilID integer the kind of demon, by its number
---@param category E_SKILL_TEKISEI_CATEGORY
function smtvv.analyze.Analyze_OpenSkillTekisei(DevilID, category) end

---Makes one of a demon's potentials known, in a table a mod holds.
---@param DevilID integer the kind of demon, by its number
---@param category E_SKILL_TEKISEI_CATEGORY
---@return table Data
function smtvv.analyze.Analyze_OpenSkillTekiseiArg(DevilID, category) end

---Makes a demon's innate skill known.
---@param DevilID integer the kind of demon, by its number
function smtvv.analyze.Analyze_OpenUniqueSkill(DevilID) end

---Makes a demon's innate skill known, in a table a mod holds.
---@param DevilID integer the kind of demon, by its number
---@return table Data
function smtvv.analyze.Analyze_OpenUniqueSkillArg(DevilID) end

---Gives a demon's information its "new" sign back.
---@param DevilID integer the kind of demon, by its number
function smtvv.analyze.Analyze_ResetNewIconFlag(DevilID) end

---Notes that the "new" sign of a demon's information was seen.
---@param DevilID integer the kind of demon, by its number
function smtvv.analyze.Analyze_SetNewIconFlag(DevilID) end

---Makes everything about a kind of demon known.
---@param DevilID integer the kind of demon, by its number
---@param IsOpen boolean true for known
function smtvv.analyze.Analyze_SetOpenFlag(DevilID, IsOpen) end

---Makes everything about a demon known, in a table a mod holds.
---@param DevilID integer the kind of demon, by its number
---@param IsOpen boolean true for known
---@return table Data
function smtvv.analyze.Analyze_SetOpenFlagArg(DevilID, IsOpen) end

---Makes known about one kind of demon what is known about another: for bosses that are the same demon.
---@param rootDevilId integer the kind that is known
---@param targetDevilId integer the kind that gets to know it
function smtvv.analyze.Analyze_TakeOverDefenceAishou(rootDevilId, targetDevilId) end

---Makes known about one demon what is known about another, in tables a mod holds.
---@param rootDevilId integer the kind that is known
---@param targetDevilId integer the kind that gets to know it
---@return table rootData
---@return table targetData
function smtvv.analyze.Analyze_TakeOverDefenceAishouArg(rootDevilId, targetDevilId) end
