---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Places, rotations and numbers
---@class smtvv.math
---@field BreakRotToAxisAndAngle GameFunction
---@field CalcCloserValue GameFunction
---@field CalcNearestPointOnLineSegment GameFunction
---@field CalcNearestPointOnSpline GameFunction
---@field GetDigitLength GameFunction
---@field GetWeightedRandom GameFunction
---@field IsInsideOrientedBox2D GameFunction
---@field IsInsideOrientedBox3D GameFunction
---@field IsLeft2D GameFunction
---@field LineToLineIntersection GameFunction
---@field MakeNormalFromTrianglePoints GameFunction
---@field MakeRelativeTransform GameFunction
---@field MakeRotFromAtoB GameFunction
---@field QuadraticFormula GameFunction
---@field SortActorsByKey GameFunction
---@field SplitDigit GameFunction
smtvv.math = {}

---Splits a rotation into an axis and an angle in degrees.
---@param Rotator table the rotation
---@return table Axis
---@return number Angle
function smtvv.math.BreakRotToAxisAndAngle(Rotator) end

---Moves a number a step to another.
---@param CurrentValue number the number now
---@param TargetValue number the number it goes to
---@param DeltaValue number the step
---@return number OutValue
---@return boolean bMatched
function smtvv.math.CalcCloserValue(CurrentValue, TargetValue, DeltaValue) end

---Finds the point of a line that is nearest to a place, and how far it is.
---@param Point table the place
---@param SegmentPoint0 table the line's start
---@param SegmentPoint1 table the line's end
---@return table OutPoint
---@return number OutDistance
function smtvv.math.CalcNearestPointOnLineSegment(Point, SegmentPoint0, SegmentPoint1) end

---Finds the point of a curve that is nearest to a place.
---@param Spline string the curve
---@param Point table the place
---@return table
function smtvv.math.CalcNearestPointOnSpline(Spline, Point) end

---Tells how many digits a number has.
---@param Num integer the number
---@return integer
function smtvv.math.GetDigitLength(Num) end

---Draws from a list by weights, and gives the place of the one drawn, from 0.
---@param WeightArray integer[] the weights, such as `{70, 20, 10}`
---@return integer
function smtvv.math.GetWeightedRandom(WeightArray) end

---Tells whether a point is inside a turned rectangle.
---@param Center table its middle
---@param Extent table half its size
---@param RotateZ number its turn in degrees
---@param target table the point
---@return boolean
function smtvv.math.IsInsideOrientedBox2D(Center, Extent, RotateZ, target) end

---Tells whether a place is inside a turned box.
---@param Transform table the box's middle and turn
---@param Extent table half its size
---@param target table the place
---@return boolean
function smtvv.math.IsInsideOrientedBox3D(Transform, Extent, target) end

---Tells whether a point lies ahead in the direction of a line: above 0 ahead, 0 beside its start, below 0 behind.
---@param v1 table the line's start
---@param v2 table the line's end
---@param target table the point
---@return number
function smtvv.math.IsLeft2D(v1, v2, target) end

---Tells whether two lines cross on the ground, and where.
---@param fromA table the first line's start
---@param fromB table the first line's end
---@param toA table the second line's start
---@param toB table the second line's end
---@return boolean
---@return table outIntersection
function smtvv.math.LineToLineIntersection(fromA, fromB, toA, toB) end

---Tells which way a triangle faces.
---@param A table its first corner
---@param B table its second corner
---@param C table its third corner
---@return table
function smtvv.math.MakeNormalFromTrianglePoints(A, B, C) end

---Gives a place as seen from another.
---@param A table the place
---@param B table the other
---@return table
function smtvv.math.MakeRelativeTransform(A, B) end

---Gives the rotation that turns one direction into another.
---@param A table the first direction
---@param B table the second direction
---@return table
function smtvv.math.MakeRotFromAtoB(A, B) end

---Solves a · x² + b · x + c = 0.
---@param A number
---@param B number
---@param C number
---@return boolean
---@return number x0
---@return number x1
function smtvv.math.QuadraticFormula(A, B, C) end

---Sorts objects by a number for each. If the two lists are not equally long, it gives an empty list.
---@param InActors string[] the objects
---@param InKeys integer[] the number of each
---@param Accending boolean true from the lowest up
---@return string[]
function smtvv.math.SortActorsByKey(InActors, InKeys, Accending) end

---Splits a number into its digits.
---@param Num integer the number
---@return integer[]
function smtvv.math.SplitDigit(Num) end
