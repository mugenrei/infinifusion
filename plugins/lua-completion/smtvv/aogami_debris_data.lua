---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Aogami husks
---@class smtvv.aogami_debris_data
---@field GetAogamiDebrisData GameFunction
---@field GetAogamiDebrisData_FromTableIndex GameFunction
---@field GetAogamiDebrisTableIndex GameFunction
---@field GetAogamiDebrisTableMax GameFunction
smtvv.aogami_debris_data = {}

---Gives a husk of a map: its item and how long it takes until it can be used again.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@param Index integer the husk's number on that map
---@return table
function smtvv.aogami_debris_data.GetAogamiDebrisData(mapId, Index) end

---Gives a husk by its number.
---@param tableIndex integer the husk's number, from 0
---@return table
function smtvv.aogami_debris_data.GetAogamiDebrisData_FromTableIndex(tableIndex) end

---Tells a husk's number, or -1.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@param Index integer the husk's number on that map
---@return integer
function smtvv.aogami_debris_data.GetAogamiDebrisTableIndex(mapId, Index) end

---Tells how many husks there are: 15.
---@return integer
function smtvv.aogami_debris_data.GetAogamiDebrisTableMax() end
