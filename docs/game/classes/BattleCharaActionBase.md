# One fighter's action

`/Script/Project.BattleCharaActionBase`, a kind of `Actor`.

While somebody acts, an object of the class `BattleCharAction_C` leads them through it: choosing, paying, the effect, counterattacks, the end. The battle makes one for each fighter. The functions here are steps of that sequence and belong to it; call them only from a watcher and only when you know the step.

What an action does to the Press Turn icons and to the Magatsuhi gauge is collected hit by hit. The strongest result counts: `SetNewPress` keeps the dearest one for the icons, `SetNewUpliftingType` the one worth the most for the gauge of each side.

```lua
-- Write into the log how each action ends for the icons.
local battle = unreal.class("/Game/Blueprints/Battle/FrameWork/Actors/BattleMain.BattleMain_C")

battle.BP_StepFuncSetTurnChange.on("pre", function(call)
    infinifusion.log(unreal.object.get(call.self, "m_PressType"))
end)
```

| Function | What it does |
| --- | --- |
| [`AddHPRefList`](#addhpreflist) | Changes the copied HP of a fighter. |
| [`AddRenzokuSkillCount`](#addrenzokuskillcount) | Counts one more action of such a skill; after the last one it ends the charge that went with it. |
| [`AddStatus`](#addstatus) | Sets a mark of this action. |
| [`ApplySummonAfterPos`](#applysummonafterpos) | Puts everybody where they stand after a summon. |
| [`BeginSelectorLabelCtrl`](#beginselectorlabelctrl) | Fades the sound for a skill, faster in a fast battle. |
| [`BP_SetSummonTask`](#bp_setsummontask) | The Blueprint's part of a summon. |
| [`CheckHPRefListDead`](#checkhpreflistdead) | Tells whether a fighter who still stands will have fallen after this action. |
| [`CheckNoRenzokuEncountByTalkEnd`](#checknorenzokuencountbytalkend) | Tells whether no other battle may follow because this one ended with a talk. |
| [`CheckStatus`](#checkstatus) | Tells whether this action has a mark, such as `E_BTL_ACT_STAT_AUTO` for the automatic battle or `E_BTL_ACT_STAT_ITEM` for an item. |
| [`ClearCounter`](#clearcounter) | Ends the wish of a fighter to strike back. |
| [`DelStatus`](#delstatus) | Takes a mark of this action away. |
| [`EndSelectorLabelCtrl`](#endselectorlabelctrl) | Sets the sound back after a skill. |
| [`GetCounterIndex`](#getcounterindex) | Gives who strikes back next. |
| [`GetHPRefListHP`](#gethpreflisthp) | Gives the copied HP of a fighter. |
| [`GetReflectCharaList`](#getreflectcharalist) | Lists the fighters a repelled attack comes back to. |
| [`IsEscapeSkill`](#isescapeskill) | Tells whether this action is a skill that ends the battle by fleeing. |
| [`MakeSkillReflectList`](#makeskillreflectlist) | Works out who repels this attack, before it starts. |
| [`MakeSummonAfterDevilList`](#makesummonafterdevillist) | Works out who stands where after a summon. |
| [`RemoveCounterIndex`](#removecounterindex) | Takes the first one off the list of those who strike back. |
| [`SelectPressAndGauge`](#selectpressandgauge) | Takes the result of one hit and notes what it means for the icons and the gauge. A weakness, a critical hit, a miss, a blocked, drained or repelled attack each have their own. |
| [`SeqReadytFunc`](#seqreadytfunc) | A step of the makers' tests. It does nothing in the retail game. |
| [`SeqSkillFunc`](#seqskillfunc) | Works out every hit of the action and hands it to the fighters. |
| [`SetAutoBattleCommandAndTargetSelect`](#setautobattlecommandandtargetselect) | Lets the automatic battle choose the action and its target. It is the one that attacks. |
| [`SetAutoBattleSkillCommandAndTargetSelect`](#setautobattleskillcommandandtargetselect) | Lets the automatic battle use one skill and choose its target. |
| [`SetCounterCommand`](#setcountercommand) | Gives a fighter who strikes back the skill for it, or an ordinary attack. |
| [`SetCounterTargetList`](#setcountertargetlist) | Chooses whom the counterattack hits: the one who attacked, or everybody of the other side. |
| [`SetFlagCharmOrConfuse`](#setflagcharmorconfuse) | Draws whether a charmed or confused fighter does something else than was chosen, and notes it: 50 %, and never for Revival Chant. |
| [`SetHPRefList`](#sethpreflist) | Copies everybody's HP, so that the action can work out who falls before it is shown. |
| [`SetNewPress`](#setnewpress) | Notes how the action ends for the icons, if that is dearer than what is noted. |
| [`SetNewUpliftingType`](#setnewupliftingtype) | Notes what the action adds to a side's Magatsuhi gauge, if that is more than what is noted. |
| [`SetReadyFunc`](#setreadyfunc) | Prepares the action once it is chosen. |
| [`SetRenzokuSkillCommand`](#setrenzokuskillcommand) | Gives a fighter whose skill comes in several actions the next one. |
| [`SetSkillFunc`](#setskillfunc) | Begins the effect of a skill, an item or an attack. |
| [`SetUpliftingOffFlag`](#setupliftingoffflag) | Notes, under the Miracle for it, that an enemy's attack on your side was weakened, for the gauge. |
| [`SetWeakAutoBattleCommandAndTargetSelect`](#setweakautobattlecommandandtargetselect) | Lets the automatic battle choose a skill that hits a weakness, and its target. |
| [`SupportTsukuyomiSummon`](#supporttsukuyomisummon) | Brings Tsukuyomi in as a guest who helps for this action. |
| [`UniqueSkill_CheckChargeDead`](#uniqueskill_checkchargedead) | Tells whether a fighter's innate skill gives them a charge because somebody fell. |
| [`UpdateDelElectrification`](#updatedelelectrification) | Takes the charge of electricity off every enemy that has one, and lists them. |

### AddHPRefList

Changes the copied HP of a fighter.

```lua
AddHPRefList(partyIndex: integer, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Value` | integer | how much; a negative number for damage |

**Called by** no Blueprint of the game.

**See** [`SetHPRefList`](#sethpreflist)

*Read in its code.*

### AddRenzokuSkillCount

Counts one more action of such a skill; after the last one it ends the charge that went with it.

```lua
AddRenzokuSkillCount(srcIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `srcIndex` | integer | the fighter's place in the battle |

**Called by** 3 functions of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### AddStatus

Sets a mark of this action.

```lua
AddStatus(InValue: E_BTL_ACT_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `InValue` | [E_BTL_ACT_STAT](../enums.md#e_btl_act_stat) | the mark |

**Called by** 33 functions of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### ApplySummonAfterPos

Puts everybody where they stand after a summon.

```lua
ApplySummonAfterPos(afterList: map of integer to Transform, summonList: list of integer, returnList: list of integer)
```

| Takes | Type | |
| --- | --- | --- |
| `afterList` | map of integer to [Transform](../engine/values.md#transform) | a place on the ground for each of them |
| `summonList` | list of integer | the places of those who come |
| `returnList` | list of integer | the places of those who go |

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### BeginSelectorLabelCtrl

Fades the sound for a skill, faster in a fast battle.

```lua
BeginSelectorLabelCtrl(BattleTempo: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `BattleTempo` | integer | how fast battles run |

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### BP_SetSummonTask

The Blueprint's part of a summon.

```lua
BP_SetSummonTask(targetIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `targetIndex` | integer | the place of the one who comes |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### CheckHPRefListDead

Tells whether a fighter who still stands will have fallen after this action.

```lua
CheckHPRefListDead(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

**See** [`SetHPRefList`](#sethpreflist)

*Read in its code.*

### CheckNoRenzokuEncountByTalkEnd

Tells whether no other battle may follow because this one ended with a talk.

```lua
CheckNoRenzokuEncountByTalkEnd(TalkResultInfo: TalkResultInfo) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `TalkResultInfo` | [TalkResultInfo](../structs.md#talkresultinfo) | how the talk ended |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckStatus

Tells whether this action has a mark, such as `E_BTL_ACT_STAT_AUTO` for the automatic battle or `E_BTL_ACT_STAT_ITEM` for an item.

```lua
CheckStatus(InValue: E_BTL_ACT_STAT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InValue` | [E_BTL_ACT_STAT](../enums.md#e_btl_act_stat) | the mark |

**Gives** boolean

**Called by** 10 functions of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### ClearCounter

Ends the wish of a fighter to strike back.

```lua
ClearCounter(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### DelStatus

Takes a mark of this action away.

```lua
DelStatus(InValue: E_BTL_ACT_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `InValue` | [E_BTL_ACT_STAT](../enums.md#e_btl_act_stat) | the mark |

**Called by** 4 functions of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### EndSelectorLabelCtrl

Sets the sound back after a skill.

```lua
EndSelectorLabelCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCounterIndex

Gives who strikes back next.

```lua
GetCounterIndex() -> integer
```

**Gives** a place in the battle, or -1 if nobody does

**Called by** 3 functions of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### GetHPRefListHP

Gives the copied HP of a fighter.

```lua
GetHPRefListHP(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** no Blueprint of the game.

**See** [`SetHPRefList`](#sethpreflist)

*Read in its code.*

### GetReflectCharaList

Lists the fighters a repelled attack comes back to.

```lua
GetReflectCharaList() -> list of integer
```

**Gives** their places in the battle

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### IsEscapeSkill

Tells whether this action is a skill that ends the battle by fleeing.

```lua
IsEscapeSkill() -> boolean
```

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BattleCharAction`.

*From the game's own Blueprints that use it.*

### MakeSkillReflectList

Works out who repels this attack, before it starts.

```lua
MakeSkillReflectList()
```

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeSummonAfterDevilList

Works out who stands where after a summon.

```lua
MakeSummonAfterDevilList(nowList: list of integer, summonList: list of integer, returnList: list of integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `nowList` | list of integer | the places of those who stand now |
| `summonList` | list of integer | the places of those who come |
| `returnList` | list of integer | the places of those who go |

**Gives** list of integer

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### RemoveCounterIndex

Takes the first one off the list of those who strike back.

```lua
RemoveCounterIndex()
```

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### SelectPressAndGauge

Takes the result of one hit and notes what it means for the icons and the gauge. A weakness, a critical hit, a miss, a blocked, drained or repelled attack each have their own.

```lua
SelectPressAndGauge(resType: E_BTL_REFLECT_RES_TYPE, DamageType: E_BTL_DAMAGE_HIT_TYPE, srcIndex: integer, dstIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `resType` | [E_BTL_REFLECT_RES_TYPE](../enums.md#e_btl_reflect_res_type) | whether the attack was blocked, drained or repelled |
| `DamageType` | [E_BTL_DAMAGE_HIT_TYPE](../enums.md#e_btl_damage_hit_type) | whether it hit a weakness, was critical, missed or was resisted |
| `srcIndex` | integer | who attacks |
| `dstIndex` | integer | who is hit |

**Called by** no Blueprint of the game.

*Read in its code.*

### SeqReadytFunc

A step of the makers' tests. It does nothing in the retail game.

```lua
SeqReadytFunc()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### SeqSkillFunc

Works out every hit of the action and hands it to the fighters.

```lua
SeqSkillFunc()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### SetAutoBattleCommandAndTargetSelect

Lets the automatic battle choose the action and its target. It is the one that attacks.

```lua
SetAutoBattleCommandAndTargetSelect()
```

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### SetAutoBattleSkillCommandAndTargetSelect

Lets the automatic battle use one skill and choose its target.

```lua
SetAutoBattleSkillCommandAndTargetSelect(SkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCounterCommand

Gives a fighter who strikes back the skill for it, or an ordinary attack.

```lua
SetCounterCommand(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** false if they cannot

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCounterTargetList

Chooses whom the counterattack hits: the one who attacked, or everybody of the other side.

```lua
SetCounterTargetList()
```

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### SetFlagCharmOrConfuse

Draws whether a charmed or confused fighter does something else than was chosen, and notes it: 50 %, and never for Revival Chant.

```lua
SetFlagCharmOrConfuse(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### SetHPRefList

Copies everybody's HP, so that the action can work out who falls before it is shown.

```lua
SetHPRefList()
```

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### SetNewPress

Notes how the action ends for the icons, if that is dearer than what is noted.

```lua
SetNewPress(press_type: E_BTL_PRESS_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `press_type` | [E_BTL_PRESS_TYPE](../enums.md#e_btl_press_type) | how the action ended |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetNewUpliftingType

Notes what the action adds to a side's Magatsuhi gauge, if that is more than what is noted.

```lua
SetNewUpliftingType(partyIndex: integer, Type: E_BTL_UPLIFTING_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | somebody of that side |
| `Type` | [E_BTL_UPLIFTING_TYPE](../enums.md#e_btl_uplifting_type) | what happened |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetReadyFunc

Prepares the action once it is chosen.

```lua
SetReadyFunc()
```

**Called by** 5 functions of the game's Blueprints, in `BattleCharAction`.

*From the game's own Blueprints that use it.*

### SetRenzokuSkillCommand

Gives a fighter whose skill comes in several actions the next one.

```lua
SetRenzokuSkillCommand(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSkillFunc

Begins the effect of a skill, an item or an attack.

```lua
SetSkillFunc()
```

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*From the game's own Blueprints that use it.*

### SetUpliftingOffFlag

Notes, under the Miracle for it, that an enemy's attack on your side was weakened, for the gauge.

```lua
SetUpliftingOffFlag(srcPartyIndex: integer, dstPartyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `srcPartyIndex` | integer | who attacks |
| `dstPartyIndex` | integer | who is hit |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetWeakAutoBattleCommandAndTargetSelect

Lets the automatic battle choose a skill that hits a weakness, and its target.

```lua
SetWeakAutoBattleCommandAndTargetSelect()
```

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### SupportTsukuyomiSummon

Brings Tsukuyomi in as a guest who helps for this action.

```lua
SupportTsukuyomiSummon()
```

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### UniqueSkill_CheckChargeDead

Tells whether a fighter's innate skill gives them a charge because somebody fell.

```lua
UniqueSkill_CheckChargeDead(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateDelElectrification

Takes the charge of electricity off every enemy that has one, and lists them.

```lua
UpdateDelElectrification() -> list of integer
```

**Gives** their places in the battle

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_Desc` | [BtlActionStack](../structs.md#btlactionstack) | who does what to whom, as it was ordered | `BattleCharAction`, `BattleCharActionFactory` |
| `m_SkillActionDesc` | [SkillActionDesc](../structs.md#skillactiondesc) | what the action did to each target; the scene is played from it | `BattleCharAction` |
| `m_UniqueName` | string | its own name, for the log | `BattleCharAction` |
| `m_ActorIndex` | integer | the fighter's place | `BattleCharAction` |
| `m_AddMPCost` | integer | MP the action costs on top of the skill's own | `BattleCharAction` |
| `m_MissByBadStatus` | [E_BAD_STATUS](../enums.md#e_bad_status) | the ailment that kept the fighter from acting | `BattleCharAction` |
| `m_SelectList` | list of integer | 1 for each place that was chosen as a target | `BattleCharAction` |
| `m_NewPressType` | [E_BTL_PRESS_TYPE](../enums.md#e_btl_press_type) | what the action does to the Press Turn icons so far |  |
| `m_NewUpliftingTypeArray` | list of [E_BTL_UPLIFTING_TYPE](../enums.md#e_btl_uplifting_type) | what it adds to the Magatsuhi gauge so far, for each side |  |
| `m_CounterIndex` | integer | the place of who strikes back now, or -1 | `BattleCharAction` |
| `m_CounterIndexArray` | list of integer | those who strike back after it |  |
| `m_PlayerDeadNum` | integer | how many of a side fell by it |  |
| `m_EnemyDeadNum` | integer | how many of a side fell by it |  |
| `m_IsContinueUpdate` | boolean | whether it goes on in the next frame | `BattleCharAction` |
