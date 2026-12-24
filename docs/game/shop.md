# Gustave's goods

`smtvv.shop`, the game's `BPL_Shop`, a Blueprint the game loads when it needs it.

Which goods the shop offers now. A Blueprint the game keeps only near the shop; elsewhere your first call loads it.

| Function | What it does |
| --- | --- |
| [`CheckShopBuyData`](#checkshopbuydata) | Tells whether the shop offers something now, and whether it is new. |
| [`CheckShopBuyFlag`](#checkshopbuyflag) | Tells whether the story is where a row of the shop's table wants it: one of the two start flags is set, or there are none, and the end flag is not. |
| [`IsShopNewItem`](#isshopnewitem) | Tells whether the shop has something the player has not seen. |

### CheckShopBuyData

Tells whether the shop offers something now, and whether it is new.

```lua
smtvv.shop.CheckShopBuyData(BuyTable: ShopBuyTable) -> BuyTable: ShopBuyTable, bOpen: boolean, bNew: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `BuyTable` | [ShopBuyTable](structs.md#shopbuytable) | a row of the shop's table |

**Gives** `BuyTable` ([ShopBuyTable](structs.md#shopbuytable)), `bOpen` (boolean), `bNew` (boolean)

**Called by** 2 functions of the game's Blueprints, in `BPL_Shop`, `BP_ShopCtrl2`.

*From the game's own Blueprints that use it.*

### CheckShopBuyFlag

Tells whether the story is where a row of the shop's table wants it: one of the two start flags is set, or there are none, and the end flag is not.

```lua
smtvv.shop.CheckShopBuyFlag(StartFlag1: integer, StartFlag2: integer, EndFlag: integer) -> bOK: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `StartFlag1` | integer | an event flag that opens it, or 0 |
| `StartFlag2` | integer | another one that opens it, or 0 |
| `EndFlag` | integer | the event flag that must not be set, or 0 |

**Gives** `bOK` (boolean)

In the game: `CheckShopBuyFlag(1, 1, 1)` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_Shop`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsShopNewItem

Tells whether the shop has something the player has not seen.

```lua
smtvv.shop.IsShopNewItem() -> bNewItem: boolean
```

**Gives** `bNewItem` (boolean)

In the game: `IsShopNewItem()` gave `true` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_ShopCtrl2`, `WB_Ryuketsu`.

*From the game's own Blueprints that use it.*
