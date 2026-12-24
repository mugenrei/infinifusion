---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `MediaBlueprintFunctionLibrary`
---@class unreal.media
---@field EnumerateAudioCaptureDevices GameFunction
---@field EnumerateVideoCaptureDevices GameFunction
---@field EnumerateWebcamCaptureDevices GameFunction
unreal.media = {}

---@param Filter integer
---@return table[] OutDevices
function unreal.media.EnumerateAudioCaptureDevices(Filter) end

---@param Filter integer
---@return table[] OutDevices
function unreal.media.EnumerateVideoCaptureDevices(Filter) end

---@param Filter integer
---@return table[] OutDevices
function unreal.media.EnumerateWebcamCaptureDevices(Filter) end
