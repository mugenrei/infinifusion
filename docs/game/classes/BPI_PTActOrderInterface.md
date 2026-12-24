# The order of the turn

`/Script/Project.BPI_PTActOrderInterface`, a kind of `Interface`.



| Function | What it does |
| --- | --- |
| [`BI_AddOrder`](#bi_addorder) | Lets a fighter who came later act in this turn too. |
| [`BI_AddOrderArray`](#bi_addorderarray) | Lets several fighters who came later act in this turn too. |
| [`BI_GetOrderList`](#bi_getorderlist) | Lists the places in the order they act this turn, 110 of them; -1 is nobody. |
| [`BI_SetNextOrder`](#bi_setnextorder) | Goes on to the next one in the order. |
| [`BI_UpdateOrder`](#bi_updateorder) | Strikes those who fell or left out of the order of this turn: their places in `m_OrderList` become -1. |

### BI_AddOrder

Lets a fighter who came later act in this turn too.

```lua
BI_AddOrder(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_AddOrderArray

Lets several fighters who came later act in this turn too.

```lua
BI_AddOrderArray(partyIndexArray: list of integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndexArray` | list of integer | their places |

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code.*

### BI_GetOrderList

Lists the places in the order they act this turn, 110 of them; -1 is nobody.

```lua
BI_GetOrderList() -> list of integer
```

**Gives** list of integer

**Called by** no Blueprint of the game.

*Seen in the running game.*

### BI_SetNextOrder

Goes on to the next one in the order.

```lua
BI_SetNextOrder()
```

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### BI_UpdateOrder

Strikes those who fell or left out of the order of this turn: their places in `m_OrderList` become -1.

```lua
BI_UpdateOrder()
```

**Called by** 2 functions of the game's Blueprints, in `BattleCharAction`.

*Read in its code.*
