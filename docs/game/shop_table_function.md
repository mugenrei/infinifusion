# The tables of Gustave's shop

`smtvv.shop_table_function`, the game's `BPL_ShopTableFunction`.

What the shop sells from which point of the story on, and the rewards for Miman.

| Function | What it does |
| --- | --- |
| [`GetShopBuyTable`](#getshopbuytable) | Gives a row of what the shop sells: the item, and the event flags from which and until when. |
| [`GetShopBuyTable_BySortID`](#getshopbuytable_bysortid) | Gives a row of what the shop sells by its place in the list. |
| [`GetShopBuyTableMax`](#getshopbuytablemax) | Tells how many rows the shop's table has: 116. |
| [`GetShopMimanItemTable`](#getshopmimanitemtable) | Gives a reward for Miman: how many Miman it needs, and the items. |
| [`GetShopMimanItemTableMax`](#getshopmimanitemtablemax) | Tells how many rewards for Miman there are, with an empty one at 0: 40. |
| [`IsExistItemInShop`](#isexistiteminshop) | Tells whether the shop sells an item now. |

### GetShopBuyTable

Gives a row of what the shop sells: the item, and the event flags from which and until when.

```lua
smtvv.shop_table_function.GetShopBuyTable(Index: integer) -> ShopBuyTable
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the row, from 0 |

**Gives** [ShopBuyTable](structs.md#shopbuytable)

```lua
local row = smtvv.shop_table_function.GetShopBuyTable(1)
infinifusion.log(smtvv.item_data.ItemIDGetName(row.ItemId))
```

In the game: `GetShopBuyTable(1)` gave `{EndFlag = 0, ItemId = 12, ShopListId = 1, StartFlag1 = 44, StartFlag2 = 318}` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BPL_Shop`, `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetShopBuyTable_BySortID

Gives a row of what the shop sells by its place in the list.

```lua
smtvv.shop_table_function.GetShopBuyTable_BySortID(InSortID: integer) -> ShopBuyTable
```

| Takes | Type | |
| --- | --- | --- |
| `InSortID` | integer | the place |

**Gives** [ShopBuyTable](structs.md#shopbuytable)

In the game: `GetShopBuyTable_BySortID(1)` gave `{EndFlag = 0, ItemId = 12, ShopListId = 1, StartFlag1 = 44, StartFlag2 = 318}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetShopBuyTableMax

Tells how many rows the shop's table has: 116.

```lua
smtvv.shop_table_function.GetShopBuyTableMax() -> integer
```

**Gives** integer

In the game: `GetShopBuyTableMax()` gave `116` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BPL_Shop`, `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetShopMimanItemTable

Gives a reward for Miman: how many Miman it needs, and the items.

```lua
smtvv.shop_table_function.GetShopMimanItemTable(Index: integer) -> ShopMimanItemTable
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the reward's number |

**Gives** [ShopMimanItemTable](structs.md#shopmimanitemtable)

In the game: `GetShopMimanItemTable(1)` gave `{DispNameID = 0, ItemList = {{ItemId = 819, Num = 1}}, MimanNum = 10}` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `WB_TutorialWindow2`, `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetShopMimanItemTableMax

Tells how many rewards for Miman there are, with an empty one at 0: 40.

```lua
smtvv.shop_table_function.GetShopMimanItemTableMax() -> integer
```

**Gives** integer

In the game: `GetShopMimanItemTableMax()` gave `40` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `WB_TutorialWindow2`, `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsExistItemInShop

Tells whether the shop sells an item now.

```lua
smtvv.shop_table_function.IsExistItemInShop(ItemId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |

**Gives** boolean

In the game: `IsExistItemInShop(1)` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleTargetDevilInfoActor`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*
