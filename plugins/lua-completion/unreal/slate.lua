---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `SlateBlueprintLibrary`
---@class unreal.slate
---@field AbsoluteToLocal GameFunction
---@field AbsoluteToViewport GameFunction
---@field EqualEqual_SlateBrush GameFunction
---@field GetAbsoluteSize GameFunction
---@field GetLocalSize GameFunction
---@field GetLocalTopLeft GameFunction
---@field IsUnderLocation GameFunction
---@field LocalToAbsolute GameFunction
---@field LocalToViewport GameFunction
---@field ScreenToViewport GameFunction
---@field ScreenToWidgetAbsolute GameFunction
---@field ScreenToWidgetLocal GameFunction
---@field TransformScalarAbsoluteToLocal GameFunction
---@field TransformScalarLocalToAbsolute GameFunction
---@field TransformVectorAbsoluteToLocal GameFunction
---@field TransformVectorLocalToAbsolute GameFunction
unreal.slate = {}

---@param Geometry table
---@param AbsoluteCoordinate table
---@return table
function unreal.slate.AbsoluteToLocal(Geometry, AbsoluteCoordinate) end

---@param AbsoluteDesktopCoordinate table
---@return table PixelPosition
---@return table ViewportPosition
function unreal.slate.AbsoluteToViewport(AbsoluteDesktopCoordinate) end

---@param A table
---@param B table
---@return boolean
function unreal.slate.EqualEqual_SlateBrush(A, B) end

---@param Geometry table
---@return table
function unreal.slate.GetAbsoluteSize(Geometry) end

---@param Geometry table
---@return table
function unreal.slate.GetLocalSize(Geometry) end

---@param Geometry table
---@return table
function unreal.slate.GetLocalTopLeft(Geometry) end

---@param Geometry table
---@param AbsoluteCoordinate table
---@return boolean
function unreal.slate.IsUnderLocation(Geometry, AbsoluteCoordinate) end

---@param Geometry table
---@param LocalCoordinate table
---@return table
function unreal.slate.LocalToAbsolute(Geometry, LocalCoordinate) end

---@param Geometry table
---@param LocalCoordinate table
---@return table PixelPosition
---@return table ViewportPosition
function unreal.slate.LocalToViewport(Geometry, LocalCoordinate) end

---@param ScreenPosition table
---@return table ViewportPosition
function unreal.slate.ScreenToViewport(ScreenPosition) end

---@param ScreenPosition table
---@param bIncludeWindowPosition boolean
---@return table AbsoluteCoordinate
function unreal.slate.ScreenToWidgetAbsolute(ScreenPosition, bIncludeWindowPosition) end

---@param Geometry table
---@param ScreenPosition table
---@param bIncludeWindowPosition boolean
---@return table LocalCoordinate
function unreal.slate.ScreenToWidgetLocal(Geometry, ScreenPosition, bIncludeWindowPosition) end

---@param Geometry table
---@param AbsoluteScalar number
---@return number
function unreal.slate.TransformScalarAbsoluteToLocal(Geometry, AbsoluteScalar) end

---@param Geometry table
---@param LocalScalar number
---@return number
function unreal.slate.TransformScalarLocalToAbsolute(Geometry, LocalScalar) end

---@param Geometry table
---@param AbsoluteVector table
---@return table
function unreal.slate.TransformVectorAbsoluteToLocal(Geometry, AbsoluteVector) end

---@param Geometry table
---@param LocalVector table
---@return table
function unreal.slate.TransformVectorLocalToAbsolute(Geometry, LocalVector) end
