---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `SsStatics`
---@class unreal.ss_statics
---@field SpawnSsPlayerAtLocation GameFunction
---@field SpawnSsPlayerAtLocationByIndex GameFunction
unreal.ss_statics = {}

---@param SsProject string
---@param AnimPackName string
---@param AnimationName string
---@param UUPerPixel number
---@param Location table
---@param Rotation table
---@param bAutoDestroy boolean
---@param TranslucencySortPriority integer
---@return string
function unreal.ss_statics.SpawnSsPlayerAtLocation(SsProject, AnimPackName, AnimationName, UUPerPixel, Location, Rotation, bAutoDestroy, TranslucencySortPriority) end

---@param SsProject string
---@param AnimPackIndex integer
---@param AnimationIndex integer
---@param UUPerPixel number
---@param Location table
---@param Rotation table
---@param bAutoDestroy boolean
---@param TranslucencySortPriority integer
---@return string
function unreal.ss_statics.SpawnSsPlayerAtLocationByIndex(SsProject, AnimPackIndex, AnimationIndex, UUPerPixel, Location, Rotation, bAutoDestroy, TranslucencySortPriority) end
