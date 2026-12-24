---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Calling a Leyline Fount
---@class smtvv.ryuketsu
---@field CallRyuketsu GameFunction
smtvv.ryuketsu = {}

---Starts a Leyline Fount as if the player had used it, from anywhere on its map.
---@param RyuketsuIndex integer `m_Index` of the fount's row in [`smtvv.ryuketsu_data`](https://mugenrei.com/infinifusion/#/game/ryuketsu_data), such as 100 for Tamachi; not the row's own number
---@return boolean Success
function smtvv.ryuketsu.CallRyuketsu(RyuketsuIndex) end
