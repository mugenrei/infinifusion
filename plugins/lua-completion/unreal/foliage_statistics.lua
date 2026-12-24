---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `FoliageStatistics`
---@class unreal.foliage_statistics
---@field FoliageOverlappingBoxCount GameFunction
---@field FoliageOverlappingSphereCount GameFunction
unreal.foliage_statistics = {}

---@param StaticMesh string
---@param Box table
---@return integer
function unreal.foliage_statistics.FoliageOverlappingBoxCount(StaticMesh, Box) end

---@param StaticMesh string
---@param CenterPosition table
---@param Radius number
---@return integer
function unreal.foliage_statistics.FoliageOverlappingSphereCount(StaticMesh, CenterPosition, Radius) end
