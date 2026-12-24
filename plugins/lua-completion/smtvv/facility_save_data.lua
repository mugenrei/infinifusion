---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Where to return to
---@class smtvv.facility_save_data
---@field GetFacilityReturnMap GameFunction
---@field SetFacilityReturnMap GameFunction
smtvv.facility_save_data = {}

---Tells where the player comes back to after a shop: the map, the area, the place.
---@return integer mapId
---@return integer AreaId
---@return integer warpPoint
function smtvv.facility_save_data.GetFacilityReturnMap() end

---Sets where the player comes back to after a shop.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@param AreaId integer the area's number on that map, from 0
---@param warpPoint integer the place's number on that map
function smtvv.facility_save_data.SetFacilityReturnMap(mapId, AreaId, warpPoint) end
