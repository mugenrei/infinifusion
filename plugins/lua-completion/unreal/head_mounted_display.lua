---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `HeadMountedDisplayFunctionLibrary`
---@class unreal.head_mounted_display
---@field BreakKey GameFunction
---@field CalibrateExternalTrackingToHMD GameFunction
---@field ClearXRTimedInputActionDelegate GameFunction
---@field ConfigureGestures GameFunction
---@field ConnectRemoteXRDevice GameFunction
---@field DisconnectRemoteXRDevice GameFunction
---@field EnableHMD GameFunction
---@field EnableLowPersistenceMode GameFunction
---@field EnumerateTrackedDevices GameFunction
---@field GetControllerTransformForTime GameFunction
---@field GetDevicePose GameFunction
---@field GetDeviceWorldPose GameFunction
---@field GetHMDData GameFunction
---@field GetHMDDeviceName GameFunction
---@field GetHMDWornState GameFunction
---@field GetMotionControllerData GameFunction
---@field GetNumOfTrackingSensors GameFunction
---@field GetOrientationAndPosition GameFunction
---@field GetPixelDensity GameFunction
---@field GetPlayAreaBounds GameFunction
---@field GetPositionalTrackingCameraParameters GameFunction
---@field GetScreenPercentage GameFunction
---@field GetTrackingOrigin GameFunction
---@field GetTrackingSensorParameters GameFunction
---@field GetTrackingToWorldTransform GameFunction
---@field GetVersionString GameFunction
---@field GetVRFocusState GameFunction
---@field GetWorldToMetersScale GameFunction
---@field GetXRSystemFlags GameFunction
---@field HasValidTrackingPosition GameFunction
---@field IsDeviceTracking GameFunction
---@field IsHeadMountedDisplayConnected GameFunction
---@field IsHeadMountedDisplayEnabled GameFunction
---@field IsInLowPersistenceMode GameFunction
---@field IsSpectatorScreenModeControllable GameFunction
---@field ResetOrientationAndPosition GameFunction
---@field SetClippingPlanes GameFunction
---@field SetSpectatorScreenMode GameFunction
---@field SetSpectatorScreenModeTexturePlusEyeLayout GameFunction
---@field SetSpectatorScreenTexture GameFunction
---@field SetTrackingOrigin GameFunction
---@field SetWorldToMetersScale GameFunction
---@field SetXRDisconnectDelegate GameFunction
---@field SetXRTimedInputActionDelegate GameFunction
---@field UpdateExternalTrackingHMDPosition GameFunction
unreal.head_mounted_display = {}

---@param InKey table
---@return string InteractionProfile
---@return EControllerHand Hand
---@return string MotionSource
---@return string Indentifier
---@return string Component
function unreal.head_mounted_display.BreakKey(InKey) end

---@param ExternalTrackingTransform table
function unreal.head_mounted_display.CalibrateExternalTrackingToHMD(ExternalTrackingTransform) end

---@param ActionPath string
function unreal.head_mounted_display.ClearXRTimedInputActionDelegate(ActionPath) end

---@param GestureConfig table
---@return boolean
function unreal.head_mounted_display.ConfigureGestures(GestureConfig) end

---@param IpAddress string
---@param BitRate integer
---@return EXRDeviceConnectionResult
function unreal.head_mounted_display.ConnectRemoteXRDevice(IpAddress, BitRate) end

function unreal.head_mounted_display.DisconnectRemoteXRDevice() end

---@param bEnable boolean
---@return boolean
function unreal.head_mounted_display.EnableHMD(bEnable) end

---@param bEnable boolean
function unreal.head_mounted_display.EnableLowPersistenceMode(bEnable) end

---@param SystemID string
---@param DeviceType EXRTrackedDeviceType
---@return table[]
function unreal.head_mounted_display.EnumerateTrackedDevices(SystemID, DeviceType) end

---@param ControllerIndex integer
---@param MotionSource string
---@param Time table
---@return boolean
---@return boolean bTimeWasUsed
---@return table Orientation
---@return table Position
---@return boolean bProvidedLinearVelocity
---@return table LinearVelocity
---@return boolean bProvidedAngularVelocity
---@return table AngularVelocityRadPerSec
function unreal.head_mounted_display.GetControllerTransformForTime(ControllerIndex, MotionSource, Time) end

---@param XRDeviceId table
---@return boolean bIsTracked
---@return table Orientation
---@return boolean bHasPositionalTracking
---@return table Position
function unreal.head_mounted_display.GetDevicePose(XRDeviceId) end

