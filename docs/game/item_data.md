# Items

`smtvv.item_data`, the game's `BPL_ItemData`.

What the party has and everything about each item. An item's number tells what it is: 1 to 220 can be used, 311 to 615 are Essences, 616 to 655 and 856 to 895 are relics, 656 to 855 are key items and Talismans ([the list](../ids/items.md)).

| Function | What it does |
| --- | --- |
| [`CanbeEntryMagatsuhiSkillByGroupId`](#canbeentrymagatsuhiskillbygroupid) | Tells whether the party has the Talisman that opens a race's Magatsuhi skill. |
| [`CanbeEntryMagatsuhiSkillByPlayer`](#canbeentrymagatsuhiskillbyplayer) | Tells whether the Nahobino's Magatsuhi skill at a place is there: only the first. |
| [`CanNewIconBeDisplayed`](#cannewiconbedisplayed) | Tells whether an item shows a "new" sign. |
| [`DidUseItemInUtsusemi`](#diduseiteminutsusemi) | Tells whether an Essence was ever used. |
| [`GetAllRelicSellingPrice`](#getallrelicsellingprice) | Tells what a shop would pay for all the party's relics. |
| [`GetHaveItemNum_Gofu_Amulet`](#gethaveitemnum_gofu_amulet) | Counts the Talismans the party has, of the 41 there are (806 to 846). |
| [`GetHaveItemNum_Reifu_Amulet`](#gethaveitemnum_reifu_amulet) | Counts the Periapts the party has, of the 27 there are (706 to 732). |
| [`GetImportantItemData`](#getimportantitemdata) | Gives everything about a key item or a Talisman. |
| [`GetItemIconIdByItemId`](#getitemiconidbyitemid) | Tells which icon an item has. |
| [`GetNewIconPriority`](#getnewiconpriority) | Gives the number the menu sorts by the "new" sign with. |
| [`GetRelicItemData`](#getrelicitemdata) | Gives everything about a relic. |
| [`GetSkillGetItemData`](#getskillgetitemdata) | Gives everything about an item that teaches a skill. The game has none: 221 to 310 are not used. |
| [`GetUseItemData`](#getuseitemdata) | Gives everything about an item to use: what it heals, who it is for, prices. |
| [`GetUtsusemiItemData`](#getutsusemiitemdata) | Gives everything about an Essence: whose it is and its price. |
| [`ItemDataClearAll`](#itemdataclearall) | Takes every item from the party. |
| [`ItemDataClearAllByReincarnation`](#itemdataclearallbyreincarnation) | Takes the items that do not come along into a new game of the kind that starts over. |
| [`ItemDataClearAllByRenewal`](#itemdataclearallbyrenewal) | Takes every item from the party, but remembers which Essences it had. A new game of one kind starts with it. |
| [`ItemDataClearOne`](#itemdataclearone) | Takes all of an item from the party, as if it had never got it. |
| [`ItemErase`](#itemerase) | Takes an item from the party. |
| [`ItemErase_AllRelic`](#itemerase_allrelic) | Takes every relic from the party. The game does it as a new game begins, after it paid for them. |
| [`ItemGet`](#itemget) | Gives the party an item. |
| [`ItemGetBuyingPrice`](#itemgetbuyingprice) | Tells what an item costs in a shop, with the discount of the Miracle for it. |
| [`ItemGetEffectName`](#itemgeteffectname) | Gives the name of the effect the game shows when an item is used, such as `sk_900`. |
| [`ItemGetHaveItems`](#itemgethaveitems) | Lists the numbers of the items the party has. |
| [`ItemGetHaveItems_Battle`](#itemgethaveitems_battle) | Lists the numbers of the items the party can use in a battle, in the order of the player's option. |
| [`ItemGetHelpMess`](#itemgethelpmess) | Gives an item's explanation in the player's language. |
| [`ItemGetKind`](#itemgetkind) | Tells what kind of item it is: to use, an Essence, a relic, a key item. |
| [`ItemGetMaxNum`](#itemgetmaxnum) | Tells how many of an item the party can carry. |
| [`ItemGetName`](#itemgetname) | Gives an item's name in the player's language. |
| [`ItemGetNum`](#itemgetnum) | Tells how many of an item the party has. |
| [`ItemGetPriority`](#itemgetpriority) | Gives the number the game sorts kinds of items by. |
| [`ItemGetSellingPrice`](#itemgetsellingprice) | Tells what a shop pays for an item. |
| [`ItemIDIsValid`](#itemidisvalid) | Tells whether a number can be an item: 1 to 895. |
| [`ItemIsFullHave`](#itemisfullhave) | Tells whether the party can carry no more of an item. |
| [`ItemIsGotten`](#itemisgotten) | Tells whether the party ever got an item, even if it is gone now. |
| [`ItemIsHave`](#itemishave) | Tells whether the party has an item. |
| [`ItemIsHaveAnyItems_Battle`](#itemishaveanyitems_battle) | Tells whether the party has anything to use in a battle. |
| [`ItemIsUseBattle`](#itemisusebattle) | Tells whether an item can be used in a battle. |
| [`ItemIsUseCamp`](#itemisusecamp) | Tells whether an item can be used outside a battle. |
| [`ItemIsUseTargetNkm`](#itemisusetargetnkm) | Tells whether an item can be used on a demon. |
| [`ItemIsUseTargetNkmFromData`](#itemisusetargetnkmfromdata) | Tells whether an item can be used on a demon, from its data. |
| [`ItemIsUseTargetPlayer`](#itemisusetargetplayer) | Tells whether an item can be used on the Nahobino. |
| [`ItemIsUseTargetPlayerFromData`](#itemisusetargetplayerfromdata) | Tells whether an item can be used on the Nahobino, from its data. |
| [`ResetNewIconSawFlag`](#resetnewiconsawflag) | Gives an item its "new" sign back. |
| [`ResetUseInUtsusemiFlag`](#resetuseinutsusemiflag) | Forgets that an Essence was used. |
| [`SetNewIconSawFlag`](#setnewiconsawflag) | Notes that the player saw an item, so it loses its "new" sign. |
| [`SetUseInUtsusemiFlag`](#setuseinutsusemiflag) | Notes that an Essence was used. |
| [`UseItemDataGetValue_All`](#useitemdatagetvalue_all) | Reads `m_All` from an item's data: whether it works on everyone. |
| [`UseItemDataGetValue_BuyingPrice`](#useitemdatagetvalue_buyingprice) | Reads `m_BuyingPrice` from an item's data: what it costs. |
| [`UseItemDataGetValue_EtcKind`](#useitemdatagetvalue_etckind) | Reads `m_Kind` from an item's data: its kind. |
| [`UseItemDataGetValue_GetExp`](#useitemdatagetvalue_getexp) | Reads `m_GetExp` from an item's data: the experience it gives. |
| [`UseItemDataGetValue_HaveMax`](#useitemdatagetvalue_havemax) | Reads `m_HaveMax` from an item's data: how many the party can carry. |
| [`UseItemDataGetValue_HpRcvPercent`](#useitemdatagetvalue_hprcvpercent) | Reads `m_HPRcvPercent` from an item's data: the part of the HP it gives back, in percent. |
| [`UseItemDataGetValue_HpRecovery`](#useitemdatagetvalue_hprecovery) | Reads `m_HPRecovery` from an item's data: the HP it gives back. |
| [`UseItemDataGetValue_IsNotBuy`](#useitemdatagetvalue_isnotbuy) | Reads `m_IsNotBuy` from an item's data: whether it cannot be bought. |
| [`UseItemDataGetValue_IsNotRelease`](#useitemdatagetvalue_isnotrelease) | Reads `m_IsNotRelease` from an item's data: whether it cannot be sold. |
| [`UseItemDataGetValue_IsUseInfinite`](#useitemdatagetvalue_isuseinfinite) | Reads `m_IsUseInfinite` from an item's data: whether it is never used up. |
| [`UseItemDataGetValue_ItemIcon`](#useitemdatagetvalue_itemicon) | Reads `m_ItemIcon` from an item's data: its icon. |
| [`UseItemDataGetValue_ItemID`](#useitemdatagetvalue_itemid) | Reads `m_ItemID` from an item's data: its number. |
| [`UseItemDataGetValue_MpRcvPercent`](#useitemdatagetvalue_mprcvpercent) | Reads `m_MPRcvPercent` from an item's data: the part of the MP it gives back, in percent. |
| [`UseItemDataGetValue_MpRecovery`](#useitemdatagetvalue_mprecovery) | Reads `m_MPRecovery` from an item's data: the MP it gives back. |
| [`UseItemDataGetValue_NameSortId`](#useitemdatagetvalue_namesortid) | Reads `m_NameSortId` from an item's data: its place by name. |
| [`UseItemDataGetValue_NkmUseType`](#useitemdatagetvalue_nkmusetype) | Reads `m_NkmUseType` from an item's data: how a demon can use it. |
| [`UseItemDataGetValue_RecBst`](#useitemdatagetvalue_recbst) | Reads `m_RecBst` from an item's data: what it cures: 1 brings back who has fallen, 100 cures every ailment. |
| [`UseItemDataGetValue_SellingPrice`](#useitemdatagetvalue_sellingprice) | Reads `m_SellingPrice` from an item's data: what a shop pays for it. |
| [`UseItemDataGetValue_SkillNo`](#useitemdatagetvalue_skillno) | Reads `m_SkillId` from an item's data: the skill it does, or 0. |
| [`UseItemDataGetValue_SortId`](#useitemdatagetvalue_sortid) | Reads `m_SortId` from an item's data: its place in the menu. |
| [`UseItemDataGetValue_UseScene`](#useitemdatagetvalue_usescene) | Reads `m_UseScene` from an item's data: where it can be used. |
| [`UseItemDataIsRecome`](#useitemdataisrecome) | Tells whether an item brings the fallen back. |
| [`UseItemDataIsRecoveryType`](#useitemdataisrecoverytype) | Tells whether an item heals HP, MP or an ailment. |
| [`UtsusemiDevilIDToItemID`](#utsusemidevilidtoitemid) | Finds a demon's Essence. |
| [`UtsusemiItemIDToDevilID`](#utsusemiitemidtodevilid) | Tells whose Essence an item is. |

### CanbeEntryMagatsuhiSkillByGroupId

Tells whether the party has the Talisman that opens a race's Magatsuhi skill.

```lua
smtvv.item_data.CanbeEntryMagatsuhiSkillByGroupId(InGroupId: integer, InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InGroupId` | integer | the race's number |
| `InIndex` | integer | the place, from 0; the first needs no Talisman |

**Gives** boolean

In the game: `CanbeEntryMagatsuhiSkillByGroupId(1, 1)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CanbeEntryMagatsuhiSkillByPlayer

Tells whether the Nahobino's Magatsuhi skill at a place is there: only the first.

```lua
smtvv.item_data.CanbeEntryMagatsuhiSkillByPlayer(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place, from 0 |

**Gives** boolean

In the game: `CanbeEntryMagatsuhiSkillByPlayer(1)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CanNewIconBeDisplayed

Tells whether an item shows a "new" sign.

```lua
smtvv.item_data.CanNewIconBeDisplayed(InItemId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InItemId` | integer | the item's number |

**Gives** boolean

In the game: `CanNewIconBeDisplayed(1)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### DidUseItemInUtsusemi

Tells whether an Essence was ever used.

```lua
smtvv.item_data.DidUseItemInUtsusemi(InItemId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InItemId` | integer | the Essence's number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleTargetDevilInfoActor`.

*Read in its code. From the game's own Blueprints that use it.*

### GetAllRelicSellingPrice

Tells what a shop would pay for all the party's relics.

```lua
smtvv.item_data.GetAllRelicSellingPrice() -> integer
```

**Gives** integer

In the game: `GetAllRelicSellingPrice()` gave `0` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetHaveItemNum_Gofu_Amulet

Counts the Talismans the party has, of the 41 there are (806 to 846).

```lua
smtvv.item_data.GetHaveItemNum_Gofu_Amulet() -> integer
```

**Gives** integer

In the game: `GetHaveItemNum_Gofu_Amulet()` gave `36` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `WB_AchievementCounterLog`, `BPL_TutorialWindowCtrl2`, `BP_TutorialWindowCtrl2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetHaveItemNum_Reifu_Amulet

Counts the Periapts the party has, of the 27 there are (706 to 732).

```lua
smtvv.item_data.GetHaveItemNum_Reifu_Amulet() -> integer
```

**Gives** integer

In the game: `GetHaveItemNum_Reifu_Amulet()` gave `19` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `WB_AchievementCounterLog`, `BPL_TutorialWindowCtrl2`, `BP_TutorialWindowCtrl2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetImportantItemData

Gives everything about a key item or a Talisman.

```lua
smtvv.item_data.GetImportantItemData(ID: integer) -> ImportantItemData
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number, 656 to 855 |

**Gives** [ImportantItemData](structs.md#importantitemdata)

In the game: `GetImportantItemData(1)` gave `{m_HaveMax = 0, m_ItemID = 0, m_ItemKind = 0, m_NameSortId = 0, m_SortId = 0, m_UseGroupMagatsuhiSkill = 0}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetItemIconIdByItemId

Tells which icon an item has.

```lua
smtvv.item_data.GetItemIconIdByItemId(InItemId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InItemId` | integer | the item's number |

**Gives** integer

In the game: `GetItemIconIdByItemId(1)` gave `10` on the map and in a battle

**Called by** 7 functions of the game's Blueprints, among them `BattleSkillActionBase`, `BattleCommand`, `WB_BtlListMenuPart`, `WB_CampItemList`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNewIconPriority

Gives the number the menu sorts by the "new" sign with.

```lua
smtvv.item_data.GetNewIconPriority(InItemId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InItemId` | integer | the item's number |

**Gives** integer

In the game: `GetNewIconPriority(1)` gave `1` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### GetRelicItemData

Gives everything about a relic.

```lua
smtvv.item_data.GetRelicItemData(ID: integer) -> RelicItemData
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number, 616 to 655 or 856 to 895 |

**Gives** [RelicItemData](structs.md#relicitemdata)

In the game: `GetRelicItemData(1)` gave `{m_CreationModePrice = 0, m_ItemID = 0, m_ItemKind = 0, m_NameSortId = 0, m_SellingPrice = 0, m_SortId = 0}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSkillGetItemData

Gives everything about an item that teaches a skill. The game has none: 221 to 310 are not used.

```lua
smtvv.item_data.GetSkillGetItemData(ID: integer) -> SkillGetItemData
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number, 221 to 310 |

**Gives** [SkillGetItemData](structs.md#skillgetitemdata)

In the game: `GetSkillGetItemData(1)` gave `{m_BuyingPrice = 0, m_HaveMax = 0, m_ItemID = -1, m_Kind = 0, m_LerningSkillID = 0, m_NameSortId = 0, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetUseItemData

Gives everything about an item to use: what it heals, who it is for, prices.

```lua
smtvv.item_data.GetUseItemData(ID: integer) -> UseItemData
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number, 1 to 220 |

**Gives** a table such as `{ m_HPRcvPercent = 35, m_BuyingPrice = 100, ... }`; an empty one for any other number

> [!WARNING]
> It is a copy. To change an item, change its record in `Item/ItemTable` with [`smtvv.tbcr`](../TBCR-SERVICES.md#tables-without-names).

In the game: `GetUseItemData(1)` gave `{m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, m_BuyingPrice = 100, m_GetExp = 0, m_GodParameter = 0, …` on the map and in a battle

**Called by** 16 functions of the game's Blueprints, among them `BattleSkillActionBase`, `BattleCharAction`, `BattleCommand`, `BattleTargetSelect`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetUtsusemiItemData

Gives everything about an Essence: whose it is and its price.

```lua
smtvv.item_data.GetUtsusemiItemData(ID: integer) -> UtsusemiItemData
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number, 311 to 615 |

**Gives** [UtsusemiItemData](structs.md#utsusemiitemdata)

In the game: `GetUtsusemiItemData(1)` gave `{m_BuyingPrice = 0, m_DevilID = 0, m_ItemID = 0, m_NameSortId = 0, m_ShopListId = 0, m_SortId = 0}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### ItemDataClearAll

Takes every item from the party.

```lua
smtvv.item_data.ItemDataClearAll()
```

> [!WARNING]
> The key items go too, and saving makes it last.

**Called by** 77 functions of the game's Blueprints, among them `BP_CampDebug_ItemLoseAll`, `BP_DebugGameSetUp_SQ001`, `BP_DebugGameSetUp_SQ002`, `BP_DebugGameSetUp_SQ003`.

*From the game's own Blueprints that use it.*

### ItemDataClearAllByReincarnation

Takes the items that do not come along into a new game of the kind that starts over.

```lua
smtvv.item_data.ItemDataClearAllByReincarnation()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ItemDataClearAllByRenewal

Takes every item from the party, but remembers which Essences it had. A new game of one kind starts with it.

```lua
smtvv.item_data.ItemDataClearAllByRenewal()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ItemDataClearOne

Takes all of an item from the party, as if it had never got it.

```lua
smtvv.item_data.ItemDataClearOne(ID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |

**Called by** 4 functions of the game's Blueprints, in `BP_CampDebug_ItemLoseAll`, `BP_CampDebug_UseItemNumber`, `MM_M060_EM2330`, `MM_M061_EM2220`.

*Read in its code. From the game's own Blueprints that use it.*

### ItemErase

Takes an item from the party.

```lua
smtvv.item_data.ItemErase(ID: integer, Num: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |
| `Num` | integer | how many |

**Called by** 57 functions of the game's Blueprints, among them `BP_TalkCtrl`, `BP_EventScript`, `MM_M062_EM0050`, `MM_M062_E2305`.

*From the game's own Blueprints that use it.*

### ItemErase_AllRelic

Takes every relic from the party. The game does it as a new game begins, after it paid for them.

```lua
smtvv.item_data.ItemErase_AllRelic()
```

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

**See** [`GetAllRelicSellingPrice`](#getallrelicsellingprice)

*Read in its code. From the game's own Blueprints that use it.*

### ItemGet

Gives the party an item.

```lua
smtvv.item_data.ItemGet(ID: integer, Num: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |
| `Num` | integer | how many |

```lua
smtvv.item_data.ItemGet(1, 5)
```

**Called by** 147 functions of the game's Blueprints, among them `BP_TalkCtrl`, `BP_CampDebug_ItemGetAll`, `BP_CampDebug_UseItemNumber`, `BP_DebugGameSetUp_FreePlay`.

**See** [`ItemErase`](#itemerase), [`ItemGetNum`](#itemgetnum)

*From the game's own Blueprints that use it.*

### ItemGetBuyingPrice

Tells what an item costs in a shop, with the discount of the Miracle for it.

```lua
smtvv.item_data.ItemGetBuyingPrice(ID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |

**Gives** integer

In the game: `ItemGetBuyingPrice(1)` gave `100` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_ShopCtrl2`, `WB_ShopItemSlot2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ItemGetEffectName

Gives the name of the effect the game shows when an item is used, such as `sk_900`.

```lua
smtvv.item_data.ItemGetEffectName(ID: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |

**Gives** text

In the game: `ItemGetEffectName(1)` gave `"sk_900"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleEffectManager`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ItemGetHaveItems

Lists the numbers of the items the party has.

```lua
smtvv.item_data.ItemGetHaveItems() -> list of integer
```

**Gives** list of integer

**Called by** 1 function of the game's Blueprints, in `BP_ShopCtrl2`.

*From the game's own Blueprints that use it.*

### ItemGetHaveItems_Battle

Lists the numbers of the items the party can use in a battle, in the order of the player's option.

```lua
smtvv.item_data.ItemGetHaveItems_Battle(sortType: E_OPTION_CONTENT_ITEM_PRIORITIZE_TYPE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `sortType` | [E_OPTION_CONTENT_ITEM_PRIORITIZE_TYPE](enums.md#e_option_content_item_prioritize_type) | what comes first: healing, attack, support or the special ones |

**Gives** list of integer

**Called by** 2 functions of the game's Blueprints, in `BattleCommand`.

*From the game's own Blueprints that use it.*

### ItemGetHelpMess

Gives an item's explanation in the player's language.

```lua
smtvv.item_data.ItemGetHelpMess(ID: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |

**Gives** text

> [!WARNING]
> It has signs such as `<item_tgt>` in it, which the game's windows replace.

In the game: `ItemGetHelpMess(1)` gave `"Slight HP recovery to <item_tgt>."` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### ItemGetKind

Tells what kind of item it is: to use, an Essence, a relic, a key item.

```lua
smtvv.item_data.ItemGetKind(ID: integer) -> E_ITEM_KIND
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |

**Gives** [E_ITEM_KIND](enums.md#e_item_kind)

In the game: `ItemGetKind(1)` gave `"E_ITEM_KIND_USE"` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, in `BPL_UICommon`, `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ItemGetMaxNum

Tells how many of an item the party can carry.

```lua
smtvv.item_data.ItemGetMaxNum(ID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |

**Gives** integer

In the game: `ItemGetMaxNum(1)` gave `50` on the map and in a battle

**Called by** 20 functions of the game's Blueprints, among them `BattleCommand`, `BPL_CampDebugMenu`, `BP_CampDebug_ItemGetAll`, `BP_CampDebug_UseItemName`.

*From the game's own Blueprints that use it. Seen in the running game.*

### ItemGetName

Gives an item's name in the player's language.

```lua
smtvv.item_data.ItemGetName(ID: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |

**Gives** text

In the game: `ItemGetName(1)` gave `"Life Stone"` on the map and in a battle

**Called by** 40 functions of the game's Blueprints, among them `BattleEffectManager`, `WB_CharaStatus`, `BP_CampDebug_ItemGetAll`, `BP_CampDebug_ItemLoseAll`.

*From the game's own Blueprints that use it. Seen in the running game.*

### ItemGetNum

Tells how many of an item the party has.

```lua
smtvv.item_data.ItemGetNum(ID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |

**Gives** integer

```lua
infinifusion.log(smtvv.item_data.ItemGetNum(1))
```

In the game: `ItemGetNum(1)` gave `99` on the map and in a battle

**Called by** 182 functions of the game's Blueprints, among them `BattleCommand`, `BP_TalkCtrl`, `BPL_CampDebugMenu`, `BP_CampDebug_ItemGetAll`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ItemGetPriority

Gives the number the game sorts kinds of items by.

```lua
smtvv.item_data.ItemGetPriority(ID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |

**Gives** integer

In the game: `ItemGetPriority(1)` gave `1` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### ItemGetSellingPrice

Tells what a shop pays for an item.

```lua
smtvv.item_data.ItemGetSellingPrice(ID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |

**Gives** integer

In the game: `ItemGetSellingPrice(1)` gave `25` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_ShopCtrl2`, `WB_ShopItemSlot2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ItemIDIsValid

Tells whether a number can be an item: 1 to 895.

```lua
smtvv.item_data.ItemIDIsValid(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |

**Gives** boolean

> [!WARNING]
> Many of those numbers are not used.

In the game: `ItemIDIsValid(1)` gave `true` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, among them `BP_CampDebug_ItemGetAll`, `BP_CampDebug_ItemLoseAll`, `BP_EventScript`, `BPL_Shop`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ItemIsFullHave

Tells whether the party can carry no more of an item.

```lua
smtvv.item_data.ItemIsFullHave(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |

**Gives** boolean

In the game: `ItemIsFullHave(1)` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_AogamiDebris`.

*From the game's own Blueprints that use it. Seen in the running game.*

### ItemIsGotten

Tells whether the party ever got an item, even if it is gone now.

```lua
smtvv.item_data.ItemIsGotten(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |

**Gives** boolean

In the game: `ItemIsGotten(1)` gave `true` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, among them `MM_M030_AddVirtualTrainer`, `MM_M085_EM2180`, `BP_FindItem`, `BP_Gimic_Chest_Piece`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ItemIsHave

Tells whether the party has an item.

```lua
smtvv.item_data.ItemIsHave(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |

**Gives** boolean

In the game: `ItemIsHave(1)` gave `true` on the map and in a battle

**Called by** 7 functions of the game's Blueprints, among them `MM_M092_EM110`, `MM_M092_EM111`, `MM_M063_EM2170`, `BP_GardenTalk`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ItemIsHaveAnyItems_Battle

Tells whether the party has anything to use in a battle.

```lua
smtvv.item_data.ItemIsHaveAnyItems_Battle() -> boolean
```

**Gives** boolean

In the game: `ItemIsHaveAnyItems_Battle()` gave `true` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_BtlCommandMenu`.

*From the game's own Blueprints that use it. Seen in the running game.*

### ItemIsUseBattle

Tells whether an item can be used in a battle.

```lua
smtvv.item_data.ItemIsUseBattle(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |

**Gives** boolean

In the game: `ItemIsUseBattle(1)` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ItemIsUseCamp

Tells whether an item can be used outside a battle.

```lua
smtvv.item_data.ItemIsUseCamp(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |

**Gives** boolean

In the game: `ItemIsUseCamp(1)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### ItemIsUseTargetNkm

Tells whether an item can be used on a demon.

```lua
smtvv.item_data.ItemIsUseTargetNkm(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |

**Gives** boolean

In the game: `ItemIsUseTargetNkm(1)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### ItemIsUseTargetNkmFromData

Tells whether an item can be used on a demon, from its data.

```lua
smtvv.item_data.ItemIsUseTargetNkmFromData(Data: UseItemData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** boolean

In the game: `ItemIsUseTargetNkmFromData({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### ItemIsUseTargetPlayer

Tells whether an item can be used on the Nahobino.

```lua
smtvv.item_data.ItemIsUseTargetPlayer(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number |

**Gives** boolean

In the game: `ItemIsUseTargetPlayer(1)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### ItemIsUseTargetPlayerFromData

Tells whether an item can be used on the Nahobino, from its data.

```lua
smtvv.item_data.ItemIsUseTargetPlayerFromData(Data: UseItemData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** boolean

In the game: `ItemIsUseTargetPlayerFromData({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### ResetNewIconSawFlag

Gives an item its "new" sign back.

```lua
smtvv.item_data.ResetNewIconSawFlag(InItemId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InItemId` | integer | the item's number |

**Gives** whether the number is an item's

**Called by** no Blueprint of the game.

*Read in its code.*

### ResetUseInUtsusemiFlag

Forgets that an Essence was used.

```lua
smtvv.item_data.ResetUseInUtsusemiFlag(InItemId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InItemId` | integer | the Essence's number, 311 to 615 |

**Gives** whether it is an Essence

**Called by** no Blueprint of the game.

*Read in its code.*

### SetNewIconSawFlag

Notes that the player saw an item, so it loses its "new" sign.

```lua
smtvv.item_data.SetNewIconSawFlag(InItemId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InItemId` | integer | the item's number |

**Gives** whether the number is an item's

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SetUseInUtsusemiFlag

Notes that an Essence was used.

```lua
smtvv.item_data.SetUseInUtsusemiFlag(InItemId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InItemId` | integer | the Essence's number, 311 to 615 |

**Gives** whether it is an Essence

**Called by** no Blueprint of the game.

*Read in its code.*

### UseItemDataGetValue_All

Reads `m_All` from an item's data: whether it works on everyone.

```lua
smtvv.item_data.UseItemDataGetValue_All(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_All({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleTargetSelect`.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_BuyingPrice

Reads `m_BuyingPrice` from an item's data: what it costs.

```lua
smtvv.item_data.UseItemDataGetValue_BuyingPrice(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_BuyingPrice({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `100` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_EtcKind

Reads `m_Kind` from an item's data: its kind.

```lua
smtvv.item_data.UseItemDataGetValue_EtcKind(Data: UseItemData) -> E_ITEM_KIND
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** [E_ITEM_KIND](enums.md#e_item_kind)

In the game: `UseItemDataGetValue_EtcKind({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `"E_ITEM_KIND_USE"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_GetExp

Reads `m_GetExp` from an item's data: the experience it gives.

```lua
smtvv.item_data.UseItemDataGetValue_GetExp(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_GetExp({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_HaveMax

Reads `m_HaveMax` from an item's data: how many the party can carry.

```lua
smtvv.item_data.UseItemDataGetValue_HaveMax(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_HaveMax({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `50` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_HpRcvPercent

Reads `m_HPRcvPercent` from an item's data: the part of the HP it gives back, in percent.

```lua
smtvv.item_data.UseItemDataGetValue_HpRcvPercent(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_HpRcvPercent({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `35` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleSkillActionBase`.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_HpRecovery

Reads `m_HPRecovery` from an item's data: the HP it gives back.

```lua
smtvv.item_data.UseItemDataGetValue_HpRecovery(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_HpRecovery({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleSkillActionBase`.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_IsNotBuy

Reads `m_IsNotBuy` from an item's data: whether it cannot be bought.

```lua
smtvv.item_data.UseItemDataGetValue_IsNotBuy(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_IsNotBuy({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_IsNotRelease

Reads `m_IsNotRelease` from an item's data: whether it cannot be sold.

```lua
smtvv.item_data.UseItemDataGetValue_IsNotRelease(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_IsNotRelease({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_ShopCtrl2`.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_IsUseInfinite

Reads `m_IsUseInfinite` from an item's data: whether it is never used up.

```lua
smtvv.item_data.UseItemDataGetValue_IsUseInfinite(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_IsUseInfinite({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_ItemIcon

Reads `m_ItemIcon` from an item's data: its icon.

```lua
smtvv.item_data.UseItemDataGetValue_ItemIcon(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_ItemIcon({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `1` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_ItemID

Reads `m_ItemID` from an item's data: its number.

```lua
smtvv.item_data.UseItemDataGetValue_ItemID(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_ItemID({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `1` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_MpRcvPercent

Reads `m_MPRcvPercent` from an item's data: the part of the MP it gives back, in percent.

```lua
smtvv.item_data.UseItemDataGetValue_MpRcvPercent(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_MpRcvPercent({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleSkillActionBase`.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_MpRecovery

Reads `m_MPRecovery` from an item's data: the MP it gives back.

```lua
smtvv.item_data.UseItemDataGetValue_MpRecovery(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_MpRecovery({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleSkillActionBase`.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_NameSortId

Reads `m_NameSortId` from an item's data: its place by name.

```lua
smtvv.item_data.UseItemDataGetValue_NameSortId(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_NameSortId({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `92` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_NkmUseType

Reads `m_NkmUseType` from an item's data: how a demon can use it.

```lua
smtvv.item_data.UseItemDataGetValue_NkmUseType(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_NkmUseType({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_RecBst

Reads `m_RecBst` from an item's data: what it cures: 1 brings back who has fallen, 100 cures every ailment.

```lua
smtvv.item_data.UseItemDataGetValue_RecBst(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_RecBst({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleSkillActionBase`.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_SellingPrice

Reads `m_SellingPrice` from an item's data: what a shop pays for it.

```lua
smtvv.item_data.UseItemDataGetValue_SellingPrice(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_SellingPrice({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `25` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_SkillNo

Reads `m_SkillId` from an item's data: the skill it does, or 0.

```lua
smtvv.item_data.UseItemDataGetValue_SkillNo(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_SkillNo({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `0` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, in `BattleSkillActionBase`, `BattleCommand`, `BattleTargetSelect`.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_SortId

Reads `m_SortId` from an item's data: its place in the menu.

```lua
smtvv.item_data.UseItemDataGetValue_SortId(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_SortId({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `15` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UseItemDataGetValue_UseScene

Reads `m_UseScene` from an item's data: where it can be used.

```lua
smtvv.item_data.UseItemDataGetValue_UseScene(Data: UseItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** integer

In the game: `UseItemDataGetValue_UseScene({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `7` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UseItemDataIsRecome

Tells whether an item brings the fallen back.

```lua
smtvv.item_data.UseItemDataIsRecome(Data: UseItemData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** boolean

In the game: `UseItemDataIsRecome({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BattleCommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### UseItemDataIsRecoveryType

Tells whether an item heals HP, MP or an ailment.

```lua
smtvv.item_data.UseItemDataIsRecoveryType(Data: UseItemData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [UseItemData](structs.md#useitemdata) | from `GetUseItemData` |

**Gives** boolean

In the game: `UseItemDataIsRecoveryType({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UtsusemiDevilIDToItemID

Finds a demon's Essence.

```lua
smtvv.item_data.UtsusemiDevilIDToItemID(DevilID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** the item's number, or 0 when the demon has none

In the game: `UtsusemiDevilIDToItemID(31)` gave `333` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_TalkCtrl`, `BattleTargetDevilInfoActor`.

*From the game's own Blueprints that use it. Seen in the running game.*

### UtsusemiItemIDToDevilID

Tells whose Essence an item is.

```lua
smtvv.item_data.UtsusemiItemIDToDevilID(ItemId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |

**Gives** the kind of demon, or 0 when it is no Essence

In the game: `UtsusemiItemIDToDevilID(1)` gave `0` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*
