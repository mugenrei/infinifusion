---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Putting windows on the screen
---@class smtvv.ui_common
---@field AddToWidgetPrio GameFunction
---@field CalcScreenToWidgetUV GameFunction
---@field CalcScreenToWidgetUVEx GameFunction
---@field GeometryEquals GameFunction
---@field SpawnUIActor GameFunction
smtvv.ui_common = {}

---Puts a window on the screen, before or behind others by its order.
---@param Widget string the window
---@param prio E_WIDGET_PRIO the order
---@return boolean
function smtvv.ui_common.AddToWidgetPrio(Widget, prio) end

---Tells which part of a picture as large as the screen lies under a window.
---@param Canvas string the window's canvas
---@param Geometry table the window's place and size
---@return table
function smtvv.ui_common.CalcScreenToWidgetUV(Canvas, Geometry) end

---Tells which part of a picture as large as the screen lies under a window, and the window's scale.
---@param Canvas string the window's canvas
---@param Geometry table the window's place and size
---@return table
---@return number OutScale
function smtvv.ui_common.CalcScreenToWidgetUVEx(Canvas, Geometry) end

---Tells whether two windows have the same place and size.
---@param A table the first window's place and size
---@param B table the second window's
---@return boolean
function smtvv.ui_common.GeometryEquals(A, B) end

---Makes an object that runs a window, or anything else that is not in the world.
---@param pClass string its class
---@return string
function smtvv.ui_common.SpawnUIActor(pClass) end
