# What a skill or item can be used for

`smtvv.async_lib`, the game's `BPL_AsyncLib`.

The battle asks here whether a skill or an item makes sense now: whether it is of some kind (`Check…`) and whether it would do anything to somebody (`IsUsed…`). They ask only about states; nothing is spent or changed.

| Function | What it does |
| --- | --- |
| [`CheckAddGaugeSkill`](#checkaddgaugeskill) | Tells whether a skill fills the Magatsuhi gauge. |
| [`CheckAidClearSkill`](#checkaidclearskill) | Tells whether a skill takes raised stats and barriers away. |
| [`CheckAnalyzeSkill`](#checkanalyzeskill) | Tells whether a skill analyses an enemy. |
| [`CheckBstCureSkill`](#checkbstcureskill) | Tells whether a skill cures ailments. |
| [`CheckBstSkill`](#checkbstskill) | Tells whether a skill only causes an ailment. |
| [`CheckChargeSkill`](#checkchargeskill) | Tells whether a skill charges the next attack. |
| [`CheckDamageCutSkill`](#checkdamagecutskill) | Tells whether a skill lowers the damage taken. |
| [`CheckHPCureItem`](#checkhpcureitem) | Tells whether an item heals HP. |
| [`CheckHPCureSkill`](#checkhpcureskill) | Tells whether a skill heals HP. |
| [`CheckKajyandaSkill`](#checkkajyandaskill) | Tells whether a skill raises or lowers stats in battle (such as Tarukaja or Tarunda). |
| [`CheckKarnSkill`](#checkkarnskill) | Tells whether a skill sets up a barrier (such as Makarakarn). |
| [`CheckMPCureItem`](#checkmpcureitem) | Tells whether an item gives MP back. |
| [`CheckMPCureSkill`](#checkmpcureskill) | Tells whether a skill gives MP back. |
| [`CheckPass`](#checkpass) | Tells whether a skill passes the turn on. |
| [`CheckPressIcon`](#checkpressicon) | Tells whether a skill changes the press turn icons. |
| [`CheckPrevTurnAvoid`](#checkprevturnavoid) | Tells whether a skill needs an attack to have missed the user in the turn before. |
| [`CheckProvokeSkill`](#checkprovokeskill) | Tells whether a skill draws the enemies' attacks. |
| [`CheckRecomeSkill`](#checkrecomeskill) | Tells whether a skill revives. |
| [`GetAddMagatsuhiSkillId`](#getaddmagatsuhiskillid) | Lists the Magatsuhi skills a unit can use now, by its race and the party. The flag `sflag0011_MagatsuhiGaugeLock` empties the list. |
| [`GetBarrierType`](#getbarriertype) | Tells which of a unit's counters a barrier uses. |
| [`GetRecoveryHPUpRate`](#getrecoveryhpuprate) | Tells by how much a skill's healing is raised, in percent: the highest that counts of its own, a state's and the Nahobino's. |
| [`GetSkillBarrierCount`](#getskillbarriercount) | Tells how many turns a skill's barrier holds. |
| [`IsUsedAddGaugeSkill`](#isusedaddgaugeskill) | Tells whether filling the Magatsuhi gauge would do anything: it is not full, and it is that side's turn to fill it. |
| [`IsUsedAidClearSkill`](#isusedaidclearskill) | Tells whether taking raised stats and barriers away would do anything: the target has some. |
| [`IsUsedAnalyzeSkill`](#isusedanalyzeskill) | Tells whether analysing would do anything: the target is not known yet. |
| [`IsUsedBstCureSkill`](#isusedbstcureskill) | Tells whether curing would do anything: the target has an ailment and stands. |
| [`IsUsedBstSkill`](#isusedbstskill) | Tells whether an ailment would do anything: the target does not have it yet. |
| [`IsUsedChargeSkill`](#isusedchargeskill) | Tells whether charging would do anything: the target is not charged yet. |
| [`IsUsedDamageCutSkill`](#isuseddamagecutskill) | Tells whether lowering damage would do anything: it is not lowered yet. |
| [`IsUsedHPCureItem`](#isusedhpcureitem) | Tells whether a healing item would do anything: the HP are not full. |
| [`IsUsedHPCureSkill`](#isusedhpcureskill) | Tells whether healing would do anything: the HP are not full. |
| [`IsUsedItem`](#isuseditem) | Tells whether an item would do anything to somebody. |
| [`IsUsedKajyandaSkill`](#isusedkajyandaskill) | Tells whether changing stats would do anything: they are not at their end yet. |
| [`IsUsedKajyandaSkillCommon`](#isusedkajyandaskillcommon) | Tells the same for one stat. |
| [`IsUsedKarnSkill`](#isusedkarnskill) | Tells whether a barrier would do anything: the target has none like it. |
| [`IsUsedMPCureItem`](#isusedmpcureitem) | Tells whether an item that gives MP would do anything: they are not full. |
| [`IsUsedMPCureSkill`](#isusedmpcureskill) | Tells whether giving MP would do anything: they are not full. |
| [`IsUsedPass`](#isusedpass) | Tells whether passing the turn on would do anything. |
| [`IsUsedPressIcon`](#isusedpressicon) | Always true. |
| [`IsUsedPrevTurnAvoid`](#isusedprevturnavoid) | Tells whether an attack missed the user in the turn before. |
| [`IsUsedProvokeSkill`](#isusedprovokeskill) | Tells whether drawing the attacks would do anything: less than three turns are left of it. |
| [`IsUsedRecomeSkill`](#isusedrecomeskill) | Tells whether reviving would do anything: the target has fallen. |
| [`IsUsedSkill`](#isusedskill) | Tells whether a skill would do anything to somebody, by asking all the questions below that belong to it. |
| [`IsUsedSkillStock`](#isusedskillstock) | Tells whether a skill would do anything to a demon in the stock. |
| [`IsUseItemCommand`](#isuseitemcommand) | Tells whether an item can be chosen now: it would do something to somebody. |
| [`IsUseItemCommandMainWork`](#isuseitemcommandmainwork) | Tells whether an item can be chosen now: it would do something to somebody. |
| [`IsUseItemTargetSelect`](#isuseitemtargetselect) | Tells whether an item may be aimed at somebody. |
| [`IsUseSkillCommand`](#isuseskillcommand) | Tells whether a skill can be chosen now: it would do something to somebody. |
| [`IsUseSkillTargetSelect`](#isuseskilltargetselect) | Tells whether a skill may be aimed at somebody. |
| [`SettleCriticalFunc`](#settlecriticalfunc) | Works out for the skill menu, for every skill of a fighter: what it costs, whether it can be used now, and whether it is sure to win a Press Turn icon with some enemy. A weakness counts only once it is known. |
| [`SettleCriticalSkill`](#settlecriticalskill) | Tells whether an attack is sure to win a Press Turn icon: it hits a weakness, or it is sure to be critical. |

### CheckAddGaugeSkill

Tells whether a skill fills the Magatsuhi gauge.

```lua
smtvv.async_lib.CheckAddGaugeSkill(skill: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |

**Gives** boolean

In the game: `CheckAddGaugeSkill({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckAidClearSkill

Tells whether a skill takes raised stats and barriers away.

```lua
smtvv.async_lib.CheckAidClearSkill(skill: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |

**Gives** boolean

In the game: `CheckAidClearSkill({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckAnalyzeSkill

Tells whether a skill analyses an enemy.

```lua
smtvv.async_lib.CheckAnalyzeSkill(skill: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |

**Gives** boolean

In the game: `CheckAnalyzeSkill({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckBstCureSkill

Tells whether a skill cures ailments.

```lua
smtvv.async_lib.CheckBstCureSkill(skill: SkillBaseData, Player: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### CheckBstSkill

Tells whether a skill only causes an ailment.

```lua
smtvv.async_lib.CheckBstSkill(skill: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |

**Gives** boolean

In the game: `CheckBstSkill({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckChargeSkill

Tells whether a skill charges the next attack.

```lua
smtvv.async_lib.CheckChargeSkill(skill: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |

**Gives** boolean

In the game: `CheckChargeSkill({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckDamageCutSkill

Tells whether a skill lowers the damage taken.

```lua
smtvv.async_lib.CheckDamageCutSkill(skill: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |

**Gives** boolean

In the game: `CheckDamageCutSkill({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckHPCureItem

Tells whether an item heals HP.

```lua
smtvv.async_lib.CheckHPCureItem(Item: UseItemData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Item` | [UseItemData](structs.md#useitemdata) | the item's data, as `item_data` gives it |

**Gives** boolean

In the game: `CheckHPCureItem({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckHPCureSkill

Tells whether a skill heals HP.

```lua
smtvv.async_lib.CheckHPCureSkill(skill: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |

**Gives** boolean

In the game: `CheckHPCureSkill({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BtlAI_DemiFiendNkmBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckKajyandaSkill

Tells whether a skill raises or lowers stats in battle (such as Tarukaja or Tarunda).

```lua
smtvv.async_lib.CheckKajyandaSkill(skill: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |

**Gives** boolean

In the game: `CheckKajyandaSkill({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckKarnSkill

Tells whether a skill sets up a barrier (such as Makarakarn).

```lua
smtvv.async_lib.CheckKarnSkill(skill: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |

**Gives** boolean

In the game: `CheckKarnSkill({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckMPCureItem

Tells whether an item gives MP back.

```lua
smtvv.async_lib.CheckMPCureItem(Item: UseItemData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Item` | [UseItemData](structs.md#useitemdata) | the item's data, as `item_data` gives it |

**Gives** boolean

In the game: `CheckMPCureItem({m_AgiUp = 0, m_All = 0, m_BattleSortType = 0, …)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckMPCureSkill

Tells whether a skill gives MP back.

```lua
smtvv.async_lib.CheckMPCureSkill(skill: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |

**Gives** boolean

In the game: `CheckMPCureSkill({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckPass

Tells whether a skill passes the turn on.

```lua
smtvv.async_lib.CheckPass(skill: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |

**Gives** boolean

In the game: `CheckPass({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckPressIcon

Tells whether a skill changes the press turn icons.

```lua
smtvv.async_lib.CheckPressIcon(skill: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |

**Gives** boolean

In the game: `CheckPressIcon({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckPrevTurnAvoid

Tells whether a skill needs an attack to have missed the user in the turn before.

```lua
smtvv.async_lib.CheckPrevTurnAvoid(skill: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |

**Gives** boolean

In the game: `CheckPrevTurnAvoid({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckProvokeSkill

Tells whether a skill draws the enemies' attacks.

```lua
smtvv.async_lib.CheckProvokeSkill(skill: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |

**Gives** boolean

In the game: `CheckProvokeSkill({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckRecomeSkill

Tells whether a skill revives.

```lua
smtvv.async_lib.CheckRecomeSkill(skill: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |

**Gives** boolean

In the game: `CheckRecomeSkill({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetAddMagatsuhiSkillId

Lists the Magatsuhi skills a unit can use now, by its race and the party. The flag `sflag0011_MagatsuhiGaugeLock` empties the list.

```lua
smtvv.async_lib.GetAddMagatsuhiSkillId(Player: BtlParty, partyAll: list of BtlParty) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `partyAll` | list of [BtlParty](structs.md#btlparty) | everybody on that side |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetBarrierType

Tells which of a unit's counters a barrier uses.

```lua
smtvv.async_lib.GetBarrierType(barrier: integer, attr: E_ATTRIBUTE_TYPE) -> E_BTL_CNT
```

| Takes | Type | |
| --- | --- | --- |
| `barrier` | integer | 2 for blocking, 4 for draining, any other for repelling |
| `attr` | [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type) | the element |

**Gives** [E_BTL_CNT](enums.md#e_btl_cnt)

In the game: `GetBarrierType(1, "E_ATTRIBUTE_TYPE_PHISICS")` gave `"E_BTL_CNT_REFLEX_PHISICS"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetRecoveryHPUpRate

Tells by how much a skill's healing is raised, in percent: the highest that counts of its own, a state's and the Nahobino's.

```lua
smtvv.async_lib.GetRecoveryHPUpRate(skill: SkillBaseData, Player: BtlParty, party: BtlParty) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetSkillBarrierCount

Tells how many turns a skill's barrier holds.

```lua
smtvv.async_lib.GetSkillBarrierCount(skill: SkillBaseData, Player: BtlParty, party: BtlParty) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedAddGaugeSkill

Tells whether filling the Magatsuhi gauge would do anything: it is not full, and it is that side's turn to fill it.

```lua
smtvv.async_lib.IsUsedAddGaugeSkill(mainWork: Object, skill: SkillBaseData, PlayerUpliftingGauge: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mainWork` | Object | the battle, a `BattleMain` |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `PlayerUpliftingGauge` | integer |  |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedAidClearSkill

Tells whether taking raised stats and barriers away would do anything: the target has some.

```lua
smtvv.async_lib.IsUsedAidClearSkill(skill: SkillBaseData, Player: BtlParty, party: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedAnalyzeSkill

Tells whether analysing would do anything: the target is not known yet.

```lua
smtvv.async_lib.IsUsedAnalyzeSkill(skill: SkillBaseData, party: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedBstCureSkill

Tells whether curing would do anything: the target has an ailment and stands.

```lua
smtvv.async_lib.IsUsedBstCureSkill(skill: SkillBaseData, party: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedBstSkill

Tells whether an ailment would do anything: the target does not have it yet.

```lua
smtvv.async_lib.IsUsedBstSkill(skill: SkillBaseData, party: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedChargeSkill

Tells whether charging would do anything: the target is not charged yet.

```lua
smtvv.async_lib.IsUsedChargeSkill(skill: SkillBaseData, party: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedDamageCutSkill

Tells whether lowering damage would do anything: it is not lowered yet.

```lua
smtvv.async_lib.IsUsedDamageCutSkill(skill: SkillBaseData, party: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedHPCureItem

Tells whether a healing item would do anything: the HP are not full.

```lua
smtvv.async_lib.IsUsedHPCureItem(skill: UseItemData, Player: BtlParty, party: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [UseItemData](structs.md#useitemdata) | the skill's data, as `skill_data` gives it |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedHPCureSkill

Tells whether healing would do anything: the HP are not full.

```lua
smtvv.async_lib.IsUsedHPCureSkill(skill: SkillBaseData, Player: BtlParty, party: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedItem

Tells whether an item would do anything to somebody.

```lua
smtvv.async_lib.IsUsedItem(Item: UseItemData, Player: BtlParty, party: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Item` | [UseItemData](structs.md#useitemdata) | the item's data, as `item_data` gives it |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedKajyandaSkill

Tells whether changing stats would do anything: they are not at their end yet.

```lua
smtvv.async_lib.IsUsedKajyandaSkill(skill: SkillBaseData, Player: BtlParty, party: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedKajyandaSkillCommon

Tells the same for one stat.

```lua
smtvv.async_lib.IsUsedKajyandaSkillCommon(Player: BtlParty, party: BtlParty, kajyanndaValue: integer, kajyanndaTurn: integer, kajyandaType: E_BTL_CNT, kajyandaTurnType: E_BTL_CNT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |
| `kajyanndaValue` | integer | how many steps up or down |
| `kajyanndaTurn` | integer | for how many turns |
| `kajyandaType` | [E_BTL_CNT](enums.md#e_btl_cnt) | the stat's counter |
| `kajyandaTurnType` | [E_BTL_CNT](enums.md#e_btl_cnt) | the counter of its turns |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedKarnSkill

Tells whether a barrier would do anything: the target has none like it.

```lua
smtvv.async_lib.IsUsedKarnSkill(skill: SkillBaseData, Player: BtlParty, party: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedMPCureItem

Tells whether an item that gives MP would do anything: they are not full.

```lua
smtvv.async_lib.IsUsedMPCureItem(skill: UseItemData, Player: BtlParty, party: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [UseItemData](structs.md#useitemdata) | the skill's data, as `skill_data` gives it |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedMPCureSkill

Tells whether giving MP would do anything: they are not full.

```lua
smtvv.async_lib.IsUsedMPCureSkill(skill: SkillBaseData, party: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedPass

Tells whether passing the turn on would do anything.

```lua
smtvv.async_lib.IsUsedPass(mainWork: Object, skill: SkillBaseData, Player: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mainWork` | Object | the battle, a `BattleMain` |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedPressIcon

Always true.

```lua
smtvv.async_lib.IsUsedPressIcon(mainWork: Object, skill: SkillBaseData, Player: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mainWork` | Object | the battle, a `BattleMain` |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedPrevTurnAvoid

Tells whether an attack missed the user in the turn before.

```lua
smtvv.async_lib.IsUsedPrevTurnAvoid(skill: SkillBaseData, Player: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedProvokeSkill

Tells whether drawing the attacks would do anything: less than three turns are left of it.

```lua
smtvv.async_lib.IsUsedProvokeSkill(skill: SkillBaseData, party: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedRecomeSkill

Tells whether reviving would do anything: the target has fallen.

```lua
smtvv.async_lib.IsUsedRecomeSkill(skill: SkillBaseData, party: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedSkill

Tells whether a skill would do anything to somebody, by asking all the questions below that belong to it.

```lua
smtvv.async_lib.IsUsedSkill(mainWork: Object, skill: SkillBaseData, Player: BtlParty, party: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mainWork` | Object | the battle, a `BattleMain` |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUsedSkillStock

Tells whether a skill would do anything to a demon in the stock.

```lua
smtvv.async_lib.IsUsedSkillStock(skill: SkillBaseData, Player: BtlParty, party: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `party` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUseItemCommand

Tells whether an item can be chosen now: it would do something to somebody.

```lua
smtvv.async_lib.IsUseItemCommand(mainWork: Object, Item: UseItemData, Player: BtlParty, partyAll: list of BtlParty, isEscape: boolean, isUse: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mainWork` | Object | the battle, a `BattleMain` |
| `Item` | [UseItemData](structs.md#useitemdata) | the item's data, as `item_data` gives it |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `partyAll` | list of [BtlParty](structs.md#btlparty) | everybody on that side |
| `isEscape` | boolean | true when the player may flee from this battle |
| `isUse` | boolean |  |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUseItemCommandMainWork

Tells whether an item can be chosen now: it would do something to somebody.

```lua
smtvv.async_lib.IsUseItemCommandMainWork(mainWork: Object, Item: UseItemData, Player: BtlParty, isEscape: boolean, isUse: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mainWork` | Object | the battle, a `BattleMain` |
| `Item` | [UseItemData](structs.md#useitemdata) | the item's data, as `item_data` gives it |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `isEscape` | boolean | true when the player may flee from this battle |
| `isUse` | boolean |  |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleCommand`.

*Read in its code. From the game's own Blueprints that use it.*

### IsUseItemTargetSelect

Tells whether an item may be aimed at somebody.

```lua
smtvv.async_lib.IsUseItemTargetSelect(mainWork: Object, Item: UseItemData, user: BtlParty, target: BtlParty, isUse: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mainWork` | Object | the battle, a `BattleMain` |
| `Item` | [UseItemData](structs.md#useitemdata) | the item's data, as `item_data` gives it |
| `user` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `target` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |
| `isUse` | boolean | what is given back when nothing speaks against it |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleCommand`.

*From the game's own Blueprints that use it.*

### IsUseSkillCommand

Tells whether a skill can be chosen now: it would do something to somebody.

```lua
smtvv.async_lib.IsUseSkillCommand(mainWork: Object, skill: SkillBaseData, Player: BtlParty, partyAll: list of BtlParty, isEscape: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mainWork` | Object | the battle, a `BattleMain` |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `partyAll` | list of [BtlParty](structs.md#btlparty) | everybody on that side |
| `isEscape` | boolean | true when the player may flee from this battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUseSkillTargetSelect

Tells whether a skill may be aimed at somebody.

```lua
smtvv.async_lib.IsUseSkillTargetSelect(mainWork: Object, skill: SkillBaseData, user: BtlParty, target: BtlParty, isUse: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mainWork` | Object | the battle, a `BattleMain` |
| `skill` | [SkillBaseData](structs.md#skillbasedata) | the skill's data, as `skill_data` gives it |
| `user` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `target` | [BtlParty](structs.md#btlparty) | whom it is meant for, a unit of the battle |
| `isUse` | boolean | what is given back when nothing speaks against it |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleCommand`.

*From the game's own Blueprints that use it.*

### SettleCriticalFunc

Works out for the skill menu, for every skill of a fighter: what it costs, whether it can be used now, and whether it is sure to win a Press Turn icon with some enemy. A weakness counts only once it is known.

```lua
smtvv.async_lib.SettleCriticalFunc(BattleMain: BattleMainWorkBase, Player: BtlParty, Enemy: list of BtlParty, partyAll: list of BtlParty) -> result: list of SkillCriticalValueOne, bFinished: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `BattleMain` | BattleMainWorkBase | the battle, a `BattleMain` |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `Enemy` | list of [BtlParty](structs.md#btlparty) |  |
| `partyAll` | list of [BtlParty](structs.md#btlparty) | everybody on that side |

**Gives** a row for each enemy and one for all together, and whether the work is done

**Called by** no Blueprint of the game.

*Read in its code.*

### SettleCriticalSkill

Tells whether an attack is sure to win a Press Turn icon: it hits a weakness, or it is sure to be critical.

```lua
smtvv.async_lib.SettleCriticalSkill(Player: BtlParty, Enemy: BtlParty, SkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Player` | [BtlParty](structs.md#btlparty) | who uses it |
| `Enemy` | [BtlParty](structs.md#btlparty) | whom it hits |
| `SkillId` | integer | the skill's number; -1 for the ordinary attack |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleTargetSelect`.

*Read in its code. From the game's own Blueprints that use it.*
