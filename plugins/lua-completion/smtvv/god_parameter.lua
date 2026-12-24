---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Miracles
---@class smtvv.god_parameter
---@field AddGodParameterPoint GameFunction
---@field ClearGodParameterSkillLearning GameFunction
---@field ClearGodParameterSkillLearningAll GameFunction
---@field GetGodParameterData GameFunction
---@field GetGodParameterDataFromEnum GameFunction
---@field GetGodParameterHelp GameFunction
---@field GetGodParameterHelpFromEnum GameFunction
---@field GetGodParameterLearningNumFromType GameFunction
---@field GetGodParameterName GameFunction
---@field GetGodParameterNameFromEnum GameFunction
---@field GetGodParameterPoint GameFunction
---@field GetGodParameterPointMaxNum GameFunction
---@field GetGodParameterSKillNum GameFunction
---@field GetGodParameterSkillState GameFunction
---@field GetUserDataFromGodParameterData GameFunction
---@field GodParameterSkillLearning GameFunction
---@field GodParameterSkillLearningAll GameFunction
---@field IsActiveGodParameterSkill GameFunction
---@field IsAddedSelectableGodParameterSkill GameFunction
---@field IsExistNewGodParameterSkill GameFunction
---@field IsLearnableGodParameterSkill GameFunction
---@field IsLearningGodParameterSkill GameFunction
---@field IsLearningGodParameterSkillFromEnum GameFunction
---@field IsSetGodParameterSkillNewIcon GameFunction
---@field ResetGodParameterSkill GameFunction
---@field ResetGodParameterSkillNewIcon GameFunction
---@field SetGodParameterPoint GameFunction
---@field SetGodParameterSkillActiveState GameFunction
---@field SetGodParameterSkillNewIcon GameFunction
smtvv.god_parameter = {}

---Adds Glory; a negative number takes it away.
---@param Value integer
function smtvv.god_parameter.AddGodParameterPoint(Value) end

---Unlearns a Miracle, with its marks, and works the Nahobino's stats out again.
---@param argSkillID integer the Miracle's number, up to 145
function smtvv.god_parameter.ClearGodParameterSkillLearning(argSkillID) end

---Unlearns every Miracle.
---@param isRenewalNewGame boolean true keeps the demons' skill slots (51 to 54) and the level cap of 150 (145), as a new game with the old one's power does
function smtvv.god_parameter.ClearGodParameterSkillLearningAll(isRenewalNewGame) end

---Gives everything about a Miracle: its level, cost, what must be learned first, the flag that opens it.
---@param ID integer the Miracle's number
---@return table
function smtvv.god_parameter.GetGodParameterData(ID) end

---Gives everything about a Miracle, by its name.
---@param ID E_GODPARAMETER_ID the Miracle, as `"E_GODPARAMETER_HADOU_00"`
---@return table
function smtvv.god_parameter.GetGodParameterDataFromEnum(ID) end

---Gives a Miracle's explanation in the player's language.
---@param ID integer the Miracle's number
---@return string
function smtvv.god_parameter.GetGodParameterHelp(ID) end

---Gives a Miracle's explanation in the player's language, by its name in the game's data.
---@param ID E_GODPARAMETER_ID the Miracle, as `"E_GODPARAMETER_HADOU_00"`
---@return string
function smtvv.god_parameter.GetGodParameterHelpFromEnum(ID) end

---Counts the learned Miracles of a kind.
---@param Type E_GODPARAMETER_TYPE the kind: Supremacy (`HADOU`), Doctrine (`HUKUIN`), Awakening (`KAKUSEI`) or Cosmos (`BANSYOU`)
---@return integer
function smtvv.god_parameter.GetGodParameterLearningNumFromType(Type) end

---Gives a Miracle's name in the player's language.
---@param ID integer the Miracle's number
---@return string
function smtvv.god_parameter.GetGodParameterName(ID) end

