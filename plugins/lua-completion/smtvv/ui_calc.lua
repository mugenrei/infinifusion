---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Rectangles that do not cover each other
---@class smtvv.ui_calc
---@field CalcRect_SlideSide GameFunction
---@field CalcRect_Sort_MinPostionX GameFunction
---@field CalcRectNoOverlaid GameFunction
smtvv.ui_calc = {}

---Moves rectangles to the side until none covers another.
---@param rect table[] the rectangles
---@return table[]
function smtvv.ui_calc.CalcRect_SlideSide(rect) end

---Sorts rectangles from left to right.
---@param rect table[] the rectangles
---@return table[]
function smtvv.ui_calc.CalcRect_Sort_MinPostionX(rect) end

---Moves rectangles until none covers another.
---@param rect table[] the rectangles
---@param ScreenSize table the screen's size
---@return table[]
function smtvv.ui_calc.CalcRectNoOverlaid(rect, ScreenSize) end
