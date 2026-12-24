---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `MotionTrackedDeviceFunctionLibrary`
---@class unreal.motion_tracked_device
---@field DisableMotionTrackingForComponent GameFunction
---@field DisableMotionTrackingOfAllControllers GameFunction
---@field DisableMotionTrackingOfControllersForPlayer GameFunction
---@field DisableMotionTrackingOfDevice GameFunction
---@field DisableMotionTrackingOfSource GameFunction
---@field EnableMotionTrackingForComponent GameFunction
---@field EnableMotionTrackingOfDevice GameFunction
---@field EnableMotionTrackingOfSource GameFunction
---@field EnumerateMotionSources GameFunction
---@field GetActiveTrackingSystemName GameFunction
---@field GetMaximumMotionTrackedControllerCount GameFunction
---@field GetMotionTrackingEnabledControllerCount GameFunction
---@field IsMotionSourceTracking GameFunction
---@field IsMotionTrackedDeviceCountManagementNecessary GameFunction
---@field IsMotionTrackingEnabledForComponent GameFunction
---@field IsMotionTrackingEnabledForDevice GameFunction
---@field IsMotionTrackingEnabledForSource GameFunction
---@field SetIsControllerMotionTrackingEnabledByDefault GameFunction
unreal.motion_tracked_device = {}

---@param MotionControllerComponent string
function unreal.motion_tracked_device.DisableMotionTrackingForComponent(MotionControllerComponent) end

function unreal.motion_tracked_device.DisableMotionTrackingOfAllControllers() end

---@param PlayerIndex integer
function unreal.motion_tracked_device.DisableMotionTrackingOfControllersForPlayer(PlayerIndex) end

---@param PlayerIndex integer
---@param Hand EControllerHand
function unreal.motion_tracked_device.DisableMotionTrackingOfDevice(PlayerIndex, Hand) end

---@param PlayerIndex integer
---@param SourceName string
function unreal.motion_tracked_device.DisableMotionTrackingOfSource(PlayerIndex, SourceName) end

---@param MotionControllerComponent string
---@return boolean
function unreal.motion_tracked_device.EnableMotionTrackingForComponent(MotionControllerComponent) end

---@param PlayerIndex integer
---@param Hand EControllerHand
---@return boolean
function unreal.motion_tracked_device.EnableMotionTrackingOfDevice(PlayerIndex, Hand) end

---@param PlayerIndex integer
---@param SourceName string
---@return boolean
function unreal.motion_tracked_device.EnableMotionTrackingOfSource(PlayerIndex, SourceName) end

---@return string[]
function unreal.motion_tracked_device.EnumerateMotionSources() end

---@return string
function unreal.motion_tracked_device.GetActiveTrackingSystemName() end

---@return integer
function unreal.motion_tracked_device.GetMaximumMotionTrackedControllerCount() end

---@return integer
function unreal.motion_tracked_device.GetMotionTrackingEnabledControllerCount() end

---@param PlayerIndex integer
---@param SourceName string
---@return boolean
function unreal.motion_tracked_device.IsMotionSourceTracking(PlayerIndex, SourceName) end

---@return boolean
function unreal.motion_tracked_device.IsMotionTrackedDeviceCountManagementNecessary() end

---@param MotionControllerComponent string
---@return boolean
function unreal.motion_tracked_device.IsMotionTrackingEnabledForComponent(MotionControllerComponent) end

---@param PlayerIndex integer
---@param Hand EControllerHand
---@return boolean
function unreal.motion_tracked_device.IsMotionTrackingEnabledForDevice(PlayerIndex, Hand) end

---@param PlayerIndex integer
---@param SourceName string
---@return boolean
function unreal.motion_tracked_device.IsMotionTrackingEnabledForSource(PlayerIndex, SourceName) end

---@param Enable boolean
function unreal.motion_tracked_device.SetIsControllerMotionTrackingEnabledByDefault(Enable) end