---Gives a Miracle's name in the player's language, by its name in the game's data.
---@param ID E_GODPARAMETER_ID the Miracle, as `"E_GODPARAMETER_HADOU_00"`
---@return string
function smtvv.god_parameter.GetGodParameterNameFromEnum(ID) end

---Tells how much Glory the party has.
---@return integer
function smtvv.god_parameter.GetGodParameterPoint() end

---Tells the most Glory the party can have: 99,999.
---@return integer
function smtvv.god_parameter.GetGodParameterPointMaxNum() end

---Tells how many Miracles the game's data has, with the unused number 0: 146.
---@return integer
function smtvv.god_parameter.GetGodParameterSKillNum() end

---Tells what a Miracle waits for: hidden, another Miracle first, more Glory, ready to learn, or learned.
---@param argSkillID integer the Miracle's number
---@return E_GODPARAMETER_STATE
function smtvv.god_parameter.GetGodParameterSkillState(argSkillID) end

---Gives the number a Miracle works with, such as how much it adds.
---@param ID E_GODPARAMETER_ID
---@return integer
function smtvv.god_parameter.GetUserDataFromGodParameterData(ID) end

---Learns a Miracle.
---@param argSkillID integer the Miracle's number
---@param forced boolean true learns it whatever it asks for, false only when it can be learned
---@return boolean
function smtvv.god_parameter.GodParameterSkillLearning(argSkillID, forced) end

---Learns every Miracle that can be learned, one after the other. The game's debug starts use it.
function smtvv.god_parameter.GodParameterSkillLearningAll() end

---Tells whether a learned Miracle is switched on. Some can be switched off in the menu.
---@param argSkillID integer the Miracle's number
---@return boolean
function smtvv.god_parameter.IsActiveGodParameterSkill(argSkillID) end

---Tells whether a Miracle is on offer: nothing opens it, or what opens it has happened.
---@param argSkillID integer the Miracle's number
---@return boolean
function smtvv.god_parameter.IsAddedSelectableGodParameterSkill(argSkillID) end

---Tells whether a Miracle is marked as new. The menu asks it for its "new" sign.
---@return boolean
function smtvv.god_parameter.IsExistNewGodParameterSkill() end

---Tells whether a Miracle can be learned right now.
---@param argSkillID integer the Miracle's number
---@return boolean
function smtvv.god_parameter.IsLearnableGodParameterSkill(argSkillID) end

---Tells whether the party has learned a Miracle.
---@param argSkillID integer the Miracle's number
---@return boolean
function smtvv.god_parameter.IsLearningGodParameterSkill(argSkillID) end

---Tells whether the party has learned a Miracle, by its name.
---@param argSkillID E_GODPARAMETER_ID the Miracle, as `"E_GODPARAMETER_HADOU_00"`
---@return boolean
function smtvv.god_parameter.IsLearningGodParameterSkillFromEnum(argSkillID) end

---Tells whether the player has seen a Miracle, so it has no "new" sign.
---@param argSkillID integer the Miracle's number
---@return boolean
function smtvv.god_parameter.IsSetGodParameterSkillNewIcon(argSkillID) end

---Unlearns a Miracle and works the Nahobino's stats out again.
---@param argSkillID integer the Miracle's number
function smtvv.god_parameter.ResetGodParameterSkill(argSkillID) end

---Gives a Miracle its "new" sign back.
---@param argSkillID integer the Miracle's number
function smtvv.god_parameter.ResetGodParameterSkillNewIcon(argSkillID) end

---Sets the Glory, from 0 to 99,999.
---@param Value integer
function smtvv.god_parameter.SetGodParameterPoint(Value) end

---Switches a learned Miracle on or off.
---@param argSkillID integer the Miracle's number
---@param IsActive boolean
function smtvv.god_parameter.SetGodParameterSkillActiveState(argSkillID, IsActive) end

---Takes the "new" sign from a Miracle: it notes that the player saw it.
---@param argSkillID integer the Miracle's number
function smtvv.god_parameter.SetGodParameterSkillNewIcon(argSkillID) end
