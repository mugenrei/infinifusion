# Fusion and the Compendium

`smtvv.unite_ctrl_data`, the game's `BPL_UniteCtrlData`.

What the World of Shadows works out: what two demons become, what it costs, what a demon inherits, which accidents happen, which demons can be summoned from the Compendium. How it does that is in [the rules of fusion](rules/fusion.md).

| Function | What it does |
| --- | --- |
| [`AdjustUniteDevilCost`](#adjustunitedevilcost) | Gives a cost back as it is; the makers' version can make it 0. |
| [`CalcAccidentSkill`](#calcaccidentskill) | Draws the skills the demon of an accident gets. |
| [`CalcDevilCost_ByBibleData`](#calcdevilcost_bybibledata) | Tells what it costs to summon a demon as it is in the Compendium. |
| [`CalcDevilCost_ByDevilData`](#calcdevilcost_bydevildata) | Tells what it costs to summon a demon as the game made it. |
| [`CalcDevilCost_ByPartyData`](#calcdevilcost_bypartydata) | Tells what a demon in the party is worth. [The price](rules/fusion.md#the-price). |
| [`CalcUniteAddExp`](#calcuniteaddexp) | Tells the experience a demon gets on top because of the demons it is made from. |
| [`CalcUniteAddExpByList`](#calcuniteaddexpbylist) | Tells the experience a demon gets on top because of the demons it is made from. |
| [`CalcUniteBonusParam`](#calcunitebonusparam) | Tells the stats a demon gets on top because of the demons it is made from. |
| [`CalcUniteBonusParamByList`](#calcunitebonusparambylist) | Tells the stats a demon gets on top because of the demons it is made from. |
| [`CheckAnyNewUniteSpFlag`](#checkanynewunitespflag) | Tells whether any special fusion has a "new" sign. |
| [`CheckNewUniteSpFlag`](#checknewunitespflag) | Tells whether a special fusion was already looked at, so that it has no "new" sign. |
| [`CheckNewUniteTutorialFlag`](#checknewunitetutorialflag) | Tells whether a page of the fusion's own tutorials was read. |
| [`CheckUniteBibleEntry`](#checkunitebibleentry) | Tells whether a kind of demon is in the Compendium. |
| [`CheckUniteKamuiOpenAnnounce`](#checkunitekamuiopenannounce) | Tells whether new demons can be fused because of a Miracle and that still has to be announced. |
| [`ClearNewUniteMenuFlag`](#clearnewunitemenuflag) | Gives all lines of the fusion menu their "new" signs back. |
| [`ClearUniteKamuiOpenAnnounceFlag`](#clearunitekamuiopenannounceflag) | Forgets which fusions a Miracle opened were announced. |
| [`ClearUniteSpOpenAnnounceFlag`](#clearunitespopenannounceflag) | Forgets which special fusions were announced. |
| [`GetBibleEntryRate`](#getbibleentryrate) | Tells how much of the Compendium is filled, in percent. |
| [`GetNkmData_ByBibleData`](#getnkmdata_bybibledata) | Gives a demon as it is in the Compendium. |
| [`GetNkmData_ByDevilData`](#getnkmdata_bydevildata) | Gives a demon as the game made it. |
| [`GetNkmData_ByPartyData`](#getnkmdata_bypartydata) | Gives a demon as it is in the party. |
| [`GetSkillRank`](#getskillrank) | Tells a skill's rank, which decides how likely it is inherited and drawn. |
| [`GetUniteBgBlurStrength`](#getunitebgblurstrength) | Gives the strength of the blur behind the fusion window back as it is. |
| [`GetUniteCtrlData`](#getunitectrldata) | Gives what the fusion window worked out. The game describes none of its fields, so a mod cannot read it. |
| [`GetUniteDevilLevel`](#getunitedevillevel) | Tells a kind of demon's level: the one in the party, the game's own or the one in the Compendium. |
| [`GetUniteDoubleResult`](#getunitedoubleresult) | Tells what two demons become when they are fused. |
| [`GetUniteLevel`](#getunitelevel) | Tells the highest level a demon may have to be fused or summoned: the player's. |
| [`GetUniteSpOpenAnnounceList`](#getunitespopenannouncelist) | Lists the special fusions that became possible and still have to be announced. |
| [`InitUniteDataCtrl`](#initunitedatactrl) | Reads the tables of the fusion window. The window does it as it opens. |
| [`IsAbleUniteInheritSkill`](#isableuniteinheritskill) | Tells whether a demon can inherit a skill when it is made by fusion. |
| [`IsAbleUniteSozaiDevil`](#isableunitesozaidevil) | Tells whether a kind of demon can be used for a fusion. |
| [`IsDispUniteUtsusemiNewIcon`](#isdispuniteutsuseminewicon) | Tells whether "Essence Fusion" has a "new" sign. |
| [`IsDynamicResolution`](#isdynamicresolution) | A help for the makers: always false in the retail game. |
| [`IsOpenBible`](#isopenbible) | Tells whether the Compendium is offered yet, by the story's flag. |
| [`IsOpenUnite`](#isopenunite) | Tells whether the fusion of two demons is offered yet, by the story's flag. |
| [`IsOpenUniteSp`](#isopenunitesp) | Tells whether any special fusion is offered yet. |
| [`IsOpenUniteTutorialType`](#isopenunitetutorialtype) | Tells whether a page of the fusion's own tutorials is listed yet. |
| [`IsOverwriteDefaultSkill`](#isoverwritedefaultskill) | Tells whether the player may replace a demon's innate skill with that of an Essence, by a Miracle. |
| [`IsOverwriteDefenceAishou`](#isoverwritedefenceaishou) | Tells whether the player may replace a demon's resistances with those of an Essence, by a Miracle. |
| [`LotUniteAccident`](#lotuniteaccident) | Draws whether a fusion of two demons ends in an accident. [The chances](rules/fusion.md#accidents). |
| [`LotUniteAccidentDevilFromID`](#lotuniteaccidentdevilfromid) | Draws which demon an accident makes instead. [How](rules/fusion.md#which-demon-comes-out). |
| [`ReadUniteCombineTable`](#readunitecombinetable) | Reads the fusion table, so that `GetUniteDoubleResult` works. The fusion window does it as it opens. |
| [`SetNewUniteSpFlag`](#setnewunitespflag) | Notes that a special fusion was looked at, so that it has no "new" sign. |
| [`SetNewUniteTutorialFlag`](#setnewunitetutorialflag) | Notes that a page of the fusion's own tutorials was read. |
| [`SummonBibleData`](#summonbibledata) | Puts a demon into the party as it is in the Compendium. |
| [`SummonDevilData`](#summondevildata) | Puts a demon into the party as the game made it. |
| [`UninitUniteDataCtrl`](#uninitunitedatactrl) | The fusion window calls it as it closes, but it does nothing in the retail game. |
| [`UniteDebug_Accident`](#unitedebug_accident) | A help for the makers: always false in the retail game. |
| [`UniteDebug_CheckBibleAllOpen`](#unitedebug_checkbibleallopen) | A help for the makers: always false in the retail game. |
| [`UniteDebug_CheckLevelUnlimited`](#unitedebug_checklevelunlimited) | A help for the makers: always false in the retail game. |
| [`UniteDebug_InitBibleData`](#unitedebug_initbibledata) | A help for the makers; it does nothing in the retail game. |
| [`UniteDebug_InitDebugFlag`](#unitedebug_initdebugflag) | A help for the makers; it does nothing in the retail game. |
| [`UniteDebug_NearlyCompletedBible`](#unitedebug_nearlycompletedbible) | A help for the makers; it does nothing in the retail game. |
| [`UniteDebug_NoCost`](#unitedebug_nocost) | A help for the makers: always false in the retail game. |
| [`UniteDebug_NonAccident`](#unitedebug_nonaccident) | A help for the makers: always false in the retail game. |
| [`UniteDebug_SetBonusDevilData`](#unitedebug_setbonusdevildata) | A help for the makers; it does nothing in the retail game. |
| [`UniteDebug_UpdateDebugFlag`](#unitedebug_updatedebugflag) | A help for the makers; it does nothing in the retail game. |
| [`UniteDebug_UpdateDebugHpMpLogFlag`](#unitedebug_updatedebughpmplogflag) | A help for the makers; it does nothing in the retail game. |
| [`UniteDebug_UseDebugSearch`](#unitedebug_usedebugsearch) | A help for the makers: always false in the retail game. |
| [`UpdateUniteKamuiOpenAnnounce`](#updateunitekamuiopenannounce) | Notes that the fusions a Miracle opened were announced. |
| [`UpdateUniteSpOpenAnnounce`](#updateunitespopenannounce) | Notes that the new special fusions were announced. |
| [`WriteNkmData_ByBibleData`](#writenkmdata_bybibledata) | Makes a demon of the party the way it is in the Compendium. |

### AdjustUniteDevilCost

Gives a cost back as it is; the makers' version can make it 0.

```lua
smtvv.unite_ctrl_data.AdjustUniteDevilCost(InCost: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCost` | integer | the cost |

**Gives** integer

In the game: `AdjustUniteDevilCost(1)` gave `1` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`, `BP_UniteTaskSkillInherit`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CalcAccidentSkill

Draws the skills the demon of an accident gets.

```lua
smtvv.unite_ctrl_data.CalcAccidentSkill(ResultDevil: integer, accidentDevil: integer, srcDevilList: list of integer) -> OutSkillList: list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `ResultDevil` | integer | the kind of demon the fusion would have made |
| `accidentDevil` | integer | the kind of demon the accident makes |
| `srcDevilList` | list of integer | the kinds of demon that were fused |

**Gives** `OutSkillList` (list of integer)

In the game: `CalcAccidentSkill(31, 1, {1, 2})` gave `{919, 160, 8, 506, 23, 99, 119}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CalcDevilCost_ByBibleData

Tells what it costs to summon a demon as it is in the Compendium.

```lua
smtvv.unite_ctrl_data.CalcDevilCost_ByBibleData(DevilID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** integer

> [!WARNING]
> It needs the fusion table, which is read as the fusion window opens; before that it gives 0.

In the game: `CalcDevilCost_ByBibleData(31)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CalcDevilCost_ByDevilData

Tells what it costs to summon a demon as the game made it.

```lua
smtvv.unite_ctrl_data.CalcDevilCost_ByDevilData(DevilID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** integer

> [!WARNING]
> It needs the fusion table, which is read as the fusion window opens; before that it gives 0.

In the game: `CalcDevilCost_ByDevilData(31)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CalcDevilCost_ByPartyData

Tells what a demon in the party is worth. [The price](rules/fusion.md#the-price).

```lua
smtvv.unite_ctrl_data.CalcDevilCost_ByPartyData(DevilID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** integer

> [!WARNING]
> It needs the fusion table, which is read as the fusion window opens; before that it gives 0.

In the game: `CalcDevilCost_ByPartyData(31)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CalcUniteAddExp

Tells the experience a demon gets on top because of the demons it is made from.

```lua
smtvv.unite_ctrl_data.CalcUniteAddExp(ResultDevil: integer, sourceDevil1: integer, sourceDevil2: integer, sourceDevil3: integer, sourceDevil4: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ResultDevil` | integer | the kind of demon that is made |
| `sourceDevil1` | integer |  |
| `sourceDevil2` | integer |  |
| `sourceDevil3` | integer |  |
| `sourceDevil4` | integer |  |

**Gives** integer

In the game: `CalcUniteAddExp(31, 31, 31, 31, 31)` gave `1031464` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CalcUniteAddExpByList

Tells the experience a demon gets on top because of the demons it is made from.

```lua
smtvv.unite_ctrl_data.CalcUniteAddExpByList(ResultDevil: integer, sourceList: list of integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ResultDevil` | integer | the kind of demon that is made |
| `sourceList` | list of integer | the kinds of demon it is made from |

**Gives** integer

In the game: `CalcUniteAddExpByList(31, {1, 2})` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CalcUniteBonusParam

Tells the stats a demon gets on top because of the demons it is made from.

```lua
smtvv.unite_ctrl_data.CalcUniteBonusParam(ResultDevil: integer, sourceDevil1: integer, sourceDevil2: integer, sourceDevil3: integer, sourceDevil4: integer) -> AbilData
```

| Takes | Type | |
| --- | --- | --- |
| `ResultDevil` | integer | the kind of demon that is made |
| `sourceDevil1` | integer |  |
| `sourceDevil2` | integer |  |
| `sourceDevil3` | integer |  |
| `sourceDevil4` | integer |  |

**Gives** [AbilData](structs.md#abildata)

> [!WARNING]
> It gives nothing without the Miracle for it.

In the game: `CalcUniteBonusParam(31, 31, 31, 31, 31)` gave `{m_Agi = 4, m_HPMax = 0, m_Luc = 1, m_MPMax = 0, m_Mgi = 3, m_Str = 5, m_Vit = 3}` on the map and in a battle

**Called by** no Blueprint of the game.

**See** [`CalcUniteBonusParamByList`](#calcunitebonusparambylist)

*Read in its code. Seen in the running game.*

### CalcUniteBonusParamByList

Tells the stats a demon gets on top because of the demons it is made from.

```lua
smtvv.unite_ctrl_data.CalcUniteBonusParamByList(ResultDevil: integer, sourceList: list of integer) -> AbilData
```

| Takes | Type | |
| --- | --- | --- |
| `ResultDevil` | integer | the kind of demon that is made |
| `sourceList` | list of integer | the kinds of demon it is made from |

**Gives** [AbilData](structs.md#abildata)

> [!WARNING]
> It gives nothing without the Miracle for it.

In the game: `CalcUniteBonusParamByList(31, {1, 2})` gave `{m_Agi = 0, m_HPMax = 0, m_Luc = 0, m_MPMax = 0, m_Mgi = 0, m_Str = 0, m_Vit = 0}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckAnyNewUniteSpFlag

Tells whether any special fusion has a "new" sign.

```lua
smtvv.unite_ctrl_data.CheckAnyNewUniteSpFlag() -> boolean
```

**Gives** boolean

In the game: `CheckAnyNewUniteSpFlag()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_UniteTaskTopMenu`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckNewUniteSpFlag

Tells whether a special fusion was already looked at, so that it has no "new" sign.

```lua
smtvv.unite_ctrl_data.CheckNewUniteSpFlag(DevilID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** boolean

In the game: `CheckNewUniteSpFlag(31)` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckNewUniteTutorialFlag

Tells whether a page of the fusion's own tutorials was read.

```lua
smtvv.unite_ctrl_data.CheckNewUniteTutorialFlag(Type: E_TUTORIAL_WINDOW_MESSAGE_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_TUTORIAL_WINDOW_MESSAGE_TYPE](enums.md#e_tutorial_window_message_type) | the page |

**Gives** boolean

In the game: `CheckNewUniteTutorialFlag("DASH")` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_UniteTaskTutorial`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckUniteBibleEntry

Tells whether a kind of demon is in the Compendium.

```lua
smtvv.unite_ctrl_data.CheckUniteBibleEntry(DevilID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** boolean

In the game: `CheckUniteBibleEntry(31)` gave `true` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BattleTargetDevilInfoActor`, `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckUniteKamuiOpenAnnounce

Tells whether new demons can be fused because of a Miracle and that still has to be announced.

```lua
smtvv.unite_ctrl_data.CheckUniteKamuiOpenAnnounce() -> boolean
```

**Gives** boolean

In the game: `CheckUniteKamuiOpenAnnounce()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_UniteTaskOpenInfo`.

*From the game's own Blueprints that use it. Seen in the running game.*

### ClearNewUniteMenuFlag

Gives all lines of the fusion menu their "new" signs back.

```lua
smtvv.unite_ctrl_data.ClearNewUniteMenuFlag()
```

**Called by** 1 function of the game's Blueprints, in `BP_UniteDebug_ClearNewFlag`.

*Read in its code. From the game's own Blueprints that use it.*

### ClearUniteKamuiOpenAnnounceFlag

Forgets which fusions a Miracle opened were announced.

```lua
smtvv.unite_ctrl_data.ClearUniteKamuiOpenAnnounceFlag()
```

**Called by** 1 function of the game's Blueprints, in `BP_UniteDebug_ClearKamuiAnnounceFlag`.

*Read in its code. From the game's own Blueprints that use it.*

### ClearUniteSpOpenAnnounceFlag

Forgets which special fusions were announced.

```lua
smtvv.unite_ctrl_data.ClearUniteSpOpenAnnounceFlag()
```

**Called by** 1 function of the game's Blueprints, in `BP_UniteDebug_ClearSpAnnounceFlag`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBibleEntryRate

Tells how much of the Compendium is filled, in percent.

```lua
smtvv.unite_ctrl_data.GetBibleEntryRate() -> integer
```

**Gives** integer

In the game: `GetBibleEntryRate()` gave `71` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_JakyoEvent`, `BP_UniteCharaPanelCtrl`, `BP_UniteTaskOpenInfo`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNkmData_ByBibleData

Gives a demon as it is in the Compendium.

```lua
smtvv.unite_ctrl_data.GetNkmData_ByBibleData(DevilID: integer) -> NkmData: NkmData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** `NkmData` ([NkmData](structs.md#nkmdata))

In the game: `GetNkmData_ByBibleData(31)` gave `{m_AutoSkill = {{m_LearnType = "E_LEARN_SKILL_DEFAULT", m_SkillId = 0}, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNkmData_ByDevilData

Gives a demon as the game made it.

```lua
smtvv.unite_ctrl_data.GetNkmData_ByDevilData(DevilID: integer) -> NkmData: NkmData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** `NkmData` ([NkmData](structs.md#nkmdata))

In the game: `GetNkmData_ByDevilData(31)` gave `{m_AutoSkill = {{m_LearnType = "E_LEARN_SKILL_DEFAULT", m_SkillId = 0}, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNkmData_ByPartyData

Gives a demon as it is in the party.

```lua
smtvv.unite_ctrl_data.GetNkmData_ByPartyData(DevilID: integer) -> NkmData: NkmData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** `NkmData` ([NkmData](structs.md#nkmdata))

In the game: `GetNkmData_ByPartyData(31)` gave `{m_AutoSkill = {{m_LearnType = "E_LEARN_SKILL_DEFAULT", m_SkillId = 0}, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSkillRank

Tells a skill's rank, which decides how likely it is inherited and drawn.

```lua
smtvv.unite_ctrl_data.GetSkillRank(SkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |

**Gives** integer

In the game: `GetSkillRank(52)` gave `24` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetUniteBgBlurStrength

Gives the strength of the blur behind the fusion window back as it is.

```lua
smtvv.unite_ctrl_data.GetUniteBgBlurStrength(InBlurStrength: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `InBlurStrength` | number | the strength |

**Gives** number

In the game: `GetUniteBgBlurStrength(0.5)` gave `0.5` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_UniteBG`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetUniteCtrlData

Gives what the fusion window worked out. The game describes none of its fields, so a mod cannot read it.

```lua
smtvv.unite_ctrl_data.GetUniteCtrlData() -> UniteCtrlData
```

**Gives** [UniteCtrlData](structs.md#unitectrldata)

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetUniteDevilLevel

Tells a kind of demon's level: the one in the party, the game's own or the one in the Compendium.

```lua
smtvv.unite_ctrl_data.GetUniteDevilLevel(DevilID: integer, nkmType: E_UNITE_NKM_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `nkmType` | [E_UNITE_NKM_TYPE](enums.md#e_unite_nkm_type) | which of them |

**Gives** integer

In the game: `GetUniteDevilLevel(31, "E_UNITE_NKM_TYPE_PARTY")` gave `48` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetUniteDoubleResult

Tells what two demons become when they are fused.

```lua
smtvv.unite_ctrl_data.GetUniteDoubleResult(DevilId1: integer, DevilId2: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilId1` | integer | the first demon's kind |
| `DevilId2` | integer | the second demon's kind |

**Gives** the kind of demon, or 0 when they cannot be fused

> [!WARNING]
> It needs the fusion table, which is read as the fusion window opens; before that it gives 0.

```lua
infinifusion.log(smtvv.unite_ctrl_data.GetUniteDoubleResult(31, 59))
```

In the game: `GetUniteDoubleResult(1, 1)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetUniteLevel

Tells the highest level a demon may have to be fused or summoned: the player's.

```lua
smtvv.unite_ctrl_data.GetUniteLevel() -> integer
```

**Gives** integer

In the game: `GetUniteLevel()` gave `150` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetUniteSpOpenAnnounceList

Lists the special fusions that became possible and still have to be announced.

```lua
smtvv.unite_ctrl_data.GetUniteSpOpenAnnounceList() -> devilIdList: list of integer, indexList: list of integer
```

**Gives** `devilIdList` (list of integer), `indexList` (list of integer)

In the game: `GetUniteSpOpenAnnounceList()` gave `{}, {}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_UniteTaskOpenInfo`.

*From the game's own Blueprints that use it. Seen in the running game.*

### InitUniteDataCtrl

Reads the tables of the fusion window. The window does it as it opens.

```lua
smtvv.unite_ctrl_data.InitUniteDataCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*From the game's own Blueprints that use it.*

### IsAbleUniteInheritSkill

Tells whether a demon can inherit a skill when it is made by fusion.

```lua
smtvv.unite_ctrl_data.IsAbleUniteInheritSkill(ResultDevilId: integer, SkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ResultDevilId` | integer | the kind of demon that is made |
| `SkillId` | integer | the skill's number |

**Gives** boolean

In the game: `IsAbleUniteInheritSkill(31, 52)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsAbleUniteSozaiDevil

Tells whether a kind of demon can be used for a fusion.

```lua
smtvv.unite_ctrl_data.IsAbleUniteSozaiDevil(DevilID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** boolean

In the game: `IsAbleUniteSozaiDevil(31)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsDispUniteUtsusemiNewIcon

Tells whether "Essence Fusion" has a "new" sign.

```lua
smtvv.unite_ctrl_data.IsDispUniteUtsusemiNewIcon() -> boolean
```

**Gives** boolean

In the game: `IsDispUniteUtsusemiNewIcon()` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_UniteTaskTopMenu`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsDynamicResolution

A help for the makers: always false in the retail game.

```lua
smtvv.unite_ctrl_data.IsDynamicResolution() -> boolean
```

**Gives** boolean

In the game: `IsDynamicResolution()` gave `false` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsOpenBible

Tells whether the Compendium is offered yet, by the story's flag.

```lua
smtvv.unite_ctrl_data.IsOpenBible() -> boolean
```

**Gives** boolean

In the game: `IsOpenBible()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_UniteTaskTopMenu`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsOpenUnite

Tells whether the fusion of two demons is offered yet, by the story's flag.

```lua
smtvv.unite_ctrl_data.IsOpenUnite() -> boolean
```

**Gives** boolean

In the game: `IsOpenUnite()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_UniteTaskTopMenu`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsOpenUniteSp

Tells whether any special fusion is offered yet.

```lua
smtvv.unite_ctrl_data.IsOpenUniteSp() -> boolean
```

**Gives** boolean

> [!WARNING]
> It needs the special fusions' table, which is read as the fusion window opens.

In the game: `IsOpenUniteSp()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_UniteTaskTopMenu`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsOpenUniteTutorialType

Tells whether a page of the fusion's own tutorials is listed yet.

```lua
smtvv.unite_ctrl_data.IsOpenUniteTutorialType(Type: E_TUTORIAL_WINDOW_MESSAGE_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_TUTORIAL_WINDOW_MESSAGE_TYPE](enums.md#e_tutorial_window_message_type) | the page |

**Gives** boolean

In the game: `IsOpenUniteTutorialType("DASH")` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_UniteTaskTutorial`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsOverwriteDefaultSkill

Tells whether the player may replace a demon's innate skill with that of an Essence, by a Miracle.

```lua
smtvv.unite_ctrl_data.IsOverwriteDefaultSkill() -> boolean
```

**Gives** boolean

In the game: `IsOverwriteDefaultSkill()` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsOverwriteDefenceAishou

Tells whether the player may replace a demon's resistances with those of an Essence, by a Miracle.

```lua
smtvv.unite_ctrl_data.IsOverwriteDefenceAishou() -> boolean
```

**Gives** boolean

In the game: `IsOverwriteDefenceAishou()` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### LotUniteAccident

Draws whether a fusion of two demons ends in an accident. [The chances](rules/fusion.md#accidents).

```lua
smtvv.unite_ctrl_data.LotUniteAccident(InSourceDevil1: integer, InSourceDevil2: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSourceDevil1` | integer | the first demon's kind |
| `InSourceDevil2` | integer | the second demon's kind |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### LotUniteAccidentDevilFromID

Draws which demon an accident makes instead. [How](rules/fusion.md#which-demon-comes-out).

```lua
smtvv.unite_ctrl_data.LotUniteAccidentDevilFromID(ResultDevil: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ResultDevil` | integer | the kind of demon the fusion would have made |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### ReadUniteCombineTable

Reads the fusion table, so that `GetUniteDoubleResult` works. The fusion window does it as it opens.

```lua
smtvv.unite_ctrl_data.ReadUniteCombineTable(pUniteAsset: UniteTableAsset) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pUniteAsset` | UniteTableAsset | `/Game/Blueprints/Gamedata/BinTable/Unite/UniteCombineTable` |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetNewUniteSpFlag

Notes that a special fusion was looked at, so that it has no "new" sign.

```lua
smtvv.unite_ctrl_data.SetNewUniteSpFlag(DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetNewUniteTutorialFlag

Notes that a page of the fusion's own tutorials was read.

```lua
smtvv.unite_ctrl_data.SetNewUniteTutorialFlag(Type: E_TUTORIAL_WINDOW_MESSAGE_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_TUTORIAL_WINDOW_MESSAGE_TYPE](enums.md#e_tutorial_window_message_type) | the page |

**Called by** 1 function of the game's Blueprints, in `BP_UniteTaskTutorial`.

*Read in its code. From the game's own Blueprints that use it.*

### SummonBibleData

Puts a demon into the party as it is in the Compendium.

```lua
smtvv.unite_ctrl_data.SummonBibleData(DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

> [!WARNING]
> It takes no Macca; `AddPartyMakka` does.

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SummonDevilData

Puts a demon into the party as the game made it.

```lua
smtvv.unite_ctrl_data.SummonDevilData(DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

> [!WARNING]
> It takes no Macca; `AddPartyMakka` does.

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### UninitUniteDataCtrl

The fusion window calls it as it closes, but it does nothing in the retail game.

```lua
smtvv.unite_ctrl_data.UninitUniteDataCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### UniteDebug_Accident

A help for the makers: always false in the retail game.

```lua
smtvv.unite_ctrl_data.UniteDebug_Accident() -> boolean
```

**Gives** boolean

In the game: `UniteDebug_Accident()` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UniteDebug_CheckBibleAllOpen

A help for the makers: always false in the retail game.

```lua
smtvv.unite_ctrl_data.UniteDebug_CheckBibleAllOpen() -> boolean
```

**Gives** boolean

In the game: `UniteDebug_CheckBibleAllOpen()` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UniteDebug_CheckLevelUnlimited

A help for the makers: always false in the retail game.

```lua
smtvv.unite_ctrl_data.UniteDebug_CheckLevelUnlimited() -> boolean
```

**Gives** boolean

In the game: `UniteDebug_CheckLevelUnlimited()` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UniteDebug_InitBibleData

A help for the makers; it does nothing in the retail game.

```lua
smtvv.unite_ctrl_data.UniteDebug_InitBibleData()
```

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### UniteDebug_InitDebugFlag

A help for the makers; it does nothing in the retail game.

```lua
smtvv.unite_ctrl_data.UniteDebug_InitDebugFlag()
```

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### UniteDebug_NearlyCompletedBible

A help for the makers; it does nothing in the retail game.

```lua
smtvv.unite_ctrl_data.UniteDebug_NearlyCompletedBible()
```

**Called by** 1 function of the game's Blueprints, in `BP_UniteDebug_NearlyCompletedBible`.

*Read in its code. From the game's own Blueprints that use it.*

### UniteDebug_NoCost

A help for the makers: always false in the retail game.

```lua
smtvv.unite_ctrl_data.UniteDebug_NoCost() -> boolean
```

**Gives** boolean

In the game: `UniteDebug_NoCost()` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UniteDebug_NonAccident

A help for the makers: always false in the retail game.

```lua
smtvv.unite_ctrl_data.UniteDebug_NonAccident() -> boolean
```

**Gives** boolean

In the game: `UniteDebug_NonAccident()` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UniteDebug_SetBonusDevilData

A help for the makers; it does nothing in the retail game.

```lua
smtvv.unite_ctrl_data.UniteDebug_SetBonusDevilData()
```

**Called by** 1 function of the game's Blueprints, in `BP_UniteDebug_BonusDevilData`.

*Read in its code. From the game's own Blueprints that use it.*

### UniteDebug_UpdateDebugFlag

A help for the makers; it does nothing in the retail game.

```lua
smtvv.unite_ctrl_data.UniteDebug_UpdateDebugFlag(flagno: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `flagno` | integer | not used |

**Called by** 7 functions of the game's Blueprints, among them `BP_UniteDebug_DynamicResolution`, `BP_UniteDebug_UpdateBibleFlag`, `BP_UniteDebug_UpdateCostFlag`, `BP_UniteDebug_UpdateLogFlag`.

*Read in its code. From the game's own Blueprints that use it.*

### UniteDebug_UpdateDebugHpMpLogFlag

A help for the makers; it does nothing in the retail game.

```lua
smtvv.unite_ctrl_data.UniteDebug_UpdateDebugHpMpLogFlag()
```

**Called by** 1 function of the game's Blueprints, in `BP_UniteDebug_UpdateHpMpLogFlag`.

*Read in its code. From the game's own Blueprints that use it.*

### UniteDebug_UseDebugSearch

A help for the makers: always false in the retail game.

```lua
smtvv.unite_ctrl_data.UniteDebug_UseDebugSearch() -> boolean
```

**Gives** boolean

In the game: `UniteDebug_UseDebugSearch()` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### UpdateUniteKamuiOpenAnnounce

Notes that the fusions a Miracle opened were announced.

```lua
smtvv.unite_ctrl_data.UpdateUniteKamuiOpenAnnounce()
```

**Called by** 1 function of the game's Blueprints, in `BP_UniteTaskOpenInfo`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateUniteSpOpenAnnounce

Notes that the new special fusions were announced.

```lua
smtvv.unite_ctrl_data.UpdateUniteSpOpenAnnounce()
```

**Called by** 1 function of the game's Blueprints, in `BP_UniteTaskOpenInfo`.

*From the game's own Blueprints that use it.*

### WriteNkmData_ByBibleData

Makes a demon of the party the way it is in the Compendium.

```lua
smtvv.unite_ctrl_data.WriteNkmData_ByBibleData(NkmIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Called by** no Blueprint of the game.

*Read in its code.*
