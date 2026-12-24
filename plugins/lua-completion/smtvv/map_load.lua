---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Loading maps early
---@class smtvv.map_load
---@field PreloadMap GameFunction
---@field UnLoadLevelInstance GameFunction
smtvv.map_load = {}

---Loads a map before the player goes there.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@param AreaId integer the area's number on that map, from 0
function smtvv.map_load.PreloadMap(mapId, AreaId) end

---Lets a level go that was loaded into the map.
---@param StreamingLevel string the level
---@return boolean bOutSuccess
function smtvv.map_load.UnLoadLevelInstance(StreamingLevel) end
