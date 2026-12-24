---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Rotating rooms
---@class smtvv.map_gimmick
---@field BPL_DgRotateFlagGet GameFunction
---@field BPL_DgRotateFlagReset GameFunction
---@field BPL_MapNaviLog GameFunction
smtvv.map_gimmick = {}

---Tells whether one of the temple's rotating rooms is turned.
---@return boolean
function smtvv.map_gimmick.BPL_DgRotateFlagGet() end

---Turns the temple's rotating rooms back, by their flags `dg_area_rotate_00` to `09`.
function smtvv.map_gimmick.BPL_DgRotateFlagReset() end

---Writes a line about a demon navigator's finds for the makers. The retail game shows it nowhere.
---@param Str string
---@param Time number the seconds it takes; 0 for at once
---@param Color table
---@param bVerbose boolean
function smtvv.map_gimmick.BPL_MapNaviLog(Str, Time, Color, bVerbose) end
