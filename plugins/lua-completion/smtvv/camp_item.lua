---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Items in the menu
---@class smtvv.camp_item
---@field CampItem_GetHaveImportantItemId GameFunction
---@field CampItem_GetHaveNormalItemId GameFunction
---@field CampItem_GetHaveRelicItemId GameFunction
---@field CampItem_GetHaveSkillGetItemId GameFunction
---@field CampItem_GetHaveUseItemId GameFunction
---@field CampItem_GetHaveUtsusemiItemId GameFunction
---@field CampItem_GetTabKindMax GameFunction
---@field CampItem_GetUsedCharData GameFunction
---@field CampItem_IsAllEffect GameFunction
---@field CampItem_IsCureItem GameFunction
---@field CampItem_IsPartySel GameFunction
---@field CampItem_IsUse GameFunction
---@field CampItem_Use GameFunction
---@field CampItem_UseAll GameFunction
---@field CanBeUseItemByScene GameFunction
---@field GetItemUseCountPlayer GameFunction
---@field GetItemUseCountPlayerDevil GameFunction
---@field HaveTraportItem GameFunction
---@field IsTraportLocked GameFunction
smtvv.camp_item = {}

---Lists the key items the player has: the items 656 to 855.
---@return integer[]
function smtvv.camp_item.CampItem_GetHaveImportantItemId() end

---Lists the items 1 to 220 the player has.
---@return integer[]
function smtvv.camp_item.CampItem_GetHaveNormalItemId() end

---Lists the relics the player has, from item 616 on.
---@return integer[]
function smtvv.camp_item.CampItem_GetHaveRelicItemId() end

---Lists the items 221 to 310 the player has. These teach a skill.
---@return integer[]
function smtvv.camp_item.CampItem_GetHaveSkillGetItemId() end

---Lists the items the player has that can be used in the menu.
---@return integer[]
function smtvv.camp_item.CampItem_GetHaveUseItemId() end

---Lists the Essences the player has: the items 311 to 615.
---@return integer[]
function smtvv.camp_item.CampItem_GetHaveUtsusemiItemId() end

---Tells how many tabs the item menu has: 3.
---@return integer
function smtvv.camp_item.CampItem_GetTabKindMax() end

---Lists the ones an item would do something for.
---@param ItemId integer the item's number
---@return table[]
function smtvv.camp_item.CampItem_GetUsedCharData(ItemId) end

---Tells whether an item works on the whole party.
---@param ItemId integer the item's number
---@return boolean
function smtvv.camp_item.CampItem_IsAllEffect(ItemId) end

---Tells whether an item heals.
---@param ItemId integer the item's number
---@return boolean
function smtvv.camp_item.CampItem_IsCureItem(ItemId) end

---Tells whether an item asks for whom it is: always yes in the retail game.
---@param ItemId integer the item's number
---@return boolean
function smtvv.camp_item.CampItem_IsPartySel(ItemId) end

---Tells whether an item can be used now: it is one for the menu, there is one, and it would do something for somebody.
---@param ItemId integer the item's number
---@return boolean
function smtvv.camp_item.CampItem_IsUse(ItemId) end

---Uses an item on somebody, or tells what it would do.
---@param ItemId integer the item's number
---@param tarNkmIndex integer the demon's place in the party's data, or -1 for the player
---@param plyType E_PLAYER_TYPE which form of the player
---@param isAll boolean true for the whole party
---@param isCheck boolean true only tells what would happen
---@param Param1 integer
---@return table
function smtvv.camp_item.CampItem_Use(ItemId, tarNkmIndex, plyType, isAll, isCheck, Param1) end

---Uses an item on the whole party, or tells whether it would do anything.
---@param ItemId integer the item's number
---@param isCheck boolean true only tells
---@param Param1 integer
---@return boolean
function smtvv.camp_item.CampItem_UseAll(ItemId, isCheck, Param1) end

---Tells whether an item is one for the menu: its `m_UseScene` says so, or it teaches a skill (221 to 310).
---@param InItemId integer
---@return boolean
function smtvv.camp_item.CanBeUseItemByScene(InItemId) end

---Works out how many of an item the player needs, and what they do together. Nothing is used.
---@param ItemId integer the item's number
---@return table
function smtvv.camp_item.GetItemUseCountPlayer(ItemId) end

---Works out how many of an item a demon needs, and what they do together. Nothing is used.
---@param ItemId integer the item's number
---@param InNkmIndex integer the demon's place in the party's data, 0 to 29
---@return table
function smtvv.camp_item.GetItemUseCountPlayerDevil(ItemId, InNkmIndex) end

---Tells whether the player has a Return Pillar.
---@return boolean
function smtvv.camp_item.HaveTraportItem() end

---Tells whether the story or the map forbids the Return Pillar now.
---@return boolean
function smtvv.camp_item.IsTraportLocked() end
