---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Moving the demons on the map
---@class smtvv.map_symbol_cpp
---@field BPL_MapSymbolLog GameFunction
---@field BPL_UpdateMapSymbolAll GameFunction
smtvv.map_symbol_cpp = {}

---A help for the makers: writes a line about a demon on the map.
---@param Str string the line
---@param Time number how long it is shown
---@param Color table its colour
---@param bVerbose boolean true for lines that are rarely wanted
function smtvv.map_symbol_cpp.BPL_MapSymbolLog(Str, Time, Color, bVerbose) end

---Moves every demon on the map by a step.
---@param deltaSec number the seconds since the last step
function smtvv.map_symbol_cpp.BPL_UpdateMapSymbolAll(deltaSec) end
