---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Which battles there are
---@class smtvv.encount_data
---@field GetEncountData GameFunction
---@field GetEncountDataNum GameFunction
---@field GetEncountPackData GameFunction
---@field GetEncountPackData_Dungeon GameFunction
---@field GetEncountPackDataNum GameFunction
---@field GetRandomEncountId GameFunction
---@field GetRandomEncountId_Dungeon GameFunction
---@field ReleaseEncountDataRandomStream GameFunction
---@field SettingEncountDataRandomStream GameFunction
smtvv.encount_data = {}

---Gives a battle: its up to 8 enemies, its music and which battle can follow. [Every field](https://mugenrei.com/infinifusion/#/game/rules/map-demons?id=a-battle-in-the-table)
---@param ID integer the battle's number
---@return table
function smtvv.encount_data.GetEncountData(ID) end

---Tells how many battles there are: 3,001.
---@return integer
function smtvv.encount_data.GetEncountDataNum() end

---Gives a pack: battles with how often each is drawn, and when the pack counts. [Every field](https://mugenrei.com/infinifusion/#/game/rules/map-demons?id=a-pack-in-the-table)
---@param ID integer the pack's number
---@return table
function smtvv.encount_data.GetEncountPackData(ID) end

---Gives the pack of a place on a map, and its number.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@param Index integer the place's number on that map
---@return table
---@return integer packId
function smtvv.encount_data.GetEncountPackData_Dungeon(mapId, Index) end

---Tells how many packs there are: 2,082.
---@return integer
function smtvv.encount_data.GetEncountPackDataNum() end

---Draws a battle from a pack, by how often each is drawn.
---@param pack_id integer the pack's number
---@return integer
function smtvv.encount_data.GetRandomEncountId(pack_id) end

---Draws a battle for a place on a map, or gives -1. A hook can choose another.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@param Index integer the place's number on that map
---@return integer
function smtvv.encount_data.GetRandomEncountId_Dungeon(mapId, Index) end

---Lets the drawing be random again.
function smtvv.encount_data.ReleaseEncountDataRandomStream() end

---Lets the drawing follow a row of random numbers, so that it can be the same again.
---@param RandomStream table the row
function smtvv.encount_data.SettingEncountDataRandomStream(RandomStream) end
