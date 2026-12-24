---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `KismetInputLibrary`
---@class unreal.input
---@field CalibrateTilt GameFunction
---@field EqualEqual_InputChordInputChord GameFunction
---@field EqualEqual_KeyKey GameFunction
---@field GetAnalogValue GameFunction
---@field GetKey GameFunction
---@field GetUserIndex GameFunction
---@field InputChord_GetDisplayName GameFunction
---@field InputEvent_IsAltDown GameFunction
---@field InputEvent_IsCommandDown GameFunction
---@field InputEvent_IsControlDown GameFunction
---@field InputEvent_IsLeftAltDown GameFunction
---@field InputEvent_IsLeftCommandDown GameFunction
---@field InputEvent_IsLeftControlDown GameFunction
---@field InputEvent_IsLeftShiftDown GameFunction
---@field InputEvent_IsRepeat GameFunction
---@field InputEvent_IsRightAltDown GameFunction
---@field InputEvent_IsRightCommandDown GameFunction
---@field InputEvent_IsRightControlDown GameFunction
---@field InputEvent_IsRightShiftDown GameFunction
---@field InputEvent_IsShiftDown GameFunction
---@field Key_GetDisplayName GameFunction
---@field Key_GetNavigationAction GameFunction
---@field Key_GetNavigationActionFromKey GameFunction
---@field Key_GetNavigationDirectionFromAnalog GameFunction
---@field Key_GetNavigationDirectionFromKey GameFunction
---@field Key_IsAnalog GameFunction
---@field Key_IsAxis1D GameFunction
---@field Key_IsAxis2D GameFunction
---@field Key_IsAxis3D GameFunction
---@field Key_IsButtonAxis GameFunction
---@field Key_IsDigital GameFunction
---@field Key_IsGamepadKey GameFunction
---@field Key_IsKeyboardKey GameFunction
---@field Key_IsModifierKey GameFunction
---@field Key_IsMouseButton GameFunction
---@field Key_IsValid GameFunction
---@field Key_IsVectorAxis GameFunction
---@field PointerEvent_GetCursorDelta GameFunction
---@field PointerEvent_GetEffectingButton GameFunction
---@field PointerEvent_GetGestureDelta GameFunction
---@field PointerEvent_GetGestureType GameFunction
---@field PointerEvent_GetLastScreenSpacePosition GameFunction
---@field PointerEvent_GetPointerIndex GameFunction
---@field PointerEvent_GetScreenSpacePosition GameFunction
---@field PointerEvent_GetTouchpadIndex GameFunction
---@field PointerEvent_GetUserIndex GameFunction
---@field PointerEvent_GetWheelDelta GameFunction
---@field PointerEvent_IsMouseButtonDown GameFunction
---@field PointerEvent_IsTouchEvent GameFunction
unreal.input = {}

function unreal.input.CalibrateTilt() end

---@param A table
---@param B table
---@return boolean
function unreal.input.EqualEqual_InputChordInputChord(A, B) end

---Whether two are the same: `a == b`.
---@param A table
---@param B table
---@return boolean
function unreal.input.EqualEqual_KeyKey(A, B) end

---@param Input table
---@return number
function unreal.input.GetAnalogValue(Input) end

---The key of the event.
---@param Input table
---@return table
function unreal.input.GetKey(Input) end

---@param Input table
---@return integer
function unreal.input.GetUserIndex(Input) end

---@param Key table
---@return string
function unreal.input.InputChord_GetDisplayName(Key) end

---@param Input table
---@return boolean
function unreal.input.InputEvent_IsAltDown(Input) end

---@param Input table
---@return boolean
function unreal.input.InputEvent_IsCommandDown(Input) end

---@param Input table
---@return boolean
function unreal.input.InputEvent_IsControlDown(Input) end

---@param Input table
---@return boolean
function unreal.input.InputEvent_IsLeftAltDown(Input) end

---@param Input table
---@return boolean
function unreal.input.InputEvent_IsLeftCommandDown(Input) end

---@param Input table
---@return boolean
function unreal.input.InputEvent_IsLeftControlDown(Input) end

