---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `KismetGuidLibrary`
---@class unreal.guid
---@field Conv_GuidToString GameFunction
---@field EqualEqual_GuidGuid GameFunction
---@field Invalidate_Guid GameFunction
---@field IsValid_Guid GameFunction
---@field NewGuid GameFunction
---@field NotEqual_GuidGuid GameFunction
---@field Parse_StringToGuid GameFunction
unreal.guid = {}

---@param InGuid table
---@return string
function unreal.guid.Conv_GuidToString(InGuid) end

---@param A table
---@param B table
---@return boolean
function unreal.guid.EqualEqual_GuidGuid(A, B) end

---@param InGuid table
---@return table InGuid
function unreal.guid.Invalidate_Guid(InGuid) end

---@param InGuid table
---@return boolean
function unreal.guid.IsValid_Guid(InGuid) end

---@return table
function unreal.guid.NewGuid() end

---@param A table
---@param B table
---@return boolean
function unreal.guid.NotEqual_GuidGuid(A, B) end

---@param GuidString string
---@return table OutGuid
---@return boolean Success
function unreal.guid.Parse_StringToGuid(GuidString) end
