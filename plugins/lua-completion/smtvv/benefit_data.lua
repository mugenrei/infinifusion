---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---What a finished game gives the next
---@class smtvv.benefit_data
---@field ExtractBenefitDevilMsgDataList GameFunction
---@field GetBenefitItemData GameFunction
---@field ObtainBenefits GameFunction
smtvv.benefit_data = {}

---Lists the demons in it.
---@param BenefitData table what a finished game gives, a `BenefitData`
---@return table devilDataList
function smtvv.benefit_data.ExtractBenefitDevilMsgDataList(BenefitData) end

---Lists the items a finished game gives, by its end.
---@param pTableObj string the table
---@param route E_BENEFIT_ROUTE the end
---@return table retData
function smtvv.benefit_data.GetBenefitItemData(pTableObj, route) end

---Gives the player what is in it, as at the start of the next game.
---@param BenefitData table what a finished game gives, a `BenefitData`
function smtvv.benefit_data.ObtainBenefits(BenefitData) end
