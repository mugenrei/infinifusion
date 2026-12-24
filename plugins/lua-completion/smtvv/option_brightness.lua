---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Brightness of the picture
---@class smtvv.option_brightness
---@field GetDisplayGamma GameFunction
---@field ResetDisplayGamma GameFunction
---@field SetDisplayGamma GameFunction
smtvv.option_brightness = {}

---Tells the picture's gamma: 2.2 is the usual.
---@return number
function smtvv.option_brightness.GetDisplayGamma() end

---Sets the picture's gamma back to the usual.
function smtvv.option_brightness.ResetDisplayGamma() end

---Sets the picture's gamma. Higher is brighter.
---@param Gamma number the value
function smtvv.option_brightness.SetDisplayGamma(Gamma) end
