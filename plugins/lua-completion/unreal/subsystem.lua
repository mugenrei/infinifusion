---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `SubsystemBlueprintLibrary`
---@class unreal.subsystem
---@field GetEngineSubsystem GameFunction
---@field GetGameInstanceSubsystem GameFunction
---@field GetLocalPlayerSubsystem GameFunction
---@field GetLocalPlayerSubSystemFromPlayerController GameFunction
---@field GetWorldSubsystem GameFunction
unreal.subsystem = {}

---@param Class string
---@return string
function unreal.subsystem.GetEngineSubsystem(Class) end

---@param ContextObject string
---@param Class string
---@return string
function unreal.subsystem.GetGameInstanceSubsystem(ContextObject, Class) end

---@param ContextObject string
---@param Class string
---@return string
function unreal.subsystem.GetLocalPlayerSubsystem(ContextObject, Class) end

---@param PlayerController string
---@param Class string
---@return string
function unreal.subsystem.GetLocalPlayerSubSystemFromPlayerController(PlayerController, Class) end

---@param ContextObject string
---@param Class string
---@return string
function unreal.subsystem.GetWorldSubsystem(ContextObject, Class) end
