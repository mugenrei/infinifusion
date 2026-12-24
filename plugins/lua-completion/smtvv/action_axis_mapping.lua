---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Writing out the keys, for the makers
---@class smtvv.action_axis_mapping
---@field LoadDefaultInputIniFile GameFunction
---@field OutputActionAxisMappingCSV GameFunction
---@field OutputDefaultActionAxisMappingCSV GameFunction
smtvv.action_axis_mapping = {}

---Reads the usual keys from the game's settings again.
function smtvv.action_axis_mapping.LoadDefaultInputIniFile() end

---A help for the makers; it does nothing in the retail game.
function smtvv.action_axis_mapping.OutputActionAxisMappingCSV() end

---Writes the usual keys into a file. The makers' menu used it.
---@param actonMappingRows table[] the actions
---@param axisMappingRows table[] the sticks
function smtvv.action_axis_mapping.OutputDefaultActionAxisMappingCSV(actonMappingRows, axisMappingRows) end
