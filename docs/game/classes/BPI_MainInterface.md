# The battle, for its parts

`/Script/Project.BPI_MainInterface`, a kind of `Interface`.

Every function here can be called on the battle itself: `unreal.object.call(battle, "BI_SetPressIconAddNum", 2, "E_BTL_SIDE_PLAYER")`. Three numbers per side decide how many icons its next turn starts with: the icons it always gets, plus `BI_SetPressIconAddNum`, plus `BI_SetPressIconIncDec`, and half of that with `BI_SetPressIconDel`.

| Function | What it does |
| --- | --- |
| [`BI_AddBattleDebugFlag`](#bi_addbattledebugflag) | Sets a test mark of the makers. [Which of them work](BattleMainWorkBase.md#the-makers-test-marks) is below. |
| [`BI_AddBattleDebugFlag2`](#bi_addbattledebugflag2) | Sets a test mark of the makers from the second set. [Which of them work](BattleMainWorkBase.md#the-makers-test-marks) is below. |
| [`BI_AddBattleFlag`](#bi_addbattleflag) | Sets a mark of the battle. |
| [`BI_AddBattleFlag2`](#bi_addbattleflag2) | Sets a mark of the second set. |
| [`BI_AddPressIconAddNum`](#bi_addpressiconaddnum) | Adds to the number of extra icons of a side's next turn. |
| [`BI_AIBaseTar_Common`](#bi_aibasetar_common) | Chooses who is aimed at, in the way `Type` says. |
| [`BI_AIBaseTar_SetTargetSelf`](#bi_aibasetar_settargetself) | Chooses the fighter itself. |
| [`BI_AIBaseTar_SetTargetSelfSideOther`](#bi_aibasetar_settargetselfsideother) | Chooses somebody else of the fighter's own side. |
| [`BI_BattleSeqStart`](#bi_battleseqstart) | Starts the battle that a description names. It does nothing if one runs already. |
| [`BI_CheckBattleDebugFlag`](#bi_checkbattledebugflag) | Tells whether a test mark of the makers is set. See `AddBattleDebugFlag`. |
| [`BI_CheckBattleDebugFlag2`](#bi_checkbattledebugflag2) | Tells whether a test mark of the second set is there. See `AddBattleDebugFlag2`. |
| [`BI_CheckBattleFlag`](#bi_checkbattleflag) | Tells whether a mark of the battle is set, such as `E_BTL_STAT_ENEMYTURN` or `E_BTL_STAT_BOSS`. |
| [`BI_CheckBattleFlag2`](#bi_checkbattleflag2) | Tells whether a mark of the second set is there. |
| [`BI_CheckDebugSkillSelectIcon`](#bi_checkdebugskillselecticon) | Belongs to the makers' menu: whether it narrows the list of skills by kind. |
| [`BI_CheckEnemyAttackType`](#bi_checkenemyattacktype) | Draws who goes first, and marks it: `E_BTL_STAT_ENEMYFIRST` if the enemies do. |
| [`BI_CheckTutorial`](#bi_checktutorial) | Tells whether a tutorial of the battle has to be shown now. |
| [`BI_CleanupTutorialData`](#bi_cleanuptutorialdata) | Takes the flag of the part that was just shown away, so that the next one comes. |
| [`BI_ClearActionPreParam`](#bi_clearactionpreparam) | Forgets what was noted for the action, before the next one. |
| [`BI_ClearPressIconAddNum`](#bi_clearpressiconaddnum) | Takes the extra icons of a side's next turn away. |
| [`BI_ClearSavedTsukuyomiHP`](#bi_clearsavedtsukuyomihp) | Forgets the kept HP. |
| [`BI_ClearUniqueSkillEfficacy_forInfo`](#bi_clearuniqueskillefficacy_forinfo) | Forgets one noted effect of a fighter's Innate Skill. |
| [`BI_DelBattleDebugFlag`](#bi_delbattledebugflag) | Takes a test mark away. |
| [`BI_DelBattleDebugFlag2`](#bi_delbattledebugflag2) | Takes a test mark of the second set away. |
| [`BI_DelBattleFlag`](#bi_delbattleflag) | Takes a mark of the battle away. |
| [`BI_DelBattleFlag2`](#bi_delbattleflag2) | Takes a mark of the second set away. |
| [`BI_EncountIsEvent`](#bi_encountisevent) | Tells the number of the story's battle, or -1 for any other. |
| [`BI_EncountIsMagatsukaSpawn`](#bi_encountismagatsukaspawn) | Tells whether the battle came from an Abscess on the map. In an ordinary battle it is false. |
| [`BI_EncountIsNotEscape`](#bi_encountisnotescape) | Tells whether the encounter forbids to flee. |
| [`BI_EncountIsRoomBoss`](#bi_encountisroomboss) | Tells whether the battle is against a boss that needs a large field. |
| [`BI_GetBossRushEventEncountID`](#bi_getbossrusheventencountid) | Gives the battle's number in a row of boss battles. |
| [`BI_GetDebugSkillList`](#bi_getdebugskilllist) | Belongs to the makers' menu: the skills it lists. |
| [`BI_GetDebugSkillSelectIconArray`](#bi_getdebugskillselecticonarray) | Belongs to the makers' menu: the kinds of skill it lists. |
| [`BI_GetGardenPointData`](#bi_getgardenpointdata) | Tells what the Demon Haunts need to know of the battle: its number, the highest level, Abscess or Magatsuhi demon. |
| [`BI_GetOverwriteSkillInfoID`](#bi_getoverwriteskillinfoid) | Tells another skill whose name is to be shown. In this game always none, -1. |
| [`BI_GetRenzokuEncountResultBonus`](#bi_getrenzokuencountresultbonus) | Tells how many times as likely items drop in this battle: 1, then 1.5, 2, 2.5 and 3 for battles in a row. Experience and Macca have [their own numbers](../rules/battle.md#macca-and-items). |
| [`BI_GetStep`](#bi_getstep) | Tells the step the battle is in. |
| [`BI_IsBossRushChallengeMode`](#bi_isbossrushchallengemode) | Tells whether this is a battle of the Boss Rush's Challenge Mode. |
| [`BI_IsMagatsuhiTalkFailedBlock`](#bi_ismagatsuhitalkfailedblock) | Tells whether talking is barred since a talk under a Magatsuhi skill failed. |
| [`BI_MakeupTutorialData`](#bi_makeuptutorialdata) | Gets a tutorial ready to be shown, by its flags, such as `sflag0101_BattleTutorial`. `sflag0107_BattleTutorialSkip` keeps the first one away. |
| [`BI_OpenAnalyzeDeadWithBoss`](#bi_openanalyzedeadwithboss) | Counts the fighters who fall together with a boss as known, for the enemy analysis. |
| [`BI_RetrieveUniqueSkillEfficacy_forInfo`](#bi_retrieveuniqueskillefficacy_forinfo) | Tells which effects of a fighter's innate skill are waiting to be shown, and forgets them. |
| [`BI_SaveTsukuyomiHP`](#bi_savetsukuyomihp) | Keeps the HP of the fighter who acts, if its skill changes it into another with the same HP. |
| [`BI_SetAchievements_Damage`](#bi_setachievements_damage) | Adds the achievement for one hit of 9,999 or more. |
| [`BI_SetAchievements_Kill`](#bi_setachievements_kill) | Counts a fallen enemy, and adds the achievements for some of them. |
| [`BI_SetAchievements_MissBlockRefAbsCount`](#bi_setachievements_missblockrefabscount) | Counts an attack the player's side avoided, blocked, repelled or drained, and adds the achievement at 50. |
| [`BI_SetAchievements_UseMagatsuhiSkillCount`](#bi_setachievements_usemagatsuhiskillcount) | Counts a Magatsuhi skill of the player's side, and adds the achievement at 20. |
| [`BI_SetAchievements_WeakCount`](#bi_setachievements_weakcount) | Counts a weakness hit by the player's side, and adds the achievement at 100. |
| [`BI_SetAchievements_WinRenzoku`](#bi_setachievements_winrenzoku) | Adds the achievement for four battles that followed at once. |
| [`BI_SetPressIconAddNum`](#bi_setpressiconaddnum) | Sets how many icons a side's next turn starts with on top of its own. It counts for one turn. |
| [`BI_SetPressIconDel`](#bi_setpressicondel) | Halves the icons of a side's next turn, the extra ones counted. It counts for one turn. |
| [`BI_SetPressIconIncDec`](#bi_setpressiconincdec) | Sets a second number of extra icons for a side's next turn, apart from `BI_SetPressIconAddNum`. |
| [`BI_SettingEnemyListMaxLevel`](#bi_settingenemylistmaxlevel) | Raises every enemy to the highest level of the battle's list, through `BI_SettingEnemyMaxLevel`. |
| [`BI_SettingEnemyMaxLevel`](#bi_settingenemymaxlevel) | Sets the highest level of the enemies. |
| [`BI_SetTutorialDoneFlag`](#bi_settutorialdoneflag) | Notes that a tutorial was shown, by its flag, such as `sflag0091_BstSludgeTutorial`. |
| [`BI_SetUniqueSkillEfficacy_forInfo`](#bi_setuniqueskillefficacy_forinfo) | Notes that an Innate Skill took effect, so the game shows it. |
| [`BI_ShuffleSummonData`](#bi_shufflesummondata) | Puts the demons an enemy calls into a random order, if the skill asks for it. |
| [`BI_UniqueSkill_AddPressIconHalfNextTurn`](#bi_uniqueskill_addpressiconhalfnextturn) | The same for an icon that shines. |
| [`BI_UniqueSkill_AddPressIconNextTurn`](#bi_uniqueskill_addpressiconnextturn) | Gives a side one more icon next turn if the fighter's innate skill does that. |
| [`BI_UniqueSkill_EqualCheckTurnEnd`](#bi_uniqueskill_equalcheckturnend) | Tells whether the innate effect noted for the end of the turn is this one. |
| [`BI_UniqueSkill_GetMagatsuhiGauge`](#bi_uniqueskill_getmagatsuhigauge) | Gives what innate skills add to the Magatsuhi gauge. |
| [`BI_UpdateMagatsuhiTalkFailedBlock`](#bi_updatemagatsuhitalkfailedblock) | Makes the time shorter for which talking is barred. |

### BI_AddBattleDebugFlag

Sets a test mark of the makers. [Which of them work](BattleMainWorkBase.md#the-makers-test-marks) is below.

```lua
BI_AddBattleDebugFlag(Value: E_BTL_STATE_DEBUG)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STATE_DEBUG](../enums.md#e_btl_state_debug) | the mark |

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_AddBattleDebugFlag2

Sets a test mark of the makers from the second set. [Which of them work](BattleMainWorkBase.md#the-makers-test-marks) is below.

```lua
BI_AddBattleDebugFlag2(Value: E_BTL_STATE_DEBUG_2)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STATE_DEBUG_2](../enums.md#e_btl_state_debug_2) | the mark |

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_AddBattleFlag

Sets a mark of the battle.

```lua
BI_AddBattleFlag(Value: E_BTL_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STAT](../enums.md#e_btl_stat) | the mark |

**Called by** 5 functions of the game's Blueprints, in `BattleAutoBattleCtrl`, `BattleCharAction`, `BattleCommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_AddBattleFlag2

Sets a mark of the second set.

```lua
BI_AddBattleFlag2(Value: E_BTL_STAT_2)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STAT_2](../enums.md#e_btl_stat_2) | the mark |

**Called by** 7 functions of the game's Blueprints, among them `EB0080_01`, `EB0170_HPCHECK1_TALK`, `EB0170_HPCHECK2_TALK`, `BattleSkillActionBase`.

*Read in its code.*

### BI_AddPressIconAddNum

Adds to the number of extra icons of a side's next turn.

```lua
BI_AddPressIconAddNum(Num: integer, side: E_BTL_SIDE)
```

| Takes | Type | |
| --- | --- | --- |
| `Num` | integer | how many more |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | whose turn |

**Called by** no Blueprint of the game.

**See** [`BI_SetPressIconAddNum`](#bi_setpressiconaddnum)

*Read in its code. Seen in the running game.*

### BI_AIBaseTar_Common

Chooses who is aimed at, in the way `Type` says.

```lua
BI_AIBaseTar_Common(actorIndex: integer, Type: E_BTL_AI_TAR, Value: integer, Value2: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `actorIndex` | integer | the fighter who acts; what it is about to use must be ordered before |
| `Type` | [E_BTL_AI_TAR](../enums.md#e_btl_ai_tar) | the way to choose |
| `Value` | integer | what the way needs, see the table |
| `Value2` | integer | a second number, for `_NOTBAD2` |

**Gives** 110 numbers, 1 for those who were chosen

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### BI_AIBaseTar_SetTargetSelf

Chooses the fighter itself.

```lua
BI_AIBaseTar_SetTargetSelf(Actor: BtlParty) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | [BtlParty](../structs.md#btlparty) | the fighter, as `GetPartyData` gives it |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_AIBaseTar_SetTargetSelfSideOther

Chooses somebody else of the fighter's own side.

```lua
BI_AIBaseTar_SetTargetSelfSideOther(partyArray: list of BtlParty, targetSide: E_BTL_SIDE, selfIndex: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |
| `targetSide` | [E_BTL_SIDE](../enums.md#e_btl_side) | the side to choose from |
| `selfIndex` | integer | the fighter's place |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_BattleSeqStart

Starts the battle that a description names. It does nothing if one runs already.

```lua
BI_BattleSeqStart(Desc: BtlDescData)
```

| Takes | Type | |
| --- | --- | --- |
| `Desc` | [BtlDescData](../structs.md#btldescdata) | the battle: its encounter, place and music |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### BI_CheckBattleDebugFlag

Tells whether a test mark of the makers is set. See `AddBattleDebugFlag`.

```lua
BI_CheckBattleDebugFlag(Value: E_BTL_STATE_DEBUG) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STATE_DEBUG](../enums.md#e_btl_state_debug) | the mark |

**Gives** boolean

**Called by** 9 functions of the game's Blueprints, in `BattleActionTaskFactory`, `BattleCamActorFactory`, `BattleCharAction`, `BattleTargetSelect`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_CheckBattleDebugFlag2

Tells whether a test mark of the second set is there. See `AddBattleDebugFlag2`.

```lua
BI_CheckBattleDebugFlag2(Value: E_BTL_STATE_DEBUG_2) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STATE_DEBUG_2](../enums.md#e_btl_state_debug_2) | the mark |

**Gives** boolean

**Called by** 6 functions of the game's Blueprints, in `BattleCharAction`, `BattleCommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_CheckBattleFlag

Tells whether a mark of the battle is set, such as `E_BTL_STAT_ENEMYTURN` or `E_BTL_STAT_BOSS`.

```lua
BI_CheckBattleFlag(Value: E_BTL_STAT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STAT](../enums.md#e_btl_stat) | the mark |

**Gives** boolean

**Called by** 18 functions of the game's Blueprints, among them `BattleSkillActionBase`, `sk_820`, `BattleActionTaskFactory`, `BattleAutoBattleCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_CheckBattleFlag2

Tells whether a mark of the second set is there.

```lua
BI_CheckBattleFlag2(Value: E_BTL_STAT_2) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STAT_2](../enums.md#e_btl_stat_2) | the mark |

**Gives** boolean

**Called by** 7 functions of the game's Blueprints, in `BattleSkillActionBase`, `BattleActionTask`, `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_CheckDebugSkillSelectIcon

Belongs to the makers' menu: whether it narrows the list of skills by kind.

```lua
BI_CheckDebugSkillSelectIcon() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_CheckEnemyAttackType

Draws who goes first, and marks it: `E_BTL_STAT_ENEMYFIRST` if the enemies do.

```lua
BI_CheckEnemyAttackType()
```

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_CheckTutorial

Tells whether a tutorial of the battle has to be shown now.

```lua
BI_CheckTutorial(tutorial: E_BTL_TUTORIAL) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `tutorial` | [E_BTL_TUTORIAL](../enums.md#e_btl_tutorial) | which |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BattleSkillActionBase`, `BattleCommand`.

*Read in its code.*

### BI_CleanupTutorialData

Takes the flag of the part that was just shown away, so that the next one comes.

```lua
BI_CleanupTutorialData()
```

**Called by** 2 functions of the game's Blueprints, in `BattleCharAction`, `BattleCommand`.

*Read in its code.*

### BI_ClearActionPreParam

Forgets what was noted for the action, before the next one.

```lua
BI_ClearActionPreParam(is_counter: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `is_counter` | boolean | true for a counter: some notes stay |

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code.*

### BI_ClearPressIconAddNum

Takes the extra icons of a side's next turn away.

```lua
BI_ClearPressIconAddNum(side: E_BTL_SIDE)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | whose turn |

**Called by** 1 function of the game's Blueprints, in `EB0210_MODECHANGE_2`.

**See** [`BI_SetPressIconAddNum`](#bi_setpressiconaddnum)

*Read in its code. Seen in the running game.*

### BI_ClearSavedTsukuyomiHP

Forgets the kept HP.

```lua
BI_ClearSavedTsukuyomiHP()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_ClearUniqueSkillEfficacy_forInfo

Forgets one noted effect of a fighter's Innate Skill.

```lua
BI_ClearUniqueSkillEfficacy_forInfo(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_DelBattleDebugFlag

Takes a test mark away.

```lua
BI_DelBattleDebugFlag(Value: E_BTL_STATE_DEBUG)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STATE_DEBUG](../enums.md#e_btl_state_debug) | the mark |

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_DelBattleDebugFlag2

Takes a test mark of the second set away.

```lua
BI_DelBattleDebugFlag2(Value: E_BTL_STATE_DEBUG_2)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STATE_DEBUG_2](../enums.md#e_btl_state_debug_2) | the mark |

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_DelBattleFlag

Takes a mark of the battle away.

```lua
BI_DelBattleFlag(Value: E_BTL_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STAT](../enums.md#e_btl_stat) | the mark |

**Called by** 4 functions of the game's Blueprints, in `BattleAutoBattleCtrl`, `BattleCharAction`, `BattleCommand`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BI_DelBattleFlag2

Takes a mark of the second set away.

```lua
BI_DelBattleFlag2(Value: E_BTL_STAT_2)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STAT_2](../enums.md#e_btl_stat_2) | the mark |

**Called by** 5 functions of the game's Blueprints, in `BattleSkillActionBase`, `BattleCharAction`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BI_EncountIsEvent

Tells the number of the story's battle, or -1 for any other.

```lua
BI_EncountIsEvent() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BattleAICommand`, `BattleEventSystem`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_EncountIsMagatsukaSpawn

Tells whether the battle came from an Abscess on the map. In an ordinary battle it is false.

```lua
BI_EncountIsMagatsukaSpawn() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Only from its name and types: a guess.*

### BI_EncountIsNotEscape

Tells whether the encounter forbids to flee.

```lua
BI_EncountIsNotEscape() -> boolean
```

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BattleCharAction`, `BattleCommand`.

*Read in its code. Seen in the running game.*

### BI_EncountIsRoomBoss

Tells whether the battle is against a boss that needs a large field.

```lua
BI_EncountIsRoomBoss() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_GetBossRushEventEncountID

Gives the battle's number in a row of boss battles.

```lua
BI_GetBossRushEventEncountID() -> integer
```

**Gives** 0 in an ordinary battle

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_GetDebugSkillList

Belongs to the makers' menu: the skills it lists.

```lua
BI_GetDebugSkillList() -> list of integer
```

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_GetDebugSkillSelectIconArray

Belongs to the makers' menu: the kinds of skill it lists.

```lua
BI_GetDebugSkillSelectIconArray() -> list of E_SKILL_ICON
```

**Gives** list of [E_SKILL_ICON](../enums.md#e_skill_icon)

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_GetGardenPointData

Tells what the Demon Haunts need to know of the battle: its number, the highest level, Abscess or Magatsuhi demon.

```lua
BI_GetGardenPointData() -> BtlGardenPointData
```

**Gives** [BtlGardenPointData](../structs.md#btlgardenpointdata)

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_GetOverwriteSkillInfoID

Tells another skill whose name is to be shown. In this game always none, -1.

```lua
BI_GetOverwriteSkillInfoID(SkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleActionTask`.

*Seen in the running game.*

### BI_GetRenzokuEncountResultBonus

Tells how many times as likely items drop in this battle: 1, then 1.5, 2, 2.5 and 3 for battles in a row. Experience and Macca have [their own numbers](../rules/battle.md#macca-and-items).

```lua
BI_GetRenzokuEncountResultBonus() -> number
```

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_GetStep

Tells the step the battle is in.

```lua
BI_GetStep() -> E_BTL_STEP
```

**Gives** [E_BTL_STEP](../enums.md#e_btl_step)

**Called by** 1 function of the game's Blueprints, in `BattleAutoBattleCtrl`.

*Seen in the running game.*

### BI_IsBossRushChallengeMode

Tells whether this is a battle of the Boss Rush's Challenge Mode.

```lua
BI_IsBossRushChallengeMode() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_IsMagatsuhiTalkFailedBlock

Tells whether talking is barred since a talk under a Magatsuhi skill failed.

```lua
BI_IsMagatsuhiTalkFailedBlock() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_MakeupTutorialData

Gets a tutorial ready to be shown, by its flags, such as `sflag0101_BattleTutorial`. `sflag0107_BattleTutorialSkip` keeps the first one away.

```lua
BI_MakeupTutorialData(Type: E_BTL_TUTORIAL_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_BTL_TUTORIAL_TYPE](../enums.md#e_btl_tutorial_type) | which |

**Called by** 3 functions of the game's Blueprints, in `EB0010_01`, `EB_MAGATSUHI_TUTORIAL`, `EB_GuestTutorial`.

*Read in its code.*

### BI_OpenAnalyzeDeadWithBoss

Counts the fighters who fall together with a boss as known, for the enemy analysis.

```lua
BI_OpenAnalyzeDeadWithBoss(dstIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `dstIndex` | integer | the boss's place in the battle |

**Called by** 1 function of the game's Blueprints, in `BattleActionTaskFactory`.

*Read in its code.*

### BI_RetrieveUniqueSkillEfficacy_forInfo

Tells which effects of a fighter's innate skill are waiting to be shown, and forgets them.

```lua
BI_RetrieveUniqueSkillEfficacy_forInfo(partyIndex: integer, uniqueSkillType: list of E_AUTO_SKILL_EXTRA_EFFECT) -> boolean, uniqueSkillType: list of E_AUTO_SKILL_EXTRA_EFFECT
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `uniqueSkillType` | list of [E_AUTO_SKILL_EXTRA_EFFECT](../enums.md#e_auto_skill_extra_effect) | the effects to ask for |

**Gives** boolean, `uniqueSkillType` (list of [E_AUTO_SKILL_EXTRA_EFFECT](../enums.md#e_auto_skill_extra_effect))

**Called by** 4 functions of the game's Blueprints, in `BattleSkillActionBase`, `BattleCharAction`, `BattleMain`.

*Read in its code.*

### BI_SaveTsukuyomiHP

Keeps the HP of the fighter who acts, if its skill changes it into another with the same HP.

```lua
BI_SaveTsukuyomiHP()
```

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code.*

### BI_SetAchievements_Damage

Adds the achievement for one hit of 9,999 or more.

```lua
BI_SetAchievements_Damage(srcPartyIndex: integer, Damage: integer, outAchievements: list of EAchievementFlag) -> outAchievements: list of EAchievementFlag
```

| Takes | Type | |
| --- | --- | --- |
| `srcPartyIndex` | integer | who attacked |
| `Damage` | integer | the damage |
| `outAchievements` | list of [EAchievementFlag](../enums.md#eachievementflag) | the list it adds to |

**Gives** `outAchievements` (list of [EAchievementFlag](../enums.md#eachievementflag))

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetAchievements_Kill

Counts a fallen enemy, and adds the achievements for some of them.

```lua
BI_SetAchievements_Kill(srcPartyIndex: integer, dstPartyIndex: integer, IsDead: boolean, outAchievements: list of EAchievementFlag) -> outAchievements: list of EAchievementFlag
```

| Takes | Type | |
| --- | --- | --- |
| `srcPartyIndex` | integer | who attacked |
| `dstPartyIndex` | integer | who was attacked |
| `IsDead` | boolean | whether they fell |
| `outAchievements` | list of [EAchievementFlag](../enums.md#eachievementflag) | the list it adds to |

**Gives** `outAchievements` (list of [EAchievementFlag](../enums.md#eachievementflag))

**Called by** 1 function of the game's Blueprints, in `BattleActionTaskFactory`.

*Read in its code.*

### BI_SetAchievements_MissBlockRefAbsCount

Counts an attack the player's side avoided, blocked, repelled or drained, and adds the achievement at 50.

```lua
BI_SetAchievements_MissBlockRefAbsCount(dstPartyIndex: integer, resType: E_BTL_REFLECT_RES_TYPE, outAchievements: list of EAchievementFlag) -> outAchievements: list of EAchievementFlag
```

| Takes | Type | |
| --- | --- | --- |
| `dstPartyIndex` | integer | who was attacked |
| `resType` | [E_BTL_REFLECT_RES_TYPE](../enums.md#e_btl_reflect_res_type) | what became of the attack |
| `outAchievements` | list of [EAchievementFlag](../enums.md#eachievementflag) | the list it adds to |

**Gives** `outAchievements` (list of [EAchievementFlag](../enums.md#eachievementflag))

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetAchievements_UseMagatsuhiSkillCount

Counts a Magatsuhi skill of the player's side, and adds the achievement at 20.

```lua
BI_SetAchievements_UseMagatsuhiSkillCount(srcPartyIndex: integer, useSkillData: SkillBaseData, outAchievements: list of EAchievementFlag) -> outAchievements: list of EAchievementFlag
```

| Takes | Type | |
| --- | --- | --- |
| `srcPartyIndex` | integer | who used it |
| `useSkillData` | [SkillBaseData](../structs.md#skillbasedata) | the skill |
| `outAchievements` | list of [EAchievementFlag](../enums.md#eachievementflag) | the list it adds to |

**Gives** `outAchievements` (list of [EAchievementFlag](../enums.md#eachievementflag))

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetAchievements_WeakCount

Counts a weakness hit by the player's side, and adds the achievement at 100.

```lua
BI_SetAchievements_WeakCount(srcPartyIndex: integer, isWeak: boolean, outAchievements: list of EAchievementFlag) -> outAchievements: list of EAchievementFlag
```

| Takes | Type | |
| --- | --- | --- |
| `srcPartyIndex` | integer | who attacked |
| `isWeak` | boolean | whether it was a weakness |
| `outAchievements` | list of [EAchievementFlag](../enums.md#eachievementflag) | the list it adds to |

**Gives** `outAchievements` (list of [EAchievementFlag](../enums.md#eachievementflag))

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetAchievements_WinRenzoku

Adds the achievement for four battles that followed at once.

```lua
BI_SetAchievements_WinRenzoku(outAchievements: list of EAchievementFlag) -> outAchievements: list of EAchievementFlag
```

| Takes | Type | |
| --- | --- | --- |
| `outAchievements` | list of [EAchievementFlag](../enums.md#eachievementflag) | the list it adds to |

**Gives** `outAchievements` (list of [EAchievementFlag](../enums.md#eachievementflag))

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it.*

### BI_SetPressIconAddNum

Sets how many icons a side's next turn starts with on top of its own. It counts for one turn.

```lua
BI_SetPressIconAddNum(Num: integer, side: E_BTL_SIDE)
```

| Takes | Type | |
| --- | --- | --- |
| `Num` | integer | how many more; 0 for none |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | whose turn |

```lua
unreal.class("/Game/Blueprints/Battle/FrameWork/Actors/BattleMain.BattleMain_C").BP_StepFuncSetTurnEnd.on("post", function(call)
    unreal.object.call(call.self, "BI_SetPressIconAddNum", 1, "E_BTL_SIDE_PLAYER")
end)
```

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_SetPressIconDel

Halves the icons of a side's next turn, the extra ones counted. It counts for one turn.

```lua
BI_SetPressIconDel(isDel: boolean, side: E_BTL_SIDE)
```

| Takes | Type | |
| --- | --- | --- |
| `isDel` | boolean | whether to halve them |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | whose turn |

**Called by** no Blueprint of the game.

**See** [`BI_SetPressIconAddNum`](#bi_setpressiconaddnum)

*Read in its code. Seen in the running game.*

### BI_SetPressIconIncDec

Sets a second number of extra icons for a side's next turn, apart from `BI_SetPressIconAddNum`.

```lua
BI_SetPressIconIncDec(Num: integer, side: E_BTL_SIDE)
```

| Takes | Type | |
| --- | --- | --- |
| `Num` | integer | how many more; a negative number takes icons away |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | whose turn |

**Called by** no Blueprint of the game.

**See** [`BI_SetPressIconAddNum`](#bi_setpressiconaddnum)

*Read in its code. Seen in the running game.*

### BI_SettingEnemyListMaxLevel

Raises every enemy to the highest level of the battle's list, through `BI_SettingEnemyMaxLevel`.

```lua
BI_SettingEnemyListMaxLevel()
```

**Called by** 1 function of the game's Blueprints, in `EB0090_BOSS_JOKA`.

*Read in its code.*

### BI_SettingEnemyMaxLevel

Sets the highest level of the enemies.

```lua
BI_SettingEnemyMaxLevel(Level: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Level` | integer | the level |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BI_SetTutorialDoneFlag

Notes that a tutorial was shown, by its flag, such as `sflag0091_BstSludgeTutorial`.

```lua
BI_SetTutorialDoneFlag(Type: E_BTL_TUTORIAL_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_BTL_TUTORIAL_TYPE](../enums.md#e_btl_tutorial_type) | which |

**Called by** 2 functions of the game's Blueprints, in `BattleSkillActionBase`, `BattleCommand`.

*Read in its code.*

### BI_SetUniqueSkillEfficacy_forInfo

Notes that an Innate Skill took effect, so the game shows it.

```lua
BI_SetUniqueSkillEfficacy_forInfo(partyIndex: integer, uniqueSkillType: list of E_AUTO_SKILL_EXTRA_EFFECT) -> uniqueSkillType: list of E_AUTO_SKILL_EXTRA_EFFECT
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `uniqueSkillType` | list of [E_AUTO_SKILL_EXTRA_EFFECT](../enums.md#e_auto_skill_extra_effect) | the effect |

**Gives** `uniqueSkillType` (list of [E_AUTO_SKILL_EXTRA_EFFECT](../enums.md#e_auto_skill_extra_effect))

**Called by** 1 function of the game's Blueprints, in `BattleSkillActionBase`.

*Read in its code.*

### BI_ShuffleSummonData

Puts the demons an enemy calls into a random order, if the skill asks for it.

```lua
BI_ShuffleSummonData(summonData: list of BtlSummonData) -> list of BtlSummonData
```

| Takes | Type | |
| --- | --- | --- |
| `summonData` | list of [BtlSummonData](../structs.md#btlsummondata) |  |

**Gives** list of [BtlSummonData](../structs.md#btlsummondata)

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code.*

### BI_UniqueSkill_AddPressIconHalfNextTurn

The same for an icon that shines.

```lua
BI_UniqueSkill_AddPressIconHalfNextTurn(partyIndex: integer, uniqueSkillType: E_AUTO_SKILL_EXTRA_EFFECT)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `uniqueSkillType` | [E_AUTO_SKILL_EXTRA_EFFECT](../enums.md#e_auto_skill_extra_effect) | the effect to look for |

**Called by** no Blueprint of the game.

**See** [`BI_UniqueSkill_AddPressIconNextTurn`](#bi_uniqueskill_addpressiconnextturn)

*Read in its code.*

### BI_UniqueSkill_AddPressIconNextTurn

Gives a side one more icon next turn if the fighter's innate skill does that.

```lua
BI_UniqueSkill_AddPressIconNextTurn(partyIndex: integer, uniqueSkillType: E_AUTO_SKILL_EXTRA_EFFECT)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `uniqueSkillType` | [E_AUTO_SKILL_EXTRA_EFFECT](../enums.md#e_auto_skill_extra_effect) | the effect to look for |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_UniqueSkill_EqualCheckTurnEnd

Tells whether the innate effect noted for the end of the turn is this one.

```lua
BI_UniqueSkill_EqualCheckTurnEnd(uniqueSkillEffect: E_AUTO_SKILL_EXTRA_EFFECT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `uniqueSkillEffect` | [E_AUTO_SKILL_EXTRA_EFFECT](../enums.md#e_auto_skill_extra_effect) | the effect |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_UniqueSkill_GetMagatsuhiGauge

Gives what innate skills add to the Magatsuhi gauge.

```lua
BI_UniqueSkill_GetMagatsuhiGauge() -> integer
```

**Gives** points of the gauge, 0 without such a skill

**Called by** 2 functions of the game's Blueprints, in `BattleCharAction`.

*Read in its code.*

### BI_UpdateMagatsuhiTalkFailedBlock

Makes the time shorter for which talking is barred.

```lua
BI_UpdateMagatsuhiTalkFailedBlock()
```

**Called by** no Blueprint of the game.

*Read in its code.*
