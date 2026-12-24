---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Items
---@class smtvv.item_data
---@field CanbeEntryMagatsuhiSkillByGroupId GameFunction
---@field CanbeEntryMagatsuhiSkillByPlayer GameFunction
---@field CanNewIconBeDisplayed GameFunction
---@field DidUseItemInUtsusemi GameFunction
---@field GetAllRelicSellingPrice GameFunction
---@field GetHaveItemNum_Gofu_Amulet GameFunction
---@field GetHaveItemNum_Reifu_Amulet GameFunction
---@field GetImportantItemData GameFunction
---@field GetItemIconIdByItemId GameFunction
---@field GetNewIconPriority GameFunction
---@field GetRelicItemData GameFunction
---@field GetSkillGetItemData GameFunction
---@field GetUseItemData GameFunction
---@field GetUtsusemiItemData GameFunction
---@field ItemDataClearAll GameFunction
---@field ItemDataClearAllByReincarnation GameFunction
---@field ItemDataClearAllByRenewal GameFunction
---@field ItemDataClearOne GameFunction
---@field ItemErase GameFunction
---@field ItemErase_AllRelic GameFunction
---@field ItemGet GameFunction
---@field ItemGetBuyingPrice GameFunction
---@field ItemGetEffectName GameFunction
---@field ItemGetHaveItems GameFunction
---@field ItemGetHaveItems_Battle GameFunction
---@field ItemGetHelpMess GameFunction
---@field ItemGetKind GameFunction
---@field ItemGetMaxNum GameFunction
---@field ItemGetName GameFunction
---@field ItemGetNum GameFunction
---@field ItemGetPriority GameFunction
---@field ItemGetSellingPrice GameFunction
---@field ItemIDIsValid GameFunction
---@field ItemIsFullHave GameFunction
---@field ItemIsGotten GameFunction
---@field ItemIsHave GameFunction
---@field ItemIsHaveAnyItems_Battle GameFunction
---@field ItemIsUseBattle GameFunction
---@field ItemIsUseCamp GameFunction
---@field ItemIsUseTargetNkm GameFunction
---@field ItemIsUseTargetNkmFromData GameFunction
---@field ItemIsUseTargetPlayer GameFunction
---@field ItemIsUseTargetPlayerFromData GameFunction
---@field ResetNewIconSawFlag GameFunction
---@field ResetUseInUtsusemiFlag GameFunction
---@field SetNewIconSawFlag GameFunction
---@field SetUseInUtsusemiFlag GameFunction
---@field UseItemDataGetValue_All GameFunction
---@field UseItemDataGetValue_BuyingPrice GameFunction
---@field UseItemDataGetValue_EtcKind GameFunction
---@field UseItemDataGetValue_GetExp GameFunction
---@field UseItemDataGetValue_HaveMax GameFunction
---@field UseItemDataGetValue_HpRcvPercent GameFunction
---@field UseItemDataGetValue_HpRecovery GameFunction
---@field UseItemDataGetValue_IsNotBuy GameFunction
---@field UseItemDataGetValue_IsNotRelease GameFunction
---@field UseItemDataGetValue_IsUseInfinite GameFunction
---@field UseItemDataGetValue_ItemIcon GameFunction
---@field UseItemDataGetValue_ItemID GameFunction
---@field UseItemDataGetValue_MpRcvPercent GameFunction
---@field UseItemDataGetValue_MpRecovery GameFunction
---@field UseItemDataGetValue_NameSortId GameFunction
---@field UseItemDataGetValue_NkmUseType GameFunction
---@field UseItemDataGetValue_RecBst GameFunction
---@field UseItemDataGetValue_SellingPrice GameFunction
---@field UseItemDataGetValue_SkillNo GameFunction
---@field UseItemDataGetValue_SortId GameFunction
---@field UseItemDataGetValue_UseScene GameFunction
---@field UseItemDataIsRecome GameFunction
---@field UseItemDataIsRecoveryType GameFunction
---@field UtsusemiDevilIDToItemID GameFunction
---@field UtsusemiItemIDToDevilID GameFunction
smtvv.item_data = {}

---Tells whether the party has the Talisman that opens a race's Magatsuhi skill.
---@param InGroupId integer the race's number
---@param InIndex integer the place, from 0; the first needs no Talisman
---@return boolean
function smtvv.item_data.CanbeEntryMagatsuhiSkillByGroupId(InGroupId, InIndex) end

---Tells whether the Nahobino's Magatsuhi skill at a place is there: only the first.
---@param InIndex integer the place, from 0
---@return boolean
function smtvv.item_data.CanbeEntryMagatsuhiSkillByPlayer(InIndex) end

---Tells whether an item shows a "new" sign.
---@param InItemId integer the item's number
---@return boolean
function smtvv.item_data.CanNewIconBeDisplayed(InItemId) end

---Tells whether an Essence was ever used.
---@param InItemId integer the Essence's number
---@return boolean
function smtvv.item_data.DidUseItemInUtsusemi(InItemId) end

---Tells what a shop would pay for all the party's relics.
---@return integer
function smtvv.item_data.GetAllRelicSellingPrice() end

