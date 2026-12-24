---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Rails
---@class smtvv.coaster_data
---@field GetCoasterSaveBufferData GameFunction
---@field GetCoasterSaveBufferDataMax GameFunction
---@field GetCoasterSaveBufferNum GameFunction
---@field GetCoasterSaveBufferStart GameFunction
smtvv.coaster_data = {}

---Gives a row of the table that shares out the room in the save.
---@param tableID integer the row, from 0
---@return table
function smtvv.coaster_data.GetCoasterSaveBufferData(tableID) end

---Tells how many rows that table has: 5.
---@return integer
function smtvv.coaster_data.GetCoasterSaveBufferDataMax() end

---Tells how many rails of a map there is room for in the save.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@return integer
function smtvv.coaster_data.GetCoasterSaveBufferNum(mapId) end

---Tells where in the save the rails of a map begin, or -1.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@return integer
function smtvv.coaster_data.GetCoasterSaveBufferStart(mapId) end
