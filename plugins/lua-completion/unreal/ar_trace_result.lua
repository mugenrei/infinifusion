---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `ARTraceResultLibrary`
---@class unreal.ar_trace_result
---@field GetDistanceFromCamera GameFunction
---@field GetLocalToTrackingTransform GameFunction
---@field GetLocalToWorldTransform GameFunction
---@field GetLocalTransform GameFunction
---@field GetTraceChannel GameFunction
---@field GetTrackedGeometry GameFunction
unreal.ar_trace_result = {}

---@param TraceResult table
---@return number
function unreal.ar_trace_result.GetDistanceFromCamera(TraceResult) end

---@param TraceResult table
---@return table
function unreal.ar_trace_result.GetLocalToTrackingTransform(TraceResult) end

---@param TraceResult table
---@return table
function unreal.ar_trace_result.GetLocalToWorldTransform(TraceResult) end

---@param TraceResult table
---@return table
function unreal.ar_trace_result.GetLocalTransform(TraceResult) end

---@param TraceResult table
---@return EARLineTraceChannels
function unreal.ar_trace_result.GetTraceChannel(TraceResult) end

---@param TraceResult table
---@return string
function unreal.ar_trace_result.GetTrackedGeometry(TraceResult) end
