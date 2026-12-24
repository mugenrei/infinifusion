---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Where enemies stand, for the makers
---@class smtvv.encount_post_data
---@field EncountPostDataInitialize GameFunction
---@field EncountPostDataLoadToArray GameFunction
---@field EncountPostDataSaveArray GameFunction
---@field EventEncountPostDataInitialize GameFunction
---@field EventEncountPostDataLoadToArray GameFunction
---@field EventEncountPostDataSaveArray GameFunction
smtvv.encount_post_data = {}

---Always gives true in the retail game.
---@return boolean
function smtvv.encount_post_data.EncountPostDataInitialize() end

---Always gives an empty list in the retail game.
---@return string[]
function smtvv.encount_post_data.EncountPostDataLoadToArray() end

---A help for the makers. It writes nothing in the retail game.
---@param Data string[] the lines
---@return boolean
function smtvv.encount_post_data.EncountPostDataSaveArray(Data) end

---Always gives true in the retail game.
---@return boolean
function smtvv.encount_post_data.EventEncountPostDataInitialize() end

---Always gives an empty list in the retail game.
---@return string[]
function smtvv.encount_post_data.EventEncountPostDataLoadToArray() end

---A help for the makers. It writes nothing in the retail game.
---@param Data string[] the lines
---@return boolean
function smtvv.encount_post_data.EventEncountPostDataSaveArray(Data) end
