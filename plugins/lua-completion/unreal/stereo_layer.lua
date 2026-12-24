---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `StereoLayerFunctionLibrary`
---@class unreal.stereo_layer
---@field EnableAutoLoadingSplashScreen GameFunction
---@field HideSplashScreen GameFunction
---@field SetSplashScreen GameFunction
---@field ShowSplashScreen GameFunction
unreal.stereo_layer = {}

---@param InAutoShowEnabled boolean
function unreal.stereo_layer.EnableAutoLoadingSplashScreen(InAutoShowEnabled) end

function unreal.stereo_layer.HideSplashScreen() end

---@param Texture string
---@param Scale table
---@param Offset table
---@param bShowLoadingMovie boolean
---@param bShowOnSet boolean
function unreal.stereo_layer.SetSplashScreen(Texture, Scale, Offset, bShowLoadingMovie, bShowOnSet) end

function unreal.stereo_layer.ShowSplashScreen() end
