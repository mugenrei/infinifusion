---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `EyeTrackerFunctionLibrary`
---@class unreal.eye_tracker
---@field GetGazeData GameFunction
---@field GetStereoGazeData GameFunction
---@field IsEyeTrackerConnected GameFunction
---@field IsStereoGazeDataAvailable GameFunction
---@field SetEyeTrackedPlayer GameFunction
unreal.eye_tracker = {}

---@return boolean
---@return table OutGazeData
function unreal.eye_tracker.GetGazeData() end

---@return boolean
---@return table OutGazeData
function unreal.eye_tracker.GetStereoGazeData() end

---@return boolean
function unreal.eye_tracker.IsEyeTrackerConnected() end

---@return boolean
function unreal.eye_tracker.IsStereoGazeDataAvailable() end

---@param PlayerController string
function unreal.eye_tracker.SetEyeTrackedPlayer(PlayerController) end
