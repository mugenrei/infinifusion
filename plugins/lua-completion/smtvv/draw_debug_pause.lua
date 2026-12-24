---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Lines and shapes while the game is paused
---@class smtvv.draw_debug_pause
---@field DrawDebugArrowWhenPaused GameFunction
---@field DrawDebugBoxWhenPaused GameFunction
---@field DrawDebugCapsuleWhenPaused GameFunction
---@field DrawDebugCircleWhenPaused GameFunction
---@field DrawDebugConeInDegreesWhenPaused GameFunction
---@field DrawDebugConeWhenPaused GameFunction
---@field DrawDebugCoordinateSystemWhenPaused GameFunction
---@field DrawDebugCylinderWhenPaused GameFunction
---@field DrawDebugLineWhenPaused GameFunction
---@field DrawDebugPointWhenPaused GameFunction
---@field DrawDebugSphereWhenPaused GameFunction
---@field DrawDebugStringWhenPaused GameFunction
smtvv.draw_debug_pause = {}

---A help for the makers; it does nothing in the retail game.
---@param LineStart table
---@param LineEnd table
---@param ArrowSize number
---@param LineColor table
---@param Thickness number
function smtvv.draw_debug_pause.DrawDebugArrowWhenPaused(LineStart, LineEnd, ArrowSize, LineColor, Thickness) end

---A help for the makers; it does nothing in the retail game.
---@param Center table
---@param Extent table
---@param LineColor table
---@param Rotation table
---@param Thickness number
function smtvv.draw_debug_pause.DrawDebugBoxWhenPaused(Center, Extent, LineColor, Rotation, Thickness) end

---A help for the makers; it does nothing in the retail game.
---@param Center table
---@param HalfHeight number
---@param Radius number
---@param Rotation table
---@param LineColor table
---@param Thickness number
function smtvv.draw_debug_pause.DrawDebugCapsuleWhenPaused(Center, HalfHeight, Radius, Rotation, LineColor, Thickness) end

---A help for the makers; it does nothing in the retail game.
---@param Center table
---@param Radius number
---@param NumSegments integer
---@param LineColor table
---@param Thickness number
---@param YAxis table
---@param ZAxis table
---@param bDrawAxis boolean
function smtvv.draw_debug_pause.DrawDebugCircleWhenPaused(Center, Radius, NumSegments, LineColor, Thickness, YAxis, ZAxis, bDrawAxis) end

---A help for the makers; it does nothing in the retail game.
---@param Origin table
---@param Direction table
---@param Length number
---@param AngleWidth number
---@param AngleHeight number
---@param NumSides integer
---@param LineColor table
---@param Thickness number
function smtvv.draw_debug_pause.DrawDebugConeInDegreesWhenPaused(Origin, Direction, Length, AngleWidth, AngleHeight, NumSides, LineColor, Thickness) end

---A help for the makers; it does nothing in the retail game.
---@param Origin table
---@param Direction table
---@param Length number
---@param AngleWidth number
---@param AngleHeight number
---@param NumSides integer
---@param LineColor table
---@param Thickness number
function smtvv.draw_debug_pause.DrawDebugConeWhenPaused(Origin, Direction, Length, AngleWidth, AngleHeight, NumSides, LineColor, Thickness) end

---A help for the makers; it does nothing in the retail game.
---@param AxisLoc table
---@param AxisRot table
---@param Scale number
---@param Thickness number
function smtvv.draw_debug_pause.DrawDebugCoordinateSystemWhenPaused(AxisLoc, AxisRot, Scale, Thickness) end

---A help for the makers; it does nothing in the retail game.
---@param Start table
---@param End table
---@param Radius number
---@param Segments integer
---@param LineColor table
---@param Thickness number
function smtvv.draw_debug_pause.DrawDebugCylinderWhenPaused(Start, End, Radius, Segments, LineColor, Thickness) end

---A help for the makers; it does nothing in the retail game.
---@param LineStart table
---@param LineEnd table
---@param LineColor table
---@param Thickness number
function smtvv.draw_debug_pause.DrawDebugLineWhenPaused(LineStart, LineEnd, LineColor, Thickness) end

---A help for the makers; it does nothing in the retail game.
---@param Position table
---@param Size number
---@param PointColor table
function smtvv.draw_debug_pause.DrawDebugPointWhenPaused(Position, Size, PointColor) end

---A help for the makers; it does nothing in the retail game.
---@param Center table
---@param Radius number
---@param Segments integer
---@param LineColor table
---@param Thickness number
function smtvv.draw_debug_pause.DrawDebugSphereWhenPaused(Center, Radius, Segments, LineColor, Thickness) end

---A help for the makers; it does nothing in the retail game.
---@param TextLocation table
---@param Text string
---@param TextColor table
function smtvv.draw_debug_pause.DrawDebugStringWhenPaused(TextLocation, Text, TextColor) end
