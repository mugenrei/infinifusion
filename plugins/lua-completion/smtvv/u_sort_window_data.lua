---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The lines of the sort window
---@class smtvv.u_sort_window_data
---@field getHelpIndexList GameFunction
---@field getSortMessageList GameFunction
smtvv.u_sort_window_data = {}

---Lists the numbers of the help for the ways to sort a list.
---@param Type E_SORT_WINDOW_SORT_TYPE which list, such as `"CAMP_SKILL"`
---@return integer[]
function smtvv.u_sort_window_data.getHelpIndexList(Type) end

---Lists the ways to sort a list, in the player's language, such as "By MP Cost".
---@param Type E_SORT_WINDOW_SORT_TYPE which list, such as `"CAMP_SKILL"`
---@return string[]
function smtvv.u_sort_window_data.getSortMessageList(Type) end
