---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Words that differ by platform
---@class smtvv.platform_terms
---@field GetPlatformTerm_Button GameFunction
---@field GetPlatformTerm_DLC GameFunction
---@field GetPlatformTerm_DLC_Short GameFunction
smtvv.platform_terms = {}

---Gives the word for a button: "Key" on a PC.
---@return string
function smtvv.platform_terms.GetPlatformTerm_Button() end

---Gives the word for add-ons: "Downloadable Content".
---@return string
function smtvv.platform_terms.GetPlatformTerm_DLC() end

---Gives the short word for add-ons: "DLC".
---@return string
function smtvv.platform_terms.GetPlatformTerm_DLC_Short() end
