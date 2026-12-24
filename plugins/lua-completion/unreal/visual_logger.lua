---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `VisualLoggerKismetLibrary`
---@class unreal.visual_logger
---@field EnableRecording GameFunction
---@field LogBox GameFunction
---@field LogLocation GameFunction
---@field LogSegment GameFunction
---@field LogText GameFunction
---@field RedirectVislog GameFunction
unreal.visual_logger = {}

---@param bEnabled boolean
function unreal.visual_logger.EnableRecording(bEnabled) end

---@param BoxShape table
---@param Text string
---@param ObjectColor table
---@param LogCategory string
---@param bAddToMessageLog boolean
function unreal.visual_logger.LogBox(BoxShape, Text, ObjectColor, LogCategory, bAddToMessageLog) end

---@param Location table
---@param Text string
---@param ObjectColor table
---@param Radius number
---@param LogCategory string
---@param bAddToMessageLog boolean
function unreal.visual_logger.LogLocation(Location, Text, ObjectColor, Radius, LogCategory, bAddToMessageLog) end

---@param SegmentStart table
---@param SegmentEnd table
---@param Text string
---@param ObjectColor table
---@param Thickness number
---@param CategoryName string
---@param bAddToMessageLog boolean
function unreal.visual_logger.LogSegment(SegmentStart, SegmentEnd, Text, ObjectColor, Thickness, CategoryName, bAddToMessageLog) end

---@param Text string
---@param LogCategory string
---@param bAddToMessageLog boolean
function unreal.visual_logger.LogText(Text, LogCategory, bAddToMessageLog) end

---@param SourceOwner string
---@param DestinationOwner string
function unreal.visual_logger.RedirectVislog(SourceOwner, DestinationOwner) end
