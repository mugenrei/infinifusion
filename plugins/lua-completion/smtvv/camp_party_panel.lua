---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Signs for resistances
---@class smtvv.camp_party_panel
---@field CampPartyPanel_CheckResistanceType GameFunction
---@field CampPartyPanel_GetAttribute_Type_Max GameFunction
---@field CampPartyPanel_GetStockPanelNum GameFunction
smtvv.camp_party_panel = {}

---Turns a resistance in percent into the sign the menus show: 0 blocks, 999 repels, 1,000 drains, 100 is normal, below resists, above is weak.
---@param Param integer the resistance in percent
---@return E_DEFENCE_RESISTANCE
function smtvv.camp_party_panel.CampPartyPanel_CheckResistanceType(Param) end

---Always gives 28 in the retail game.
---@return integer
function smtvv.camp_party_panel.CampPartyPanel_GetAttribute_Type_Max() end

---Always gives 30 in the retail game.
---@return integer
function smtvv.camp_party_panel.CampPartyPanel_GetStockPanelNum() end