---Counts the Talismans the party has, of the 41 there are (806 to 846).
---@return integer
function smtvv.item_data.GetHaveItemNum_Gofu_Amulet() end

---Counts the Periapts the party has, of the 27 there are (706 to 732).
---@return integer
function smtvv.item_data.GetHaveItemNum_Reifu_Amulet() end

---Gives everything about a key item or a Talisman.
---@param ID integer the item's number, 656 to 855
---@return table
function smtvv.item_data.GetImportantItemData(ID) end

---Tells which icon an item has.
---@param InItemId integer the item's number
---@return integer
function smtvv.item_data.GetItemIconIdByItemId(InItemId) end

---Gives the number the menu sorts by the "new" sign with.
---@param InItemId integer the item's number
---@return integer
function smtvv.item_data.GetNewIconPriority(InItemId) end

---Gives everything about a relic.
---@param ID integer the item's number, 616 to 655 or 856 to 895
---@return table
function smtvv.item_data.GetRelicItemData(ID) end

---Gives everything about an item that teaches a skill. The game has none: 221 to 310 are not used.
---@param ID integer the item's number, 221 to 310
---@return table
function smtvv.item_data.GetSkillGetItemData(ID) end

---Gives everything about an item to use: what it heals, who it is for, prices.
---@param ID integer the item's number, 1 to 220
---@return table
function smtvv.item_data.GetUseItemData(ID) end

---Gives everything about an Essence: whose it is and its price.
---@param ID integer the item's number, 311 to 615
---@return table
function smtvv.item_data.GetUtsusemiItemData(ID) end

---Takes every item from the party.
function smtvv.item_data.ItemDataClearAll() end

---Takes the items that do not come along into a new game of the kind that starts over.
function smtvv.item_data.ItemDataClearAllByReincarnation() end

---Takes every item from the party, but remembers which Essences it had. A new game of one kind starts with it.
function smtvv.item_data.ItemDataClearAllByRenewal() end

---Takes all of an item from the party, as if it had never got it.
---@param ID integer the item's number
function smtvv.item_data.ItemDataClearOne(ID) end

---Takes an item from the party.
---@param ID integer the item's number
---@param Num integer how many
function smtvv.item_data.ItemErase(ID, Num) end

---Takes every relic from the party. The game does it as a new game begins, after it paid for them.
function smtvv.item_data.ItemErase_AllRelic() end

---Gives the party an item.
---@param ID integer the item's number
---@param Num integer how many
function smtvv.item_data.ItemGet(ID, Num) end

---Tells what an item costs in a shop, with the discount of the Miracle for it.
---@param ID integer the item's number
---@return integer
function smtvv.item_data.ItemGetBuyingPrice(ID) end

---Gives the name of the effect the game shows when an item is used, such as `sk_900`.
---@param ID integer the item's number
---@return string
function smtvv.item_data.ItemGetEffectName(ID) end

---Lists the numbers of the items the party has.
---@return integer[]
function smtvv.item_data.ItemGetHaveItems() end

---Lists the numbers of the items the party can use in a battle, in the order of the player's option.
---@param sortType E_OPTION_CONTENT_ITEM_PRIORITIZE_TYPE what comes first: healing, attack, support or the special ones
---@return integer[]
function smtvv.item_data.ItemGetHaveItems_Battle(sortType) end

---Gives an item's explanation in the player's language.
---@param ID integer the item's number
---@return string
function smtvv.item_data.ItemGetHelpMess(ID) end

---Tells what kind of item it is: to use, an Essence, a relic, a key item.
---@param ID integer the item's number
---@return E_ITEM_KIND
function smtvv.item_data.ItemGetKind(ID) end

---Tells how many of an item the party can carry.
---@param ID integer the item's number
---@return integer
function smtvv.item_data.ItemGetMaxNum(ID) end

---Gives an item's name in the player's language.
---@param ID integer the item's number
---@return string
function smtvv.item_data.ItemGetName(ID) end

---Tells how many of an item the party has.
---@param ID integer the item's number
---@return integer
function smtvv.item_data.ItemGetNum(ID) end

---Gives the number the game sorts kinds of items by.
---@param ID integer the item's number
---@return integer
function smtvv.item_data.ItemGetPriority(ID) end

---Tells what a shop pays for an item.
---@param ID integer the item's number
---@return integer
function smtvv.item_data.ItemGetSellingPrice(ID) end

---Tells whether a number can be an item: 1 to 895.
---@param ID integer the item's number
---@return boolean
function smtvv.item_data.ItemIDIsValid(ID) end

---Tells whether the party can carry no more of an item.
---@param ID integer the item's number
---@return boolean
function smtvv.item_data.ItemIsFullHave(ID) end

---Tells whether the party ever got an item, even if it is gone now.
---@param ID integer the item's number
---@return boolean
function smtvv.item_data.ItemIsGotten(ID) end

---Tells whether the party has an item.
---@param ID integer the item's number
---@return boolean
function smtvv.item_data.ItemIsHave(ID) end

