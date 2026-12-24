---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `KismetNodeHelperLibrary`
---@class unreal.node_helper
---@field BitIsMarked GameFunction
---@field ClearAllBits GameFunction
---@field ClearBit GameFunction
---@field GetEnumeratorName GameFunction
---@field GetEnumeratorUserFriendlyName GameFunction
---@field GetEnumeratorValueFromIndex GameFunction
---@field GetFirstUnmarkedBit GameFunction
---@field GetRandomUnmarkedBit GameFunction
---@field GetUnmarkedBit GameFunction
---@field GetValidValue GameFunction
---@field HasMarkedBit GameFunction
---@field HasUnmarkedBit GameFunction
---@field MarkBit GameFunction
unreal.node_helper = {}

---@param Data integer
---@param Index integer
---@return boolean
function unreal.node_helper.BitIsMarked(Data, Index) end

---What a Blueprint uses to choose each way once before one comes again.
---@return integer Data
function unreal.node_helper.ClearAllBits() end

---@param Index integer
---@return integer Data
function unreal.node_helper.ClearBit(Index) end

---The name of a number in a set of names, with the set before it: `E_BAD_STATUS::E_BAD_STATUS_DEAD`.
---@param Enum string
---@param EnumeratorValue integer
---@return string
function unreal.node_helper.GetEnumeratorName(Enum, EnumeratorValue) end

---The name alone.
---@param Enum string
---@param EnumeratorValue integer
---@return string
function unreal.node_helper.GetEnumeratorUserFriendlyName(Enum, EnumeratorValue) end

---The number of the first, second, … of them, counted from 0.
---@param Enum string
---@param EnumeratorIndex integer
---@return integer
function unreal.node_helper.GetEnumeratorValueFromIndex(Enum, EnumeratorIndex) end

---@param Data integer
---@param StartIdx integer
---@param NumBits integer
---@return integer
function unreal.node_helper.GetFirstUnmarkedBit(Data, StartIdx, NumBits) end

---@param Data integer
---@param StartIdx integer
---@param NumBits integer
---@return integer
function unreal.node_helper.GetRandomUnmarkedBit(Data, StartIdx, NumBits) end

---What a Blueprint uses to choose each way once before one comes again.
---@param Data integer
---@param StartIdx integer
---@param NumBits integer
---@param bRandom boolean
---@return integer
function unreal.node_helper.GetUnmarkedBit(Data, StartIdx, NumBits, bRandom) end

---The number itself if it belongs to the set, otherwise the last one of it.
---@param Enum string
---@param EnumeratorValue integer
---@return integer
function unreal.node_helper.GetValidValue(Enum, EnumeratorValue) end

---@param Data integer
---@param NumBits integer
---@return boolean
function unreal.node_helper.HasMarkedBit(Data, NumBits) end

---What a Blueprint uses to choose each way once before one comes again.
---@param Data integer
---@param NumBits integer
---@return boolean
function unreal.node_helper.HasUnmarkedBit(Data, NumBits) end

---What a Blueprint uses to choose each way once before one comes again.
---@param Index integer
---@return integer Data
function unreal.node_helper.MarkBit(Index) end
