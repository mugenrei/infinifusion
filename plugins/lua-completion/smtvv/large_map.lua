---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Is this Da'at?
---@class smtvv.large_map
---@field CurrentMapIsDaath GameFunction
---@field CurrentMapShouldPlayMoonAgeSE GameFunction
---@field MapIdIsDaath GameFunction
---@field SetLandscapeMaterial_InDevelop GameFunction
smtvv.large_map = {}

---Tells whether the map the player is on is one of Da'at: 60 to 79.
---@return boolean
function smtvv.large_map.CurrentMapIsDaath() end

---Tells whether the moon's sound plays on this map: 16, 35, 36, 38, 60 to 64, 92 and 101.
---@return boolean
function smtvv.large_map.CurrentMapShouldPlayMoonAgeSE() end

---Tells whether a map is one of Da'at: 60 to 79.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@return boolean
function smtvv.large_map.MapIdIsDaath(mapId) end

---A help for the makers; it does nothing in the retail game.
---@param InLandscape string
---@param InNewMaterial string
function smtvv.large_map.SetLandscapeMaterial_InDevelop(InLandscape, InNewMaterial) end
