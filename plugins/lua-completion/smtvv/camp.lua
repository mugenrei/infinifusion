---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Data for the status screen
---@class smtvv.camp
---@field GetAddSkill GameFunction
---@field GetNowLevelNextExp GameFunction
---@field IsCampOpen GameFunction
---@field MakeAddSkill_Nkm GameFunction
---@field MakeAddSkill_Player GameFunction
---@field MakeAddSkillData GameFunction
---@field MakeBadStatusArray GameFunction
---@field MakeEndureWeadData GameFunction
---@field MakeStatusSkillData GameFunction
smtvv.camp = {}

---Lists the skills somebody learns after a level.
---@param Level integer the level
---@param DevilId integer the kind of demon, by its number, or below 1 for the player
---@return table[] AddSkill
function smtvv.camp.GetAddSkill(Level, DevilId) end

---Tells how much experience the next level needs in all.
---@param Level integer the level
---@param nkmIndex integer the demon's place in the party's data, or below 0 for the player
---@return integer Exp
function smtvv.camp.GetNowLevelNextExp(Level, nkmIndex) end

---Tells whether the main menu is open.
---@return boolean IsOpen
function smtvv.camp.IsCampOpen() end

---Lists the skills a demon learns after a level.
---@param devilId integer the kind of demon, by its number
---@param level integer the level
---@return table[] AddSkillData
function smtvv.camp.MakeAddSkill_Nkm(devilId, level) end

---Lists the skills the player learns after a level.
---@param level integer the level
---@return table[] AddSkillArray
function smtvv.camp.MakeAddSkill_Player(level) end

---Lists the skills somebody learns later, for the status screen.
---@param Level integer the level
---@param Id integer the kind of demon, by its number, or below 1 for the player
---@return table[] AddSkill
function smtvv.camp.MakeAddSkillData(Level, Id) end

---Turns ailments into a list of them.
---@param BadStatus integer the ailments, one bit for each
---@return E_BAD_STATUS[] BadStatusArray
function smtvv.camp.MakeBadStatusArray(BadStatus) end

---Lists a demon's resistances for the status screen. Empty in the retail game.
---@param DevilId integer the kind of demon, by its number
---@return table[] Return_Value_M_En_Weak
function smtvv.camp.MakeEndureWeadData(DevilId) end

---Makes the list of skills for the status screen.
---@param Array integer[] the skills' numbers
---@param SkillPropaty integer[] how often each was raised
---@return integer[] Array
---@return integer[] SkillPropaty
---@return table[] SkillData
function smtvv.camp.MakeStatusSkillData(Array, SkillPropaty) end
