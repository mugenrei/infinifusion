---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Keys and buttons
---@class smtvv.key_config
---@field AddActionMappingKey GameFunction
---@field AddAxisMappingKey GameFunction
---@field ClearActionMappingKey GameFunction
---@field ClearAxisMappingKey GameFunction
---@field ConvertKeys_ForController GameFunction
---@field GetActionMapping_FromKey GameFunction
---@field GetActionMappingKey_ForHelp GameFunction
---@field GetActionMappingKeys GameFunction
---@field GetAxisMapping_FromKey GameFunction
---@field GetAxisMappingKeys GameFunction
---@field GetAxisMappingKeys_ForHelp GameFunction
---@field GetDefaultActionMappingRows GameFunction
---@field GetDefaultMainKey_FromActionMapping GameFunction
---@field GetDefaultMainKey_FromAxisMapping GameFunction
---@field GetDefaultSubKey_FromActionMapping GameFunction
---@field GetDefaultSubKey_FromAxisMapping GameFunction
---@field GetMainKey_FromActionMapping GameFunction
---@field GetMainKey_FromAxisMapping GameFunction
---@field GetSafetyKey_FromActionMapping GameFunction
---@field GetSafetyKey_FromAxisMapping GameFunction
---@field GetStickSensitivityScale GameFunction
---@field GetSubKey_FromActionMapping GameFunction
---@field GetSubKey_FromAxisMapping GameFunction
---@field LoadActionAxisMapping GameFunction
---@field RemoveActionMappingKey GameFunction
---@field RemoveAxisMappingKey GameFunction
---@field ResetActionMappingToDefault GameFunction
---@field ResetAxisMappingToDefault GameFunction
---@field RewriteActionMapping_ActionAndCancel GameFunction
---@field RewriteActionMapping_FieldL3 GameFunction
---@field RewriteActionMapping_FieldR3 GameFunction
---@field RewriteActionMapping_MovieSkip GameFunction
---@field SaveActionAxisMapping GameFunction
---@field SetMainKey_FromActionMapping GameFunction
---@field SetMainKey_FromAxisMapping GameFunction
---@field SetStickSensitivity GameFunction
---@field SetSubKey_FromActionMapping GameFunction
---@field SetSubKey_FromAxisMapping GameFunction
smtvv.key_config = {}

---Gives an action one more key.
---@param ActionMapping E_ACTION_MAPPING_TYPE the action
---@param Key table the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom"
function smtvv.key_config.AddActionMappingKey(ActionMapping, Key) end

---Gives an axis one more key.
---@param AxisMapping E_AXIS_MAPPING_TYPE the axis
---@param Key table the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom"
---@param Scale number how strongly it counts; negative for the other direction
function smtvv.key_config.AddAxisMappingKey(AxisMapping, Key, Scale) end

---Takes all keys from an action, of the kinds asked for.
---@param ActionMapping E_ACTION_MAPPING_TYPE the action
---@param Gamepad boolean true for those of the controller
---@param Keyboard boolean true for those of the keyboard
---@param MouseButton boolean true for those of the mouse
---@param OtherKey boolean true for any other
function smtvv.key_config.ClearActionMappingKey(ActionMapping, Gamepad, Keyboard, MouseButton, OtherKey) end

---Takes all keys from an axis, of the kinds asked for.
---@param AxisMapping E_AXIS_MAPPING_TYPE the axis
---@param Gamepad boolean true for those of the controller
---@param Keyboard boolean true for those of the keyboard
---@param MouseButton boolean true for those of the mouse
---@param OtherKey boolean true for any other
function smtvv.key_config.ClearAxisMappingKey(AxisMapping, Gamepad, Keyboard, MouseButton, OtherKey) end

---Keeps only the keys of a list that are of the kinds asked for.
---@param InKeys table[] the keys
---@param Gamepad boolean true for those of the controller
---@param Keyboard boolean true for those of the keyboard
---@param Mouse boolean true for those of the mouse
---@param OtherKey boolean true for any other
---@return table[] outKeys
function smtvv.key_config.ConvertKeys_ForController(InKeys, Gamepad, Keyboard, Mouse, OtherKey) end

---Lists the actions a key does.
---@param Key table the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom"
---@return E_ACTION_MAPPING_TYPE[] ActionMappings
function smtvv.key_config.GetActionMapping_FromKey(Key) end

---Tells the key of an action the button help shows.
---@param ActionMapping E_ACTION_MAPPING_TYPE the action
---@return boolean
---@return table Key
function smtvv.key_config.GetActionMappingKey_ForHelp(ActionMapping) end

