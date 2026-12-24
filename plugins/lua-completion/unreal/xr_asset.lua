---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `XRAssetFunctionLibrary`
---@class unreal.xr_asset
---@field AddDeviceVisualizationComponentBlocking GameFunction
---@field AddNamedDeviceVisualizationComponentBlocking GameFunction
unreal.xr_asset = {}

---@param target string
---@param XRDeviceId table
---@param bManualAttachment boolean
---@param RelativeTransform table
---@return string
function unreal.xr_asset.AddDeviceVisualizationComponentBlocking(target, XRDeviceId, bManualAttachment, RelativeTransform) end

---@param target string
---@param SystemName string
---@param DeviceName string
---@param bManualAttachment boolean
---@param RelativeTransform table
---@return string
---@return table XRDeviceId
function unreal.xr_asset.AddNamedDeviceVisualizationComponentBlocking(target, SystemName, DeviceName, bManualAttachment, RelativeTransform) end