---@param XRDeviceId table
---@return boolean bIsTracked
---@return table Orientation
---@return boolean bHasPositionalTracking
---@return table Position
function unreal.head_mounted_display.GetDeviceWorldPose(XRDeviceId) end

---@return table HMDData
function unreal.head_mounted_display.GetHMDData() end

---@return string
function unreal.head_mounted_display.GetHMDDeviceName() end

---@return EHMDWornState
function unreal.head_mounted_display.GetHMDWornState() end

---@param Hand EControllerHand
---@return table MotionControllerData
function unreal.head_mounted_display.GetMotionControllerData(Hand) end

---@return integer
function unreal.head_mounted_display.GetNumOfTrackingSensors() end

---@return table DeviceRotation
---@return table DevicePosition
function unreal.head_mounted_display.GetOrientationAndPosition() end

---How finely the picture for glasses is painted. Only a menu of the makers asks.
---@return number
function unreal.head_mounted_display.GetPixelDensity() end

---@param Origin EHMDTrackingOrigin
---@return table
function unreal.head_mounted_display.GetPlayAreaBounds(Origin) end

---@return table CameraOrigin
---@return table CameraRotation
---@return number HFOV
---@return number VFOV
---@return number CameraDistance
---@return number NearPlane
---@return number FarPlane
function unreal.head_mounted_display.GetPositionalTrackingCameraParameters() end

---@return number
function unreal.head_mounted_display.GetScreenPercentage() end

---@return EHMDTrackingOrigin
function unreal.head_mounted_display.GetTrackingOrigin() end

---@param Index integer
---@return table Origin
---@return table Rotation
---@return number LeftFOV
---@return number RightFOV
---@return number TopFOV
---@return number BottomFOV
---@return number Distance
---@return number NearPlane
---@return number FarPlane
---@return boolean IsActive
function unreal.head_mounted_display.GetTrackingSensorParameters(Index) end

---@return table
function unreal.head_mounted_display.GetTrackingToWorldTransform() end

---@return string
function unreal.head_mounted_display.GetVersionString() end

---@return boolean bUseFocus
---@return boolean bHasFocus
function unreal.head_mounted_display.GetVRFocusState() end

---@return number
function unreal.head_mounted_display.GetWorldToMetersScale() end

---@return integer
function unreal.head_mounted_display.GetXRSystemFlags() end

---@return boolean
function unreal.head_mounted_display.HasValidTrackingPosition() end

---@param XRDeviceId table
---@return boolean
function unreal.head_mounted_display.IsDeviceTracking(XRDeviceId) end

---@return boolean
function unreal.head_mounted_display.IsHeadMountedDisplayConnected() end

---@return boolean
function unreal.head_mounted_display.IsHeadMountedDisplayEnabled() end

---@return boolean
function unreal.head_mounted_display.IsInLowPersistenceMode() end

---@return boolean
function unreal.head_mounted_display.IsSpectatorScreenModeControllable() end

---@param Yaw number
---@param options EOrientPositionSelector
function unreal.head_mounted_display.ResetOrientationAndPosition(Yaw, options) end

---@param Near number
---@param Far number
function unreal.head_mounted_display.SetClippingPlanes(Near, Far) end

---@param Mode ESpectatorScreenMode
function unreal.head_mounted_display.SetSpectatorScreenMode(Mode) end

---@param EyeRectMin table
---@param EyeRectMax table
---@param TextureRectMin table
---@param TextureRectMax table
---@param bDrawEyeFirst boolean
---@param bClearBlack boolean
---@param bUseAlpha boolean
function unreal.head_mounted_display.SetSpectatorScreenModeTexturePlusEyeLayout(EyeRectMin, EyeRectMax, TextureRectMin, TextureRectMax, bDrawEyeFirst, bClearBlack, bUseAlpha) end

---@param InTexture string
function unreal.head_mounted_display.SetSpectatorScreenTexture(InTexture) end

---@param Origin EHMDTrackingOrigin
function unreal.head_mounted_display.SetTrackingOrigin(Origin) end

---@param NewScale number
function unreal.head_mounted_display.SetWorldToMetersScale(NewScale) end

---@param InDisconnectedDelegate function
function unreal.head_mounted_display.SetXRDisconnectDelegate(InDisconnectedDelegate) end

---@param ActionName string
---@param InDelegate function
function unreal.head_mounted_display.SetXRTimedInputActionDelegate(ActionName, InDelegate) end

---@param ExternalTrackingTransform table
function unreal.head_mounted_display.UpdateExternalTrackingHMDPosition(ExternalTrackingTransform) end
