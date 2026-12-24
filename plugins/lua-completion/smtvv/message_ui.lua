---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Reading message files
---@class smtvv.message_ui
---@field GetMessageDataFromId GameFunction
---@field GetMessageDataFromLabel GameFunction
smtvv.message_ui = {}

---Gives a message out of a message file by its number.
---@param pScriptMessage string the file, such as `SystemMess`
---@param MessageID integer the number
---@return table
function smtvv.message_ui.GetMessageDataFromId(pScriptMessage, MessageID) end

---Gives a message out of a message file by its label.
---@param pScriptMessage string the file, such as `SystemMess`
---@param Label string the label
---@return table
function smtvv.message_ui.GetMessageDataFromLabel(pScriptMessage, Label) end
