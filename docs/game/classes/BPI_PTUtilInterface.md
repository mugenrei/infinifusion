# Questions about the fighters, for the battle's parts

`/Script/Project.BPI_PTUtilInterface`, a kind of `Interface`.

Every function here can be called on the battle itself: `unreal.object.call(battle, "BI_GetUpliftingGauge", "E_BTL_SIDE_PLAYER")`. "Uplifting" is the makers' word for the Magatsuhi gauge. It goes from 0 to 100, and each side has its own.

| Function | What it does |
| --- | --- |
| [`BI_AddUpliftingGauge`](#bi_addupliftinggauge) | Adds to a side's Magatsuhi gauge. It stops at 100 and at 0. |
| [`BI_CalcAndApplyPressIcon`](#bi_calcandapplypressicon) | Takes the icons an action costs. See [the Press Turn icons](../rules/battle.md#press-turn-icons). |
| [`BI_CalcMoonAgeTurn`](#bi_calcmoonageturn) | Lets the skills that wait for a new moon come one turn closer, for everybody. |
| [`BI_CalcUpliftingGauge`](#bi_calcupliftinggauge) | Gives the points one kind of event adds to the gauge. They come from the table [`magatsuhi_gauge`](../../assets/battle/BattleCalcTable.md), which a mod can change. |
| [`BI_CheckEnemyLoseBattleEnd`](#bi_checkenemylosebattleend) | Tells whether the player has won: no enemy that matters is left. |
| [`BI_CheckHaveSkill`](#bi_checkhaveskill) | Tells whether a fighter has a skill. |
| [`BI_CheckMagatsuhiDevil`](#bi_checkmagatsuhidevil) | Tells whether a fighter is a Magatsuhi demon, an enemy in a cloud of Magatsuhi. |
| [`BI_CheckMaxUpliftingGauge`](#bi_checkmaxupliftinggauge) | Tells whether the gauge just became full: it is full now and was not before the last change. |
| [`BI_CheckMitama`](#bi_checkmitama) | Tells whether a fighter is an enemy of the family Mitama. |
| [`BI_ChkENTargetAllArray`](#bi_chkentargetallarray) | Tells whether the enemies used something against the whole party in the last turns. |
| [`BI_ChkUseSkill`](#bi_chkuseskill) | Tells whether a skill was used in the last turns. |
| [`BI_ClearActionParamAll`](#bi_clearactionparamall) | Sets back what everybody on the field keeps for one action only. |
| [`BI_ClearMitamaAnalyzeData`](#bi_clearmitamaanalyzedata) | Forgets what the player has found out about a Mitama in this battle. |
| [`BI_ClearMitamaAnalyzeDataAll`](#bi_clearmitamaanalyzedataall) | Forgets what the player has found out about all Mitama in this battle. |
| [`BI_ConstEnemyNum`](#bi_constenemynum) | Gives how many places there are for enemies. |
| [`BI_ConstEnemyStart`](#bi_constenemystart) | Gives the place of the first enemy. |
| [`BI_ConstPartyMax`](#bi_constpartymax) | Tells how many places there are: 110. |
| [`BI_ConstStockNum`](#bi_conststocknum) | Tells how many places the stock has: 40. |
| [`BI_ConstStockStart`](#bi_conststockstart) | Tells the first place of the stock: 70. |
| [`BI_CopyMitamaAnalyzeData`](#bi_copymitamaanalyzedata) | Gives a fighter what the player has found out about another one. |
| [`BI_DelBossFlagPartyList`](#bi_delbossflagpartylist) | Takes several boss's rules from everybody. |
| [`BI_EscapeFailedForPlayer`](#bi_escapefailedforplayer) | A help for the makers; it does nothing in the retail game. |
| [`BI_ExeMitamaAnalyzeData`](#bi_exemitamaanalyzedata) | Notes for the enemy analysis which elements were tried on a Mitama. |
| [`BI_GetActCharmSkill`](#bi_getactcharmskill) | Draws what a charmed fighter does for the other side: one of its healing skills, and one that raises stats, Tetrakarn or Makarakarn. A stat that is at its highest for everyone there is left out. |
| [`BI_GetActPassNum`](#bi_getactpassnum) | Tells how much others have done since a fighter last acted. |
| [`BI_GetAllIsInFieldList`](#bi_getallisinfieldlist) | Lists the places of everybody on the field, the player's side first. |
| [`BI_GetAllIsInFieldPartyData`](#bi_getallisinfieldpartydata) | Lists the data of everybody on the field. |
| [`BI_GetBattlePartyIndexByNkmIndex`](#bi_getbattlepartyindexbynkmindex) | Tells the place of a demon of the player's in the battle. |
| [`BI_GetBstNum`](#bi_getbstnum) | Gives how often a fighter had an ailment in this battle. |
| [`BI_GetEnemyPartyIndexWithDevilID`](#bi_getenemypartyindexwithdevilid) | Tells the place of the first enemy of a kind. |
| [`BI_GetEnemyPartyIndexWithDevilIDOrRootID`](#bi_getenemypartyindexwithdevilidorrootid) | Tells the place of the first enemy of a kind, or of one that was that kind before it changed. |
| [`BI_GetExistNum`](#bi_getexistnum) | Gives how many fighters of a side stand. |
| [`BI_GetGlobalActNum`](#bi_getglobalactnum) | Counts what all fighters have done in this battle. |
| [`BI_GetGodSkillDownAidType`](#bi_getgodskilldownaidtype) | Tells which stat of the enemies a Miracle lowered at the last change of demons. |
| [`BI_GetGodSkillUpAidType`](#bi_getgodskillupaidtype) | Tells which stat a Miracle raised at the last change of demons. |
| [`BI_GetIndexSide`](#bi_getindexside) | Tells whether a place is one of the enemies'. Every other place, a guest's too, counts as the player's. |
| [`BI_GetItemlCureHPValueExpected`](#bi_getitemlcurehpvalueexpected) | Gives the HP an item would restore, without using it. |
| [`BI_GetItemlCureMPValueExpected`](#bi_getitemlcurempvalueexpected) | Gives the MP an item would restore, without using it. |
| [`BI_GetMagatsuhiDevilParamRate`](#bi_getmagatsuhidevilparamrate) | Gives what a demon strengthened by Magatsuhi has more of. |
| [`BI_GetMitamaAnalyzeData`](#bi_getmitamaanalyzedata) | Tells what the player has found out about a Mitama in this battle. |
| [`BI_GetNowActNum`](#bi_getnowactnum) | Tells how often a fighter has acted in this battle. |
| [`BI_GetPartnerList`](#bi_getpartnerlist) | Lists the places of the guests on the field. |
| [`BI_GetPartyDataAll`](#bi_getpartydataall) | Gives everything about all 110 places at once. |
| [`BI_GetPressIcon`](#bi_getpressicon) | Gives the icons left in this turn. |
| [`BI_GetPressType`](#bi_getpresstype) | Gives how the last action ended for the icons. |
| [`BI_GetPrevUpliftingGauge`](#bi_getprevupliftinggauge) | Gives the gauge of the player's side before its last change. |
| [`BI_GetSideIsBossFlagList`](#bi_getsideisbossflaglist) | Lists the places of a side's fighters with a boss mark, as `CheckBossFlag` knows them. |
| [`BI_GetSideIsInFieldList`](#bi_getsideisinfieldlist) | Lists the places of everybody of a side who is on the field. |
| [`BI_GetSideIsInFieldPartyData`](#bi_getsideisinfieldpartydata) | Lists the data of everybody of a side who is on the field. |
| [`BI_GetSideIsStat2List`](#bi_getsideisstat2list) | Lists the places of a side's fighters with a mark of `CheckFlag2`. |
| [`BI_GetSideIsStatList`](#bi_getsideisstatlist) | Lists the places of a side's fighters with a mark of `CheckFlag`. |
| [`BI_GetSideIsTargetList`](#bi_getsideistargetlist) | Lists the places of everybody of a side who can be attacked now. |
| [`BI_GetSideListCondition`](#bi_getsidelistcondition) | Lists the places of a side by conditions, the stock too. |
| [`BI_GetSideListDevilIDList`](#bi_getsidelistdevilidlist) | Lists which kinds of demons a side has on the field. |
| [`BI_GetSkillCureHPValueExpected`](#bi_getskillcurehpvalueexpected) | Gives the HP a skill would restore, without using it. |
| [`BI_GetSkillCureMPValueExpected`](#bi_getskillcurempvalueexpected) | Gives the MP a skill would restore, without using it. |
| [`BI_GetUnitAveLocation`](#bi_getunitavelocation) | Tells the middle of a side on the field. |
| [`BI_GetUpliftingGauge`](#bi_getupliftinggauge) | Gives a side's Magatsuhi gauge. |
| [`BI_GetVirtualActOrder`](#bi_getvirtualactorder) | A help for the makers; in the retail game it lists -1 sixteen times. |
| [`BI_IsCharge`](#bi_ischarge) | Tells whether a fighter has a charge ready, of any kind. |
| [`BI_IsPressIcon`](#bi_ispressicon) | Tells whether icons are left. |
| [`BI_IsUseUpliftingGauge`](#bi_isuseupliftinggauge) | Tells whether a side's gauge is full, so that a Magatsuhi skill can be used. |
| [`BI_OpenAnalyze`](#bi_openanalyze) | Shows the player everything about an enemy, as after an analysis. |
| [`BI_OpenAnalyze_AutoSkill`](#bi_openanalyze_autoskill) | Notes for the enemy analysis that a passive skill showed itself. |
| [`BI_ReturnEnemy`](#bi_returnenemy) | Sends the enemies that were called during the battle away. |
| [`BI_SetChkENTargetAllArray`](#bi_setchkentargetallarray) | Notes that the enemies used something against the whole party this turn. |
| [`BI_SetDeadParam`](#bi_setdeadparam) | Lets a fighter fall: 0 HP, every counter, command and ailment gone, and a demon of the player's is noted as fallen in the party's data. |
| [`BI_SetEnemyBattleIn`](#bi_setenemybattlein) | Puts an enemy into a free place. |
| [`BI_SetMitamaAnalyzeData`](#bi_setmitamaanalyzedata) | Makes room to note what the player finds out about a Mitama in this battle. |
| [`BI_SetPressType`](#bi_setpresstype) | Sets how the action ends for the icons. |
| [`BI_SetPrevUpliftingGauge`](#bi_setprevupliftinggauge) | Sets what counts as the gauge before the last change. |
| [`BI_SetUpliftingGauge`](#bi_setupliftinggauge) | Sets a side's Magatsuhi gauge. |
| [`BI_SetUseSkill`](#bi_setuseskill) | Notes that a skill was used now. |
| [`BI_SharedBossHPRate`](#bi_sharedbosshprate) | Gives bosses that share their HP the same share of HP. |
| [`BI_TakeOverDefenceAishou`](#bi_takeoverdefenceaishou) | Shares what the player knows of an enemy's affinities with the kind in its `m_DefenceAishouRootDevilID`, and the other way round, where the two are the same. |
| [`BI_UpdateBossAishou`](#bi_updatebossaishou) | Gives every enemy that changed its kind the affinities it should have now. |
| [`BI_UpdateBossAishouTurnStart`](#bi_updatebossaishouturnstart) | Makes enemies with the innate effect `E_UNIQUE_WEAK_TO_ABS` drain in this turn the elements that hit their weakness in the last one. |
| [`BI_UpdateBossShareOpenAishou`](#bi_updatebossshareopenaishou) | Shows the player for all parts of a boss what is known of one. |
| [`BI_UpdateIsInFieldList`](#bi_updateisinfieldlist) | Works out again who of a side is on the field. |
| [`BI_UpdateUseSkillArray`](#bi_updateuseskillarray) | Moves the skills the enemies used one turn back; it remembers 10 turns. |
| [`BI_UseUpliftingGauge`](#bi_useupliftinggauge) | Spends a full gauge. |

### BI_AddUpliftingGauge

Adds to a side's Magatsuhi gauge. It stops at 100 and at 0.

```lua
BI_AddUpliftingGauge(side: E_BTL_SIDE, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | whose gauge |
| `Value` | integer | how much; a negative number takes away |

> [!WARNING]
> Nothing happens while the battle has the makers' mark `E_NO_UPLIFTING_GAUGE`.

```lua
local battle = unreal.class("/Game/Blueprints/Battle/FrameWork/Actors/BattleMain.BattleMain_C")
battle.BP_StepFuncSetTurnEnd.on("post", function(call)
    unreal.object.call(call.self, "BI_AddUpliftingGauge", "E_BTL_SIDE_PLAYER", 10)
end)
```

**Called by** 4 functions of the game's Blueprints, in `BattleCharAction`, `BattleMain`.

*Read in its code. Seen in the running game.*

### BI_CalcAndApplyPressIcon

Takes the icons an action costs. See [the Press Turn icons](../rules/battle.md#press-turn-icons).

```lua
BI_CalcAndApplyPressIcon(press_type: E_BTL_PRESS_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `press_type` | [E_BTL_PRESS_TYPE](../enums.md#e_btl_press_type) | how the action ended |

**Called by** 6 functions of the game's Blueprints, in `BattleActionTask`, `BattleCharAction`, `BattleMain`.

*Read in its code. Seen in the running game.*

### BI_CalcMoonAgeTurn

Lets the skills that wait for a new moon come one turn closer, for everybody.

```lua
BI_CalcMoonAgeTurn()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_CalcUpliftingGauge

Gives the points one kind of event adds to the gauge. They come from the table [`magatsuhi_gauge`](../../assets/battle/BattleCalcTable.md), which a mod can change.

```lua
BI_CalcUpliftingGauge(Type: E_BTL_UPLIFTING_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_BTL_UPLIFTING_TYPE](../enums.md#e_btl_uplifting_type) | what happened |

**Gives** with a random part drawn anew each time

**Called by** 2 functions of the game's Blueprints, in `BattleCharAction`, `BattleMain`.

*Read in its code. Seen in the running game.*

### BI_CheckEnemyLoseBattleEnd

Tells whether the player has won: no enemy that matters is left.

```lua
BI_CheckEnemyLoseBattleEnd() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BI_CheckHaveSkill

Tells whether a fighter has a skill.

```lua
BI_CheckHaveSkill(partyIndex: integer, SkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `SkillId` | integer | the skill's number |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_CheckMagatsuhiDevil

Tells whether a fighter is a Magatsuhi demon, an enemy in a cloud of Magatsuhi.

```lua
BI_CheckMagatsuhiDevil(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_CheckMaxUpliftingGauge

Tells whether the gauge just became full: it is full now and was not before the last change.

```lua
BI_CheckMaxUpliftingGauge(side: E_BTL_SIDE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | whose gauge |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

**See** [`BI_IsUseUpliftingGauge`](#bi_isuseupliftinggauge)

*Read in its code. Seen in the running game.*

### BI_CheckMitama

Tells whether a fighter is an enemy of the family Mitama.

```lua
BI_CheckMitama(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### BI_ChkENTargetAllArray

Tells whether the enemies used something against the whole party in the last turns.

```lua
BI_ChkENTargetAllArray(Turn: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Turn` | integer | how many turns back |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. Seen in the running game.*

### BI_ChkUseSkill

Tells whether a skill was used in the last turns.

```lua
BI_ChkUseSkill(Turn: integer, SkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Turn` | integer | how many turns, this one counted |
| `SkillId` | integer | the skill's number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. Seen in the running game.*

### BI_ClearActionParamAll

Sets back what everybody on the field keeps for one action only.

```lua
BI_ClearActionParamAll()
```

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code.*

### BI_ClearMitamaAnalyzeData

Forgets what the player has found out about a Mitama in this battle.

```lua
BI_ClearMitamaAnalyzeData(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_ClearMitamaAnalyzeDataAll

Forgets what the player has found out about all Mitama in this battle.

```lua
BI_ClearMitamaAnalyzeDataAll()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_ConstEnemyNum

Gives how many places there are for enemies.

```lua
BI_ConstEnemyNum() -> integer
```

**Gives** 49

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_ConstEnemyStart

Gives the place of the first enemy.

```lua
BI_ConstEnemyStart() -> integer
```

**Gives** 5

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_ConstPartyMax

Tells how many places there are: 110.

```lua
BI_ConstPartyMax() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_ConstStockNum

Tells how many places the stock has: 40.

```lua
BI_ConstStockNum() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_ConstStockStart

Tells the first place of the stock: 70.

```lua
BI_ConstStockStart() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. Seen in the running game.*

### BI_CopyMitamaAnalyzeData

Gives a fighter what the player has found out about another one.

```lua
BI_CopyMitamaAnalyzeData(partyIndex: integer, AnalyzeData: AnalyzeData)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `AnalyzeData` | [AnalyzeData](../structs.md#analyzedata) | what is known |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_DelBossFlagPartyList

Takes several boss's rules from everybody.

```lua
BI_DelBossFlagPartyList(flagArray: list of E_BTL_BOSS_FLAG)
```

| Takes | Type | |
| --- | --- | --- |
| `flagArray` | list of [E_BTL_BOSS_FLAG](../enums.md#e_btl_boss_flag) | the rules |

**Called by** 4 functions of the game's Blueprints, in `EB0170_HPCHECK1`, `EB0170_HPCHECK1_TALK`, `EB0170_HPCHECK2`, `EB0170_HPCHECK2_TALK`.

*Read in its code.*

### BI_EscapeFailedForPlayer

A help for the makers; it does nothing in the retail game.

```lua
BI_EscapeFailedForPlayer()
```

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code.*

### BI_ExeMitamaAnalyzeData

Notes for the enemy analysis which elements were tried on a Mitama.

```lua
BI_ExeMitamaAnalyzeData(partyIndex: integer, useSkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the Mitama's place in the battle |
| `useSkillId` | integer | the skill that was used |

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code.*

### BI_GetActCharmSkill

Draws what a charmed fighter does for the other side: one of its healing skills, and one that raises stats, Tetrakarn or Makarakarn. A stat that is at its highest for everyone there is left out.

```lua
BI_GetActCharmSkill(partyIndex: integer) -> repair: integer, repairIndex: list of integer, aid: integer, aidIndex: list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** `repair` (integer), `repairIndex` (list of integer), `aid` (integer), `aidIndex` (list of integer)

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### BI_GetActPassNum

Tells how much others have done since a fighter last acted.

```lua
BI_GetActPassNum(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. Seen in the running game.*

### BI_GetAllIsInFieldList

Lists the places of everybody on the field, the player's side first.

```lua
BI_GetAllIsInFieldList() -> list of integer
```

**Gives** list of integer

**Called by** 4 functions of the game's Blueprints, in `BattleCamActorFactory`, `BattleMain`, `BattleTargetSelect`.

*Read in its code. Seen in the running game.*

### BI_GetAllIsInFieldPartyData

Lists the data of everybody on the field.

```lua
BI_GetAllIsInFieldPartyData(isTargetOnly: boolean) -> list of BtlParty
```

| Takes | Type | |
| --- | --- | --- |
| `isTargetOnly` | boolean | true for those who can be attacked only |

**Gives** list of [BtlParty](../structs.md#btlparty)

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BI_GetBattlePartyIndexByNkmIndex

Tells the place of a demon of the player's in the battle.

```lua
BI_GetBattlePartyIndexByNkmIndex(InNkmIndex: integer, InPlayerIndex: integer, InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InNkmIndex` | integer | the demon's place in the party's data, from 0; -1 for the protagonist |
| `InPlayerIndex` | integer | for the protagonist, their place in the battle |
| `InType` | integer | 0 for the field, 1 for the stock |

**Gives** the place, or -1

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it.*

### BI_GetBstNum

Gives how often a fighter had an ailment in this battle.

```lua
BI_GetBstNum(partyIndex: integer, bst: E_BAD_STATUS) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `bst` | [E_BAD_STATUS](../enums.md#e_bad_status) | the ailment |

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BattleAICommand`.

*Read in its code. Seen in the running game.*

### BI_GetEnemyPartyIndexWithDevilID

Tells the place of the first enemy of a kind.

```lua
BI_GetEnemyPartyIndexWithDevilID(DevilID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** the place, or -1

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. Seen in the running game.*

### BI_GetEnemyPartyIndexWithDevilIDOrRootID

Tells the place of the first enemy of a kind, or of one that was that kind before it changed.

```lua
BI_GetEnemyPartyIndexWithDevilIDOrRootID(DevilID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** the place, or -1

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_GetExistNum

Gives how many fighters of a side stand.

```lua
BI_GetExistNum(side: E_BTL_SIDE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | whose side |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_GetGlobalActNum

Counts what all fighters have done in this battle.

```lua
BI_GetGlobalActNum() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Seen in the running game.*

### BI_GetGodSkillDownAidType

Tells which stat of the enemies a Miracle lowered at the last change of demons.

```lua
BI_GetGodSkillDownAidType() -> E_BTL_CNT
```

**Gives** the counter, or `"E_BTL_CNT_INVALID"`

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_GetGodSkillUpAidType

Tells which stat a Miracle raised at the last change of demons.

```lua
BI_GetGodSkillUpAidType() -> E_BTL_CNT
```

**Gives** the counter, or `"E_BTL_CNT_INVALID"`

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. Seen in the running game.*

### BI_GetIndexSide

Tells whether a place is one of the enemies'. Every other place, a guest's too, counts as the player's.

```lua
BI_GetIndexSide(partyIndex: integer) -> E_BTL_SIDE
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [E_BTL_SIDE](../enums.md#e_btl_side)

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

**See** [`BattlePartySystemComponentBase.GetSideFromIndex`](BattlePartySystemComponentBase.md#getsidefromindex)

*Read in its code. Seen in the running game.*

### BI_GetItemlCureHPValueExpected

Gives the HP an item would restore, without using it.

```lua
BI_GetItemlCureHPValueExpected(ItemId: integer, UserIndex: integer, targetIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `UserIndex` | integer | who would use it |
| `targetIndex` | integer | who would get it |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BattleMain`, `BattleTargetSelect`.

*Read in its code. Seen in the running game.*

### BI_GetItemlCureMPValueExpected

Gives the MP an item would restore, without using it.

```lua
BI_GetItemlCureMPValueExpected(ItemId: integer, UserIndex: integer, targetIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `UserIndex` | integer | who would use it |
| `targetIndex` | integer | who would get it |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BattleMain`, `BattleTargetSelect`.

*Read in its code. Seen in the running game.*

### BI_GetMagatsuhiDevilParamRate

Gives what a demon strengthened by Magatsuhi has more of.

```lua
BI_GetMagatsuhiDevilParamRate() -> MagatsuhiDevilParamRate
```

**Gives** rates in percent for HP, abilities, experience, Macca and items: 250, 130, 500, 1000 and 2500

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_GetMitamaAnalyzeData

Tells what the player has found out about a Mitama in this battle.

```lua
BI_GetMitamaAnalyzeData(partyIndex: integer) -> AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [AnalyzeData](../structs.md#analyzedata)

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BI_GetNowActNum

Tells how often a fighter has acted in this battle.

```lua
BI_GetNowActNum(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. Seen in the running game.*

### BI_GetPartnerList

Lists the places of the guests on the field.

```lua
BI_GetPartnerList() -> list of integer
```

**Gives** list of integer

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_GetPartyDataAll

Gives everything about all 110 places at once.

```lua
BI_GetPartyDataAll() -> list of BtlParty
```

**Gives** list of [BtlParty](../structs.md#btlparty)

> [!WARNING]
> It copies a very large list each time. [`BI_GetPartyData`](BPI_PTMemDataInterface.md#bi_getpartydata) gives one fighter.

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code.*

### BI_GetPressIcon

Gives the icons left in this turn.

```lua
BI_GetPressIcon() -> PressIcon
```

**Gives** `m_PressPoint` counts the solid ones, `m_PressPointHalf` all of them

**Called by** 3 functions of the game's Blueprints, in `BattleAICommand`.

*Read in its code. Seen in the running game.*

### BI_GetPressType

Gives how the last action ended for the icons.

```lua
BI_GetPressType() -> E_BTL_PRESS_TYPE
```

**Gives** [E_BTL_PRESS_TYPE](../enums.md#e_btl_press_type)

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_GetPrevUpliftingGauge

Gives the gauge of the player's side before its last change.

```lua
BI_GetPrevUpliftingGauge() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_GetSideIsBossFlagList

Lists the places of a side's fighters with a boss mark, as `CheckBossFlag` knows them.

```lua
BI_GetSideIsBossFlagList(side: E_BTL_SIDE, flag: E_BTL_BOSS_FLAG) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `flag` | [E_BTL_BOSS_FLAG](../enums.md#e_btl_boss_flag) | the mark |

**Gives** list of integer

**Called by** 10 functions of the game's Blueprints, in `EB0210_MODECHANGE_1`, `BattleAICommand`, `BattleCharAction`, `BattleMain`.

*Read in its code. Seen in the running game.*

### BI_GetSideIsInFieldList

Lists the places of everybody of a side who is on the field.

```lua
BI_GetSideIsInFieldList(side: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |

**Gives** list of integer

```lua
local enemies = unreal.object.call(party, "GetSideIsInFieldList", "E_BTL_SIDE_ENEMY")
```

**Called by** 52 functions of the game's Blueprints, among them `BattleAICommand`, `BattleActionTask`, `BattleCamActorFactory`, `BattleCharAction`.

*Read in its code. Seen in the running game.*

### BI_GetSideIsInFieldPartyData

Lists the data of everybody of a side who is on the field.

```lua
BI_GetSideIsInFieldPartyData(side: E_BTL_SIDE) -> list of BtlParty
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |

**Gives** list of [BtlParty](../structs.md#btlparty)

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BI_GetSideIsStat2List

Lists the places of a side's fighters with a mark of `CheckFlag2`.

```lua
BI_GetSideIsStat2List(side: E_BTL_SIDE, stat: E_BTL_PARTY_STAT2) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `stat` | [E_BTL_PARTY_STAT2](../enums.md#e_btl_party_stat2) | the mark |

**Gives** list of integer

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. Seen in the running game.*

### BI_GetSideIsStatList

Lists the places of a side's fighters with a mark of `CheckFlag`.

```lua
BI_GetSideIsStatList(side: E_BTL_SIDE, stat: E_BTL_PARTY_STAT) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `stat` | [E_BTL_PARTY_STAT](../enums.md#e_btl_party_stat) | the mark |

**Gives** list of integer

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. Seen in the running game.*

### BI_GetSideIsTargetList

Lists the places of everybody of a side who can be attacked now.

```lua
BI_GetSideIsTargetList(side: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |

**Gives** list of integer

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BI_GetSideListCondition

Lists the places of a side by conditions, the stock too.

```lua
BI_GetSideListCondition(side: E_BTL_SIDE, IsInField: boolean, isHitTarget: boolean, isDmgChara: boolean) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `IsInField` | boolean | true for those on the field only |
| `isHitTarget` | boolean | true for those that the last attack hit only |
| `isDmgChara` | boolean | true for those that took damage only |

**Gives** list of integer

**Called by** 1 function of the game's Blueprints, in `BattleCamActorFactory`.

*Read in its code. Seen in the running game.*

### BI_GetSideListDevilIDList

Lists which kinds of demons a side has on the field.

```lua
BI_GetSideListDevilIDList(side: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |

**Gives** list of integer

**Called by** 1 function of the game's Blueprints, in `BattleActionTask`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BI_GetSkillCureHPValueExpected

Gives the HP a skill would restore, without using it.

```lua
BI_GetSkillCureHPValueExpected(SkillId: integer, UserIndex: integer, targetIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |
| `UserIndex` | integer | who would use it |
| `targetIndex` | integer | who would get it |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BattleMain`, `BattleTargetSelect`.

*Read in its code.*

### BI_GetSkillCureMPValueExpected

Gives the MP a skill would restore, without using it.

```lua
BI_GetSkillCureMPValueExpected(SkillId: integer, UserIndex: integer, targetIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |
| `UserIndex` | integer | who would use it |
| `targetIndex` | integer | who would get it |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BattleMain`, `BattleTargetSelect`.

*Read in its code.*

### BI_GetUnitAveLocation

Tells the middle of a side on the field.

```lua
BI_GetUnitAveLocation(side: E_BTL_SIDE, SocketName: name) -> Vector
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `SocketName` | name | which point of the bodies to take; `"None"` for where they stand |

**Gives** [Vector](../engine/values.md#vector)

**Called by** 2 functions of the game's Blueprints, in `BattleCamActorFactory`, `BattleTargetSelect`.

*Read in its code. Seen in the running game.*

### BI_GetUpliftingGauge

Gives a side's Magatsuhi gauge.

```lua
BI_GetUpliftingGauge(side: E_BTL_SIDE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | whose gauge |

**Gives** 0 to 100

**Called by** 3 functions of the game's Blueprints, in `BattleAICommand`, `BattleMain`.

*Read in its code. Seen in the running game.*

### BI_GetVirtualActOrder

A help for the makers; in the retail game it lists -1 sixteen times.

```lua
BI_GetVirtualActOrder(partyIndex: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_IsCharge

Tells whether a fighter has a charge ready, of any kind.

```lua
BI_IsCharge(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_IsPressIcon

Tells whether icons are left.

```lua
BI_IsPressIcon() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code.*

### BI_IsUseUpliftingGauge

Tells whether a side's gauge is full, so that a Magatsuhi skill can be used.

```lua
BI_IsUseUpliftingGauge(side: E_BTL_SIDE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | whose gauge |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. Seen in the running game.*

### BI_OpenAnalyze

Shows the player everything about an enemy, as after an analysis.

```lua
BI_OpenAnalyze(party: BtlParty)
```

| Takes | Type | |
| --- | --- | --- |
| `party` | [BtlParty](../structs.md#btlparty) | the enemy's data |

**Called by** 1 function of the game's Blueprints, in `EB0090_BOSS_JOKA`.

*Read in its code.*

### BI_OpenAnalyze_AutoSkill

Notes for the enemy analysis that a passive skill showed itself.

```lua
BI_OpenAnalyze_AutoSkill(partyIndex: integer, SkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | who has it |
| `SkillId` | integer | the skill's number |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_ReturnEnemy

Sends the enemies that were called during the battle away.

```lua
BI_ReturnEnemy()
```

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code.*

### BI_SetChkENTargetAllArray

Notes that the enemies used something against the whole party this turn.

```lua
BI_SetChkENTargetAllArray(isUse: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isUse` | boolean | true or false |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetDeadParam

Lets a fighter fall: 0 HP, every counter, command and ailment gone, and a demon of the player's is noted as fallen in the party's data.

```lua
BI_SetDeadParam(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

> [!WARNING]
> It changes only the data. The falling itself is shown by the battle.

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### BI_SetEnemyBattleIn

Puts an enemy into a free place.

```lua
BI_SetEnemyBattleIn(targetIndex: integer, DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `targetIndex` | integer | the place |
| `DevilID` | integer | the kind of demon, by its number |

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### BI_SetMitamaAnalyzeData

Makes room to note what the player finds out about a Mitama in this battle.

```lua
BI_SetMitamaAnalyzeData(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SetPressType

Sets how the action ends for the icons.

```lua
BI_SetPressType(pressType: E_BTL_PRESS_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `pressType` | [E_BTL_PRESS_TYPE](../enums.md#e_btl_press_type) | how it ended |

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_SetPrevUpliftingGauge

Sets what counts as the gauge before the last change.

```lua
BI_SetPrevUpliftingGauge(Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | integer | 0 to 100 |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code.*

### BI_SetUpliftingGauge

Sets a side's Magatsuhi gauge.

```lua
BI_SetUpliftingGauge(side: E_BTL_SIDE, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | whose gauge |
| `Value` | integer | 0 to 100 |

> [!WARNING]
> Nothing happens while the battle has the makers' mark `E_NO_UPLIFTING_GAUGE`.

**Called by** 2 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. Seen in the running game.*

### BI_SetUseSkill

Notes that a skill was used now.

```lua
BI_SetUseSkill(SkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_SharedBossHPRate

Gives bosses that share their HP the same share of HP.

```lua
BI_SharedBossHPRate()
```

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code.*

### BI_TakeOverDefenceAishou

Shares what the player knows of an enemy's affinities with the kind in its `m_DefenceAishouRootDevilID`, and the other way round, where the two are the same.

```lua
BI_TakeOverDefenceAishou()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_UpdateBossAishou

Gives every enemy that changed its kind the affinities it should have now.

```lua
BI_UpdateBossAishou() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### BI_UpdateBossAishouTurnStart

Makes enemies with the innate effect `E_UNIQUE_WEAK_TO_ABS` drain in this turn the elements that hit their weakness in the last one.

```lua
BI_UpdateBossAishouTurnStart() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_UpdateBossShareOpenAishou

Shows the player for all parts of a boss what is known of one.

```lua
BI_UpdateBossShareOpenAishou() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code.*

### BI_UpdateIsInFieldList

Works out again who of a side is on the field.

```lua
BI_UpdateIsInFieldList(side: E_BTL_SIDE)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_UpdateUseSkillArray

Moves the skills the enemies used one turn back; it remembers 10 turns.

```lua
BI_UpdateUseSkillArray()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_UseUpliftingGauge

Spends a full gauge.

```lua
BI_UseUpliftingGauge(side: E_BTL_SIDE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | whose gauge |

**Gives** false if it was not full; nothing is taken then

**Called by** 2 functions of the game's Blueprints, in `BattleCharAction`, `BattleMain`.

*Read in its code. Seen in the running game.*
