---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The levels a map is made of
---@class smtvv.map_level_ctrl
---@field GetAgratEnvLevel GameFunction
---@field GetAreaBattleHideLevel GameFunction
---@field GetAreaIdEnv GameFunction
---@field GetAreaResidentLevel GameFunction
---@field GetGardenLevel GameFunction
---@field GetMinimap GameFunction
---@field GetPersistentLevel GameFunction
---@field GetPersistentMapName GameFunction
---@field GetPersistentName GameFunction
---@field GetResidentLevel GameFunction
---@field GetSystemLevel GameFunction
---@field GetUnresidentLevel GameFunction
---@field GetUnresidentLevel_check GameFunction
smtvv.map_level_ctrl = {}

---Tells whether the story changes a map's light now, and the levels for it.
---@param MapID integer the map's number
---@param Type E_MAP_SYSTEMRESIDENT_ID the purpose
---@return boolean Enable
---@return table[] EnvLevels
function smtvv.map_level_ctrl.GetAgratEnvLevel(MapID, Type) end

---Lists the levels that are hidden during a battle in an area.
---@param MapId integer the map's number, such as 60 (Minato) or 61
---@param AreaId integer the area's number on that map, from 0
---@return table[] BattleHideLevel
function smtvv.map_level_ctrl.GetAreaBattleHideLevel(MapId, AreaId) end

---Tells which area counts for the light on a map.
---@param MapId integer the map's number, such as 60 (Minato) or 61
---@return integer AreaIdEnv
function smtvv.map_level_ctrl.GetAreaIdEnv(MapId) end

---Lists the levels that are always there in an area.
---@param MapId integer the map's number, such as 60 (Minato) or 61
---@param AreaId integer the area's number on that map, from 0
---@return table[] AreaResidentLevel
function smtvv.map_level_ctrl.GetAreaResidentLevel(MapId, AreaId) end

---Tells the levels of the Demon Haunt that belong to a map.
---@param MapId integer the map's number, such as 60 (Minato) or 61
---@return table Garden
function smtvv.map_level_ctrl.GetGardenLevel(MapId) end

---Gives a map's minimap: its pictures, its size, its middle.
---@param MapId integer the map's number, such as 60 (Minato) or 61
---@return table Minimap
function smtvv.map_level_ctrl.GetMinimap(MapId) end

---Tells a map's main level.
---@param MapId integer the map's number, such as 60 (Minato) or 61
---@return table ResidentLevel
function smtvv.map_level_ctrl.GetPersistentLevel(MapId) end

---Tells the makers' name of a map, such as "M060__ダアト_上野周辺".
---@param l_mapid integer the map's number
---@return string MapName
function smtvv.map_level_ctrl.GetPersistentMapName(l_mapid) end

---Tells the name of a map's main level, or "None".
---@param MapID integer the map's number
---@return string PersistentName
function smtvv.map_level_ctrl.GetPersistentName(MapID) end

---Lists the levels that are always there on a map.
---@param MapID integer the map's number
---@return table[] ResidentLevel
function smtvv.map_level_ctrl.GetResidentLevel(MapID) end

---Lists a map's levels for one purpose, such as the light, the menu or the shop.
---@param MapId integer the map's number, such as 60 (Minato) or 61
---@param Type E_MAP_SYSTEMRESIDENT_ID the purpose
---@param StreamOnly boolean true only those that are loaded later
---@return table[] ResidentLevel
function smtvv.map_level_ctrl.GetSystemLevel(MapId, Type, StreamOnly) end

---Lists the levels an area has at this point of the story, and those that must go.
---@param MapID integer the map's number
---@param AreaID integer the area's number on that map, or -1
---@return table[] UnResidentLevel
---@return table[] UnLoadList
function smtvv.map_level_ctrl.GetUnresidentLevel(MapID, AreaID) end

---A help for the makers to look at an area's levels.
---@param MapID integer the map's number
---@param AreaID integer the area's number on that map
function smtvv.map_level_ctrl.GetUnresidentLevel_check(MapID, AreaID) end
