---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---What the player presses
---@class smtvv.pad
---@field CallManualActionMapping GameFunction
---@field CallManualAxisMapping GameFunction
---@field CheckGamePadEnable GameFunction
---@field CheckGamePadUI GameFunction
---@field CheckMouseKeyboardEnable GameFunction
---@field ConvertAxisMovingScale GameFunction
---@field GetAxisPad GameFunction
---@field GetInputActionMappings GameFunction
---@field GetMousePos GameFunction
---@field GetMouseWheelAxis GameFunction
---@field IsActionPadCheck GameFunction
---@field IsHold_MouseAnyButton GameFunction
---@field IsHold_MouseLeftButton GameFunction
---@field IsMovedMouseCursor GameFunction
---@field RepeatActionCheck_ForCrossKey GameFunction
smtvv.pad = {}

---Lets the game believe the player pressed something.
---@param ActionMapping E_ACTION_MAPPING_TYPE the action
function smtvv.pad.CallManualActionMapping(ActionMapping) end

---Lets the game believe the player pushed a stick.
---@param AxisMapping E_AXIS_MAPPING_TYPE the axis
---@param Scale number how far, -1 to 1
function smtvv.pad.CallManualAxisMapping(AxisMapping, Scale) end

---Tells whether a controller works now.
---@return boolean Enable
function smtvv.pad.CheckGamePadEnable() end

---Tells whether the player used a controller last, and so sees its signs.
---@return boolean Gamepad
function smtvv.pad.CheckGamePadUI() end

---Tells whether mouse and keyboard work now.
---@return boolean Enable
function smtvv.pad.CheckMouseKeyboardEnable() end

---Turns how far a stick is pushed into how fast the player walks.
---@param InAxisValue number how far it is pushed
---@return number OutAxisValue
function smtvv.pad.ConvertAxisMovingScale(InAxisValue) end

---Tells how far the player pushes a stick or holds its keys, -1 to 1.
---@param AxisMapping E_AXIS_MAPPING_TYPE the axis
---@return number Value
function smtvv.pad.GetAxisPad(AxisMapping) end

---Lists everything the player presses now.
---@param InputType E_INPUT_TYPE held, pressed this moment, let go, or repeated
---@return E_ACTION_MAPPING_TYPE[] ActionMappings
function smtvv.pad.GetInputActionMappings(InputType) end

---Tells where the pointer is on the screen.
---@return boolean Success
---@return number X
---@return number Y
function smtvv.pad.GetMousePos() end

---Tells how far the mouse wheel was turned: 0 for not.
---@return number Axis
function smtvv.pad.GetMouseWheelAxis() end

---Tells whether the player presses something now.
---@param ActionMapping E_ACTION_MAPPING_TYPE the action
---@param InputType E_INPUT_TYPE `"E_INPUT_TYPE_TRIGGER"` for the first moment, `"E_INPUT_TYPE_HOLD"` for as long as it is held
---@return boolean Success
function smtvv.pad.IsActionPadCheck(ActionMapping, InputType) end

---Tells whether any mouse button is held.
---@return boolean Hold
function smtvv.pad.IsHold_MouseAnyButton() end

---Tells whether the left mouse button is held.
---@return boolean Hold
function smtvv.pad.IsHold_MouseLeftButton() end

---Tells whether the pointer moved.
---@return boolean Moved
function smtvv.pad.IsMovedMouseCursor() end

---Tells whether something counts as pressed again, as a held arrow in a list does.
---@param ActionMapping E_ACTION_MAPPING_TYPE the action
---@return boolean Success
function smtvv.pad.RepeatActionCheck_ForCrossKey(ActionMapping) end
