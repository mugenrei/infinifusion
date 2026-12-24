---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `TimeManagementBlueprintLibrary`
---@class unreal.time_management
---@field Add_FrameNumberFrameNumber GameFunction
---@field Add_FrameNumberInteger GameFunction
---@field Conv_FrameNumberToInteger GameFunction
---@field Conv_FrameRateToSeconds GameFunction
---@field Conv_QualifiedFrameTimeToSeconds GameFunction
---@field Conv_TimecodeToString GameFunction
---@field Divide_FrameNumberInteger GameFunction
---@field GetTimecode GameFunction
---@field GetTimecodeFrameRate GameFunction
---@field IsValid_Framerate GameFunction
---@field IsValid_MultipleOf GameFunction
---@field Multiply_FrameNumberInteger GameFunction
---@field Multiply_SecondsFrameRate GameFunction
---@field SnapFrameTimeToRate GameFunction
---@field Subtract_FrameNumberFrameNumber GameFunction
---@field Subtract_FrameNumberInteger GameFunction
---@field TransformTime GameFunction
unreal.time_management = {}

---@param A table
---@param B table
---@return table
function unreal.time_management.Add_FrameNumberFrameNumber(A, B) end

---@param A table
---@param B integer
---@return table
function unreal.time_management.Add_FrameNumberInteger(A, B) end

---@param InFrameNumber table
---@return integer
function unreal.time_management.Conv_FrameNumberToInteger(InFrameNumber) end

---@param InFrameRate table
---@return number
function unreal.time_management.Conv_FrameRateToSeconds(InFrameRate) end

---What `GetDuration` gives, in seconds.
---@param InFrameTime table
---@return number
function unreal.time_management.Conv_QualifiedFrameTimeToSeconds(InFrameTime) end

---@param InTimecode table
---@param bForceSignDisplay boolean
---@return string
function unreal.time_management.Conv_TimecodeToString(InTimecode, bForceSignDisplay) end

---@param A table
---@param B integer
---@return table
function unreal.time_management.Divide_FrameNumberInteger(A, B) end

---@return table
function unreal.time_management.GetTimecode() end

---@return table
function unreal.time_management.GetTimecodeFrameRate() end

---@param InFrameRate table
---@return boolean
function unreal.time_management.IsValid_Framerate(InFrameRate) end

---@param InFrameRate table
---@param OtherFramerate table
---@return boolean
function unreal.time_management.IsValid_MultipleOf(InFrameRate, OtherFramerate) end

---@param A table
---@param B integer
---@return table
function unreal.time_management.Multiply_FrameNumberInteger(A, B) end

---@param TimeInSeconds number
---@param FrameRate table
---@return table
function unreal.time_management.Multiply_SecondsFrameRate(TimeInSeconds, FrameRate) end

---@param SourceTime table
---@param SourceRate table
---@param SnapToRate table
---@return table
function unreal.time_management.SnapFrameTimeToRate(SourceTime, SourceRate, SnapToRate) end

---@param A table
---@param B table
---@return table
function unreal.time_management.Subtract_FrameNumberFrameNumber(A, B) end

---@param A table
---@param B integer
---@return table
function unreal.time_management.Subtract_FrameNumberInteger(A, B) end

---@param SourceTime table
---@param SourceRate table
---@param DestinationRate table
---@return table
function unreal.time_management.TransformTime(SourceTime, SourceRate, DestinationRate) end
