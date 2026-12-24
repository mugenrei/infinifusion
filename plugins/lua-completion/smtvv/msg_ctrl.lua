---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Keys in the message window
---@class smtvv.msg_ctrl
---@field MsgCtrl_GetAutoWaitTIme GameFunction
---@field MsgCtrl_IsPressedDecideKey GameFunction
---@field MsgCtrl_IsSelectBottomCursor GameFunction
---@field MsgCtrl_IsSelectTopCursor GameFunction
---@field MsgCtrl_UpdateMW_AutoState GameFunction
---@field MsgCtrl_UpdateMW_DispOff GameFunction
---@field MsgCtrl_UpdateMW_FastEffect GameFunction
---@field MsgCtrl_UpdateMW_MoveCursor GameFunction
smtvv.msg_ctrl = {}

---Tells how long a message stays when it goes on by itself, by its length.
---@return number
function smtvv.msg_ctrl.MsgCtrl_GetAutoWaitTIme() end

---Tells whether the player wants the next message, and whether they hold the key to go fast.
---@return boolean PressedAdvanceKey
---@return boolean IsFastKey
function smtvv.msg_ctrl.MsgCtrl_IsPressedDecideKey() end

---Tells whether the cursor of a choice is on the last line.
---@return boolean IsBottom
function smtvv.msg_ctrl.MsgCtrl_IsSelectBottomCursor() end

---Tells whether the cursor of a choice is on the first line.
---@return boolean IsTop
function smtvv.msg_ctrl.MsgCtrl_IsSelectTopCursor() end

---Turns going on by itself on or off as the player presses.
---@return boolean IsAutoMW
function smtvv.msg_ctrl.MsgCtrl_UpdateMW_AutoState() end

---Hides or shows the message window as the player presses.
---@return boolean IsVisibleMW
function smtvv.msg_ctrl.MsgCtrl_UpdateMW_DispOff() end

---Shows whether the player holds the key to go fast.
---@return boolean IsDispEffect
function smtvv.msg_ctrl.MsgCtrl_UpdateMW_FastEffect() end

---Moves the cursor of a choice as the player presses.
---@return boolean IsMoveCursor
function smtvv.msg_ctrl.MsgCtrl_UpdateMW_MoveCursor() end
