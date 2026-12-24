---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `AndroidPermissionFunctionLibrary`
---@class unreal.android_permission
---@field AcquirePermissions GameFunction
---@field CheckPermission GameFunction
unreal.android_permission = {}

---@param Permissions string[]
---@return string
function unreal.android_permission.AcquirePermissions(Permissions) end

---@param permission string
---@return boolean
function unreal.android_permission.CheckPermission(permission) end
