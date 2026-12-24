# The list of a shop

`/Script/Project.ShopItemList`, a kind of `Object`.

What a shop's page lists: items with whether they are new.

| Function | What it does |
| --- | --- |
| [`Add`](#add) | Adds an item at the end. |
| [`Empty`](#empty) | Empties the list. |
| [`GetData`](#getdata) | Gives one line. |
| [`GetDataIndex`](#getdataindex) | Gives the line of an item, or -1. |
| [`GetList`](#getlist) | Gives the whole list. |
| [`IsExistNewIcon`](#isexistnewicon) | Tells whether a line is new. |
| [`Remove`](#remove) | Takes an item out. |
| [`RemoveAt`](#removeat) | Takes a line out. |
| [`Reset`](#reset) | Empties the list and keeps its room. |
| [`SetNewItemFlag`](#setnewitemflag) | Notes whether a line is new. |
| [`Sort`](#sort) | Sorts it. |

### Add

Adds an item at the end.

```lua
Add(Data: ShopItemData)
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [ShopItemData](../structs.md#shopitemdata) | the item |

**Called by** 2 functions of the game's Blueprints, in `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*

### Empty

Empties the list.

```lua
Empty()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### GetData

Gives one line.

```lua
GetData(Index: integer) -> ShopItemData
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the line, from 0 |

**Gives** [ShopItemData](../structs.md#shopitemdata)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetDataIndex

Gives the line of an item, or -1.

```lua
GetDataIndex(Data: ShopItemData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [ShopItemData](../structs.md#shopitemdata) | the item |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetList

Gives the whole list.

```lua
GetList() -> list of ShopItemData
```

**Gives** list of [ShopItemData](../structs.md#shopitemdata)

**Called by** 1 function of the game's Blueprints, in `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsExistNewIcon

Tells whether a line is new.

```lua
IsExistNewIcon() -> boolean
```

**Gives** boolean

**Called by** 5 functions of the game's Blueprints, in `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*

### Remove

Takes an item out.

```lua
Remove(Data: ShopItemData)
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [ShopItemData](../structs.md#shopitemdata) | the item |

**Called by** 1 function of the game's Blueprints, in `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*

### RemoveAt

Takes a line out.

```lua
RemoveAt(Index: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the line, from 0 |

**Called by** no Blueprint of the game.

*Read in its code.*

### Reset

Empties the list and keeps its room.

```lua
Reset()
```

**Called by** 3 functions of the game's Blueprints, in `BP_ShopCtrl2`.

*From the game's own Blueprints that use it.*

### SetNewItemFlag

Notes whether a line is new.

```lua
SetNewItemFlag(Index: integer, bNew: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the line, from 0 |
| `bNew` | boolean | true for new |

**Called by** 1 function of the game's Blueprints, in `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*

### Sort

Sorts it.

```lua
Sort(Type: E_SHOP_ITEM_SORT_TYPE, bAscending: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_SHOP_ITEM_SORT_TYPE](../enums.md#e_shop_item_sort_type) | by what |
| `bAscending` | boolean | true from small to large |

**Called by** 1 function of the game's Blueprints, in `BP_ShopCtrl2`.

*From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_ItemList` | list of [ShopItemData](../structs.md#shopitemdata) | what the shop has |  |
