---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Demons
---@class smtvv.devil_data
---@field CheckUniqueSkillEffect GameFunction
---@field DevilBaseDataGetValue_IsDummy GameFunction
---@field EnemyBaseDataGetValue_IsDummy GameFunction
---@field GetAreaPriorityByDevilId GameFunction
---@field GetCreateModeDevilAbilData GameFunction
---@field GetCreateModeDevilDataArray GameFunction
---@field GetCreateModeDevilRate GameFunction
---@field GetDevilBaseData GameFunction
---@field GetDevilBaseTableNum GameFunction
---@field GetDevilName GameFunction
---@field GetDevilRaceName GameFunction
---@field GetDevilRaceNameByRaceID GameFunction
---@field GetEmemyBaseTableNum GameFunction
---@field GetEnemyBaseData GameFunction
---@field GetEnemyDefaultMagatsuhiSkillId GameFunction
---@field GetEnemyMagatsuhiSkillId GameFunction
---@field GetMapAreaPriority GameFunction
---@field GetMapPosPriority GameFunction
---@field GetRaceIdByDevilId GameFunction
---@field GetRacePriorityByDevilId GameFunction
---@field IsGuestByDevilID GameFunction
smtvv.devil_data = {}

---Tells whether a kind's innate skill has an effect.
---@param ID integer the kind of demon, by its number
---@param SkillExtraEffect E_AUTO_SKILL_EXTRA_EFFECT
---@return boolean
function smtvv.devil_data.CheckUniqueSkillEffect(ID, SkillExtraEffect) end

---Tells whether a row of the demons' table is unused.
---@param pData table from `GetDevilBaseData`
---@return boolean
function smtvv.devil_data.DevilBaseDataGetValue_IsDummy(pData) end

---Tells whether a row of the enemies' table is unused.
---@param pData table from `GetEnemyBaseData`
---@return boolean
function smtvv.devil_data.EnemyBaseDataGetValue_IsDummy(pData) end

---Gives the number the Compendium sorts demons by where they live with. It depends on the story's path.
---@param InDevilId integer the kind of demon, by its number
---@return integer
function smtvv.devil_data.GetAreaPriorityByDevilId(InDevilId) end

---Gives a demon's stats in the mode where demons are made freely ("create mode").
---@param DevilID integer the kind of demon, by its number
---@return table
function smtvv.devil_data.GetCreateModeDevilAbilData(DevilID) end

---Gives the table of the mode where demons are made freely.
---@return table[]
function smtvv.devil_data.GetCreateModeDevilDataArray() end

---Gives the rates of the mode where demons are made freely.
---@return table
function smtvv.devil_data.GetCreateModeDevilRate() end

---Gives everything about a kind of demon as an ally: level, stats, skills, resistances, potentials, what it learns.
---@param ID integer the kind of demon, by its number
---@return table
function smtvv.devil_data.GetDevilBaseData(ID) end

---Tells how many rows the table of demons has: 1,201.
---@return integer
function smtvv.devil_data.GetDevilBaseTableNum() end

---Gives a demon's name in the player's language.
---@param ID integer the kind of demon, by its number
---@return string
function smtvv.devil_data.GetDevilName(ID) end

---Gives the race of a kind of demon in the player's language.
---@param ID integer the kind of demon, by its number
---@return string
function smtvv.devil_data.GetDevilRaceName(ID) end

---Gives a race's name in the player's language.
---@param raceID integer the race's number
---@return string
function smtvv.devil_data.GetDevilRaceNameByRaceID(raceID) end

---Tells how many rows the table of enemies has: 1,201.
---@return integer
function smtvv.devil_data.GetEmemyBaseTableNum() end

---Gives everything about a kind of demon as an enemy: level, HP, stats, skills, drops, experience, its AI, how many turns it has.
---@param ID integer the kind of demon, by its number
---@return table
function smtvv.devil_data.GetEnemyBaseData(ID) end

---Tells which Magatsuhi skill enemies without their own one use: 146 in a Godborn game or in Challenge Mode, 60 otherwise.
---@param DevilID integer the kind of demon, by its number
---@param isChallengeBtl boolean true for a battle in the virtual trainer's Challenge Mode
---@return integer
function smtvv.devil_data.GetEnemyDefaultMagatsuhiSkillId(DevilID, isChallengeBtl) end

---Tells which Magatsuhi skill an enemy uses.
---@param DevilID integer the kind of demon, by its number
---@param Index integer 0 for its own one; nothing comes back for any other
---@param isChallengeBtl boolean true for a battle in the virtual trainer's Challenge Mode
---@return integer
function smtvv.devil_data.GetEnemyMagatsuhiSkillId(DevilID, Index, isChallengeBtl) end

---Gives an area's part of that number.
---@param InAreaId integer the area's name in the text table
---@return integer
function smtvv.devil_data.GetMapAreaPriority(InAreaId) end

---Gives a place's part of that number.
---@param InPosId integer the place's name in the text table
---@return integer
function smtvv.devil_data.GetMapPosPriority(InPosId) end

---Tells the race of a kind of demon, as a number.
---@param InDevilId integer the kind of demon, by its number
---@return integer
function smtvv.devil_data.GetRaceIdByDevilId(InDevilId) end

---Gives the number lists sort demons by their race with.
---@param InDevilId integer the kind of demon, by its number
---@return integer
function smtvv.devil_data.GetRacePriorityByDevilId(InDevilId) end

---Tells whether a kind is a guest of the story.
---@param DevilID integer the kind of demon, by its number
---@return boolean
function smtvv.devil_data.IsGuestByDevilID(DevilID) end