---@param Input table
---@return boolean
function unreal.input.InputEvent_IsLeftShiftDown(Input) end

---@param Input table
---@return boolean
function unreal.input.InputEvent_IsRepeat(Input) end

---@param Input table
---@return boolean
function unreal.input.InputEvent_IsRightAltDown(Input) end

---@param Input table
---@return boolean
function unreal.input.InputEvent_IsRightCommandDown(Input) end

---@param Input table
---@return boolean
function unreal.input.InputEvent_IsRightControlDown(Input) end

---@param Input table
---@return boolean
function unreal.input.InputEvent_IsRightShiftDown(Input) end

---@param Input table
---@return boolean
function unreal.input.InputEvent_IsShiftDown(Input) end

---Its name for the player: `Space Bar`.
---@param Key table
---@return string
function unreal.input.Key_GetDisplayName(Key) end

---@param InKey table
---@return EUINavigationAction
function unreal.input.Key_GetNavigationAction(InKey) end

---@param InKeyEvent table
---@return EUINavigationAction
function unreal.input.Key_GetNavigationActionFromKey(InKeyEvent) end

---@param InAnalogEvent table
---@return EUINavigation
function unreal.input.Key_GetNavigationDirectionFromAnalog(InAnalogEvent) end

---@param InKeyEvent table
---@return EUINavigation
function unreal.input.Key_GetNavigationDirectionFromKey(InKeyEvent) end

---Whether it is a stick or trigger, which can be pushed a little.
---@param Key table
---@return boolean
function unreal.input.Key_IsAnalog(Key) end

---@param Key table
---@return boolean
function unreal.input.Key_IsAxis1D(Key) end

---@param Key table
---@return boolean
function unreal.input.Key_IsAxis2D(Key) end

---@param Key table
---@return boolean
function unreal.input.Key_IsAxis3D(Key) end

---@param Key table
---@return boolean
function unreal.input.Key_IsButtonAxis(Key) end

---@param Key table
---@return boolean
function unreal.input.Key_IsDigital(Key) end

---Where it is.
---@param Key table
---@return boolean
function unreal.input.Key_IsGamepadKey(Key) end

---Where it is.
---@param Key table
---@return boolean
function unreal.input.Key_IsKeyboardKey(Key) end

---@param Key table
---@return boolean
function unreal.input.Key_IsModifierKey(Key) end

---Where it is.
---@param Key table
---@return boolean
function unreal.input.Key_IsMouseButton(Key) end

---@param Key table
---@return boolean
function unreal.input.Key_IsValid(Key) end

---@param Key table
---@return boolean
function unreal.input.Key_IsVectorAxis(Key) end

---@param Input table
---@return table
function unreal.input.PointerEvent_GetCursorDelta(Input) end

---@param Input table
---@return table
function unreal.input.PointerEvent_GetEffectingButton(Input) end

---@param Input table
---@return table
function unreal.input.PointerEvent_GetGestureDelta(Input) end

---@param Input table
---@return ESlateGesture
function unreal.input.PointerEvent_GetGestureType(Input) end

---@param Input table
---@return table
function unreal.input.PointerEvent_GetLastScreenSpacePosition(Input) end

---@param Input table
---@return integer
function unreal.input.PointerEvent_GetPointerIndex(Input) end

---@param Input table
---@return table
function unreal.input.PointerEvent_GetScreenSpacePosition(Input) end

---@param Input table
---@return integer
function unreal.input.PointerEvent_GetTouchpadIndex(Input) end

---@param Input table
---@return integer
function unreal.input.PointerEvent_GetUserIndex(Input) end

---How far the wheel turned; above 0 away from you.
---@param Input table
---@return number
function unreal.input.PointerEvent_GetWheelDelta(Input) end

---Whether a mouse button was held.
---@param Input table
---@param MouseButton table
---@return boolean
function unreal.input.PointerEvent_IsMouseButtonDown(Input, MouseButton) end

---@param Input table
---@return boolean
function unreal.input.PointerEvent_IsTouchEvent(Input) end
