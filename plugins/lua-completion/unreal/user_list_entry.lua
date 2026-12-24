---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `UserListEntryLibrary`
---@class unreal.user_list_entry
---@field GetOwningListView GameFunction
---@field IsListItemExpanded GameFunction
---@field IsListItemSelected GameFunction
unreal.user_list_entry = {}

---@param UserListEntry string
---@return string
function unreal.user_list_entry.GetOwningListView(UserListEntry) end

---@param UserListEntry string
---@return boolean
function unreal.user_list_entry.IsListItemExpanded(UserListEntry) end

---@param UserListEntry string
---@return boolean
function unreal.user_list_entry.IsListItemSelected(UserListEntry) end