---Lists the keys of an action, of the kinds asked for.
---@param ActionMapping E_ACTION_MAPPING_TYPE the action
---@param Gamepad boolean true for those of the controller
---@param Keyboard boolean true for those of the keyboard
---@param MouseButton boolean true for those of the mouse
---@param OtherKey boolean true for any other
---@return table[] Keys
function smtvv.key_config.GetActionMappingKeys(ActionMapping, Gamepad, Keyboard, MouseButton, OtherKey) end

---Lists the axes a key moves.
---@param Key table the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom"
---@return E_AXIS_MAPPING_TYPE[] AxisMappings
function smtvv.key_config.GetAxisMapping_FromKey(Key) end

---Lists the keys of an axis, of the kinds asked for, and how strongly each counts.
---@param AxisMapping E_AXIS_MAPPING_TYPE the axis
---@param Gamepad boolean true for those of the controller
---@param Keyboard boolean true for those of the keyboard
---@param MouseButton boolean true for those of the mouse
---@param OtherKey boolean true for any other
---@return table[] Keys
---@return number[] Scales
function smtvv.key_config.GetAxisMappingKeys(AxisMapping, Gamepad, Keyboard, MouseButton, OtherKey) end

---Lists the keys of an axis the button help shows.
---@param AxisMapping E_AXIS_MAPPING_TYPE the axis
---@return boolean
---@return table[] Keys
function smtvv.key_config.GetAxisMappingKeys_ForHelp(AxisMapping) end

---Lists all actions with the keys they have at first.
---@return table[]
function smtvv.key_config.GetDefaultActionMappingRows() end

---Tells the main key an action has at first.
---@param ActionMapping E_ACTION_MAPPING_TYPE the action
---@param Gamepad boolean true for the controller, false for keyboard and mouse
---@return boolean
---@return table Key
function smtvv.key_config.GetDefaultMainKey_FromActionMapping(ActionMapping, Gamepad) end

---Tells the main key an axis has at first in one direction.
---@param AxisMapping E_AXIS_MAPPING_TYPE the axis
---@param Plus boolean true for forward or right, false for back or left
---@param Gamepad boolean true for the controller, false for keyboard and mouse
---@return boolean
---@return table Key
function smtvv.key_config.GetDefaultMainKey_FromAxisMapping(AxisMapping, Plus, Gamepad) end

---Tells the second key an action has at first.
---@param ActionMapping E_ACTION_MAPPING_TYPE the action
---@param Gamepad boolean true for the controller, false for keyboard and mouse
---@return boolean
---@return table Key
function smtvv.key_config.GetDefaultSubKey_FromActionMapping(ActionMapping, Gamepad) end

---Tells the second key an axis has at first in one direction.
---@param AxisMapping E_AXIS_MAPPING_TYPE the axis
---@param Plus boolean true for forward or right, false for back or left
---@param Gamepad boolean true for the controller, false for keyboard and mouse
---@return boolean
---@return table Key
function smtvv.key_config.GetDefaultSubKey_FromAxisMapping(AxisMapping, Plus, Gamepad) end

---Tells the main key of an action.
---@param ActionMapping E_ACTION_MAPPING_TYPE the action
---@param Gamepad boolean true for the controller, false for keyboard and mouse
---@return boolean
---@return table Key
function smtvv.key_config.GetMainKey_FromActionMapping(ActionMapping, Gamepad) end

---Tells the main key of an axis in one direction.
---@param AxisMapping E_AXIS_MAPPING_TYPE the axis
---@param Plus boolean true for forward or right, false for back or left
---@param Gamepad boolean true for the controller, false for keyboard and mouse
---@return boolean
---@return table Key
function smtvv.key_config.GetMainKey_FromAxisMapping(AxisMapping, Plus, Gamepad) end

---Tells the key of an action that always works.
---@param ActionMapping E_ACTION_MAPPING_TYPE the action
---@return boolean
---@return table Key
function smtvv.key_config.GetSafetyKey_FromActionMapping(ActionMapping) end

---Tells the key of an axis in one direction that always works.
---@param AxisMapping E_AXIS_MAPPING_TYPE the axis
---@param Plus boolean true for forward or right, false for back or left
---@return boolean
---@return table Key
function smtvv.key_config.GetSafetyKey_FromAxisMapping(AxisMapping, Plus) end

---Tells how much stronger than usual the sticks work.
---@return number
function smtvv.key_config.GetStickSensitivityScale() end

