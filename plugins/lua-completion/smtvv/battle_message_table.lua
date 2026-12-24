---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The battle's messages
---@class smtvv.battle_message_table
---@field BattleMessageTableClearInst GameFunction
---@field BattleMessageTableCreateInst GameFunction
---@field BattleMessageTableGetInst GameFunction
smtvv.battle_message_table = {}

---Lets the battle's messages go.
function smtvv.battle_message_table.BattleMessageTableClearInst() end

---Loads the battle's messages.
---@param pMessage string the message file
---@return string
function smtvv.battle_message_table.BattleMessageTableCreateInst(pMessage) end

---Gives the battle's messages, or `nil` outside of one.
---@return string
function smtvv.battle_message_table.BattleMessageTableGetInst() end
