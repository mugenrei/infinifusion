---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `CriWareFunctionLibrary`
---@class unreal.cri_ware
---@field SetGameVariableByName GameFunction
---@field SetGlobalLabelToSelectorByName GameFunction
---@field SetSpeakerAngleArray GameFunction
unreal.cri_ware = {}

---@param GameVariableName string
---@param Value number
function unreal.cri_ware.SetGameVariableByName(GameVariableName, Value) end

---@param SelectorName string
---@param LabelName string
function unreal.cri_ware.SetGlobalLabelToSelectorByName(SelectorName, LabelName) end

---@param SpeakerSystem ECriWareSpeakerSystem
---@param Angles number[]
function unreal.cri_ware.SetSpeakerAngleArray(SpeakerSystem, Angles) end
