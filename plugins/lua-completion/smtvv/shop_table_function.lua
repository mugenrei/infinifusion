---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The tables of Gustave's shop
---@class smtvv.shop_table_function
---@field GetShopBuyTable GameFunction
---@field GetShopBuyTable_BySortID GameFunction
---@field GetShopBuyTableMax GameFunction
---@field GetShopMimanItemTable GameFunction
---@field GetShopMimanItemTableMax GameFunction
---@field IsExistItemInShop GameFunction
smtvv.shop_table_function = {}

---Gives a row of what the shop sells: the item, and the event flags from which and until when.
---@param Index integer the row, from 0
---@return table
function smtvv.shop_table_function.GetShopBuyTable(Index) end

---Gives a row of what the shop sells by its place in the list.
---@param InSortID integer the place
---@return table
function smtvv.shop_table_function.GetShopBuyTable_BySortID(InSortID) end

---Tells how many rows the shop's table has: 116.
---@return integer
function smtvv.shop_table_function.GetShopBuyTableMax() end

---Gives a reward for Miman: how many Miman it needs, and the items.
---@param Index integer the reward's number
---@return table
function smtvv.shop_table_function.GetShopMimanItemTable(Index) end

---Tells how many rewards for Miman there are, with an empty one at 0: 40.
---@return integer
function smtvv.shop_table_function.GetShopMimanItemTableMax() end

---Tells whether the shop sells an item now.
---@param ItemId integer the item's number
---@return boolean
function smtvv.shop_table_function.IsExistItemInShop(ItemId) end
