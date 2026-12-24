---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Party members on a menu panel
---@class smtvv.camp_party
---@field CheckCharBst GameFunction
---@field CreateCharaPanelList GameFunction
---@field CreateEmptyCharaPanelData GameFunction
---@field CreateNkmPanleData GameFunction
---@field CreatePlayerPanelData GameFunction
---@field GetHpData GameFunction
---@field GetIsEmpty GameFunction
---@field GetIsParty GameFunction
---@field GetLevel_ToText GameFunction
---@field GetMpData GameFunction
---@field GetName GameFunction
---@field GetNkmDevilId GameFunction
---@field GetNkmPanelData GameFunction
---@field GetPlayerPanelData GameFunction
---@field IsEntryBattle GameFunction
smtvv.camp_party = {}

---Tells whether somebody has an ailment.
---@param NkmIndex integer the demon's place in the party's data, or below 0 for the player
---@param Bst E_BAD_STATUS the ailment
---@return boolean ret
function smtvv.camp_party.CheckCharBst(NkmIndex, Bst) end

---Makes the data of all panels: the player and every demon.
---@return table[] PanelData
function smtvv.camp_party.CreateCharaPanelList() end

---Makes the data of an empty panel.
---@param IsStock boolean true for one in the stock
---@return table CharaPanelData
function smtvv.camp_party.CreateEmptyCharaPanelData(IsStock) end

---Makes the data of a demon's panel.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param IsStock boolean true for one in the stock
---@return table CharaPanelData
function smtvv.camp_party.CreateNkmPanleData(NkmIndex, IsStock) end

---Makes the data of the player's panel.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@return table CharaPanelData
function smtvv.camp_party.CreatePlayerPanelData(playerType) end

---Gives HP and full HP out of a panel's data.
---@param Data table the table that is asked or changed
---@return integer Hp
---@return integer HpMax
function smtvv.camp_party.GetHpData(Data) end

---Tells whether a panel's data is of nobody.
---@param CharaPanelData table
---@return boolean IsEmpty
function smtvv.camp_party.GetIsEmpty(CharaPanelData) end

---Tells whether a panel's data is of the battle party.
---@param Data table the table that is asked or changed
---@return boolean IsParty
function smtvv.camp_party.GetIsParty(Data) end

---Gives the level out of a panel's data, as text.
---@param Data table the table that is asked or changed
---@return string Level
function smtvv.camp_party.GetLevel_ToText(Data) end

---Gives MP and full MP out of a panel's data.
---@param Data table the table that is asked or changed
---@return integer Mp
---@return integer MpMax
function smtvv.camp_party.GetMpData(Data) end

---Gives the name out of a panel's data.
---@param Data table the table that is asked or changed
---@return string Name
function smtvv.camp_party.GetName(Data) end

---Tells which kind of demon somebody in the party is.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return integer M_ID
function smtvv.camp_party.GetNkmDevilId(NkmIndex) end

---Tells a demon's name, level, HP, MP and state for a panel.
---@param nkmIndex integer
---@return string Name
---@return integer Return_Value_M_Level
---@return integer Return_Value_M_HP
---@return integer Return_Value_M_Std_Param_M_HPMax
---@return integer Return_Value_M_MP
---@return integer Return_Value_M_Std_Param_M_MPMax
---@return integer Return_Value_M_Bad_Status
function smtvv.camp_party.GetNkmPanelData(nkmIndex) end

---Tells the player's name, level, HP, MP and state for a panel. The name is a placeholder in Japanese in the retail game.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@return string Name
---@return integer Return_Value_M_Level
---@return integer Return_Value_M_HP
---@return integer Return_Value_M_Natural_Param_M_HPMax
---@return integer Return_Value_M_MP
---@return integer Return_Value_M_Natural_Param_M_MPMax
---@return integer Return_Value_M_Bad_Status
---@return integer ParamPoint
function smtvv.camp_party.GetPlayerPanelData(playerType) end

---Tells whether a demon is in the battle party.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return boolean
function smtvv.camp_party.IsEntryBattle(NkmIndex) end
