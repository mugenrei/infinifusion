---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The status screen
---@class smtvv.chara_status_object
---@field AddViewSlaveLocationBP GameFunction
---@field ConvertResistancesBadIndex2Index GameFunction
---@field GetConditionText GameFunction
---@field GetDevilProfile GameFunction
---@field GetDevilSpawnAreaText GameFunction
---@field GetPlayerFullName GameFunction
---@field GetPlayerName GameFunction
---@field GetPlayerProfile GameFunction
---@field GetResistancesBadIconID GameFunction
---@field GetResistancesBadText GameFunction
---@field GetSkillNameText GameFunction
---@field GetSpawnDelayForCharaChanger2DBase GameFunction
---@field GetSpawnEarlyDelayForCharaChanger2DBase GameFunction
---@field IsCompleteLoadTexture GameFunction
---@field IsMagatsuhiSkillSlot GameFunction
---@field IsSlotAnimSimpleType GameFunction
---@field IsSlotItem GameFunction
---@field IsSlotTitle GameFunction
---@field PreStreamStatusModelTexture GameFunction
---@field ReleaseResidentStreamingTexture GameFunction
---@field SetBiographyText GameFunction
---@field Test_LogStatus GameFunction
smtvv.chara_status_object = {}

---Loads pictures as if the camera also stood somewhere else.
---@param SlaveLocation table the place
---@param BoostFactor number how much more it counts than usual
---@param bOverrideLocation boolean true counts only that place
---@param Duration number the seconds
function smtvv.chara_status_object.AddViewSlaveLocationBP(SlaveLocation, BoostFactor, bOverrideLocation, Duration) end

---Tells an ailment's place in the list of resistances.
---@param resistancesBadIndex integer the ailment's place on the screen, 0 to 5
---@return integer
function smtvv.chara_status_object.ConvertResistancesBadIndex2Index(resistancesBadIndex) end

---Gives the text of a state in battle.
---@param conditionMessage string the message file of the states
---@param textID integer the message's number in it
---@return string
function smtvv.chara_status_object.GetConditionText(conditionMessage, textID) end

---Gives the text about a demon.
---@param DevilID integer the kind of demon, by its number
---@param StatusMessage string the message file of the status screen
---@param DevilProfile string the message file `DevilProfile`
---@return string
function smtvv.chara_status_object.GetDevilProfile(DevilID, StatusMessage, DevilProfile) end

---Tells where a demon is found, as the screen shows it.
---@param DevilID integer the kind of demon, by its number
---@param isTop boolean true for the first line, false for the second
---@param mapAreaMessage string the message file of the places' names
---@return string
function smtvv.chara_status_object.GetDevilSpawnAreaText(DevilID, isTop, mapAreaMessage) end

---Tells the player's whole name.
---@return string
function smtvv.chara_status_object.GetPlayerFullName() end

---Tells the player's first name.
---@return string
function smtvv.chara_status_object.GetPlayerName() end

---Gives the text about the player, by the story so far.
---@param profile string the message file `DevilProfile`
---@return string
function smtvv.chara_status_object.GetPlayerProfile(profile) end

---Tells the icon of an ailment on the screen.
---@param resistancesBadIndex integer the ailment's place on the screen, 0 to 5
---@return integer
function smtvv.chara_status_object.GetResistancesBadIconID(resistancesBadIndex) end

---Gives the word for a resistance to an ailment.
---@param Type E_DEFENCE_RESISTANCE the resistance
---@param IsLast boolean true for the last one of a line
---@param StatusMessage string the message file of the status screen
---@return string
function smtvv.chara_status_object.GetResistancesBadText(Type, IsLast, StatusMessage) end

---Gives a skill's name as the screen shows it, with how often it was raised.
---@param SkillId integer the skill's number
---@param addNum integer how often it was raised
---@param systemMessage string the message file `SystemMess`
---@return string
function smtvv.chara_status_object.GetSkillNameText(SkillId, addNum, systemMessage) end

---How long the screen's model waits before it appears: always 0 in the retail game.
---@param stepNum integer not used
---@return integer
function smtvv.chara_status_object.GetSpawnDelayForCharaChanger2DBase(stepNum) end

---How long the screen's model waits before it is made: always 0 in the retail game.
---@param stepNum integer not used
---@return integer
function smtvv.chara_status_object.GetSpawnEarlyDelayForCharaChanger2DBase(stepNum) end

---Tells whether the model's pictures are loaded at full size.
---@param CustomPawn string the model
---@return boolean
---@return string CustomPawn
function smtvv.chara_status_object.IsCompleteLoadTexture(CustomPawn) end

---Tells whether a line of the screen is a Magatsuhi skill.
---@param slotData table the line
---@return boolean
function smtvv.chara_status_object.IsMagatsuhiSkillSlot(slotData) end

---Tells whether a line of the screen appears in the simple way.
---@param Type E_UI_STATUS_SLOT the kind of line
---@return boolean
function smtvv.chara_status_object.IsSlotAnimSimpleType(Type) end

---Tells whether a line of the screen is an item.
---@param Type E_UI_STATUS_SLOT the kind of line
---@return boolean
function smtvv.chara_status_object.IsSlotItem(Type) end

---Tells whether a line of the screen is a title.
---@param Type E_UI_STATUS_SLOT the kind of line
---@return boolean
function smtvv.chara_status_object.IsSlotTitle(Type) end

---Loads the model's pictures at full size before it is shown.
---@param CustomPawn string the model
---@param second number for how many seconds they stay
---@return string CustomPawn
function smtvv.chara_status_object.PreStreamStatusModelTexture(CustomPawn, second) end

---Lets the model's pictures go again.
---@param CustomPawn string the model
---@return string CustomPawn
function smtvv.chara_status_object.ReleaseResidentStreamingTexture(CustomPawn) end

---Writes the text about a demon into the lines of the screen.
---@param textArr string[] the lines
---@param DevilID integer the kind of demon, by its number
---@param StatusMessage string the message file of the status screen
---@param DevilProfile string the message file `DevilProfile`
---@param Offset integer how far it is scrolled
---@return integer newOffset
---@return number scrollBarRate
---@return integer rowMax
function smtvv.chara_status_object.SetBiographyText(textArr, DevilID, StatusMessage, DevilProfile, Offset) end

---A help for the makers; it does nothing in the retail game.
---@param dataObj string
function smtvv.chara_status_object.Test_LogStatus(dataObj) end