---Tells the second key of an action.
---@param ActionMapping E_ACTION_MAPPING_TYPE the action
---@param Gamepad boolean true for the controller, false for keyboard and mouse
---@return boolean
---@return table Key
function smtvv.key_config.GetSubKey_FromActionMapping(ActionMapping, Gamepad) end

---Tells the second key of an axis in one direction.
---@param AxisMapping E_AXIS_MAPPING_TYPE the axis
---@param Plus boolean true for forward or right, false for back or left
---@param Gamepad boolean true for the controller, false for keyboard and mouse
---@return boolean
---@return table Key
function smtvv.key_config.GetSubKey_FromAxisMapping(AxisMapping, Plus, Gamepad) end

---Takes all keys from the options.
---@param systemSaveLoad boolean true for the ones in the file of the options
function smtvv.key_config.LoadActionAxisMapping(systemSaveLoad) end

---Takes a key from an action.
---@param ActionMapping E_ACTION_MAPPING_TYPE the action
---@param Key table the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom"
function smtvv.key_config.RemoveActionMappingKey(ActionMapping, Key) end

---Takes a key from an axis.
---@param AxisMapping E_AXIS_MAPPING_TYPE the axis
---@param Key table the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom"
function smtvv.key_config.RemoveAxisMappingKey(AxisMapping, Key) end

---Gives all actions the keys they had at first, of the kinds asked for.
---@param Gamepad boolean true for those of the controller
---@param Keyboard boolean true for those of the keyboard
---@param MouseButton boolean true for those of the mouse
---@param OtherKey boolean true for any other
function smtvv.key_config.ResetActionMappingToDefault(Gamepad, Keyboard, MouseButton, OtherKey) end

---Gives all axes the keys they had at first, of the kinds asked for.
---@param Gamepad boolean true for those of the controller
---@param Keyboard boolean true for those of the keyboard
---@param MouseButton boolean true for those of the mouse
---@param OtherKey boolean true for any other
function smtvv.key_config.ResetAxisMappingToDefault(Gamepad, Keyboard, MouseButton, OtherKey) end

---Swaps the buttons for "confirm" and "cancel", as the option "Confirm Action Settings" does.
---@param reverse boolean true swaps them, false puts them back
function smtvv.key_config.RewriteActionMapping_ActionAndCancel(reverse) end

---Chooses what pushing the left stick does on the map, as the option for it does.
---@param StickButtonAction E_StickButtonAction nothing, keep running or put the camera behind the player
function smtvv.key_config.RewriteActionMapping_FieldL3(StickButtonAction) end

---Chooses what pushing the right stick does on the map, as the option for it does.
---@param StickButtonAction E_StickButtonAction nothing, keep running or put the camera behind the player
function smtvv.key_config.RewriteActionMapping_FieldR3(StickButtonAction) end

---Chooses which button skips movies, as the option "Skip Event Settings" does.
---@param reverse boolean true for the other button
function smtvv.key_config.RewriteActionMapping_MovieSkip(reverse) end

---Writes all keys into the options.
---@param SystemSave boolean true also saves the file of the options
function smtvv.key_config.SaveActionAxisMapping(SystemSave) end

---Makes a key the main one of an action.
---@param ActionMapping E_ACTION_MAPPING_TYPE the action
---@param Key table the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom"
---@return boolean
function smtvv.key_config.SetMainKey_FromActionMapping(ActionMapping, Key) end

---Makes a key the main one of an axis in one direction.
---@param AxisMapping E_AXIS_MAPPING_TYPE the axis
---@param Plus boolean true for forward or right, false for back or left
---@param Key table the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom"
---@return boolean
function smtvv.key_config.SetMainKey_FromAxisMapping(AxisMapping, Plus, Key) end

---Sets how strongly the sticks work.
---@param Volume integer 0 to 10, 5 is usual
function smtvv.key_config.SetStickSensitivity(Volume) end

---Makes a key the second one of an action.
---@param ActionMapping E_ACTION_MAPPING_TYPE the action
---@param Key table the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom"
---@return boolean
function smtvv.key_config.SetSubKey_FromActionMapping(ActionMapping, Key) end

---Makes a key the second one of an axis in one direction.
---@param AxisMapping E_AXIS_MAPPING_TYPE the axis
---@param Plus boolean true for forward or right, false for back or left
---@param Key table the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom"
---@return boolean
function smtvv.key_config.SetSubKey_FromAxisMapping(AxisMapping, Plus, Key) end
