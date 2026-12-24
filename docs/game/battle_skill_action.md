# How a skill is played

`smtvv.battle_skill_action`, the game's `BPL_BattleSkillAction`.

Builds the description of what a skill just did, which the battle then plays: who acts, whom it hits, the damage, who falls. Each function takes the description and gives a new one with one thing added. The battle builds it in its own code; a mod can use these to play a skill by itself.

| Function | What it does |
| --- | --- |
| [`BattleSkillActionDescAddDrainHPMP`](#battleskillactiondescadddrainhpmp) | Adds HP and MP the user gets from the ones it hits. |
| [`BattleSkillActionDescAddExtendAction`](#battleskillactiondescaddextendaction) | Adds something that happens after the skill. |
| [`BattleSkillActionDescAddTargetInfo`](#battleskillactiondescaddtargetinfo) | Adds somebody the skill hits. |
| [`BattleSkillActionDescSetActorIndex`](#battleskillactiondescsetactorindex) | Sets who acts. |
| [`BattleSkillActionDescSetCounterOn`](#battleskillactiondescsetcounteron) | Sets that it is a counterattack. |
| [`BattleSkillActionDescSetExtraAction`](#battleskillactiondescsetextraaction) | Sets that no skill is played but what an ailment does, such as waking up or acting on its own. |
| [`BattleSkillActionDescSetSkillID`](#battleskillactiondescsetskillid) | Sets which skill is played. |
| [`BattleSkillActionGetSkillMasterEffectID`](#battleskillactiongetskillmastereffectid) | Tells which effect an innate skill shows in it, and over whom. |
| [`BattleSkillActionIsSkillMasterExec`](#battleskillactionisskillmasterexec) | Tells whether an innate skill has a part in it. |
| [`BattleSkillActionIsTargetDead`](#battleskillactionistargetdead) | Tells whether somebody the skill hits falls. |
| [`BattleSkillActionIsTargetNum`](#battleskillactionistargetnum) | Tells how many the skill hits. |
| [`BattleSkillActionLoadTable`](#battleskillactionloadtable) | Reads a table of how skills look, the scene for each. |
| [`BattleSkillActionTargetInfoComboOn`](#battleskillactiontargetinfocomboon) | Sets that the hit is part of a combo. |
| [`BattleSkillActionTargetInfoGuardOn`](#battleskillactiontargetinfoguardon) | Sets that they guard. |
| [`BattleSkillActionTargetInfoResistOn`](#battleskillactiontargetinforesiston) | Sets that they resist. |
| [`BattleSkillActionTargetInfoSetAid`](#battleskillactiontargetinfosetaid) | Sets which raising or lowering is shown over them. |
| [`BattleSkillActionTargetInfoSetBst`](#battleskillactiontargetinfosetbst) | Sets which ailment they get. |
| [`BattleSkillActionTargetInfoSetCounterOn`](#battleskillactiontargetinfosetcounteron) | Sets that they strike back. |
| [`BattleSkillActionTargetInfoSetCriticalLevel`](#battleskillactiontargetinfosetcriticallevel) | Sets how strongly a critical hit is shown. |
| [`BattleSkillActionTargetInfoSetDeadOff`](#battleskillactiontargetinfosetdeadoff) | Sets that their fall is not shown. |
| [`BattleSkillActionTargetInfoSetDeadOn`](#battleskillactiontargetinfosetdeadon) | Sets that they fall. |
| [`BattleSkillActionTargetInfoSetHit`](#battleskillactiontargetinfosethit) | Adds one hit. |
| [`BattleSkillActionTargetInfoSetHitFull`](#battleskillactiontargetinfosethitfull) | Adds one hit with everything it does. |
| [`BattleSkillActionTargetInfoSetNahobinoBreakOn`](#battleskillactiontargetinfosetnahobinobreakon) | Sets that the Nahobino's guard breaks. |
| [`BattleSkillActionTargetInfoSetRecBst`](#battleskillactiontargetinfosetrecbst) | Sets which ailments they are cured of. |
| [`BattleSkillActionTargetInfoSetRecHP`](#battleskillactiontargetinfosetrechp) | Sets how many HP a hit heals. |
| [`BattleSkillActionTargetInfoSetRecMP`](#battleskillactiontargetinfosetrecmp) | Sets how many MP a hit gives back. |
| [`BattleSkillActionTargetInfoSetTargetIndex`](#battleskillactiontargetinfosettargetindex) | Sets who is hit. |

### BattleSkillActionDescAddDrainHPMP

Adds HP and MP the user gets from the ones it hits.

```lua
smtvv.battle_skill_action.BattleSkillActionDescAddDrainHPMP(src: SkillActionDesc, drainHP: integer, drainMP: integer) -> SkillActionDesc
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionDesc](structs.md#skillactiondesc) | the description so far |
| `drainHP` | integer | the HP |
| `drainMP` | integer | the MP |

**Gives** [SkillActionDesc](structs.md#skillactiondesc)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionDescAddExtendAction

Adds something that happens after the skill.

```lua
smtvv.battle_skill_action.BattleSkillActionDescAddExtendAction(src: SkillActionDesc, extend: SkillActionExtend) -> SkillActionDesc
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionDesc](structs.md#skillactiondesc) | the description so far |
| `extend` | [SkillActionExtend](structs.md#skillactionextend) | what happens |

**Gives** [SkillActionDesc](structs.md#skillactiondesc)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionDescAddTargetInfo

Adds somebody the skill hits.

```lua
smtvv.battle_skill_action.BattleSkillActionDescAddTargetInfo(src: SkillActionDesc, Data: SkillActionTargetInfo, isReflex: boolean) -> SkillActionDesc
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionDesc](structs.md#skillactiondesc) | the description so far |
| `Data` | [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | what happens to them |
| `isReflex` | boolean | true when the skill was repelled onto them |

**Gives** [SkillActionDesc](structs.md#skillactiondesc)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionDescSetActorIndex

Sets who acts.

```lua
smtvv.battle_skill_action.BattleSkillActionDescSetActorIndex(src: SkillActionDesc, partyIndex: integer) -> SkillActionDesc
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionDesc](structs.md#skillactiondesc) | the description so far |
| `partyIndex` | integer | their place in the battle |

**Gives** [SkillActionDesc](structs.md#skillactiondesc)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionDescSetCounterOn

Sets that it is a counterattack.

```lua
smtvv.battle_skill_action.BattleSkillActionDescSetCounterOn(src: SkillActionDesc) -> SkillActionDesc
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionDesc](structs.md#skillactiondesc) | the description so far |

**Gives** [SkillActionDesc](structs.md#skillactiondesc)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionDescSetExtraAction

Sets that no skill is played but what an ailment does, such as waking up or acting on its own.

```lua
smtvv.battle_skill_action.BattleSkillActionDescSetExtraAction(src: SkillActionDesc, Action: E_BTL_EXTRA_ACTION) -> SkillActionDesc
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionDesc](structs.md#skillactiondesc) | the description so far |
| `Action` | [E_BTL_EXTRA_ACTION](enums.md#e_btl_extra_action) | what the ailment does |

**Gives** [SkillActionDesc](structs.md#skillactiondesc)

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### BattleSkillActionDescSetSkillID

Sets which skill is played.

```lua
smtvv.battle_skill_action.BattleSkillActionDescSetSkillID(src: SkillActionDesc, SkillId: integer, ItemId: integer) -> SkillActionDesc
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionDesc](structs.md#skillactiondesc) | the description so far |
| `SkillId` | integer | the skill's number |
| `ItemId` | integer | the item it comes from, or 0 |

**Gives** [SkillActionDesc](structs.md#skillactiondesc)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionGetSkillMasterEffectID

Tells which effect an innate skill shows in it, and over whom.

```lua
smtvv.battle_skill_action.BattleSkillActionGetSkillMasterEffectID(src: SkillActionDesc) -> effectID: integer, target: E_SKILL_MASTER_TARGET
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionDesc](structs.md#skillactiondesc) | the description so far |

**Gives** `effectID` (integer), `target` ([E_SKILL_MASTER_TARGET](enums.md#e_skill_master_target))

**Called by** 1 function of the game's Blueprints, in `BattleSkillActionBase`.

*Read in its code. From the game's own Blueprints that use it.*

### BattleSkillActionIsSkillMasterExec

Tells whether an innate skill has a part in it.

```lua
smtvv.battle_skill_action.BattleSkillActionIsSkillMasterExec(src: SkillActionDesc) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionDesc](structs.md#skillactiondesc) | the description so far |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleSkillActionBase`.

*Read in its code. From the game's own Blueprints that use it.*

### BattleSkillActionIsTargetDead

Tells whether somebody the skill hits falls.

```lua
smtvv.battle_skill_action.BattleSkillActionIsTargetDead(src: SkillActionDesc, Index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionDesc](structs.md#skillactiondesc) | the description so far |
| `Index` | integer | which of them, from 0 |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionIsTargetNum

Tells how many the skill hits.

```lua
smtvv.battle_skill_action.BattleSkillActionIsTargetNum(src: SkillActionDesc) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionDesc](structs.md#skillactiondesc) | the description so far |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionLoadTable

Reads a table of how skills look, the scene for each.

```lua
smtvv.battle_skill_action.BattleSkillActionLoadTable(DataTable: DataTable, OutMap: map of name to BattleSkillAction_Raw) -> boolean, OutMap: map of name to BattleSkillAction_Raw
```

| Takes | Type | |
| --- | --- | --- |
| `DataTable` | DataTable | the table |
| `OutMap` | map of name to [BattleSkillAction_Raw](structs.md#battleskillaction_raw) | what is there already |

**Gives** whether it could, and all rows by name

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionTargetInfoComboOn

Sets that the hit is part of a combo.

```lua
smtvv.battle_skill_action.BattleSkillActionTargetInfoComboOn(src: SkillActionTargetInfo) -> SkillActionTargetInfo
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | the description so far |

**Gives** [SkillActionTargetInfo](structs.md#skillactiontargetinfo)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionTargetInfoGuardOn

Sets that they guard.

```lua
smtvv.battle_skill_action.BattleSkillActionTargetInfoGuardOn(src: SkillActionTargetInfo) -> SkillActionTargetInfo
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | the description so far |

**Gives** [SkillActionTargetInfo](structs.md#skillactiontargetinfo)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionTargetInfoResistOn

Sets that they resist.

```lua
smtvv.battle_skill_action.BattleSkillActionTargetInfoResistOn(src: SkillActionTargetInfo) -> SkillActionTargetInfo
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | the description so far |

**Gives** [SkillActionTargetInfo](structs.md#skillactiontargetinfo)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionTargetInfoSetAid

Sets which raising or lowering is shown over them.

```lua
smtvv.battle_skill_action.BattleSkillActionTargetInfoSetAid(src: SkillActionTargetInfo, aid: E_BTL_SKILL_ACTION_AID) -> SkillActionTargetInfo
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | the description so far |
| `aid` | [E_BTL_SKILL_ACTION_AID](enums.md#e_btl_skill_action_aid) |  |

**Gives** [SkillActionTargetInfo](structs.md#skillactiontargetinfo)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionTargetInfoSetBst

Sets which ailment they get.

```lua
smtvv.battle_skill_action.BattleSkillActionTargetInfoSetBst(src: SkillActionTargetInfo, bst: integer) -> SkillActionTargetInfo
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | the description so far |
| `bst` | integer | the ailments, one bit for each |

**Gives** [SkillActionTargetInfo](structs.md#skillactiontargetinfo)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionTargetInfoSetCounterOn

Sets that they strike back.

```lua
smtvv.battle_skill_action.BattleSkillActionTargetInfoSetCounterOn(src: SkillActionTargetInfo) -> SkillActionTargetInfo
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | the description so far |

**Gives** [SkillActionTargetInfo](structs.md#skillactiontargetinfo)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionTargetInfoSetCriticalLevel

Sets how strongly a critical hit is shown.

```lua
smtvv.battle_skill_action.BattleSkillActionTargetInfoSetCriticalLevel(src: SkillActionTargetInfo, Value: integer) -> SkillActionTargetInfo
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | the description so far |
| `Value` | integer | the strength |

**Gives** [SkillActionTargetInfo](structs.md#skillactiontargetinfo)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionTargetInfoSetDeadOff

Sets that their fall is not shown.

```lua
smtvv.battle_skill_action.BattleSkillActionTargetInfoSetDeadOff(src: SkillActionTargetInfo) -> SkillActionTargetInfo
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | the description so far |

**Gives** [SkillActionTargetInfo](structs.md#skillactiontargetinfo)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionTargetInfoSetDeadOn

Sets that they fall.

```lua
smtvv.battle_skill_action.BattleSkillActionTargetInfoSetDeadOn(src: SkillActionTargetInfo, deadType: E_BTL_DEAD_EFFECT) -> SkillActionTargetInfo
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | the description so far |
| `deadType` | [E_BTL_DEAD_EFFECT](enums.md#e_btl_dead_effect) | how |

**Gives** [SkillActionTargetInfo](structs.md#skillactiontargetinfo)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionTargetInfoSetHit

Adds one hit.

```lua
smtvv.battle_skill_action.BattleSkillActionTargetInfoSetHit(src: SkillActionTargetInfo, Value: E_BTL_REFLECT_RES_TYPE, damageHit: E_BTL_DAMAGE_HIT_TYPE, Damage: integer, damageReal: integer) -> SkillActionTargetInfo
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | the description so far |
| `Value` | [E_BTL_REFLECT_RES_TYPE](enums.md#e_btl_reflect_res_type) | what became of it: hit, repelled, drained, blocked, missed, … |
| `damageHit` | [E_BTL_DAMAGE_HIT_TYPE](enums.md#e_btl_damage_hit_type) | normal, critical or on a weakness |
| `Damage` | integer | the damage that is shown |
| `damageReal` | integer | the HP that are really lost |

**Gives** [SkillActionTargetInfo](structs.md#skillactiontargetinfo)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionTargetInfoSetHitFull

Adds one hit with everything it does.

```lua
smtvv.battle_skill_action.BattleSkillActionTargetInfoSetHitFull(src: SkillActionTargetInfo, Value: E_BTL_REFLECT_RES_TYPE, damageHit: E_BTL_DAMAGE_HIT_TYPE, Damage: integer, damageReal: integer, rec: integer, damageMP: integer, recMP: integer) -> SkillActionTargetInfo
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | the description so far |
| `Value` | [E_BTL_REFLECT_RES_TYPE](enums.md#e_btl_reflect_res_type) | what became of it: hit, repelled, drained, blocked, missed, … |
| `damageHit` | [E_BTL_DAMAGE_HIT_TYPE](enums.md#e_btl_damage_hit_type) | normal, critical or on a weakness |
| `Damage` | integer | the damage that is shown |
| `damageReal` | integer | the HP that are really lost |
| `rec` | integer | the HP that are healed |
| `damageMP` | integer | the MP that are lost |
| `recMP` | integer | the MP that are given back |

**Gives** [SkillActionTargetInfo](structs.md#skillactiontargetinfo)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionTargetInfoSetNahobinoBreakOn

Sets that the Nahobino's guard breaks.

```lua
smtvv.battle_skill_action.BattleSkillActionTargetInfoSetNahobinoBreakOn(src: SkillActionTargetInfo) -> SkillActionTargetInfo
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | the description so far |

**Gives** [SkillActionTargetInfo](structs.md#skillactiontargetinfo)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionTargetInfoSetRecBst

Sets which ailments they are cured of.

```lua
smtvv.battle_skill_action.BattleSkillActionTargetInfoSetRecBst(src: SkillActionTargetInfo, bst: integer) -> SkillActionTargetInfo
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | the description so far |
| `bst` | integer | the ailments, one bit for each |

**Gives** [SkillActionTargetInfo](structs.md#skillactiontargetinfo)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionTargetInfoSetRecHP

Sets how many HP a hit heals.

```lua
smtvv.battle_skill_action.BattleSkillActionTargetInfoSetRecHP(src: SkillActionTargetInfo, recHP: integer, Index: integer) -> SkillActionTargetInfo
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | the description so far |
| `recHP` | integer | the HP |
| `Index` | integer | which hit, from 0 |

**Gives** [SkillActionTargetInfo](structs.md#skillactiontargetinfo)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionTargetInfoSetRecMP

Sets how many MP a hit gives back.

```lua
smtvv.battle_skill_action.BattleSkillActionTargetInfoSetRecMP(src: SkillActionTargetInfo, recMP: integer, Index: integer) -> SkillActionTargetInfo
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | the description so far |
| `recMP` | integer | the MP |
| `Index` | integer | which hit, from 0 |

**Gives** [SkillActionTargetInfo](structs.md#skillactiontargetinfo)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleSkillActionTargetInfoSetTargetIndex

Sets who is hit.

```lua
smtvv.battle_skill_action.BattleSkillActionTargetInfoSetTargetIndex(src: SkillActionTargetInfo, partyIndex: integer, fromPartyIndex: integer) -> SkillActionTargetInfo
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | the description so far |
| `partyIndex` | integer | their place in the battle |
| `fromPartyIndex` | integer | whose place they took, when somebody covers another |

**Gives** [SkillActionTargetInfo](structs.md#skillactiontargetinfo)

**Called by** no Blueprint of the game.

*Read in its code.*
