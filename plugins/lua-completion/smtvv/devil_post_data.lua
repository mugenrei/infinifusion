---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Room for demons, for the makers
---@class smtvv.devil_post_data
---@field DevilPostDataInitialize GameFunction
---@field DevilPostDataLoadToArray GameFunction
---@field DevilPostDataSaveArray GameFunction
smtvv.devil_post_data = {}

---Always gives true in the retail game.
---@return boolean
function smtvv.devil_post_data.DevilPostDataInitialize() end

---Always gives an empty list in the retail game.
---@return string[]
function smtvv.devil_post_data.DevilPostDataLoadToArray() end

---A help for the makers. It writes nothing in the retail game.
---@param Data string[] the lines
---@return boolean
function smtvv.devil_post_data.DevilPostDataSaveArray(Data) end
