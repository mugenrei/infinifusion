---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Demon navigators and what they find
---@class smtvv.navi_devil_data
---@field ConvertNaviDevilGimmickActors GameFunction
---@field GetNaviDevilData GameFunction
---@field GetNaviDevilData_FromDevilID GameFunction
---@field GetNaviDevilData_FromEnum GameFunction
---@field GetNaviDevilDataMax GameFunction
---@field GetNaviDevilGimmickData GameFunction
---@field GetNaviDevilGimmickData_FromID GameFunction
---@field GetNaviDevilGimmickDataMax GameFunction
---@field GetNaviDevilGimmickUniqueSaveID GameFunction
smtvv.navi_devil_data = {}

---Sorts the hidden places of a map by their kind.
---@param pActorList string[] the places
---@param categoryList integer[] the kind of each
---@return table[] Out
function smtvv.navi_devil_data.ConvertNaviDevilGimmickActors(pActorList, categoryList) end

---Gives the data of a demon navigator.
---@param Index integer its number, 1 to 25
---@return table
function smtvv.navi_devil_data.GetNaviDevilData(Index) end

---Gives the data of the demon navigator of a kind of demon. All 0 when it is none.
---@param DevilID integer the kind of demon, by its number
---@return table
function smtvv.navi_devil_data.GetNaviDevilData_FromDevilID(DevilID) end

---Gives the data of a demon navigator: its kind of demon, the kind of places it finds, the event flag it needs, its extra chance of items.
---@param devilEnum E_NAVI_DEVIL which one, such as `"E_NAVI_DEVIL_DEV059_PIXIE"`
---@return table
function smtvv.navi_devil_data.GetNaviDevilData_FromEnum(devilEnum) end

---Tells how many demon navigators the table has, with an empty one at 0: 26.
---@return integer
function smtvv.navi_devil_data.GetNaviDevilDataMax() end

---Gives the data of a hidden place: what is found there, and which battle may wait.
---@param Index integer the place's row in the table, from 0
---@return table
function smtvv.navi_devil_data.GetNaviDevilGimmickData(Index) end

---Gives the data of a hidden place on a map, and its row in the table.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@param Index integer the place's number on that map
---@param excavateType integer the kind of place
---@param nowNavi integer the demon navigator that is there
---@return table
---@return integer tableIndex
function smtvv.navi_devil_data.GetNaviDevilGimmickData_FromID(mapId, Index, excavateType, nowNavi) end

---Tells how many hidden places the table has: 2,087.
---@return integer
function smtvv.navi_devil_data.GetNaviDevilGimmickDataMax() end

---Tells the number under which the save remembers a hidden place, or -1 when it comes back.
---@param tableIndex integer the place's row in the table, from 0
---@return integer
function smtvv.navi_devil_data.GetNaviDevilGimmickUniqueSaveID(tableIndex) end
