---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The tutorials
---@class smtvv.tutorial_window_data
---@field getTutorialWindowData GameFunction
smtvv.tutorial_window_data = {}

---Gives one of the game's tutorials: the numbers of its title and text, its place in the list.
---@param Type E_TUTORIAL_WINDOW_MESSAGE_TYPE which one, such as `"DASH"`
---@return table
function smtvv.tutorial_window_data.getTutorialWindowData(Type) end
