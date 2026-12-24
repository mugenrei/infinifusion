---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `XRLoadingScreenFunctionLibrary`
---@class unreal.xr_loading_screen
---@field AddLoadingScreenSplash GameFunction
---@field ClearLoadingScreenSplashes GameFunction
---@field HideLoadingScreen GameFunction
---@field SetLoadingScreen GameFunction
---@field ShowLoadingScreen GameFunction
unreal.xr_loading_screen = {}

---@param Texture string
---@param Translation table
---@param Rotation table
---@param Size table
---@param DeltaRotation table
---@param bClearBeforeAdd boolean
function unreal.xr_loading_screen.AddLoadingScreenSplash(Texture, Translation, Rotation, Size, DeltaRotation, bClearBeforeAdd) end

function unreal.xr_loading_screen.ClearLoadingScreenSplashes() end

function unreal.xr_loading_screen.HideLoadingScreen() end

---@param Texture string
---@param Scale table
---@param Offset table
---@param bShowLoadingMovie boolean
---@param bShowOnSet boolean
function unreal.xr_loading_screen.SetLoadingScreen(Texture, Scale, Offset, bShowLoadingMovie, bShowOnSet) end

function unreal.xr_loading_screen.ShowLoadingScreen() end
