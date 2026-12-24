---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Chests
---@class smtvv.takara_data
---@field GetTakaraData GameFunction
---@field GetTakaraData_TableID GameFunction
---@field GetTakaraDataId GameFunction
smtvv.takara_data = {}

---Gives a chest of a map: what is in it and the flags it depends on.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@param takaraID integer the chest's number on that map
---@return table
---@return integer SaveId
function smtvv.takara_data.GetTakaraData(mapId, takaraID) end

---Gives a chest by its number in the save.
---@param tableID integer the chest's number in the save
---@return table
function smtvv.takara_data.GetTakaraData_TableID(tableID) end

---Tells a chest's number in the save.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@param takaraID integer the chest's number on that map
---@return integer SaveId
function smtvv.takara_data.GetTakaraDataId(mapId, takaraID) end
