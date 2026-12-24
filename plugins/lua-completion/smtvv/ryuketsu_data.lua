---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Leyline Founts
---@class smtvv.ryuketsu_data
---@field ConvertRyuketsuNameLabel GameFunction
---@field GetRyuketsuData GameFunction
---@field GetRyuketsuData_FromMapID GameFunction
---@field GetRyuketsuDataId_FromMapID GameFunction
---@field GetRyuketsuDataMax GameFunction
---@field GetRyuketsuIDList_Sorted GameFunction
smtvv.ryuketsu_data = {}

---Gives the label under which the text table has a Fount's name now. Some change their name with the story.
---@param beforeLabel string the label in the Fount's data
---@return string
function smtvv.ryuketsu_data.ConvertRyuketsuNameLabel(beforeLabel) end

---Gives everything about a Leyline Fount.
---@param ID integer the Fount's number, from 0
---@return table
function smtvv.ryuketsu_data.GetRyuketsuData(ID) end

---Gives a Leyline Fount of an area, and its number.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@param AreaId integer the area's number on that map, from 0
---@param Index integer the Fount's number in that area
---@return table
---@return integer ID
function smtvv.ryuketsu_data.GetRyuketsuData_FromMapID(mapId, AreaId, Index) end

---Tells the number of a Leyline Fount of an area.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@param AreaId integer the area's number on that map, from 0
---@param Index integer the Fount's number in that area
---@return integer ID
function smtvv.ryuketsu_data.GetRyuketsuDataId_FromMapID(mapId, AreaId, Index) end

---Tells how many Leyline Founts there are: 98.
---@return integer
function smtvv.ryuketsu_data.GetRyuketsuDataMax() end

---Lists the Founts' numbers in the order of the warp window.
---@return integer[]
function smtvv.ryuketsu_data.GetRyuketsuIDList_Sorted() end
