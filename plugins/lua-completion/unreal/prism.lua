---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `PrismFunctionLibrary`
---@class unreal.prism
---@field AddMessage GameFunction
---@field PushMessage GameFunction
---@field SetActive GameFunction
---@field SetInFocus GameFunction
unreal.prism = {}

---@param Key string
---@param Value string
function unreal.prism.AddMessage(Key, Value) end

---@param EventId string
---@param EventName string
function unreal.prism.PushMessage(EventId, EventName) end

---@param bActive boolean
function unreal.prism.SetActive(bActive) end

---@param bInFocus boolean
function unreal.prism.SetInFocus(bInFocus) end
