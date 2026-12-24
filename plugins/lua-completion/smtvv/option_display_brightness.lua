---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The brightness option
---@class smtvv.option_display_brightness
---@field ResetOptionDisplayBrightness GameFunction
---@field SetOptionDisplayBrightness GameFunction
smtvv.option_display_brightness = {}

---Sets the picture's brightness to the usual, 2.2.
function smtvv.option_display_brightness.ResetOptionDisplayBrightness() end

---Sets the picture's brightness by the value of the option.
---@param Volume integer the option's value
function smtvv.option_display_brightness.SetOptionDisplayBrightness(Volume) end
