---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Relics on the map
---@class smtvv.relic_data
---@field GetRelicData GameFunction
---@field GetRelicData_FromTableIndex GameFunction
---@field GetRelicSaveBufferData GameFunction
---@field GetRelicSaveBufferDataMax GameFunction
---@field GetRelicSaveBufferNum GameFunction
---@field GetRelicSaveBufferStart GameFunction
---@field GetRelicTableIndex GameFunction
smtvv.relic_data = {}

---Gives a relic place of a map: what it can give, how likely each is and when it is full again.
---@param mapId integer the map's number, such as 60
---@param Index integer the place's number on that map
---@return table
function smtvv.relic_data.GetRelicData(mapId, Index) end

---Gives a relic place by its row in the table of all of them.
---@param tableIndex integer the row
---@return table
function smtvv.relic_data.GetRelicData_FromTableIndex(tableIndex) end

---Gives how much room an area has in the save for its relic places.
---@param tableID integer the row, from 0
---@return table
function smtvv.relic_data.GetRelicSaveBufferData(tableID) end

---Tells how many areas have room in the save for relic places: 5.
---@return integer
function smtvv.relic_data.GetRelicSaveBufferDataMax() end

---Tells how many relic places an area has room for in the save.
---@param mapId integer the map's number, such as 60
---@param AreaId integer the area's number on that map
---@return integer
function smtvv.relic_data.GetRelicSaveBufferNum(mapId, AreaId) end

---Tells where in the save an area's relic places begin, or -1.
---@param mapId integer the map's number, such as 60
---@param AreaId integer the area's number on that map
---@return integer
function smtvv.relic_data.GetRelicSaveBufferStart(mapId, AreaId) end

---Tells the row a map's relic place has in the table of all of them.
---@param mapId integer the map's number, such as 60
---@param Index integer the place's number on that map
---@return integer
function smtvv.relic_data.GetRelicTableIndex(mapId, Index) end
