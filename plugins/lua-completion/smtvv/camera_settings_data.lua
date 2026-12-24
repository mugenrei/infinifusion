---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The camera's settings for each map
---@class smtvv.camera_settings_data
---@field GetCameraPresetData GameFunction
smtvv.camera_settings_data = {}

---Gives a map's camera settings: how far away and how high it is for each of the player's choices, how fast it follows.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@return table CameraMapData
function smtvv.camera_settings_data.GetCameraPresetData(mapId) end
