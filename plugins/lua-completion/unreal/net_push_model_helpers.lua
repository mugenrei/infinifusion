---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `NetPushModelHelpers`
---@class unreal.net_push_model_helpers
---@field MarkPropertyDirty GameFunction
---@field MarkPropertyDirtyFromRepIndex GameFunction
unreal.net_push_model_helpers = {}

---@param Object string
---@param PropertyName string
function unreal.net_push_model_helpers.MarkPropertyDirty(Object, PropertyName) end

---Tells the network that a value changed. This game has none.
---@param Object string
---@param RepIndex integer
---@param PropertyName string
function unreal.net_push_model_helpers.MarkPropertyDirtyFromRepIndex(Object, RepIndex, PropertyName) end
