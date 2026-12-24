# The fighters' data, for the battle's parts

`/Script/Project.BPI_PTMemDataInterface`, a kind of `Interface`.

Every function here can be called on the battle itself: `unreal.object.call(battle, "BI_GetPartyData", 0)`.

| Function | What it does |
| --- | --- |
| [`BI_AddAidCounter`](#bi_addaidcounter) | Adds to one of a fighter's counters, within what that counter can be. |
| [`BI_AddCureHPValue`](#bi_addcurehpvalue) | Adds to the healing that waits for a fighter. |
| [`BI_AddCureMPValue`](#bi_addcurempvalue) | Adds to the MP that wait for a fighter. |
| [`BI_AddDeadCharID`](#bi_adddeadcharid) | Notes which kind of fighter fell. |
| [`BI_AddHPMP`](#bi_addhpmp) | Adds HP or MP to a fighter; a negative number takes away. It stays between 0 and the maximum. An enemy's MP never changes this way. |
| [`BI_AddPrevTurnInfoMinusDamageNum`](#bi_addprevturninfominusdamagenum) | Raises the number `m_MinusDamageNum` of `GetPrevTurnInfo`: how often a fighter was hit in a weakness this turn. |
| [`BI_BstDamageKuishibari`](#bi_bstdamagekuishibari) | Lets a fighter live on after deadly damage from an ailment, if a skill or an item allows it. |
| [`BI_CheckBossFlagDeadEffect`](#bi_checkbossflagdeadeffect) | Tells whether an enemy falls with the bright end of a boss while another one of its kind still stands. |
| [`BI_CheckUseKuiSkill`](#bi_checkusekuiskill) | Tells whether a fighter would live on after a deadly hit, and with which skill or item. |
| [`BI_CheckUseMagatsuhiSkill`](#bi_checkusemagatsuhiskill) | Tells whether a fighter can use a Magatsuhi skill. |
| [`BI_ClampHP`](#bi_clamphp) | Brings HP beyond the maximum back to the maximum. |
| [`BI_ClearBarrierAidCounter`](#bi_clearbarrieraidcounter) | Ends a fighter's shields. |
| [`BI_ClearCharmSkillID`](#bi_clearcharmskillid) | Forgets which skill a charmed fighter was made to use. |
| [`BI_ClearCounter`](#bi_clearcounter) | Forgets the passive that made a fighter strike back. |
| [`BI_ClearDeadCharaID`](#bi_cleardeadcharaid) | Forgets which kinds fell. |
| [`BI_ClearDeadNum`](#bi_cleardeadnum) | Sets the counts of the fallen of both sides back to 0. |
| [`BI_ClearNowCommand`](#bi_clearnowcommand) | Forgets what a fighter was about to do. |
| [`BI_ConditionMapUpdate`](#bi_conditionmapupdate) | Works out again which signs a fighter shows. |
| [`BI_CureHPMPAutoSkill`](#bi_curehpmpautoskill) | Gives a fighter the HP and MP that their passives restore. |
| [`BI_GetAidCounter`](#bi_getaidcounter) | Tells one of a fighter's counters: how far a stat is raised, how many turns a shield stays … |
| [`BI_GetAutoSkillExtraEffectRate`](#bi_getautoskillextraeffectrate) | Multiplies what a fighter's passives give for an effect. |
| [`BI_GetAutoSkillExtraEffectValue`](#bi_getautoskillextraeffectvalue) | Adds up what a fighter's passives give for an effect. |
| [`BI_GetAutoSkillIncludedDefenceAishou`](#bi_getautoskillincludeddefenceaishou) | Lists a fighter's affinities with what their passives change. |
| [`BI_GetBtlCharaData`](#bi_getbtlcharadata) | Gives a fighter's stats, skills and affinities in the battle, a copy. |
| [`BI_GetCharaID`](#bi_getcharaid) | Tells which kind of demon a fighter is, by its number. The Nahobino is 0. |
| [`BI_GetCharaTypeDetail`](#bi_getcharatypedetail) | Tells what a fighter is: the Nahobino, a demon, an enemy, a guest … |
| [`BI_GetCharmSkillID`](#bi_getcharmskillid) | Tells which skill a charmed fighter was made to use. |
| [`BI_GetCondtionMapList`](#bi_getcondtionmaplist) | Lists the states of a fighter the game shows as signs beside the name. |
| [`BI_GetCounterSkill`](#bi_getcounterskill) | Tells the skill a fighter strikes back with. |
| [`BI_GetCureHPValue`](#bi_getcurehpvalue) | Tells the healing that waits for a fighter. |
| [`BI_GetCureMPValue`](#bi_getcurempvalue) | Tells the MP that wait for a fighter. |
| [`BI_GetEnemyUpliftingPartyIndex`](#bi_getenemyupliftingpartyindex) | Tells the place of an enemy on the field, drawn by chance. |
| [`BI_GetHeroData`](#bi_getherodata) | Gives the protagonist's data in the battle. |
| [`BI_GetHeroIndex`](#bi_getheroindex) | Tells the protagonist's place, 0 in most battles. |
| [`BI_GetHitOffset`](#bi_gethitoffset) | Tells the number that `SetHitOffset` set. |
| [`BI_GetHomeTransform`](#bi_gethometransform) | Tells where a fighter stands when they do nothing. |
| [`BI_GetHPRatio`](#bi_gethpratio) | Tells the share of HP a fighter has left, 0 to 1. |
| [`BI_GetHPUpValue`](#bi_gethpupvalue) | Tells how many HP the next healing gives beyond the maximum. |
| [`BI_GetHPUpValueUI`](#bi_gethpupvalueui) | Tells how many HP beyond the maximum the screen shows. |
| [`BI_GetKuiDeadStockPartyIndex`](#bi_getkuideadstockpartyindex) | Gives the place of the stock demon that fell in the protagonist's stead. |
| [`BI_GetKuiLevel`](#bi_getkuilevel) | Tells how a fighter just lived on. |
| [`BI_GetKuishibariCureHP`](#bi_getkuishibaricurehp) | Tells how many HP a fighter gets when they live on. |
| [`BI_GetMagatsuhiSkill`](#bi_getmagatsuhiskill) | Lists the Magatsuhi skills a fighter can use now. The flag `sflag0011_MagatsuhiGaugeLock` empties the list. |
| [`BI_GetMaxHP`](#bi_getmaxhp) | Tells a fighter's maximum HP. |
| [`BI_GetMPRatio`](#bi_getmpratio) | Tells the share of MP a fighter has left, 0 to 1. |
| [`BI_GetNowCommand`](#bi_getnowcommand) | Tells what a fighter is about to do. |
| [`BI_GetNowHP`](#bi_getnowhp) | Tells a fighter's HP. |
| [`BI_GetPartyData`](#bi_getpartydata) | Gives everything the battle knows about one fighter: HP, MP, abilities, ailments, counters, skills. |
| [`BI_GetPartyName`](#bi_getpartyname) | Tells a fighter's name. |
| [`BI_GetPrevCommand`](#bi_getprevcommand) | Tells what a fighter did before. |
| [`BI_GetPrevCommandTurn`](#bi_getprevcommandturn) | Lists what a fighter did in the last turns. |
| [`BI_GetPrevHPRatio`](#bi_getprevhpratio) | Tells the share of HP a fighter had when it was last remembered, 0 before the first time. |
| [`BI_GetPrevTurnInfo`](#bi_getprevturninfo) | Tells what happened to a fighter in an earlier turn: with which elements their own attacks were repelled, drained or blocked, which elements hit them, and which of those hit a weakness. |
| [`BI_GetSide`](#bi_getside) | Tells which side a fighter is on, by who they are. |
| [`BI_GetSkillCost`](#bi_getskillcost) | Tells the MP a skill costs a fighter now. |
| [`BI_GetSkillCostCore`](#bi_getskillcostcore) | Tells the MP a skill costs a fighter by their skills and potentials, without what the battle changes. |
| [`BI_GetSkillTekisei`](#bi_getskilltekisei) | Tells a fighter's potential for a skill. |
| [`BI_GetStartPartyIndexWhenPlayerTargetSelect`](#bi_getstartpartyindexwhenplayertargetselect) | Tells whom the marker stands on first when the player chooses a target. |
| [`BI_IncDeadNum`](#bi_incdeadnum) | Counts one more fallen fighter of a side. |
| [`BI_IsCurrentCommandUseGodSkillSummon`](#bi_iscurrentcommandusegodskillsummon) | Tells whether whoever acts now calls a demon with a skill. |
| [`BI_IsDead`](#bi_isdead) | Tells whether a fighter has fallen. An empty place counts as fallen. |
| [`BI_IsDown`](#bi_isdown) | Tells whether a boss lies on the ground. |
| [`BI_IsElectrification`](#bi_iselectrification) | Tells whether a fighter is charged with electricity, as some bosses are. |
| [`BI_IsExist`](#bi_isexist) | Tells whether somebody is in a place. |
| [`BI_IsGuest`](#bi_isguest) | Tells whether a fighter is a guest. |
| [`BI_IsHaveAutoSkillExtraEffect`](#bi_ishaveautoskillextraeffect) | Tells whether a passive of the fighter has an effect. |
| [`BI_IsHeroIndex`](#bi_isheroindex) | Tells whether a fighter is the protagonist. |
| [`BI_IsInField`](#bi_isinfield) | Tells whether a fighter stands on the field: there, not fallen and gone, not in the stock. |
| [`BI_IsUplifting`](#bi_isuplifting) | Tells whether a fighter's side has used a Magatsuhi skill whose effect lasts. |
| [`BI_MaxSkillTekisei`](#bi_maxskilltekisei) | Sets all of a fighter's potentials to the highest. |
| [`BI_ModeChange`](#bi_modechange) | Turns an enemy into another kind, as bosses do between their forms. |
| [`BI_ResetSkillTekisei`](#bi_resetskilltekisei) | Sets a fighter's potentials back. |
| [`BI_SaveNowHP`](#bi_savenowhp) | Remembers a fighter's HP for `GetPrevHPRatio`. |
| [`BI_SaveNowHPAll`](#bi_savenowhpall) | Remembers everybody's HP for `GetPrevHPRatio`. |
| [`BI_SetAidCounter`](#bi_setaidcounter) | Sets one of a fighter's counters, within what that counter can be. |
| [`BI_SetAidCounterMin`](#bi_setaidcountermin) | Sets one of a fighter's counters to the lowest it can be. |
| [`BI_SetBossFlagDeadEffectOff`](#bi_setbossflagdeadeffectoff) | Takes the marks of a boss away that keep it from falling: that it cannot die, that it stays at no HP, and that it ends in white light. |
| [`BI_SetCharmSkillID`](#bi_setcharmskillid) | Notes which skill a charmed fighter is made to use. |
| [`BI_SetCounterAutoSkill`](#bi_setcounterautoskill) | Notes the passive that makes a fighter strike back. |
| [`BI_SetCounterSkill`](#bi_setcounterskill) | Sets the skill a fighter strikes back with. |
| [`BI_SetCureHPValue`](#bi_setcurehpvalue) | Sets the healing that waits for a fighter. |
| [`BI_SetCureMPValue`](#bi_setcurempvalue) | Sets the MP that wait for a fighter. |
| [`BI_SetDown`](#bi_setdown) | Notes that a boss lies on the ground, or not. |
| [`BI_SetElectrification`](#bi_setelectrification) | Charges a fighter with electricity, or not. |
| [`BI_SetHitOffset`](#bi_sethitoffset) | Sets a number that changes how well a fighter hits. |
| [`BI_SetHomeTransform`](#bi_sethometransform) | Sets where a fighter stands when they do nothing. |
| [`BI_SetHPUpValue`](#bi_sethpupvalue) | Sets how many HP the next healing gives beyond the maximum. |
| [`BI_SetHPUpValueUI`](#bi_sethpupvalueui) | Sets how many HP beyond the maximum the screen shows. |
| [`BI_SetKuiLevel`](#bi_setkuilevel) | Notes how a fighter just lived on. |
| [`BI_SetNowCommand`](#bi_setnowcommand) | Sets what a fighter is about to do. |
| [`BI_SetNowCommandSetAttack`](#bi_setnowcommandsetattack) | Lets a fighter attack next. |
| [`BI_SetNowCommandSetSkill`](#bi_setnowcommandsetskill) | Lets a fighter use a skill next. |
| [`BI_SetNowCommandVarious`](#bi_setnowcommandvarious) | Sets the kind of a fighter's next command and, for a skill, its number. |
| [`BI_SetPoisonDamageRate`](#bi_setpoisondamagerate) | Sets the share of HP that poison takes from a fighter. |
| [`BI_SetPrevCommand`](#bi_setprevcommand) | Notes a fighter's command among what they did before. |
| [`BI_SetPrevTurnInfoAbsAttr`](#bi_setprevturninfoabsattr) | Notes for `GetPrevTurnInfo` that a fighter's attack with an element was drained this turn. |
| [`BI_SetPrevTurnInfoAttrDamaged`](#bi_setprevturninfoattrdamaged) | Notes for `GetPrevTurnInfo` that an element hit a fighter this turn. |
| [`BI_SetPrevTurnInfoBlockAttr`](#bi_setprevturninfoblockattr) | Notes for `GetPrevTurnInfo` that a fighter's attack with an element was blocked this turn. |
| [`BI_SetPrevTurnInfoRefAttr`](#bi_setprevturninforefattr) | Notes for `GetPrevTurnInfo` that a fighter's attack with an element was repelled this turn. |
| [`BI_SetPrevTurnInfoWeakDamaged`](#bi_setprevturninfoweakdamaged) | Notes for `GetPrevTurnInfo` that an element hit a fighter's weakness this turn. |
| [`BI_SetUniqueSkillParty`](#bi_setuniqueskillparty) | Remembers a copy of a fighter, for their Innate Skill. |
| [`BI_SetUplifting`](#bi_setuplifting) | Notes that a fighter's side has used a Magatsuhi skill whose effect lasts, or not. |
| [`BI_UniqueSkill_CheckChaosRuler`](#bi_uniqueskill_checkchaosruler) | Tells whether a fighter's innate skill switches the innate skills of others off. |
| [`BI_UniqueSkill_GetCheatingRate`](#bi_uniqueskill_getcheatingrate) | Gives how many times as likely an innate skill makes the chances of a side. |
| [`BI_UniqueSkill_GetCureActionEnd`](#bi_uniqueskill_getcureactionend) | Gives what a fighter's innate skill restores after an action. |
| [`BI_UniqueSkill_GetCureMPMagatsuhiGaugeMax`](#bi_uniqueskill_getcurempmagatsuhigaugemax) | Gives the MP a fighter gets back when the Magatsuhi gauge is full. |
| [`BI_UniqueSkill_GetCureTurnEnd`](#bi_uniqueskill_getcureturnend) | Gives what a fighter's innate skill restores when the turn ends. |
| [`BI_UniqueSkill_GetCureTurnStart`](#bi_uniqueskill_getcureturnstart) | Gives what a fighter's innate skill restores when the turn starts. |
| [`BI_UniqueSkill_SetAddInfo`](#bi_uniqueskill_setaddinfo) | Draws whether an innate skill with a chance works on this hit, and notes it. |
| [`BI_UpdateAbsKuishibari`](#bi_updateabskuishibari) | Lets a fighter with the innate skill for it survive a fatal hit by draining HP from the first enemy. Ailments go too. |

### BI_AddAidCounter

Adds to one of a fighter's counters, within what that counter can be.

```lua
BI_AddAidCounter(partyIndex: integer, Type: E_BTL_CNT, Point: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Type` | [E_BTL_CNT](../enums.md#e_btl_cnt) | which counter |
| `Point` | integer | how much; a negative number takes away |

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code.*

### BI_AddCureHPValue

Adds to the healing that waits for a fighter.

```lua
BI_AddCureHPValue(partyIndex: integer, addValue: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `addValue` | integer | how many HP |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_AddCureMPValue

Adds to the MP that wait for a fighter.

```lua
BI_AddCureMPValue(partyIndex: integer, addValue: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `addValue` | integer | how many MP |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_AddDeadCharID

Notes which kind of fighter fell.

```lua
BI_AddDeadCharID(side: E_BTL_SIDE, partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side of the one who fell |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code.*

### BI_AddHPMP

Adds HP or MP to a fighter; a negative number takes away. It stays between 0 and the maximum. An enemy's MP never changes this way.

```lua
BI_AddHPMP(partyIndex: integer, InValue: integer, isHP: boolean, isIgnoreDebugFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `InValue` | integer | how much |
| `isHP` | boolean | true for HP, false for MP |
| `isIgnoreDebugFlag` | boolean | true also when the makers' tests keep HP as they are; the game gives false |

**Called by** 1 function of the game's Blueprints, in `BattleActionTask`.

*Read in its code.*

### BI_AddPrevTurnInfoMinusDamageNum

Raises the number `m_MinusDamageNum` of `GetPrevTurnInfo`: how often a fighter was hit in a weakness this turn.

```lua
BI_AddPrevTurnInfoMinusDamageNum(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_BstDamageKuishibari

Lets a fighter live on after deadly damage from an ailment, if a skill or an item allows it.

```lua
BI_BstDamageKuishibari(partyIndex: integer) -> E_KUISHIBARI_LEVEL
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** how they live on, or `"E_KUISHIBARI_LEVEL_NONE"`

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it.*

### BI_CheckBossFlagDeadEffect

Tells whether an enemy falls with the bright end of a boss while another one of its kind still stands.

```lua
BI_CheckBossFlagDeadEffect(dstPartyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `dstPartyIndex` | integer | the enemy's place in the battle |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleActionTaskFactory`.

*Read in its code.*

### BI_CheckUseKuiSkill

Tells whether a fighter would live on after a deadly hit, and with which skill or item.

```lua
BI_CheckUseKuiSkill(partyIndex: integer) -> E_KUISHIBARI_LEVEL
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [E_KUISHIBARI_LEVEL](../enums.md#e_kuishibari_level)

**Called by** no Blueprint of the game.

**See** [`BI_BstDamageKuishibari`](#bi_bstdamagekuishibari)

*Read in its code.*

### BI_CheckUseMagatsuhiSkill

Tells whether a fighter can use a Magatsuhi skill.

```lua
BI_CheckUseMagatsuhiSkill(partyIndex: integer, SkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `SkillId` | integer | the skill's number |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_ClampHP

Brings HP beyond the maximum back to the maximum.

```lua
BI_ClampHP(partyIndex: integer, battleAfter: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `battleAfter` | boolean | true to write the player's HP and MP into the party's data too |

**Called by** 2 functions of the game's Blueprints, in `BattleMain`.

*Read in its code.*

### BI_ClearBarrierAidCounter

Ends a fighter's shields.

```lua
BI_ClearBarrierAidCounter(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_ClearCharmSkillID

Forgets which skill a charmed fighter was made to use.

```lua
BI_ClearCharmSkillID(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it.*

### BI_ClearCounter

Forgets the passive that made a fighter strike back.

```lua
BI_ClearCounter(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_ClearDeadCharaID

Forgets which kinds fell.

```lua
BI_ClearDeadCharaID()
```

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code.*

### BI_ClearDeadNum

Sets the counts of the fallen of both sides back to 0.

```lua
BI_ClearDeadNum()
```

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code.*

### BI_ClearNowCommand

Forgets what a fighter was about to do.

```lua
BI_ClearNowCommand(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** 2 functions of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### BI_ConditionMapUpdate

Works out again which signs a fighter shows.

```lua
BI_ConditionMapUpdate(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code.*

### BI_CureHPMPAutoSkill

Gives a fighter the HP and MP that their passives restore.

```lua
BI_CureHPMPAutoSkill(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code.*

### BI_GetAidCounter

Tells one of a fighter's counters: how far a stat is raised, how many turns a shield stays …

```lua
BI_GetAidCounter(partyIndex: integer, Type: E_BTL_CNT) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Type` | [E_BTL_CNT](../enums.md#e_btl_cnt) | which counter |

**Gives** integer

**Called by** 20 functions of the game's Blueprints, in `BattleAICommand`, `BattleActionTask`, `BattleCharAction`, `BattleCommand`.

**See** [`BI_SetAidCounter`](#bi_setaidcounter)

*Read in its code. Seen in the running game.*

### BI_GetAutoSkillExtraEffectRate

Multiplies what a fighter's passives give for an effect.

```lua
BI_GetAutoSkillExtraEffectRate(partyIndex: integer, Value: E_AUTO_SKILL_EXTRA_EFFECT, is_large: boolean) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Value` | [E_AUTO_SKILL_EXTRA_EFFECT](../enums.md#e_auto_skill_extra_effect) | the effect |
| `is_large` | boolean | true for the largest one instead of the product |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_GetAutoSkillExtraEffectValue

Adds up what a fighter's passives give for an effect.

```lua
BI_GetAutoSkillExtraEffectValue(partyIndex: integer, Value: E_AUTO_SKILL_EXTRA_EFFECT, is_large: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Value` | [E_AUTO_SKILL_EXTRA_EFFECT](../enums.md#e_auto_skill_extra_effect) | the effect |
| `is_large` | boolean | true for the largest one instead of the sum |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_GetAutoSkillIncludedDefenceAishou

Lists a fighter's affinities with what their passives change.

```lua
BI_GetAutoSkillIncludedDefenceAishou(partyIndex: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_GetBtlCharaData

Gives a fighter's stats, skills and affinities in the battle, a copy.

```lua
BI_GetBtlCharaData(partyIndex: integer) -> BtlCharData
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [BtlCharData](../structs.md#btlchardata)

**Called by** 12 functions of the game's Blueprints, in `BattleAICommand`, `BattleCharAction`.

*Read in its code. Seen in the running game.*

### BI_GetCharaID

Tells which kind of demon a fighter is, by its number. The Nahobino is 0.

```lua
BI_GetCharaID(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** 12 functions of the game's Blueprints, in `BattleAICommand`, `BattleCharAction`.

*Read in its code. Seen in the running game.*

### BI_GetCharaTypeDetail

Tells what a fighter is: the Nahobino, a demon, an enemy, a guest …

```lua
BI_GetCharaTypeDetail(partyIndex: integer) -> E_BTL_CHAR_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [E_BTL_CHAR_TYPE](../enums.md#e_btl_char_type)

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_GetCharmSkillID

Tells which skill a charmed fighter was made to use.

```lua
BI_GetCharmSkillID(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** the skill's number, or -1

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_GetCondtionMapList

Lists the states of a fighter the game shows as signs beside the name.

```lua
BI_GetCondtionMapList(partyIndex: integer) -> list of E_BTL_CNT
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** names from `E_BTL_CNT`; an empty list if there is nothing to show

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_GetCounterSkill

Tells the skill a fighter strikes back with.

```lua
BI_GetCounterSkill(partyIndex: integer, IsElectrification: boolean, isUniqueSkillCounter: boolean, isAvoidCounter: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `IsElectrification` | boolean |  |
| `isUniqueSkillCounter` | boolean |  |
| `isAvoidCounter` | boolean |  |

**Gives** the skill's number, or -1

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code.*

### BI_GetCureHPValue

Tells the healing that waits for a fighter.

```lua
BI_GetCureHPValue(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code.*

### BI_GetCureMPValue

Tells the MP that wait for a fighter.

```lua
BI_GetCureMPValue(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BattleCharAction`, `BattleMain`.

*Read in its code.*

### BI_GetEnemyUpliftingPartyIndex

Tells the place of an enemy on the field, drawn by chance.

```lua
BI_GetEnemyUpliftingPartyIndex() -> integer
```

**Gives** the place, or -1

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code.*

### BI_GetHeroData

Gives the protagonist's data in the battle.

```lua
BI_GetHeroData() -> BtlParty
```

**Gives** [BtlParty](../structs.md#btlparty)

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_GetHeroIndex

Tells the protagonist's place, 0 in most battles.

```lua
BI_GetHeroIndex() -> integer
```

**Gives** integer

**Called by** 4 functions of the game's Blueprints, in `BattleAICommand`, `BattleCharAction`, `BP_TalkCtrl`.

*Read in its code. Seen in the running game.*

### BI_GetHitOffset

Tells the number that `SetHitOffset` set.

```lua
BI_GetHitOffset(partyIndex: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_GetHomeTransform

Tells where a fighter stands when they do nothing.

```lua
BI_GetHomeTransform(partyIndex: integer) -> Transform
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [Transform](../engine/values.md#transform)

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_GetHPRatio

Tells the share of HP a fighter has left, 0 to 1.

```lua
BI_GetHPRatio(partyIndex: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_GetHPUpValue

Tells how many HP the next healing gives beyond the maximum.

```lua
BI_GetHPUpValue(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_GetHPUpValueUI

Tells how many HP beyond the maximum the screen shows.

```lua
BI_GetHPUpValueUI(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_GetKuiDeadStockPartyIndex

Gives the place of the stock demon that fell in the protagonist's stead.

```lua
BI_GetKuiDeadStockPartyIndex() -> integer
```

**Gives** a place in the battle, or -1 if there was none

**Called by** 1 function of the game's Blueprints, in `BattleActionTaskFactory`.

*Read in its code. Seen in the running game.*

### BI_GetKuiLevel

Tells how a fighter just lived on.

```lua
BI_GetKuiLevel(partyIndex: integer) -> E_KUISHIBARI_LEVEL
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [E_KUISHIBARI_LEVEL](../enums.md#e_kuishibari_level)

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code.*

### BI_GetKuishibariCureHP

Tells how many HP a fighter gets when they live on.

```lua
BI_GetKuishibariCureHP(partyIndex: integer, Level: E_KUISHIBARI_LEVEL) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Level` | [E_KUISHIBARI_LEVEL](../enums.md#e_kuishibari_level) | how they live on |

**Gives** the maximum HP for the kinds that heal fully, else 0

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it.*

### BI_GetMagatsuhiSkill

Lists the Magatsuhi skills a fighter can use now. The flag `sflag0011_MagatsuhiGaugeLock` empties the list.

```lua
BI_GetMagatsuhiSkill(partyIndex: integer, checkMultiSkill: boolean) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `checkMultiSkill` | boolean | true for those too that need several demons |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_GetMaxHP

Tells a fighter's maximum HP.

```lua
BI_GetMaxHP(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_GetMPRatio

Tells the share of MP a fighter has left, 0 to 1.

```lua
BI_GetMPRatio(partyIndex: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_GetNowCommand

Tells what a fighter is about to do.

```lua
BI_GetNowCommand(partyIndex: integer) -> BtlCommand
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [BtlCommand](../structs.md#btlcommand)

**Called by** 12 functions of the game's Blueprints, in `BattleCharAction`, `BattleMain`.

*Read in its code. Seen in the running game.*

### BI_GetNowHP

Tells a fighter's HP.

```lua
BI_GetNowHP(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** no Blueprint of the game.

**See** [`BI_GetMaxHP`](#bi_getmaxhp), [`BattlePartySystemComponentBase.SetHPMP`](BattlePartySystemComponentBase.md#sethpmp)

*Read in its code. Seen in the running game.*

### BI_GetPartyData

Gives everything the battle knows about one fighter: HP, MP, abilities, ailments, counters, skills.

```lua
BI_GetPartyData(partyIndex: integer) -> BtlParty
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** a copy; to change something use the functions made for it, such as `BI_SetHPMP`

> [!WARNING]
> It is a large value. For one number ask the function for that number.

**Called by** 12 functions of the game's Blueprints, in `BattleAICommand`, `BattleActionTask`, `BattleCharAction`, `BattleTargetSelect`.

*Read in its code. Seen in the running game.*

### BI_GetPartyName

Tells a fighter's name.

```lua
BI_GetPartyName(partyIndex: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** text

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BI_GetPrevCommand

Tells what a fighter did before.

```lua
BI_GetPrevCommand(partyIndex: integer, commandIndex: integer) -> BtlCommand
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `commandIndex` | integer | 0 for the last time, 1 for the time before … |

**Gives** [BtlCommand](../structs.md#btlcommand)

> [!WARNING]
> A number beyond what is remembered gives nonsense.

**Called by** 3 functions of the game's Blueprints, in `BattleAICommand`.

*Read in its code. Seen in the running game.*

### BI_GetPrevCommandTurn

Lists what a fighter did in the last turns.

```lua
BI_GetPrevCommandTurn(partyIndex: integer, Turn: integer) -> list of BtlCommand
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Turn` | integer | how far back: 0 for this turn, 1 for the one before too … |

**Gives** list of [BtlCommand](../structs.md#btlcommand)

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code.*

### BI_GetPrevHPRatio

Tells the share of HP a fighter had when it was last remembered, 0 before the first time.

```lua
BI_GetPrevHPRatio(partyIndex: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_GetPrevTurnInfo

Tells what happened to a fighter in an earlier turn: with which elements their own attacks were repelled, drained or blocked, which elements hit them, and which of those hit a weakness.

```lua
BI_GetPrevTurnInfo(partyIndex: integer, turnIndex: integer) -> BtlPrevTurnInfo
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `turnIndex` | integer | 0 for this turn, 1 for the one before … |

**Gives** [BtlPrevTurnInfo](../structs.md#btlprevturninfo)

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_GetSide

Tells which side a fighter is on, by who they are.

```lua
BI_GetSide(partyIndex: integer) -> E_BTL_SIDE
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [E_BTL_SIDE](../enums.md#e_btl_side)

**Called by** 9 functions of the game's Blueprints, in `BattleActionTask`, `BattleCharAction`, `BattleTargetSelect`.

**See** [`BattlePartySystemComponentBase.GetSideFromIndex`](BattlePartySystemComponentBase.md#getsidefromindex)

*Read in its code. Seen in the running game.*

### BI_GetSkillCost

Tells the MP a skill costs a fighter now.

```lua
BI_GetSkillCost(partyIndex: integer, SkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `SkillId` | integer | the skill's number |

**Gives** integer

**Called by** no Blueprint of the game.

**See** [`BI_GetSkillCostCore`](#bi_getskillcostcore)

*Read in its code.*

### BI_GetSkillCostCore

Tells the MP a skill costs a fighter by their skills and potentials, without what the battle changes.

```lua
BI_GetSkillCostCore(partyIndex: integer, SkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `SkillId` | integer | the skill's number |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_GetSkillTekisei

Tells a fighter's potential for a skill.

```lua
BI_GetSkillTekisei(partyIndex: integer, SkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `SkillId` | integer | the skill's number |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_GetStartPartyIndexWhenPlayerTargetSelect

Tells whom the marker stands on first when the player chooses a target.

```lua
BI_GetStartPartyIndexWhenPlayerTargetSelect(ActorPartyIndex: integer, SkillId: integer, ItemId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ActorPartyIndex` | integer | the place of whoever acts |
| `SkillId` | integer | the skill's number |
| `ItemId` | integer | the item's number |

**Gives** the place, or -1

**Called by** 2 functions of the game's Blueprints, in `BattleCommand`, `BattleTargetSelect`.

*Only from its name and types: a guess.*

### BI_IncDeadNum

Counts one more fallen fighter of a side.

```lua
BI_IncDeadNum(side: E_BTL_SIDE)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | whose side |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code.*

### BI_IsCurrentCommandUseGodSkillSummon

Tells whether whoever acts now calls a demon with a skill.

```lua
BI_IsCurrentCommandUseGodSkillSummon() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_IsDead

Tells whether a fighter has fallen. An empty place counts as fallen.

```lua
BI_IsDead(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_IsDown

Tells whether a boss lies on the ground.

```lua
BI_IsDown(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_IsElectrification

Tells whether a fighter is charged with electricity, as some bosses are.

```lua
BI_IsElectrification(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_IsExist

Tells whether somebody is in a place.

```lua
BI_IsExist(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. Seen in the running game.*

### BI_IsGuest

Tells whether a fighter is a guest.

```lua
BI_IsGuest(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_IsHaveAutoSkillExtraEffect

Tells whether a passive of the fighter has an effect.

```lua
BI_IsHaveAutoSkillExtraEffect(partyIndex: integer, Value: E_AUTO_SKILL_EXTRA_EFFECT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Value` | [E_AUTO_SKILL_EXTRA_EFFECT](../enums.md#e_auto_skill_extra_effect) | the effect |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_IsHeroIndex

Tells whether a fighter is the protagonist.

```lua
BI_IsHeroIndex(party_index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `party_index` | integer |  |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_IsInField

Tells whether a fighter stands on the field: there, not fallen and gone, not in the stock.

```lua
BI_IsInField(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BattleAICommand`, `BattleTargetSelect`.

*Read in its code. Seen in the running game.*

### BI_IsUplifting

Tells whether a fighter's side has used a Magatsuhi skill whose effect lasts.

```lua
BI_IsUplifting(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BattleAICommand`, `BattleActionTask`.

*Read in its code. Seen in the running game.*

### BI_MaxSkillTekisei

Sets all of a fighter's potentials to the highest.

```lua
BI_MaxSkillTekisei(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_ModeChange

Turns an enemy into another kind, as bosses do between their forms.

```lua
BI_ModeChange(partyIndex: integer, afterDevilID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `afterDevilID` | integer | what it becomes, by its number |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it.*

### BI_ResetSkillTekisei

Sets a fighter's potentials back.

```lua
BI_ResetSkillTekisei(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SaveNowHP

Remembers a fighter's HP for `GetPrevHPRatio`.

```lua
BI_SaveNowHP(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it.*

### BI_SaveNowHPAll

Remembers everybody's HP for `GetPrevHPRatio`.

```lua
BI_SaveNowHPAll()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetAidCounter

Sets one of a fighter's counters, within what that counter can be.

```lua
BI_SetAidCounter(partyIndex: integer, Type: E_BTL_CNT, Point: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Type` | [E_BTL_CNT](../enums.md#e_btl_cnt) | which counter |
| `Point` | integer | the new number |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetAidCounterMin

Sets one of a fighter's counters to the lowest it can be.

```lua
BI_SetAidCounterMin(partyIndex: integer, Type: E_BTL_CNT)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Type` | [E_BTL_CNT](../enums.md#e_btl_cnt) | which counter |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetBossFlagDeadEffectOff

Takes the marks of a boss away that keep it from falling: that it cannot die, that it stays at no HP, and that it ends in white light.

```lua
BI_SetBossFlagDeadEffectOff(dstPartyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `dstPartyIndex` | integer | the enemy's place in the battle |

**Called by** 1 function of the game's Blueprints, in `BattleActionTaskFactory`.

*Read in its code.*

### BI_SetCharmSkillID

Notes which skill a charmed fighter is made to use.

```lua
BI_SetCharmSkillID(partyIndex: integer, SkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `SkillId` | integer | the skill's number |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetCounterAutoSkill

Notes the passive that makes a fighter strike back.

```lua
BI_SetCounterAutoSkill(partyIndex: integer, SkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `SkillId` | integer | the skill's number |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetCounterSkill

Sets the skill a fighter strikes back with.

```lua
BI_SetCounterSkill(partyIndex: integer, SkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `SkillId` | integer | the skill's number |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetCureHPValue

Sets the healing that waits for a fighter.

```lua
BI_SetCureHPValue(partyIndex: integer, HPValue: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `HPValue` | integer | how many HP |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code.*

### BI_SetCureMPValue

Sets the MP that wait for a fighter.

```lua
BI_SetCureMPValue(partyIndex: integer, MPValue: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `MPValue` | integer | how many MP |

**Called by** 3 functions of the game's Blueprints, in `BattleCharAction`, `BattleMain`.

*Read in its code.*

### BI_SetDown

Notes that a boss lies on the ground, or not.

```lua
BI_SetDown(partyIndex: integer, Down: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Down` | boolean | true or false |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetElectrification

Charges a fighter with electricity, or not.

```lua
BI_SetElectrification(partyIndex: integer, Electrification: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Electrification` | boolean | true or false |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetHitOffset

Sets a number that changes how well a fighter hits.

```lua
BI_SetHitOffset(partyIndex: integer, Offset: number)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Offset` | number | the number |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetHomeTransform

Sets where a fighter stands when they do nothing.

```lua
BI_SetHomeTransform(partyIndex: integer, Transform: Transform)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Transform` | [Transform](../engine/values.md#transform) | the place, the direction and the size |

**Called by** 2 functions of the game's Blueprints, in `BattleActionTask`, `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### BI_SetHPUpValue

Sets how many HP the next healing gives beyond the maximum.

```lua
BI_SetHPUpValue(partyIndex: integer, hpUpValue: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `hpUpValue` | integer | how many HP |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetHPUpValueUI

Sets how many HP beyond the maximum the screen shows.

```lua
BI_SetHPUpValueUI(partyIndex: integer, hpUpValue: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `hpUpValue` | integer | how many HP |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetKuiLevel

Notes how a fighter just lived on.

```lua
BI_SetKuiLevel(partyIndex: integer, Level: E_KUISHIBARI_LEVEL)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Level` | [E_KUISHIBARI_LEVEL](../enums.md#e_kuishibari_level) | how |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetNowCommand

Sets what a fighter is about to do.

```lua
BI_SetNowCommand(partyIndex: integer, Data: BtlCommand)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Data` | [BtlCommand](../structs.md#btlcommand) | the command |

**Called by** 7 functions of the game's Blueprints, in `BattleAICommand`, `BattleCharAction`.

*Read in its code.*

### BI_SetNowCommandSetAttack

Lets a fighter attack next.

```lua
BI_SetNowCommandSetAttack(partyIndex: integer, target: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `target` | integer | the target's place |

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Only from its name and types: a guess.*

### BI_SetNowCommandSetSkill

Lets a fighter use a skill next.

```lua
BI_SetNowCommandSetSkill(partyIndex: integer, SkillId: integer, target: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `SkillId` | integer | the skill's number |
| `target` | integer | the target's place |

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Only from its name and types: a guess.*

### BI_SetNowCommandVarious

Sets the kind of a fighter's next command and, for a skill, its number.

```lua
BI_SetNowCommandVarious(comm_type: E_BTL_COMM_TYPE, partyIndex: integer, n1: integer, n2: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `comm_type` | [E_BTL_COMM_TYPE](../enums.md#e_btl_comm_type) | the kind of command |
| `partyIndex` | integer | the fighter's place in the battle |
| `n1` | integer | for a skill, its number |
| `n2` | integer | not used |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetPoisonDamageRate

Sets the share of HP that poison takes from a fighter.

```lua
BI_SetPoisonDamageRate(partyIndex: integer, rate: number)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `rate` | number | the share |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetPrevCommand

Notes a fighter's command among what they did before.

```lua
BI_SetPrevCommand(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetPrevTurnInfoAbsAttr

Notes for `GetPrevTurnInfo` that a fighter's attack with an element was drained this turn.

```lua
BI_SetPrevTurnInfoAbsAttr(partyIndex: integer, attr: E_ATTRIBUTE_TYPE, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |
| `sw` | boolean | true or false |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetPrevTurnInfoAttrDamaged

Notes for `GetPrevTurnInfo` that an element hit a fighter this turn.

```lua
BI_SetPrevTurnInfoAttrDamaged(partyIndex: integer, attr: E_ATTRIBUTE_TYPE, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |
| `sw` | boolean | true or false |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetPrevTurnInfoBlockAttr

Notes for `GetPrevTurnInfo` that a fighter's attack with an element was blocked this turn.

```lua
BI_SetPrevTurnInfoBlockAttr(partyIndex: integer, attr: E_ATTRIBUTE_TYPE, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |
| `sw` | boolean | true or false |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetPrevTurnInfoRefAttr

Notes for `GetPrevTurnInfo` that a fighter's attack with an element was repelled this turn.

```lua
BI_SetPrevTurnInfoRefAttr(partyIndex: integer, attr: E_ATTRIBUTE_TYPE, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |
| `sw` | boolean | true or false |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetPrevTurnInfoWeakDamaged

Notes for `GetPrevTurnInfo` that an element hit a fighter's weakness this turn.

```lua
BI_SetPrevTurnInfoWeakDamaged(partyIndex: integer, attr: E_ATTRIBUTE_TYPE, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |
| `sw` | boolean | true or false |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetUniqueSkillParty

Remembers a copy of a fighter, for their Innate Skill.

```lua
BI_SetUniqueSkillParty(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code.*

### BI_SetUplifting

Notes that a fighter's side has used a Magatsuhi skill whose effect lasts, or not.

```lua
BI_SetUplifting(partyIndex: integer, Uplifting: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Uplifting` | boolean | true or false |

**Called by** 1 function of the game's Blueprints, in `BattleActionTask`.

*Read in its code. From the game's own Blueprints that use it.*

### BI_UniqueSkill_CheckChaosRuler

Tells whether a fighter's innate skill switches the innate skills of others off.

```lua
BI_UniqueSkill_CheckChaosRuler(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_UniqueSkill_GetCheatingRate

Gives how many times as likely an innate skill makes the chances of a side.

```lua
BI_UniqueSkill_GetCheatingRate(side: E_BTL_SIDE) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | whose side |

**Gives** 1 without such a skill

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_UniqueSkill_GetCureActionEnd

Gives what a fighter's innate skill restores after an action.

```lua
BI_UniqueSkill_GetCureActionEnd(partyIndex: integer, reserveDeadPartyIndex: integer, isAllAction: boolean, isDeadOnly: boolean) -> out_CureHP: integer, outCureMP: integer, outCureBst: integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `reserveDeadPartyIndex` | integer | the place of somebody who falls through this action |
| `isAllAction` | boolean | whether the action was aimed at everybody |
| `isDeadOnly` | boolean | only the effects that need somebody to fall |

**Gives** `out_CureHP` (integer), `outCureMP` (integer), `outCureBst` (integer)

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code.*

### BI_UniqueSkill_GetCureMPMagatsuhiGaugeMax

Gives the MP a fighter gets back when the Magatsuhi gauge is full.

```lua
BI_UniqueSkill_GetCureMPMagatsuhiGaugeMax(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code.*

### BI_UniqueSkill_GetCureTurnEnd

Gives what a fighter's innate skill restores when the turn ends.

```lua
BI_UniqueSkill_GetCureTurnEnd(partyIndex: integer) -> outCureHP: integer, outCureMP: integer, outCureBst: integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** HP, MP and how many ailments

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code.*

### BI_UniqueSkill_GetCureTurnStart

Gives what a fighter's innate skill restores when the turn starts.

```lua
BI_UniqueSkill_GetCureTurnStart(partyIndex: integer) -> outCureHP: integer, outCureMP: integer, outCureBst: integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** HP, MP and how many ailments

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code.*

### BI_UniqueSkill_SetAddInfo

Draws whether an innate skill with a chance works on this hit, and notes it.

```lua
BI_UniqueSkill_SetAddInfo(srcIndex: integer, dstIndex: integer, SkillExtraEffect: E_AUTO_SKILL_EXTRA_EFFECT)
```

| Takes | Type | |
| --- | --- | --- |
| `srcIndex` | integer | who attacks |
| `dstIndex` | integer | who is hit |
| `SkillExtraEffect` | [E_AUTO_SKILL_EXTRA_EFFECT](../enums.md#e_auto_skill_extra_effect) | the effect |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_UpdateAbsKuishibari

Lets a fighter with the innate skill for it survive a fatal hit by draining HP from the first enemy. Ailments go too.

```lua
BI_UpdateAbsKuishibari(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** 2 functions of the game's Blueprints, in `BattleSkillActionBase`, `BattleActionTaskFactory`.

*Read in its code.*
