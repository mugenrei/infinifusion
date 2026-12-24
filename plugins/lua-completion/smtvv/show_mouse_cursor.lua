---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Showing the mouse pointer
---@class smtvv.show_mouse_cursor
---@field CallCloseDebugMenu_ShowMouseCursor GameFunction
---@field CallOpenDebugMenu_ShowMouseCursor GameFunction
---@field LogShowMouseCursorStack GameFunction
---@field PeekShowMouseCursor GameFunction
---@field PopShowMouseCursor GameFunction
---@field PushShowMouseCursor GameFunction
---@field ResetMouseCursorBasePosition GameFunction
---@field SetForceShowMouseCursor GameFunction
---@field SetTopShowMouseCursor GameFunction
---@field UpdateShowMouseCursor GameFunction
smtvv.show_mouse_cursor = {}

---A help for the makers; it does nothing in the retail game.
function smtvv.show_mouse_cursor.CallCloseDebugMenu_ShowMouseCursor() end

---A help for the makers; it does nothing in the retail game.
function smtvv.show_mouse_cursor.CallOpenDebugMenu_ShowMouseCursor() end

---Writes the pile into the makers' log.
function smtvv.show_mouse_cursor.LogShowMouseCursorStack() end

---Tells the wish on top of the pile.
---@return table
function smtvv.show_mouse_cursor.PeekShowMouseCursor() end

---Takes a wish off the pile.
---@param SceneName string the name it was put there with
---@return table
function smtvv.show_mouse_cursor.PopShowMouseCursor(SceneName) end

---Puts a wish on the pile.
---@param SceneName string a name of your own, such as "MyMod"
---@param bShow boolean true shows the pointer
function smtvv.show_mouse_cursor.PushShowMouseCursor(SceneName, bShow) end

---Counts the pointer's movement from where it is now.
function smtvv.show_mouse_cursor.ResetMouseCursorBasePosition() end

---Shows the pointer whatever the player uses, as when they type the name.
---@param SceneName string the name the wish was put there with
---@param bForceShow boolean true for always
function smtvv.show_mouse_cursor.SetForceShowMouseCursor(SceneName, bForceShow) end

---Changes the wish on top of the pile.
---@param SceneName string the name it was put there with
---@param bShow boolean true shows the pointer
function smtvv.show_mouse_cursor.SetTopShowMouseCursor(SceneName, bShow) end

---Shows or hides the pointer again by the pile.
function smtvv.show_mouse_cursor.UpdateShowMouseCursor() end
