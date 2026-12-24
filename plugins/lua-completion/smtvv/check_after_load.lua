---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Is the player inside something?
---@class smtvv.check_after_load
---@field CheckPlayerOverlapComponent_AfterLoad GameFunction
smtvv.check_after_load = {}

---Tells whether the player stands in one of several shapes when the map has just been loaded.
---@param CheckComponents string[] the shapes
---@param IgnoreDistance number shapes farther away than this do not count
---@return string[] CheckComponents
---@return boolean OverlapComponent
function smtvv.check_after_load.CheckPlayerOverlapComponent_AfterLoad(CheckComponents, IgnoreDistance) end
