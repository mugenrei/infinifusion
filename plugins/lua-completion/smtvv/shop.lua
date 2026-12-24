---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Gustave's goods
---@class smtvv.shop
---@field CheckShopBuyData GameFunction
---@field CheckShopBuyFlag GameFunction
---@field IsShopNewItem GameFunction
smtvv.shop = {}

---Tells whether the shop offers something now, and whether it is new.
---@param BuyTable table a row of the shop's table
---@return table BuyTable
---@return boolean bOpen
---@return boolean bNew
function smtvv.shop.CheckShopBuyData(BuyTable) end

---Tells whether the story is where a row of the shop's table wants it: one of the two start flags is set, or there are none, and the end flag is not.
---@param StartFlag1 integer an event flag that opens it, or 0
---@param StartFlag2 integer another one that opens it, or 0
---@param EndFlag integer the event flag that must not be set, or 0
---@return boolean bOK
function smtvv.shop.CheckShopBuyFlag(StartFlag1, StartFlag2, EndFlag) end

---Tells whether the shop has something the player has not seen.
---@return boolean bNewItem
function smtvv.shop.IsShopNewItem() end
