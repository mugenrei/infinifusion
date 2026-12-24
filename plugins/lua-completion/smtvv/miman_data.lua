---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Miman
---@class smtvv.miman_data
---@field GetMimanData GameFunction
---@field GetMimanSaveBufferData GameFunction
---@field GetMimanSaveBufferDataMax GameFunction
---@field GetMimanSaveBufferNum GameFunction
---@field GetMimanSaveBufferStart GameFunction
smtvv.miman_data = {}

---Tells how much Glory the Miman of a map give.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@return table
function smtvv.miman_data.GetMimanData(mapId) end

---Gives a row of the table that shares out the room in the save.
---@param tableID integer the row, from 0
---@return table
function smtvv.miman_data.GetMimanSaveBufferData(tableID) end

---Tells how many rows that table has: 5.
---@return integer
function smtvv.miman_data.GetMimanSaveBufferDataMax() end

---Tells how many Miman of an area there is room for in the save.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@param AreaId integer the area's number on that map, from 0
---@return integer
function smtvv.miman_data.GetMimanSaveBufferNum(mapId, AreaId) end

---Tells where in the save the Miman of an area begin, or -1.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@param AreaId integer the area's number on that map, from 0
---@return integer
function smtvv.miman_data.GetMimanSaveBufferStart(mapId, AreaId) end