---Tells whether the party has anything to use in a battle.
---@return boolean
function smtvv.item_data.ItemIsHaveAnyItems_Battle() end

---Tells whether an item can be used in a battle.
---@param ID integer the item's number
---@return boolean
function smtvv.item_data.ItemIsUseBattle(ID) end

---Tells whether an item can be used outside a battle.
---@param ID integer the item's number
---@return boolean
function smtvv.item_data.ItemIsUseCamp(ID) end

---Tells whether an item can be used on a demon.
---@param ID integer the item's number
---@return boolean
function smtvv.item_data.ItemIsUseTargetNkm(ID) end

---Tells whether an item can be used on a demon, from its data.
---@param Data table from `GetUseItemData`
---@return boolean
function smtvv.item_data.ItemIsUseTargetNkmFromData(Data) end

---Tells whether an item can be used on the Nahobino.
---@param ID integer the item's number
---@return boolean
function smtvv.item_data.ItemIsUseTargetPlayer(ID) end

---Tells whether an item can be used on the Nahobino, from its data.
---@param Data table from `GetUseItemData`
---@return boolean
function smtvv.item_data.ItemIsUseTargetPlayerFromData(Data) end

---Gives an item its "new" sign back.
---@param InItemId integer the item's number
---@return boolean
function smtvv.item_data.ResetNewIconSawFlag(InItemId) end

---Forgets that an Essence was used.
---@param InItemId integer the Essence's number, 311 to 615
---@return boolean
function smtvv.item_data.ResetUseInUtsusemiFlag(InItemId) end

---Notes that the player saw an item, so it loses its "new" sign.
---@param InItemId integer the item's number
---@return boolean
function smtvv.item_data.SetNewIconSawFlag(InItemId) end

---Notes that an Essence was used.
---@param InItemId integer the Essence's number, 311 to 615
---@return boolean
function smtvv.item_data.SetUseInUtsusemiFlag(InItemId) end

---Reads `m_All` from an item's data: whether it works on everyone.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_All(Data) end

---Reads `m_BuyingPrice` from an item's data: what it costs.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_BuyingPrice(Data) end

---Reads `m_Kind` from an item's data: its kind.
---@param Data table from `GetUseItemData`
---@return E_ITEM_KIND
function smtvv.item_data.UseItemDataGetValue_EtcKind(Data) end

---Reads `m_GetExp` from an item's data: the experience it gives.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_GetExp(Data) end

---Reads `m_HaveMax` from an item's data: how many the party can carry.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_HaveMax(Data) end

---Reads `m_HPRcvPercent` from an item's data: the part of the HP it gives back, in percent.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_HpRcvPercent(Data) end

---Reads `m_HPRecovery` from an item's data: the HP it gives back.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_HpRecovery(Data) end

---Reads `m_IsNotBuy` from an item's data: whether it cannot be bought.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_IsNotBuy(Data) end

---Reads `m_IsNotRelease` from an item's data: whether it cannot be sold.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_IsNotRelease(Data) end

---Reads `m_IsUseInfinite` from an item's data: whether it is never used up.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_IsUseInfinite(Data) end

---Reads `m_ItemIcon` from an item's data: its icon.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_ItemIcon(Data) end

---Reads `m_ItemID` from an item's data: its number.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_ItemID(Data) end

---Reads `m_MPRcvPercent` from an item's data: the part of the MP it gives back, in percent.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_MpRcvPercent(Data) end

---Reads `m_MPRecovery` from an item's data: the MP it gives back.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_MpRecovery(Data) end

---Reads `m_NameSortId` from an item's data: its place by name.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_NameSortId(Data) end

---Reads `m_NkmUseType` from an item's data: how a demon can use it.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_NkmUseType(Data) end

---Reads `m_RecBst` from an item's data: what it cures: 1 brings back who has fallen, 100 cures every ailment.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_RecBst(Data) end

---Reads `m_SellingPrice` from an item's data: what a shop pays for it.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_SellingPrice(Data) end

---Reads `m_SkillId` from an item's data: the skill it does, or 0.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_SkillNo(Data) end

---Reads `m_SortId` from an item's data: its place in the menu.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_SortId(Data) end

---Reads `m_UseScene` from an item's data: where it can be used.
---@param Data table from `GetUseItemData`
---@return integer
function smtvv.item_data.UseItemDataGetValue_UseScene(Data) end

---Tells whether an item brings the fallen back.
---@param Data table from `GetUseItemData`
---@return boolean
function smtvv.item_data.UseItemDataIsRecome(Data) end

---Tells whether an item heals HP, MP or an ailment.
---@param Data table from `GetUseItemData`
---@return boolean
function smtvv.item_data.UseItemDataIsRecoveryType(Data) end

---Finds a demon's Essence.
---@param DevilID integer the kind of demon, by its number
---@return integer
function smtvv.item_data.UtsusemiDevilIDToItemID(DevilID) end

---Tells whose Essence an item is.
---@param ItemId integer the item's number
---@return integer
function smtvv.item_data.UtsusemiItemIDToDevilID(ItemId) end
