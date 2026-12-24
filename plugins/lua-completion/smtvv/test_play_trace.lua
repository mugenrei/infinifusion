---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Left from the makers' tests
---@class smtvv.test_play_trace
---@field GetTestTraceData GameFunction
---@field GetTestTraceFileName GameFunction
---@field SetTestTraceData GameFunction
smtvv.test_play_trace = {}

---Always gives an empty text in the retail game.
---@param Filename string not used
---@return string
function smtvv.test_play_trace.GetTestTraceData(Filename) end

---Always gives an empty list in the retail game.
---@return string[]
function smtvv.test_play_trace.GetTestTraceFileName() end

---Always gives false in the retail game.
---@param Text string
---@param Filename string
---@return boolean
function smtvv.test_play_trace.SetTestTraceData(Text, Filename) end
