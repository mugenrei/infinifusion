---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Amalgams
---@class smtvv.shinsei_data
---@field GetShinseiData GameFunction
---@field GetShinseiSaveBufferData GameFunction
---@field GetShinseiSaveBufferDataMax GameFunction
---@field GetShinseiSaveBufferNum GameFunction
---@field GetShinseiSaveBufferStart GameFunction
smtvv.shinsei_data = {}

---Tells how much Glory an Amalgam of a size gives.
---@param Kind E_ShinseiKind
---@return table
function smtvv.shinsei_data.GetShinseiData(Kind) end

---Gives a row of the table that shares out the room in the save.
---@param tableID integer the row, from 0
---@return table
function smtvv.shinsei_data.GetShinseiSaveBufferData(tableID) end

---Tells how many rows that table has: 5.
---@return integer
function smtvv.shinsei_data.GetShinseiSaveBufferDataMax() end

---Tells how many Amalgams of an area there is room for in the save.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@param AreaId integer the area's number on that map, from 0
---@return integer
function smtvv.shinsei_data.GetShinseiSaveBufferNum(mapId, AreaId) end

---Tells where in the save the Amalgams of an area begin, or -1.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@param AreaId integer the area's number on that map, from 0
---@return integer
function smtvv.shinsei_data.GetShinseiSaveBufferStart(mapId, AreaId) end
