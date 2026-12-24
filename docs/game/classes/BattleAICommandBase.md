# What the enemies' decisions ask

`/Script/Project.BattleAICommandBase`, a kind of `ActorComponent`.

An enemy's Blueprint decides with these questions, and with the orders of `BattleAICommand_C`, which stands on this class. How a mod gives an enemy its own orders, and how the common demons decide, is in [The rules of battle](../rules/battle.md#what-an-enemy-does).

A mod seldom needs this class itself: `BattleAICommand_C` has short functions for nearly all of it, whose names begin with `BI_`, such as `BI_ChkPLTetra` for `AIBaseChk_PLTetra`. They answer for the enemy whose turn it is.

**Words in the names**

| Word | Means |
| --- | --- |
| `PL`, `EN` | The player's side, the enemies |
| `Aishou` | A resistance, as a number: 0 blocks, below 100 resists, 100 is neutral, above 100 is weak, 999 drains, 1000 repels |
| `Plus`, `Flat`, `Minus` | Resists, neutral, weak |
| `Hojo` | A skill that supports |
| `Provoke`, `Chohatsu` | Somebody who provokes, so that enemies aim at them |
| `Tetra`, `Makra`, `Maka` | A shield that repels Strength-based attacks, one that repels magic |
| `ENAnalyze` | By what the enemies have found out: until they know a fighter's resistances (mark `E_BTL_PARTY_STAT2_DISABLED_AISHOU`), they take it that everything works on them |
| `BefTurn` | In the turn before |

**Targets.** The functions `AIBaseTar_…` choose who is aimed at. They give a list of 110 numbers, one for each place in the battle, with 1 for those who were chosen. `AIBaseTar_Common` is the one the game calls. It chooses in one of these ways, for an attack on one; an attack on all takes all:

| `Type` | Takes | `Value` |
| --- | --- | --- |
| `E_BTL_AI_TAR_AI`, `_RND` | The game's own [aim](../rules/battle.md#how-a-common-demon-decides), anybody | |
| `_HPMIN`, `_HPMAX`, `_HP_RATIO_MIN`, `_HP_RATIO_MAX` | The one with the fewest or most HP, or the smallest or largest share of them | |
| `_HPRATE` | Somebody at this share of HP or less | percent |
| `_BAD`, `_NOTBAD` | Somebody with this ailment, or without it | the ailment's number |
| `_NOTBAD2` | Somebody who had the ailment fewer times in this battle | the ailment's number; `Value2` how many times |
| `_ID`, `_NOTID` | A kind of demon, or anybody else | the demon's number |
| `_PARTY_INDEX`, `_NOT_PARTY_INDEX` | One place, or anybody else | the place |
| `_MINE`, `_MYAI` | Itself, somebody else of its side | |
| `_AISHOU_PLUS`, `_AISHOU_FLAT`, `_AISHOU_MINUS`, each also with `NOT` | Somebody who resists, is neutral or weak | the element's number |
| `_REFLEX`, `_ABSORB`, `_BLOCK`, each also with `NOT` | Somebody who repels, drains or blocks | the element's number |
| `_GUARD`, `_TETORA`, `_MAKARA`, each also with `NOT` | Somebody who guards, or has such a shield | |
| `_HOJO_MIN`, `_HOJO_MAX` | The one with the lowest or highest rank | 0 attack, 1 magic, 2 defence, 3 accuracy and evasion |
| `_HOJO_AI`, `_VALID_SKILL` | Somebody a support skill helps, or a skill works on | the skill's number |
| `_REC_CRITICAL`, `_NOT_CRITICAL`, `_REC_COUNTER` | Somebody who took a critical hit, did not, or was just countered | |
| `_PROVOKE` | Somebody who provokes | |
| `_WEAK`, `_SMART` | The one its action hurts most; anybody whose shield does not repel it | |
| `_EN_ANALYZE`, `_EN_ANALYZE2` | As `_WEAK`, by what the enemies have found out | |
| `_AUTOBATTLE` | As the auto-battle aims | |
| `_RENZOKU_SKILL` | The one who was hit last, while they stand | the place |

Where nobody fits, the game's own aim is taken.

