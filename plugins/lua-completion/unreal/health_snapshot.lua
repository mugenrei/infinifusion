---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `HealthSnapshotBlueprintLibrary`
---@class unreal.health_snapshot
---@field LogPerformanceSnapshot GameFunction
---@field StartPerformanceSnapshots GameFunction
---@field StopPerformanceSnapshots GameFunction
unreal.health_snapshot = {}

---@param SnapshotTitle string
---@param bResetStats boolean
function unreal.health_snapshot.LogPerformanceSnapshot(SnapshotTitle, bResetStats) end

function unreal.health_snapshot.StartPerformanceSnapshots() end

function unreal.health_snapshot.StopPerformanceSnapshots() end
