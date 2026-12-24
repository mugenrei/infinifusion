---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Numbers on the party's panels
---@class smtvv.chara_panel_base
---@field CalcSupportParameter GameFunction
---@field GetBezier GameFunction
---@field GetCharaPanelVNumberMoveMode GameFunction
---@field GetCharaPanelVNumberPosMode GameFunction
---@field GetInterporatePosition GameFunction
---@field GetSupportParameter GameFunction
---@field GetVNumberMode GameFunction
---@field SetCharaPanelVNumberMoveMode GameFunction
---@field SetCharaPanelVNumberPosMode GameFunction
smtvv.chara_panel_base = {}

---Tells which sign a panel shows for a counter of the battle, such as a raised attack.
---@param InBTLCNT E_BTL_CNT the counter
---@param InValue integer its value
---@return E_CHARAPANEL_SUPPORTICON_TYPE
function smtvv.chara_panel_base.CalcSupportParameter(InBTLCNT, InValue) end

---Gives a point of a curve with four points.
---@param x0 number the first
---@param x1 number the second
---@param x2 number the third
---@param x3 number the fourth
---@param bt number the part of the way, 0 to 1
---@return number
function smtvv.chara_panel_base.GetBezier(x0, x1, x2, x3, bt) end

---Tells how the numbers over a panel move.
---@return integer
function smtvv.chara_panel_base.GetCharaPanelVNumberMoveMode() end

---Tells where the numbers over a panel stand.
---@return integer
function smtvv.chara_panel_base.GetCharaPanelVNumberPosMode() end

---Gives the place a part of the way from one place to another.
---@param InPosStart table the first place
---@param InPosEnd table the second place
---@param InRatio number the part, 0 to 1
---@return table
function smtvv.chara_panel_base.GetInterporatePosition(InPosStart, InPosEnd, InRatio) end

---Tells which sign a panel shows for a counter of the battle, whatever its value.
---@param InBTLCNT E_BTL_CNT the counter
---@return E_CHARAPANEL_SUPPORTICON_TYPE
function smtvv.chara_panel_base.GetSupportParameter(InBTLCNT) end

---Tells whether the numbers over a panel show HP or MP or both: 0 for none, 1 for one, 2 for both.
---@param InCalcHP integer the change of the HP
---@param InCalcMP integer the change of the MP
---@return integer
function smtvv.chara_panel_base.GetVNumberMode(InCalcHP, InCalcMP) end

---Sets how the numbers over a panel move.
---@param InMoveMode integer 0 in all of the game's menus
---@return boolean
function smtvv.chara_panel_base.SetCharaPanelVNumberMoveMode(InMoveMode) end

---Sets where the numbers over a panel stand.
---@param InPosMode integer 0 to 5
---@return boolean
function smtvv.chara_panel_base.SetCharaPanelVNumberPosMode(InPosMode) end