| Function | What it does |
| --- | --- |
| [`AIBaseChk_ENMakraID`](#aibasechk_enmakraid) | Tells whether an enemy of a kind has a shield that repels magic. |
| [`AIBaseChk_ENTetraID`](#aibasechk_entetraid) | Tells whether an enemy of a kind has a shield that repels Strength-based attacks. |
| [`AIBaseChk_ENUsedSkillIDTurn`](#aibasechk_enusedskillidturn) | Tells whether the enemies used a skill lately. |
| [`AIBaseChk_MyAtcAbsorptionBefTurn`](#aibasechk_myatcabsorptionbefturn) | Tells whether an element of the fighter's attack was drained in the turn before. |
| [`AIBaseChk_MyAtcBlockBefTurn`](#aibasechk_myatcblockbefturn) | Tells whether an element of the fighter's attack was blocked in the turn before. |
| [`AIBaseChk_MyAtcReflectionBefTurn`](#aibasechk_myatcreflectionbefturn) | Tells whether an element of the fighter's attack was repelled in the turn before. |
| [`AIBaseChk_MyDmgAishouBefTurn`](#aibasechk_mydmgaishoubefturn) | Tells whether an element hit the fighter in the turn before. |
| [`AIBaseChk_MyUsedSkillIDTurn`](#aibasechk_myusedskillidturn) | Tells whether the fighter itself used a skill lately. |
| [`AIBaseChk_PLAishouAbsorption`](#aibasechk_plaishouabsorption) | Tells whether somebody in the party drains an element. |
| [`AIBaseChk_PLAishouBlock`](#aibasechk_plaishoublock) | Tells whether somebody in the party blocks an element. |
| [`AIBaseChk_PLAishouReflection`](#aibasechk_plaishoureflection) | Tells whether somebody in the party repels an element. |
| [`AIBaseChk_PLChohatsu`](#aibasechk_plchohatsu) | Tells whether somebody in the party provokes. |
| [`AIBaseChk_PLGuard`](#aibasechk_plguard) | Tells whether somebody in the party guards. |
| [`AIBaseChk_PLMakra`](#aibasechk_plmakra) | Tells whether somebody in the party has a shield that repels magic. |
| [`AIBaseChk_PLNotGuard`](#aibasechk_plnotguard) | Tells whether somebody in the party does not guard. |
| [`AIBaseChk_PLNotMakra`](#aibasechk_plnotmakra) | Tells whether somebody in the party has no shield that repels magic. |
| [`AIBaseChk_PLNotTetra`](#aibasechk_plnottetra) | Tells whether somebody in the party has no shield that repels Strength-based attacks. |
| [`AIBaseChk_PLTetra`](#aibasechk_pltetra) | Tells whether somebody in the party has a shield that repels Strength-based attacks. |
| [`AIBaseChk_PLValidAttr`](#aibasechk_plvalidattr) | Tells whether an element works on a kind of demon in the party. |
| [`AIBaseChk_PLValidSkillID`](#aibasechk_plvalidskillid) | Tells whether a skill works on a kind of demon in the party. |
| [`AIBaseChk_VailAttrDevilID_ENAnalyze`](#aibasechk_vailattrdevilid_enanalyze) | Tells whether an element works on a kind of demon in the party, as far as the enemies know. |
| [`AIBaseChk_VailAttrDevilID_ENAnalyze2`](#aibasechk_vailattrdevilid_enanalyze2) | The same, but somebody who resists Strength-based attacks counts as one they do not work on. |
| [`AIBaseChk_VailSkillDevilID_ENAnalyze`](#aibasechk_vailskilldevilid_enanalyze) | Tells whether a skill works on a kind of demon in the party, as far as the enemies know. |
| [`AIBaseChk_VailSkillDevilID_ENAnalyze2`](#aibasechk_vailskilldevilid_enanalyze2) | The same, but somebody who resists Strength-based attacks counts as one they do not work on. |
| [`AIBaseGet_AishouChangeAll`](#aibaseget_aishouchangeall) | Lists the elements the fighter repels. |
| [`AIBaseGet_AishouChangeThisTurn`](#aibaseget_aishouchangethisturn) | Lists the elements that hit a weakness of the fighter in the turn before. |
| [`AIBaseGet_AttackSkillID`](#aibaseget_attackskillid) | Picks one of the fighter's attack skills. It leaves out those its side used this turn or the last, if others are left. |
| [`AIBaseGet_ChargeSkillID`](#aibaseget_chargeskillid) | Picks one of the fighter's skills that charge an attack, such as Charge. |
| [`AIBaseGet_HojoSkillIDNotCharge`](#aibaseget_hojoskillidnotcharge) | Picks one of the fighter's support skills that charge nothing. It leaves out those its side used this turn or the last, if others are left. |
| [`AIBaseGet_HojoSkillValidTarget`](#aibaseget_hojoskillvalidtarget) | Counts whom a support skill helps now. |
| [`AIBaseGet_HPHealSkillID`](#aibaseget_hphealskillid) | Picks one of the fighter's skills that give HP back. It leaves out those its side used this turn, if others are left. |
| [`AIBaseGet_MagatsuhiDevilNum`](#aibaseget_magatsuhidevilnum) | Counts the Magatsuhi demons on the field. |
| [`AIBaseGet_MagicChargeEffectiveSkillID`](#aibaseget_magicchargeeffectiveskillid) | Picks one of the fighter's skills that Concentrate makes stronger. |
| [`AIBaseGet_MyDmgAishouMinusBefTurn`](#aibaseget_mydmgaishouminusbefturn) | Tells the count of hits in a weakness in the turn before. Nothing in the game was found that raises it; `AIBaseGet_AishouChangeThisTurn` has the elements instead. |
| [`AIBaseGet_PhysicalChargeEffectiveSkillID`](#aibaseget_physicalchargeeffectiveskillid) | Picks one of the fighter's skills that Charge makes stronger. |
| [`AIBaseGet_PLAishouAbsorption`](#aibaseget_plaishouabsorption) | Counts the party's fighters who drain an element. |
| [`AIBaseGet_PLAishouBlock`](#aibaseget_plaishoublock) | Counts the party's fighters who block an element. |
| [`AIBaseGet_PLAishouFlat`](#aibaseget_plaishouflat) | Counts the party's fighters an element hurts as usual. |
| [`AIBaseGet_PLAishouMinus`](#aibaseget_plaishouminus) | Counts the party's fighters who are weak to an element. |
| [`AIBaseGet_PLAishouPlus`](#aibaseget_plaishouplus) | Counts the party's fighters who resist an element. |
| [`AIBaseGet_PLAishouReflection`](#aibaseget_plaishoureflection) | Counts the party's fighters who repel an element. |
| [`AIBaseGet_PLNumValidAttrENAnalyze`](#aibaseget_plnumvalidattrenanalyze) | Counts the party's fighters an element works on, as far as the enemies know. |
| [`AIBaseGet_PLNumValidAttrENAnalyze2`](#aibaseget_plnumvalidattrenanalyze2) | The same, but somebody who resists Strength-based attacks counts as one they do not work on. |
| [`AIBaseGet_PLNumValidSkillENAnalyze`](#aibaseget_plnumvalidskillenanalyze) | Counts the party's fighters a skill works on, as far as the enemies know. For a skill that hits all it is 0 unless it works on everybody. |
| [`AIBaseGet_PLNumValidSkillENAnalyze2`](#aibaseget_plnumvalidskillenanalyze2) | The same, but somebody who resists Strength-based attacks counts as one they do not work on. |
| [`AIBaseGet_PLPrvoke`](#aibaseget_plprvoke) | Tells the kind of the party's fighter who provokes: 0 for the protagonist, -1 for nobody. |
| [`AIBaseGet_PLShieldNum`](#aibaseget_plshieldnum) | Counts the party's fighters with a shield against an element. |
| [`AIBaseGet_PLValidAttrNum`](#aibaseget_plvalidattrnum) | Counts the party's fighters an element works on. |
| [`AIBaseGet_PLValidSkillNum`](#aibaseget_plvalidskillnum) | Counts the party's fighters a skill works on. |
| [`AIBaseGet_SkillIDBySkillType`](#aibaseget_skillidbyskilltype) | Picks one of the fighter's skills of a kind. It leaves out those its side used this turn or the last, if others are left. |
| [`AIBaseGet_TarPLChohatsu_ENAnalyze`](#aibaseget_tarplchohatsu_enanalyze) | Tells the kind of the party's fighter who provokes and is aimed at for it, with the same chance as `AIBaseTar_Provoke`, or -1. |
| [`AIBaseGet_UpliftRate`](#aibaseget_upliftrate) | Tells how likely a Magatsuhi demon uses the gauge now, in percent. [The rules](../rules/battle.md#how-a-common-demon-decides) have the numbers. |
| [`AIBaseGetBadStatusToBtlCnt`](#aibasegetbadstatustobtlcnt) | Tells which counter of a fighter holds how often they had an ailment. |
| [`AIBaseGetEfficacyToBtlCnt`](#aibasegetefficacytobtlcnt) | Tells which counter of a fighter holds the rank of an effect. |
| [`AIBaseTar_Common`](#aibasetar_common) | Chooses who is aimed at, in the way `Type` says. |
| [`AIBaseTar_GetTargetSideArea`](#aibasetar_gettargetsidearea) | Tells whom a skill can reach. |
| [`AIBaseTar_Provoke`](#aibasetar_provoke) | Tells which fighter that provokes is aimed at: with 100 % at full HP, falling to 50 % with none left. |
| [`AIBaseTar_SetProvoke`](#aibasetar_setprovoke) | Chooses somebody who provokes. |
| [`AIBaseTar_SetRenzokuSkill`](#aibasetar_setrenzokuskill) | Chooses the one who was hit before, for a skill that hits again, while they stand. |
| [`AIBaseTar_SetTarAishouAbsorption`](#aibasetar_settaraishouabsorption) | Chooses somebody who drains an element. |
| [`AIBaseTar_SetTarAishouBlock`](#aibasetar_settaraishoublock) | Chooses somebody who blocks an element. |
| [`AIBaseTar_SetTarAishouNotAbsorption`](#aibasetar_settaraishounotabsorption) | Chooses somebody who does not drain an element. |
| [`AIBaseTar_SetTarAishouNotBlock`](#aibasetar_settaraishounotblock) | Chooses somebody who does not block an element. |
| [`AIBaseTar_SetTarAllEnemy`](#aibasetar_settarallenemy) | Chooses every enemy on the field. |
| [`AIBaseTar_SetTarAutoBattle`](#aibasetar_settarautobattle) | Aims as the auto-battle does: at enemies known to take Strength-based damage, then at unknown ones, never at a shield while others are left. |
| [`AIBaseTar_SetTargetAI`](#aibasetar_settargetai) | Aims [as the game does](../rules/battle.md#how-a-common-demon-decides): who provokes, else mostly those with much HP. |
| [`AIBaseTar_SetTargetAishouFlat`](#aibasetar_settargetaishouflat) | Chooses somebody an element hurts as usual. |
| [`AIBaseTar_SetTargetAishouMinus`](#aibasetar_settargetaishouminus) | Chooses somebody weak to an element. |
| [`AIBaseTar_SetTargetAishouNotFlat`](#aibasetar_settargetaishounotflat) | Chooses somebody who resists an element or is weak to it. |
| [`AIBaseTar_SetTargetAishouNotMinus`](#aibasetar_settargetaishounotminus) | Chooses somebody who is not weak to an element. |
| [`AIBaseTar_SetTargetAishouNotPlus`](#aibasetar_settargetaishounotplus) | Chooses somebody who does not resist an element. |
| [`AIBaseTar_SetTargetAishouNotReflection`](#aibasetar_settargetaishounotreflection) | Chooses somebody who does not repel an element. |
| [`AIBaseTar_SetTargetAishouPlus`](#aibasetar_settargetaishouplus) | Chooses somebody who resists an element. |
| [`AIBaseTar_SetTargetAishouReflection`](#aibasetar_settargetaishoureflection) | Chooses somebody who repels an element. |
| [`AIBaseTar_SetTargetBadStatus`](#aibasetar_settargetbadstatus) | Chooses somebody with an ailment. |
| [`AIBaseTar_SetTargetHojoAI`](#aibasetar_settargethojoai) | Chooses somebody a support skill helps. |
| [`AIBaseTar_SetTargetHojoMAX`](#aibasetar_settargethojomax) | Chooses the one with the highest rank of an effect. |
| [`AIBaseTar_SetTargetHojoMIN`](#aibasetar_settargethojomin) | Chooses the one with the lowest rank of an effect. |
| [`AIBaseTar_SetTargetHPMAX`](#aibasetar_settargethpmax) | Chooses the one with the most HP. |
| [`AIBaseTar_SetTargetHPMAXn`](#aibasetar_settargethpmaxn) | Chooses the one whose HP are the N-th most. |
| [`AIBaseTar_SetTargetHPMIN`](#aibasetar_settargethpmin) | Chooses the one with the fewest HP. |
| [`AIBaseTar_SetTargetHPPerc`](#aibasetar_settargethpperc) | Chooses somebody at a share of HP or less. |
| [`AIBaseTar_SetTargetHPRatioMAX`](#aibasetar_settargethpratiomax) | Chooses the one with the largest share of HP left. |
| [`AIBaseTar_SetTargetHPRatioMIN`](#aibasetar_settargethpratiomin) | Chooses the one with the smallest share of HP left. |
| [`AIBaseTar_SetTargetID`](#aibasetar_settargetid) | Chooses a kind of demon. |
| [`AIBaseTar_SetTargetNotBadStatus`](#aibasetar_settargetnotbadstatus) | Chooses somebody without an ailment. |
| [`AIBaseTar_SetTargetNotBadStatus2`](#aibasetar_settargetnotbadstatus2) | Chooses somebody who had an ailment fewer times in this battle than a number. |
| [`AIBaseTar_SetTargetNotCritical`](#aibasetar_settargetnotcritical) | Chooses somebody who took no critical hit. |
| [`AIBaseTar_SetTargetNotID`](#aibasetar_settargetnotid) | Chooses anybody but a kind of demon. |
| [`AIBaseTar_SetTargetNotPartyIndex`](#aibasetar_settargetnotpartyindex) | Chooses anybody but the one in a place. |
| [`AIBaseTar_SetTargetPartyIndex`](#aibasetar_settargetpartyindex) | Chooses the one in a place. |
| [`AIBaseTar_SetTargetRandom`](#aibasetar_settargetrandom) | Chooses anybody, one as likely as the other. |
| [`AIBaseTar_SetTargetRecCounter`](#aibasetar_settargetreccounter) | Chooses somebody marked for a counter. |
| [`AIBaseTar_SetTargetRecCritical`](#aibasetar_settargetreccritical) | Chooses somebody who took a critical hit, by who has the most HP. |
| [`AIBaseTar_SetTargetSelf`](#aibasetar_settargetself) | Chooses the fighter itself. |
| [`AIBaseTar_SetTargetSelfSideOther`](#aibasetar_settargetselfsideother) | Chooses somebody else of the fighter's own side. |
| [`AIBaseTar_SetTargetSmart`](#aibasetar_settargetsmart) | Chooses anybody, but leaves out those whose shield repels the action. |
| [`AIBaseTar_SetTargetWeak`](#aibasetar_settargetweak) | Chooses the one the action hurts most: weak before neutral before resisting. A shield that repels it counts as worst. |
| [`AIBaseTar_SetTarGuard`](#aibasetar_settarguard) | Chooses somebody who guards. |
| [`AIBaseTar_SetTarMaka`](#aibasetar_settarmaka) | Chooses somebody with a shield that repels magic. |
| [`AIBaseTar_SetTarNotGuard`](#aibasetar_settarnotguard) | Chooses somebody who does not guard. |
| [`AIBaseTar_SetTarNotMaka`](#aibasetar_settarnotmaka) | Chooses somebody without a shield that repels magic. |
| [`AIBaseTar_SetTarNotTetra`](#aibasetar_settarnottetra) | Chooses somebody without a shield that repels Strength-based attacks. |
| [`AIBaseTar_SetTarTetra`](#aibasetar_settartetra) | Chooses somebody with a shield that repels Strength-based attacks. |
| [`AIBaseTar_SetValidSkill`](#aibasetar_setvalidskill) | Chooses somebody a skill works on: none of its elements is blocked, drained or repelled. |
| [`CheckAishouFlat`](#checkaishouflat) | Tells whether a number means a neutral resistance: 100. |
| [`CheckAishouMinus`](#checkaishouminus) | Tells whether a number means a weakness: 101 to 998, or above 1000. |
| [`CheckAishouNotFlat`](#checkaishounotflat) | Tells whether a number means that somebody resists or is weak. |
| [`CheckAishouNotMinus`](#checkaishounotminus) | Tells whether a number means no weakness: 1 to 100. |
| [`CheckAishouNotPlus`](#checkaishounotplus) | Tells whether a number means that somebody does not resist: 100 to 998, or above 1000. |
| [`CheckAishouPlus`](#checkaishouplus) | Tells whether a number means that somebody resists: 1 to 99. |
| [`CheckEnemySidePartyData`](#checkenemysidepartydata) | Tells whether a fighter is an enemy and the enemies are the side that is looked for. |
| [`CheckExistPartyData`](#checkexistpartydata) | Tells whether a fighter stands on the field and has not fallen. |
| [`CheckPlayerSidePartyData`](#checkplayersidepartydata) | Tells whether a fighter is on the player's side and that is the side that is looked for. |
| [`Chk_BattleEventFlag`](#chk_battleeventflag) | Tells whether the mark `E_BTL_STAT_2_EVENT` is set, which bosses use for something that happened in their battle. |
| [`Chk_BattleEventFlag2`](#chk_battleeventflag2) | The same for `E_BTL_STAT_2_EVENT_2`. |
| [`Chk_SummonPositionDevilID`](#chk_summonpositiondevilid) | Tells whether a kind of demon stands in one of the places for called demons. |
| [`GetElectrificationNum`](#getelectrificationnum) | Counts the enemies charged with electricity. |
| [`GetEmptyPosSummonDevilId`](#getemptypossummondevilid) | Tells which of four demons can be called into which free place. |
| [`OptUpLifting_TurnEnd`](#optuplifting_turnend) | Lets an enemy begin its Magatsuhi skill at the end of the turn. |

### AIBaseChk_ENMakraID

Tells whether an enemy of a kind has a shield that repels magic.

```lua
AIBaseChk_ENMakraID(DevilID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_ENTetraID

Tells whether an enemy of a kind has a shield that repels Strength-based attacks.

```lua
AIBaseChk_ENTetraID(DevilID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_ENUsedSkillIDTurn

Tells whether the enemies used a skill lately.

```lua
AIBaseChk_ENUsedSkillIDTurn(SkillId: integer, Turn: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |
| `Turn` | integer | how far back: 1 for this turn, 2 with the one before |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### AIBaseChk_MyAtcAbsorptionBefTurn

Tells whether an element of the fighter's attack was drained in the turn before.

```lua
AIBaseChk_MyAtcAbsorptionBefTurn(myPartyIndex: integer, attr: E_ATTRIBUTE_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `myPartyIndex` | integer | the fighter who decides |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_MyAtcBlockBefTurn

Tells whether an element of the fighter's attack was blocked in the turn before.

```lua
AIBaseChk_MyAtcBlockBefTurn(myPartyIndex: integer, attr: E_ATTRIBUTE_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `myPartyIndex` | integer | the fighter who decides |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_MyAtcReflectionBefTurn

Tells whether an element of the fighter's attack was repelled in the turn before.

```lua
AIBaseChk_MyAtcReflectionBefTurn(myPartyIndex: integer, attr: E_ATTRIBUTE_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `myPartyIndex` | integer | the fighter who decides |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_MyDmgAishouBefTurn

Tells whether an element hit the fighter in the turn before.

```lua
AIBaseChk_MyDmgAishouBefTurn(myPartyIndex: integer, attr: E_ATTRIBUTE_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `myPartyIndex` | integer | the fighter who decides |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_MyUsedSkillIDTurn

Tells whether the fighter itself used a skill lately.

```lua
AIBaseChk_MyUsedSkillIDTurn(myPartyIndex: integer, SkillId: integer, Turn: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `myPartyIndex` | integer | the fighter who decides |
| `SkillId` | integer | the skill's number |
| `Turn` | integer | how far back: 0 for this turn, 1 for the one before too |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### AIBaseChk_PLAishouAbsorption

Tells whether somebody in the party drains an element.

```lua
AIBaseChk_PLAishouAbsorption(N: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `N` | integer | the element's number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_PLAishouBlock

Tells whether somebody in the party blocks an element.

```lua
AIBaseChk_PLAishouBlock(N: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `N` | integer | the element's number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_PLAishouReflection

Tells whether somebody in the party repels an element.

```lua
AIBaseChk_PLAishouReflection(N: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `N` | integer | the element's number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_PLChohatsu

Tells whether somebody in the party provokes.

```lua
AIBaseChk_PLChohatsu() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_PLGuard

Tells whether somebody in the party guards.

```lua
AIBaseChk_PLGuard() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_PLMakra

Tells whether somebody in the party has a shield that repels magic.

```lua
AIBaseChk_PLMakra() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_PLNotGuard

Tells whether somebody in the party does not guard.

```lua
AIBaseChk_PLNotGuard() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_PLNotMakra

Tells whether somebody in the party has no shield that repels magic.

```lua
AIBaseChk_PLNotMakra() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_PLNotTetra

Tells whether somebody in the party has no shield that repels Strength-based attacks.

```lua
AIBaseChk_PLNotTetra() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_PLTetra

Tells whether somebody in the party has a shield that repels Strength-based attacks.

```lua
AIBaseChk_PLTetra() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_PLValidAttr

Tells whether an element works on a kind of demon in the party.

```lua
AIBaseChk_PLValidAttr(DevilID: integer, attr: E_ATTRIBUTE_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_PLValidSkillID

Tells whether a skill works on a kind of demon in the party.

```lua
AIBaseChk_PLValidSkillID(DevilID: integer, SkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `SkillId` | integer | the skill's number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_VailAttrDevilID_ENAnalyze

Tells whether an element works on a kind of demon in the party, as far as the enemies know.

```lua
AIBaseChk_VailAttrDevilID_ENAnalyze(DevilID: integer, attr: E_ATTRIBUTE_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_VailAttrDevilID_ENAnalyze2

The same, but somebody who resists Strength-based attacks counts as one they do not work on.

```lua
AIBaseChk_VailAttrDevilID_ENAnalyze2(DevilID: integer, attr: E_ATTRIBUTE_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_VailSkillDevilID_ENAnalyze

Tells whether a skill works on a kind of demon in the party, as far as the enemies know.

```lua
AIBaseChk_VailSkillDevilID_ENAnalyze(DevilID: integer, SkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `SkillId` | integer | the skill's number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseChk_VailSkillDevilID_ENAnalyze2

The same, but somebody who resists Strength-based attacks counts as one they do not work on.

```lua
AIBaseChk_VailSkillDevilID_ENAnalyze2(DevilID: integer, SkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `SkillId` | integer | the skill's number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_AishouChangeAll

Lists the elements the fighter repels.

```lua
AIBaseGet_AishouChangeAll(myPartyIndex: integer) -> list of E_ATTRIBUTE_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `myPartyIndex` | integer | the fighter who decides |

**Gives** list of [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type)

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_AishouChangeThisTurn

Lists the elements that hit a weakness of the fighter in the turn before.

```lua
AIBaseGet_AishouChangeThisTurn(myPartyIndex: integer) -> list of E_ATTRIBUTE_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `myPartyIndex` | integer | the fighter who decides |

**Gives** list of [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type)

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_AttackSkillID

Picks one of the fighter's attack skills. It leaves out those its side used this turn or the last, if others are left.

```lua
AIBaseGet_AttackSkillID(myPartyIndex: integer, isAll: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `myPartyIndex` | integer | the fighter who decides |
| `isAll` | boolean | true for attacks on all, false for attacks on one |

**Gives** the skill's number, or 0

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_ChargeSkillID

Picks one of the fighter's skills that charge an attack, such as Charge.

```lua
AIBaseGet_ChargeSkillID(myPartyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `myPartyIndex` | integer | the fighter who decides |

**Gives** the skill's number, or 0

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### AIBaseGet_HojoSkillIDNotCharge

Picks one of the fighter's support skills that charge nothing. It leaves out those its side used this turn or the last, if others are left.

```lua
AIBaseGet_HojoSkillIDNotCharge(myPartyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `myPartyIndex` | integer | the fighter who decides |

**Gives** the skill's number, or 0

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### AIBaseGet_HojoSkillValidTarget

Counts whom a support skill helps now.

```lua
AIBaseGet_HojoSkillValidTarget(myPartyIndex: integer, SkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `myPartyIndex` | integer | the fighter who decides |
| `SkillId` | integer | the skill's number |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### AIBaseGet_HPHealSkillID

Picks one of the fighter's skills that give HP back. It leaves out those its side used this turn, if others are left.

```lua
AIBaseGet_HPHealSkillID(myPartyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `myPartyIndex` | integer | the fighter who decides |

**Gives** the skill's number, or 0

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### AIBaseGet_MagatsuhiDevilNum

Counts the Magatsuhi demons on the field.

```lua
AIBaseGet_MagatsuhiDevilNum() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_MagicChargeEffectiveSkillID

Picks one of the fighter's skills that Concentrate makes stronger.

```lua
AIBaseGet_MagicChargeEffectiveSkillID(myPartyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `myPartyIndex` | integer | the fighter who decides |

**Gives** the skill's number, or 0

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_MyDmgAishouMinusBefTurn

Tells the count of hits in a weakness in the turn before. Nothing in the game was found that raises it; `AIBaseGet_AishouChangeThisTurn` has the elements instead.

```lua
AIBaseGet_MyDmgAishouMinusBefTurn(myPartyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `myPartyIndex` | integer | the fighter who decides |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_PhysicalChargeEffectiveSkillID

Picks one of the fighter's skills that Charge makes stronger.

```lua
AIBaseGet_PhysicalChargeEffectiveSkillID(myPartyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `myPartyIndex` | integer | the fighter who decides |

**Gives** the skill's number, or 0

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_PLAishouAbsorption

Counts the party's fighters who drain an element.

```lua
AIBaseGet_PLAishouAbsorption(N: E_ATTRIBUTE_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `N` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_PLAishouBlock

Counts the party's fighters who block an element.

```lua
AIBaseGet_PLAishouBlock(N: E_ATTRIBUTE_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `N` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_PLAishouFlat

Counts the party's fighters an element hurts as usual.

```lua
AIBaseGet_PLAishouFlat(N: E_ATTRIBUTE_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `N` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_PLAishouMinus

Counts the party's fighters who are weak to an element.

```lua
AIBaseGet_PLAishouMinus(N: E_ATTRIBUTE_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `N` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_PLAishouPlus

Counts the party's fighters who resist an element.

```lua
AIBaseGet_PLAishouPlus(N: E_ATTRIBUTE_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `N` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_PLAishouReflection

Counts the party's fighters who repel an element.

```lua
AIBaseGet_PLAishouReflection(N: E_ATTRIBUTE_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `N` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_PLNumValidAttrENAnalyze

Counts the party's fighters an element works on, as far as the enemies know.

```lua
AIBaseGet_PLNumValidAttrENAnalyze(attr: E_ATTRIBUTE_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_PLNumValidAttrENAnalyze2

The same, but somebody who resists Strength-based attacks counts as one they do not work on.

```lua
AIBaseGet_PLNumValidAttrENAnalyze2(attr: E_ATTRIBUTE_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_PLNumValidSkillENAnalyze

Counts the party's fighters a skill works on, as far as the enemies know. For a skill that hits all it is 0 unless it works on everybody.

```lua
AIBaseGet_PLNumValidSkillENAnalyze(SkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_PLNumValidSkillENAnalyze2

The same, but somebody who resists Strength-based attacks counts as one they do not work on.

```lua
AIBaseGet_PLNumValidSkillENAnalyze2(SkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_PLPrvoke

Tells the kind of the party's fighter who provokes: 0 for the protagonist, -1 for nobody.

```lua
AIBaseGet_PLPrvoke() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_PLShieldNum

Counts the party's fighters with a shield against an element.

```lua
AIBaseGet_PLShieldNum(attr: E_ATTRIBUTE_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_PLValidAttrNum

Counts the party's fighters an element works on.

```lua
AIBaseGet_PLValidAttrNum(attr: E_ATTRIBUTE_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_PLValidSkillNum

Counts the party's fighters a skill works on.

```lua
AIBaseGet_PLValidSkillNum(SkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_SkillIDBySkillType

Picks one of the fighter's skills of a kind. It leaves out those its side used this turn or the last, if others are left.

```lua
AIBaseGet_SkillIDBySkillType(myPartyIndex: integer, skillType: E_SKILL_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `myPartyIndex` | integer | the fighter who decides |
| `skillType` | [E_SKILL_TYPE](../enums.md#e_skill_type) | the kind |

**Gives** the skill's number, or 0

**Called by** 2 functions of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_TarPLChohatsu_ENAnalyze

Tells the kind of the party's fighter who provokes and is aimed at for it, with the same chance as `AIBaseTar_Provoke`, or -1.

```lua
AIBaseGet_TarPLChohatsu_ENAnalyze() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseGet_UpliftRate

Tells how likely a Magatsuhi demon uses the gauge now, in percent. [The rules](../rules/battle.md#how-a-common-demon-decides) have the numbers.

```lua
AIBaseGet_UpliftRate(isEnemySurpriseTurn: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `isEnemySurpriseTurn` | boolean | true for the first turn of enemies who went first |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### AIBaseGetBadStatusToBtlCnt

Tells which counter of a fighter holds how often they had an ailment.

```lua
AIBaseGetBadStatusToBtlCnt(bst: E_BAD_STATUS) -> E_BTL_CNT
```

| Takes | Type | |
| --- | --- | --- |
| `bst` | [E_BAD_STATUS](../enums.md#e_bad_status) | the ailment |

**Gives** [E_BTL_CNT](../enums.md#e_btl_cnt)

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseGetEfficacyToBtlCnt

Tells which counter of a fighter holds the rank of an effect.

```lua
AIBaseGetEfficacyToBtlCnt(efficacy: E_EFFICACY_BD) -> E_BTL_CNT
```

| Takes | Type | |
| --- | --- | --- |
| `efficacy` | [E_EFFICACY_BD](../enums.md#e_efficacy_bd) | attack, magic, defence, or accuracy and evasion |

**Gives** [E_BTL_CNT](../enums.md#e_btl_cnt)

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_Common

Chooses who is aimed at, in the way `Type` says.

```lua
AIBaseTar_Common(actorIndex: integer, Type: E_BTL_AI_TAR, Value: integer, Value2: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `actorIndex` | integer | the fighter who acts; what it is about to use must be ordered before |
| `Type` | [E_BTL_AI_TAR](../enums.md#e_btl_ai_tar) | the way to choose |
| `Value` | integer | what the way needs, see the table |
| `Value2` | integer | a second number, for `_NOTBAD2` |

**Gives** 110 numbers, 1 for those who were chosen

**Called by** 44 functions of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseTar_GetTargetSideArea

Tells whom a skill can reach.

```lua
AIBaseTar_GetTargetSideArea(actorSide: E_BTL_SIDE, SkillTarget: E_SKILL_TARGET) -> targetSide: E_BTL_SIDE, Area: E_BTL_AI_AREA
```

| Takes | Type | |
| --- | --- | --- |
| `actorSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side of the one who acts |
| `SkillTarget` | [E_SKILL_TARGET](../enums.md#e_skill_target) | what the skill says |

**Gives** the side, and whether one, all of it, everybody or only the user

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_Provoke

Tells which fighter that provokes is aimed at: with 100 % at full HP, falling to 50 % with none left.

```lua
AIBaseTar_Provoke(partyArray: list of BtlParty, targetSide: E_BTL_SIDE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |

**Gives** the place, or -1

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetProvoke

Chooses somebody who provokes.

```lua
AIBaseTar_SetProvoke(partyArray: list of BtlParty, targetSide: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetRenzokuSkill

Chooses the one who was hit before, for a skill that hits again, while they stand.

```lua
AIBaseTar_SetRenzokuSkill(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, partyIndex: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTarAishouAbsorption

Chooses somebody who drains an element.

```lua
AIBaseTar_SetTarAishouAbsorption(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, N: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `N` | integer | the element's number |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTarAishouBlock

Chooses somebody who blocks an element.

```lua
AIBaseTar_SetTarAishouBlock(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, N: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `N` | integer | the element's number |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTarAishouNotAbsorption

Chooses somebody who does not drain an element.

```lua
AIBaseTar_SetTarAishouNotAbsorption(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, N: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `N` | integer | the element's number |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTarAishouNotBlock

Chooses somebody who does not block an element.

```lua
AIBaseTar_SetTarAishouNotBlock(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, N: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `N` | integer | the element's number |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTarAllEnemy

Chooses every enemy on the field.

```lua
AIBaseTar_SetTarAllEnemy() -> list of integer
```

**Gives** list of integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### AIBaseTar_SetTarAutoBattle

Aims as the auto-battle does: at enemies known to take Strength-based damage, then at unknown ones, never at a shield while others are left.

```lua
AIBaseTar_SetTarAutoBattle(partyArray: list of BtlParty, targetSide: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetAI

Aims [as the game does](../rules/battle.md#how-a-common-demon-decides): who provokes, else mostly those with much HP.

```lua
AIBaseTar_SetTargetAI(partyArray: list of BtlParty, targetSide: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### AIBaseTar_SetTargetAishouFlat

Chooses somebody an element hurts as usual.

```lua
AIBaseTar_SetTargetAishouFlat(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, aishou: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `aishou` | integer | the element's number |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetAishouMinus

Chooses somebody weak to an element.

```lua
AIBaseTar_SetTargetAishouMinus(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, aishou: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `aishou` | integer | the element's number |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetAishouNotFlat

Chooses somebody who resists an element or is weak to it.

```lua
AIBaseTar_SetTargetAishouNotFlat(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, aishou: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `aishou` | integer | the element's number |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetAishouNotMinus

Chooses somebody who is not weak to an element.

```lua
AIBaseTar_SetTargetAishouNotMinus(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, aishou: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `aishou` | integer | the element's number |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetAishouNotPlus

Chooses somebody who does not resist an element.

```lua
AIBaseTar_SetTargetAishouNotPlus(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, aishou: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `aishou` | integer | the element's number |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetAishouNotReflection

Chooses somebody who does not repel an element.

```lua
AIBaseTar_SetTargetAishouNotReflection(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, N: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `N` | integer | the element's number |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetAishouPlus

Chooses somebody who resists an element.

```lua
AIBaseTar_SetTargetAishouPlus(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, aishou: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `aishou` | integer | the element's number |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetAishouReflection

Chooses somebody who repels an element.

```lua
AIBaseTar_SetTargetAishouReflection(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, N: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `N` | integer | the element's number |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetBadStatus

Chooses somebody with an ailment.

```lua
AIBaseTar_SetTargetBadStatus(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, bst: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `bst` | integer | the ailment's number |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetHojoAI

Chooses somebody a support skill helps.

```lua
AIBaseTar_SetTargetHojoAI(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, SkillId: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `SkillId` | integer | the skill's number |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetHojoMAX

Chooses the one with the highest rank of an effect.

```lua
AIBaseTar_SetTargetHojoMAX(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, efficacy: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `efficacy` | integer | 0 attack, 1 magic, 2 defence, 3 accuracy and evasion |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetHojoMIN

Chooses the one with the lowest rank of an effect.

```lua
AIBaseTar_SetTargetHojoMIN(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, efficacy: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `efficacy` | integer | 0 attack, 1 magic, 2 defence, 3 accuracy and evasion |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetHPMAX

Chooses the one with the most HP.

```lua
AIBaseTar_SetTargetHPMAX(partyArray: list of BtlParty, targetSide: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetHPMAXn

Chooses the one whose HP are the N-th most.

```lua
AIBaseTar_SetTargetHPMAXn(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, N: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `N` | integer | 1 for the most, 2 for the second and so on |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetHPMIN

Chooses the one with the fewest HP.

```lua
AIBaseTar_SetTargetHPMIN(partyArray: list of BtlParty, targetSide: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetHPPerc

Chooses somebody at a share of HP or less.

```lua
AIBaseTar_SetTargetHPPerc(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, N: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `N` | integer | percent |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetHPRatioMAX

Chooses the one with the largest share of HP left.

```lua
AIBaseTar_SetTargetHPRatioMAX(partyArray: list of BtlParty, targetSide: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetHPRatioMIN

Chooses the one with the smallest share of HP left.

```lua
AIBaseTar_SetTargetHPRatioMIN(partyArray: list of BtlParty, targetSide: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetID

Chooses a kind of demon.

```lua
AIBaseTar_SetTargetID(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, ID: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `ID` | integer | the demon's number |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetNotBadStatus

Chooses somebody without an ailment.

```lua
AIBaseTar_SetTargetNotBadStatus(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, bst: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `bst` | integer | the ailment's number |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetNotBadStatus2

Chooses somebody who had an ailment fewer times in this battle than a number.

```lua
AIBaseTar_SetTargetNotBadStatus2(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, bst: integer, Num: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `bst` | integer | the ailment's number |
| `Num` | integer | how many times |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetNotCritical

Chooses somebody who took no critical hit.

```lua
AIBaseTar_SetTargetNotCritical(partyArray: list of BtlParty, targetSide: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetNotID

Chooses anybody but a kind of demon.

```lua
AIBaseTar_SetTargetNotID(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, ID: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `ID` | integer | the demon's number |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetNotPartyIndex

Chooses anybody but the one in a place.

```lua
AIBaseTar_SetTargetNotPartyIndex(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, partyIndex: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetPartyIndex

Chooses the one in a place.

```lua
AIBaseTar_SetTargetPartyIndex(partyArray: list of BtlParty, partyIndex: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetRandom

Chooses anybody, one as likely as the other.

```lua
AIBaseTar_SetTargetRandom(partyArray: list of BtlParty, targetSide: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetRecCounter

Chooses somebody marked for a counter.

```lua
AIBaseTar_SetTargetRecCounter(partyArray: list of BtlParty, targetSide: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetRecCritical

Chooses somebody who took a critical hit, by who has the most HP.

```lua
AIBaseTar_SetTargetRecCritical(partyArray: list of BtlParty, targetSide: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetSelf

Chooses the fighter itself.

```lua
AIBaseTar_SetTargetSelf(Actor: BtlParty) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | [BtlParty](../structs.md#btlparty) | the fighter, as `GetPartyData` gives it |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetSelfSideOther

Chooses somebody else of the fighter's own side.

```lua
AIBaseTar_SetTargetSelfSideOther(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, selfIndex: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `selfIndex` | integer | the fighter's place |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetSmart

Chooses anybody, but leaves out those whose shield repels the action.

```lua
AIBaseTar_SetTargetSmart(actorIndex: integer, partyArray: list of BtlParty, targetSide: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `actorIndex` | integer |  |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTargetWeak

Chooses the one the action hurts most: weak before neutral before resisting. A shield that repels it counts as worst.

```lua
AIBaseTar_SetTargetWeak(actorIndex: integer, partyArray: list of BtlParty, targetSide: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `actorIndex` | integer |  |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTarGuard

Chooses somebody who guards.

```lua
AIBaseTar_SetTarGuard(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, N: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `N` | integer | not used |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTarMaka

Chooses somebody with a shield that repels magic.

```lua
AIBaseTar_SetTarMaka(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, N: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `N` | integer | not used |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTarNotGuard

Chooses somebody who does not guard.

```lua
AIBaseTar_SetTarNotGuard(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, N: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `N` | integer | not used |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTarNotMaka

Chooses somebody without a shield that repels magic.

```lua
AIBaseTar_SetTarNotMaka(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, N: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `N` | integer | not used |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTarNotTetra

Chooses somebody without a shield that repels Strength-based attacks.

```lua
AIBaseTar_SetTarNotTetra(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, N: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `N` | integer | not used |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetTarTetra

Chooses somebody with a shield that repels Strength-based attacks.

```lua
AIBaseTar_SetTarTetra(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, N: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `N` | integer | not used |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AIBaseTar_SetValidSkill

Chooses somebody a skill works on: none of its elements is blocked, drained or repelled.

```lua
AIBaseTar_SetValidSkill(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, SkillId: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `SkillId` | integer | the skill's number |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### CheckAishouFlat

Tells whether a number means a neutral resistance: 100.

```lua
CheckAishouFlat(targetAishou: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `targetAishou` | integer | the number |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckAishouMinus

Tells whether a number means a weakness: 101 to 998, or above 1000.

```lua
CheckAishouMinus(targetAishou: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `targetAishou` | integer | the number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckAishouNotFlat

Tells whether a number means that somebody resists or is weak.

```lua
CheckAishouNotFlat(targetAishou: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `targetAishou` | integer | the number |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckAishouNotMinus

Tells whether a number means no weakness: 1 to 100.

```lua
CheckAishouNotMinus(targetAishou: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `targetAishou` | integer | the number |

**Gives** boolean

> [!WARNING]
> Blocking, draining and repelling (0, 999, 1000) are none of these to the six questions about a number.

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckAishouNotPlus

Tells whether a number means that somebody does not resist: 100 to 998, or above 1000.

```lua
CheckAishouNotPlus(targetAishou: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `targetAishou` | integer | the number |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckAishouPlus

Tells whether a number means that somebody resists: 1 to 99.

```lua
CheckAishouPlus(targetAishou: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `targetAishou` | integer | the number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckEnemySidePartyData

Tells whether a fighter is an enemy and the enemies are the side that is looked for.

```lua
CheckEnemySidePartyData(party: BtlParty, targetSide: E_BTL_SIDE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `party` | [BtlParty](../structs.md#btlparty) | the fighter |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### CheckExistPartyData

Tells whether a fighter stands on the field and has not fallen.

```lua
CheckExistPartyData(party: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `party` | [BtlParty](../structs.md#btlparty) | the fighter |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### CheckPlayerSidePartyData

Tells whether a fighter is on the player's side and that is the side that is looked for.

```lua
CheckPlayerSidePartyData(party: BtlParty, targetSide: E_BTL_SIDE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `party` | [BtlParty](../structs.md#btlparty) | the fighter |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### Chk_BattleEventFlag

Tells whether the mark `E_BTL_STAT_2_EVENT` is set, which bosses use for something that happened in their battle.

```lua
Chk_BattleEventFlag() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### Chk_BattleEventFlag2

The same for `E_BTL_STAT_2_EVENT_2`.

```lua
Chk_BattleEventFlag2() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### Chk_SummonPositionDevilID

Tells whether a kind of demon stands in one of the places for called demons.

```lua
Chk_SummonPositionDevilID(summonIndex: integer, DevilID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `summonIndex` | integer | the place, from 0 |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### GetElectrificationNum

Counts the enemies charged with electricity.

```lua
GetElectrificationNum() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetEmptyPosSummonDevilId

Tells which of four demons can be called into which free place.

```lua
GetEmptyPosSummonDevilId(DevilID_0: integer, DevilID_1: integer, DevilID_2: integer, DevilID_3: integer, isExclusionLeader: boolean) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID_0` | integer | the demon for the first place, 0 for none |
| `DevilID_1` | integer | the demon for the second place |
| `DevilID_2` | integer | the demon for the third place |
| `DevilID_3` | integer | the demon for the fourth place |
| `isExclusionLeader` | boolean | true leaves out the leader's place |

**Gives** four numbers, 0 where the place is taken

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### OptUpLifting_TurnEnd

Lets an enemy begin its Magatsuhi skill at the end of the turn.

```lua
OptUpLifting_TurnEnd(DevilID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** whether that kind of demon is there

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*
