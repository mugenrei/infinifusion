# Items in the menu

`smtvv.camp_item`, the game's `BPL_CampItem`.

Which items can be used in the menu, and what they do there.

| Function | What it does |
| --- | --- |
| [`CampItem_GetHaveImportantItemId`](#campitem_gethaveimportantitemid) | Lists the key items the player has: the items 656 to 855. |
| [`CampItem_GetHaveNormalItemId`](#campitem_gethavenormalitemid) | Lists the items 1 to 220 the player has. |
| [`CampItem_GetHaveRelicItemId`](#campitem_gethaverelicitemid) | Lists the relics the player has, from item 616 on. |
| [`CampItem_GetHaveSkillGetItemId`](#campitem_gethaveskillgetitemid) | Lists the items 221 to 310 the player has. These teach a skill. |
| [`CampItem_GetHaveUseItemId`](#campitem_gethaveuseitemid) | Lists the items the player has that can be used in the menu. |
| [`CampItem_GetHaveUtsusemiItemId`](#campitem_gethaveutsusemiitemid) | Lists the Essences the player has: the items 311 to 615. |
| [`CampItem_GetTabKindMax`](#campitem_gettabkindmax) | Tells how many tabs the item menu has: 3. |
| [`CampItem_GetUsedCharData`](#campitem_getusedchardata) | Lists the ones an item would do something for. |
| [`CampItem_IsAllEffect`](#campitem_isalleffect) | Tells whether an item works on the whole party. |
| [`CampItem_IsCureItem`](#campitem_iscureitem) | Tells whether an item heals. |
| [`CampItem_IsPartySel`](#campitem_ispartysel) | Tells whether an item asks for whom it is: always yes in the retail game. |
| [`CampItem_IsUse`](#campitem_isuse) | Tells whether an item can be used now: it is one for the menu, there is one, and it would do something for somebody. |
| [`CampItem_Use`](#campitem_use) | Uses an item on somebody, or tells what it would do. |
| [`CampItem_UseAll`](#campitem_useall) | Uses an item on the whole party, or tells whether it would do anything. |
| [`CanBeUseItemByScene`](#canbeuseitembyscene) | Tells whether an item is one for the menu: its `m_UseScene` says so, or it teaches a skill (221 to 310). |
| [`GetItemUseCountPlayer`](#getitemusecountplayer) | Works out how many of an item the player needs, and what they do together. Nothing is used. |
| [`GetItemUseCountPlayerDevil`](#getitemusecountplayerdevil) | Works out how many of an item a demon needs, and what they do together. Nothing is used. |
| [`HaveTraportItem`](#havetraportitem) | Tells whether the player has a Return Pillar. |
| [`IsTraportLocked`](#istraportlocked) | Tells whether the story or the map forbids the Return Pillar now. |

### CampItem_GetHaveImportantItemId

Lists the key items the player has: the items 656 to 855.

```lua
smtvv.camp_item.CampItem_GetHaveImportantItemId() -> list of integer
```

**Gives** list of integer

In the game: `CampItem_GetHaveImportantItemId()` gave `{706, 707, 708, 709, 710, 713, 714, 715, 716, 717, 718, 719, 722, 723, 724, 726, 727, 730, 732, 769, 770, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CampItem_GetHaveNormalItemId

Lists the items 1 to 220 the player has.

```lua
smtvv.camp_item.CampItem_GetHaveNormalItemId() -> list of integer
```

**Gives** list of integer

In the game: `CampItem_GetHaveNormalItemId()` gave `{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 37, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CampItem_GetHaveRelicItemId

Lists the relics the player has, from item 616 on.

```lua
smtvv.camp_item.CampItem_GetHaveRelicItemId() -> list of integer
```

**Gives** list of integer

In the game: `CampItem_GetHaveRelicItemId()` gave `{}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CampItem_GetHaveSkillGetItemId

Lists the items 221 to 310 the player has. These teach a skill.

```lua
smtvv.camp_item.CampItem_GetHaveSkillGetItemId() -> list of integer
```

**Gives** list of integer

In the game: `CampItem_GetHaveSkillGetItemId()` gave `{}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CampItem_GetHaveUseItemId

Lists the items the player has that can be used in the menu.

```lua
smtvv.camp_item.CampItem_GetHaveUseItemId() -> list of integer
```

**Gives** list of integer

In the game: `CampItem_GetHaveUseItemId()` gave `{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 37, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CampItem_GetHaveUtsusemiItemId

Lists the Essences the player has: the items 311 to 615.

```lua
smtvv.camp_item.CampItem_GetHaveUtsusemiItemId() -> list of integer
```

**Gives** list of integer

In the game: `CampItem_GetHaveUtsusemiItemId()` gave `{312, 313, 314, 315, 317, 319, 320, 321, 322, 324, 325, 326, 328, 329, 330, 331, 333, 336, 337, 338, 339, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CampItem_GetTabKindMax

Tells how many tabs the item menu has: 3.

```lua
smtvv.camp_item.CampItem_GetTabKindMax() -> integer
```

**Gives** integer

In the game: `CampItem_GetTabKindMax()` gave `3` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### CampItem_GetUsedCharData

Lists the ones an item would do something for.

```lua
smtvv.camp_item.CampItem_GetUsedCharData(ItemId: integer) -> list of CampCommonCharaData
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |

**Gives** list of [CampCommonCharaData](structs.md#campcommoncharadata)

In the game: `CampItem_GetUsedCharData(1)` gave `{}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CampItem_IsAllEffect

Tells whether an item works on the whole party.

```lua
smtvv.camp_item.CampItem_IsAllEffect(ItemId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |

**Gives** boolean

In the game: `CampItem_IsAllEffect(1)` gave `false` on the map and in a battle

**Called by** 7 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CampItem_IsCureItem

Tells whether an item heals.

```lua
smtvv.camp_item.CampItem_IsCureItem(ItemId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |

**Gives** boolean

In the game: `CampItem_IsCureItem(1)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CampItem_IsPartySel

Tells whether an item asks for whom it is: always yes in the retail game.

```lua
smtvv.camp_item.CampItem_IsPartySel(ItemId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |

**Gives** boolean

In the game: `CampItem_IsPartySel(1)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CampItem_IsUse

Tells whether an item can be used now: it is one for the menu, there is one, and it would do something for somebody.

```lua
smtvv.camp_item.CampItem_IsUse(ItemId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |

**Gives** boolean

In the game: `CampItem_IsUse(1)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CampItem_Use

Uses an item on somebody, or tells what it would do.

```lua
smtvv.camp_item.CampItem_Use(ItemId: integer, tarNkmIndex: integer, plyType: E_PLAYER_TYPE, isAll: boolean, isCheck: boolean, Param1: integer) -> CampItemResult
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `tarNkmIndex` | integer | the demon's place in the party's data, or -1 for the player |
| `plyType` | [E_PLAYER_TYPE](enums.md#e_player_type) | which form of the player |
| `isAll` | boolean | true for the whole party |
| `isCheck` | boolean | true only tells what would happen |
| `Param1` | integer |  |

**Gives** what it did: HP, MP and ailments healed, levels, attributes and potentials gained

**Called by** no Blueprint of the game.

*Read in its code.*

### CampItem_UseAll

Uses an item on the whole party, or tells whether it would do anything.

```lua
smtvv.camp_item.CampItem_UseAll(ItemId: integer, isCheck: boolean, Param1: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `isCheck` | boolean | true only tells |
| `Param1` | integer |  |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### CanBeUseItemByScene

Tells whether an item is one for the menu: its `m_UseScene` says so, or it teaches a skill (221 to 310).

```lua
smtvv.camp_item.CanBeUseItemByScene(InItemId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InItemId` | integer |  |

**Gives** boolean

In the game: `CanBeUseItemByScene(1)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetItemUseCountPlayer

Works out how many of an item the player needs, and what they do together. Nothing is used.

```lua
smtvv.camp_item.GetItemUseCountPlayer(ItemId: integer) -> CampItemResult
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |

**Gives** [CampItemResult](structs.md#campitemresult)

In the game: `GetItemUseCountPlayer(1)` gave `{CureBst = 0, CureHp = 0, CureMp = 0, IsUsed = false, LevelUp = 0, Tekisei = 0, UpParam_Agi = 0, …` on the map and in a battle

**Called by** no Blueprint of the game.

**See** [`GetItemUseCountPlayerDevil`](#getitemusecountplayerdevil)

*Seen in the running game.*

### GetItemUseCountPlayerDevil

Works out how many of an item a demon needs, and what they do together. Nothing is used.

```lua
smtvv.camp_item.GetItemUseCountPlayerDevil(ItemId: integer, InNkmIndex: integer) -> CampItemResult
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `InNkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** how many in `UseCount`, such as 3 Life Stones, and with them 265 HP in `CureHp`

In the game: `GetItemUseCountPlayerDevil(1, 17)` gave `{CureBst = 0, CureHp = 0, CureMp = 0, IsUsed = false, LevelUp = 0, Tekisei = 0, UpParam_Agi = 0, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### HaveTraportItem

Tells whether the player has a Return Pillar.

```lua
smtvv.camp_item.HaveTraportItem() -> boolean
```

**Gives** boolean

In the game: `HaveTraportItem()` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsTraportLocked

Tells whether the story or the map forbids the Return Pillar now.

```lua
smtvv.camp_item.IsTraportLocked() -> boolean
```

**Gives** boolean

In the game: `IsTraportLocked()` gave `false` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `ProjectGameMode`, `MapCommonCtrl`, `BP_Traport`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*
