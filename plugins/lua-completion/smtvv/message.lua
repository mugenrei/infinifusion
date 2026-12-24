---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The message window itself
---@class smtvv.message
---@field CreateMessageWidget GameFunction
---@field DeleteMessageWidget GameFunction
---@field GetMessageWidget GameFunction
smtvv.message = {}

---Gives the message window too: the game has just one.
---@return string MessWidget
function smtvv.message.CreateMessageWidget() end

---Does nothing in the retail game.
---@param MessageWidget string
---@param IsAllDelete boolean
function smtvv.message.DeleteMessageWidget(MessageWidget, IsAllDelete) end

---Gives the message window, a `WB_Message`.
---@return string Widget
function smtvv.message.GetMessageWidget() end
