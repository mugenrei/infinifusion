---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Gustave's shop in the save
---@class smtvv.facility_shop
---@field CheckShopFirstFlag GameFunction
---@field CheckShopMimanRewardFlag GameFunction
---@field CheckShopNewItemFlag GameFunction
---@field CheckShopRelicEvent GameFunction
---@field ClearShopCommonFlag GameFunction
---@field ClearShopMimanRewardFlag GameFunction
---@field ClearShopNewItemFlag GameFunction
---@field GetShopSaveData GameFunction
---@field IsOpenShopMimanRewardMenu GameFunction
---@field LotShopEnterMessage GameFunction
---@field LotShopExitMessage GameFunction
---@field SetShopFirstFlag GameFunction
---@field SetShopMimanRewardFlag GameFunction
---@field SetShopNewItemFlag GameFunction
---@field SetShopRelicEventFlag GameFunction
smtvv.facility_shop = {}

---Tells whether the player was in the shop before.
---@return boolean
function smtvv.facility_shop.CheckShopFirstFlag() end

---Tells whether a reward for Miman was taken.
---@param ID integer the reward's number
---@return boolean
function smtvv.facility_shop.CheckShopMimanRewardFlag(ID) end

---Tells whether the player has seen something in the shop. What was not seen has the "new" sign.
---@param ItemId integer the item's number
---@return boolean
function smtvv.facility_shop.CheckShopNewItemFlag(ItemId) end

---Tells whether Gustave still has to explain that he buys relics: you have one, and he has not done it yet.
---@return boolean
function smtvv.facility_shop.CheckShopRelicEvent() end

---Lets the shop forget its other marks.
function smtvv.facility_shop.ClearShopCommonFlag() end

---Lets the shop forget which rewards for Miman were taken.
function smtvv.facility_shop.ClearShopMimanRewardFlag() end

---Lets the shop forget what the player has seen.
function smtvv.facility_shop.ClearShopNewItemFlag() end

---Gives everything the shop remembers.
---@return table
function smtvv.facility_shop.GetShopSaveData() end

---Tells whether the shop offers rewards for Miman: after the first Miman was found.
---@return boolean
function smtvv.facility_shop.IsOpenShopMimanRewardMenu() end

---Draws which greeting Gustave says, a whole number between two.
---@param Min integer the lowest
---@param Max integer the highest
---@return integer
function smtvv.facility_shop.LotShopEnterMessage(Min, Max) end

---Draws which farewell Gustave says, a whole number between two.
---@param Min integer the lowest
---@param Max integer the highest
---@return integer
function smtvv.facility_shop.LotShopExitMessage(Min, Max) end

---Sets whether the player was in the shop before.
---@param sw boolean true for yes
function smtvv.facility_shop.SetShopFirstFlag(sw) end

---Sets whether a reward for Miman was taken. It does not give the reward.
---@param ID integer the reward's number
---@param sw boolean true for taken
function smtvv.facility_shop.SetShopMimanRewardFlag(ID, sw) end

---Sets whether the player has seen something in the shop.
---@param ItemId integer the item's number
---@param sw boolean true for seen
function smtvv.facility_shop.SetShopNewItemFlag(ItemId, sw) end

---Sets whether Gustave has explained that he buys relics.
---@param sw boolean true for yes
function smtvv.facility_shop.SetShopRelicEventFlag(sw) end
