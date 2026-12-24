---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Making the table of signs on the map
---@class smtvv.minimap_icon_table
---@field OutputMinimapIconTableCSV GameFunction
---@field SetMinimapIconTableRowFromHelper GameFunction
---@field SetMinimapIconTableRowFromHelperLocation GameFunction
smtvv.minimap_icon_table = {}

---Writes the table into a file. The makers' menu used it.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@param AreaId integer the area's number on that map, from 0
---@param InObjects string[] the things on the map
---@param PostFix string what is added to the file's name
function smtvv.minimap_icon_table.OutputMinimapIconTableCSV(mapId, AreaId, InObjects, PostFix) end

---Makes a row for a thing on the map. The makers built the table with it.
---@param Actor string the thing
---@param Helper table what is known about it
---@return table OutRow
function smtvv.minimap_icon_table.SetMinimapIconTableRowFromHelper(Actor, Helper) end

---Makes a row for a place on the map. The makers built the table with it.
---@param Location table the place
---@param Helper table what is known about it
---@return table OutRow
function smtvv.minimap_icon_table.SetMinimapIconTableRowFromHelperLocation(Location, Helper) end
