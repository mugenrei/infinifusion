# Gustave's shop in the save

`smtvv.facility_shop`, the game's `BPL_FacilityShop`.

What the shop remembers: which goods the player has seen, and which rewards for Miman were taken.

| Function | What it does |
| --- | --- |
| [`CheckShopFirstFlag`](#checkshopfirstflag) | Tells whether the player was in the shop before. |
| [`CheckShopMimanRewardFlag`](#checkshopmimanrewardflag) | Tells whether a reward for Miman was taken. |
| [`CheckShopNewItemFlag`](#checkshopnewitemflag) | Tells whether the player has seen something in the shop. What was not seen has the "new" sign. |
| [`CheckShopRelicEvent`](#checkshoprelicevent) | Tells whether Gustave still has to explain that he buys relics: you have one, and he has not done it yet. |
| [`ClearShopCommonFlag`](#clearshopcommonflag) | Lets the shop forget its other marks. |
| [`ClearShopMimanRewardFlag`](#clearshopmimanrewardflag) | Lets the shop forget which rewards for Miman were taken. |
| [`ClearShopNewItemFlag`](#clearshopnewitemflag) | Lets the shop forget what the player has seen. |
| [`GetShopSaveData`](#getshopsavedata) | Gives everything the shop remembers. |
| [`IsOpenShopMimanRewardMenu`](#isopenshopmimanrewardmenu) | Tells whether the shop offers rewards for Miman: after the first Miman was found. |
| [`LotShopEnterMessage`](#lotshopentermessage) | Draws which greeting Gustave says, a whole number between two. |
| [`LotShopExitMessage`](#lotshopexitmessage) | Draws which farewell Gustave says, a whole number between two. |
| [`SetShopFirstFlag`](#setshopfirstflag) | Sets whether the player was in the shop before. |
| [`SetShopMimanRewardFlag`](#setshopmimanrewardflag) | Sets whether a reward for Miman was taken. It does not give the reward. |
| [`SetShopNewItemFlag`](#setshopnewitemflag) | Sets whether the player has seen something in the shop. |
| [`SetShopRelicEventFlag`](#setshopreliceventflag) | Sets whether Gustave has explained that he buys relics. |

### CheckShopFirstFlag

Tells whether the player was in the shop before.

```lua
smtvv.facility_shop.CheckShopFirstFlag() -> boolean
```

**Gives** boolean

In the game: `CheckShopFirstFlag()` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckShopMimanRewardFlag

Tells whether a reward for Miman was taken.

```lua
smtvv.facility_shop.CheckShopMimanRewardFlag(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the reward's number |

**Gives** boolean

In the game: `CheckShopMimanRewardFlag(1)` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckShopNewItemFlag

Tells whether the player has seen something in the shop. What was not seen has the "new" sign.

```lua
smtvv.facility_shop.CheckShopNewItemFlag(ItemId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |

**Gives** boolean

In the game: `CheckShopNewItemFlag(1)` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BPL_Shop`, `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckShopRelicEvent

Tells whether Gustave still has to explain that he buys relics: you have one, and he has not done it yet.

```lua
smtvv.facility_shop.CheckShopRelicEvent() -> boolean
```

**Gives** boolean

In the game: `CheckShopRelicEvent()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_EvEnterShop`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ClearShopCommonFlag

Lets the shop forget its other marks.

```lua
smtvv.facility_shop.ClearShopCommonFlag()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearShopMimanRewardFlag

Lets the shop forget which rewards for Miman were taken.

```lua
smtvv.facility_shop.ClearShopMimanRewardFlag()
```

**Called by** 1 function of the game's Blueprints, in `BP_ShopDebug_ClearMimanFlag`.

*Read in its code. From the game's own Blueprints that use it.*

### ClearShopNewItemFlag

Lets the shop forget what the player has seen.

```lua
smtvv.facility_shop.ClearShopNewItemFlag()
```

**Called by** 1 function of the game's Blueprints, in `BP_ShopDebug_ClearNewItemFlag`.

*Read in its code. From the game's own Blueprints that use it.*

### GetShopSaveData

Gives everything the shop remembers.

```lua
smtvv.facility_shop.GetShopSaveData() -> ShopSaveData
```

**Gives** [ShopSaveData](structs.md#shopsavedata)

In the game: `GetShopSaveData()` gave `{m_CommonFlag = {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, m_MimanRewardFlag = {0, 0, 0, 0, 0, 0, 0, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsOpenShopMimanRewardMenu

Tells whether the shop offers rewards for Miman: after the first Miman was found.

```lua
smtvv.facility_shop.IsOpenShopMimanRewardMenu() -> boolean
```

**Gives** boolean

In the game: `IsOpenShopMimanRewardMenu()` gave `true` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### LotShopEnterMessage

Draws which greeting Gustave says, a whole number between two.

```lua
smtvv.facility_shop.LotShopEnterMessage(Min: integer, Max: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Min` | integer | the lowest |
| `Max` | integer | the highest |

**Gives** integer

In the game: `LotShopEnterMessage(1, 5)` gave `3` on the map; `LotShopEnterMessage(1, 5)` gave `5` in a battle

**Called by** 1 function of the game's Blueprints, in `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### LotShopExitMessage

Draws which farewell Gustave says, a whole number between two.

```lua
smtvv.facility_shop.LotShopExitMessage(Min: integer, Max: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Min` | integer | the lowest |
| `Max` | integer | the highest |

**Gives** integer

In the game: `LotShopExitMessage(1, 5)` gave `3` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### SetShopFirstFlag

Sets whether the player was in the shop before.

```lua
smtvv.facility_shop.SetShopFirstFlag(sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `sw` | boolean | true for yes |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetShopMimanRewardFlag

Sets whether a reward for Miman was taken. It does not give the reward.

```lua
smtvv.facility_shop.SetShopMimanRewardFlag(ID: integer, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the reward's number |
| `sw` | boolean | true for taken |

**Called by** 1 function of the game's Blueprints, in `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*

### SetShopNewItemFlag

Sets whether the player has seen something in the shop.

```lua
smtvv.facility_shop.SetShopNewItemFlag(ItemId: integer, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `sw` | boolean | true for seen |

**Called by** 1 function of the game's Blueprints, in `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*

### SetShopRelicEventFlag

Sets whether Gustave has explained that he buys relics.

```lua
smtvv.facility_shop.SetShopRelicEventFlag(sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `sw` | boolean | true for yes |

**Called by** 1 function of the game's Blueprints, in `BP_EvEnterShop`.

*Read in its code. From the game's own Blueprints that use it.*
