---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `MeshVertexPainterKismetLibrary`
---@class unreal.mesh_vertex_painter
---@field PaintVerticesLerpAlongAxis GameFunction
---@field PaintVerticesSingleColor GameFunction
---@field RemovePaintedVertices GameFunction
unreal.mesh_vertex_painter = {}

---@param StaticMeshComponent string
---@param StartColor table
---@param EndColor table
---@param Axis EVertexPaintAxis
---@param bConvertToSRGB boolean
function unreal.mesh_vertex_painter.PaintVerticesLerpAlongAxis(StaticMeshComponent, StartColor, EndColor, Axis, bConvertToSRGB) end

---@param StaticMeshComponent string
---@param FillColor table
---@param bConvertToSRGB boolean
function unreal.mesh_vertex_painter.PaintVerticesSingleColor(StaticMeshComponent, FillColor, bConvertToSRGB) end

---@param StaticMeshComponent string
function unreal.mesh_vertex_painter.RemovePaintedVertices(StaticMeshComponent) end
