# What is known about enemies

`smtvv.analyze`, the game's `BPL_Analyze`.

What the player found out about each kind of demon: its resistances, skills and potentials, and whether it was analysed as a whole. The enemy information in the menu shows it. The functions ending in `Arg` do the same with a table a mod holds, from `Analyze_GetAnalyzeData`, and not with the save.

| Function | What it does |
| --- | --- |
| [`Analyze_AllClearByReincarnation`](#analyze_allclearbyreincarnation) | A help for the makers; it does nothing in the retail game. |
| [`Analyze_AllClearByRenewal`](#analyze_allclearbyrenewal) | A help for the makers; it does nothing in the retail game. |
| [`Analyze_CheckIsOpenAnalyze`](#analyze_checkisopenanalyze) | Tells whether everything about a kind of demon is known. |
| [`Analyze_CheckIsOpenAnalyzeArg`](#analyze_checkisopenanalyzearg) | Tells whether everything about a demon is known, in a table a mod holds. |
| [`Analyze_CheckIsOpenDefenceAisyou`](#analyze_checkisopendefenceaisyou) | Tells whether a demon's resistance to an element is known. |
| [`Analyze_CheckIsOpenDefenceAisyouArg`](#analyze_checkisopendefenceaisyouarg) | Tells whether a demon's resistance to an element is known, in a table a mod holds. |
| [`Analyze_CheckIsOpenSkill`](#analyze_checkisopenskill) | Tells whether one of a demon's skills is known. |
| [`Analyze_CheckIsOpenSkillArg`](#analyze_checkisopenskillarg) | Tells whether one of a demon's skills is known, in a table a mod holds. |
| [`Analyze_CheckIsOpenSkillTekisei`](#analyze_checkisopenskilltekisei) | Tells whether one of a demon's potentials is known. |
| [`Analyze_CheckIsOpenSkillTekiseiArg`](#analyze_checkisopenskilltekiseiarg) | Tells whether one of a demon's potentials is known, in a table a mod holds. |
| [`Analyze_CheckIsOpenUniqueSkill`](#analyze_checkisopenuniqueskill) | Tells whether a demon's innate skill is known. |
| [`Analyze_CheckIsOpenUniqueSkillArg`](#analyze_checkisopenuniqueskillarg) | Tells whether a demon's innate skill is known, in a table a mod holds. |
| [`Analyze_Clear`](#analyze_clear) | Forgets everything about a kind of demon. |
| [`Analyze_GetAnalyzeData`](#analyze_getanalyzedata) | Gives what is known about a kind of demon, as one table. |
| [`Analyze_IsNewIconFlagOn`](#analyze_isnewiconflagon) | Tells whether the "new" sign of a demon's information was seen. |
| [`Analyze_OpenAutoSkill`](#analyze_openautoskill) | Makes one of a demon's automatic skills known. |
| [`Analyze_OpenAutoSkillArg`](#analyze_openautoskillarg) | Makes one of a demon's automatic skills known, in a table a mod holds. |
| [`Analyze_OpenDefenceAishou`](#analyze_opendefenceaishou) | Makes a demon's resistance to a skill's element known. The battle does it with every hit. |
| [`Analyze_OpenDefenceAishouArg`](#analyze_opendefenceaishouarg) | Makes a demon's resistance to a skill's element known, in a table a mod holds. |
| [`Analyze_OpenDefenceAishouAttr`](#analyze_opendefenceaishouattr) | Makes a demon's resistance to an element known. |
| [`Analyze_OpenDefenceAishouAttrArg`](#analyze_opendefenceaishouattrarg) | Makes a demon's resistance to an element known, in a table a mod holds. |
| [`Analyze_OpenSkill`](#analyze_openskill) | Makes one of a demon's skills known. |
| [`Analyze_OpenSkillArg`](#analyze_openskillarg) | Makes one of a demon's skills known, in a table a mod holds. |
| [`Analyze_OpenSkillTekisei`](#analyze_openskilltekisei) | Makes one of a demon's potentials known. |
| [`Analyze_OpenSkillTekiseiArg`](#analyze_openskilltekiseiarg) | Makes one of a demon's potentials known, in a table a mod holds. |
| [`Analyze_OpenUniqueSkill`](#analyze_openuniqueskill) | Makes a demon's innate skill known. |
| [`Analyze_OpenUniqueSkillArg`](#analyze_openuniqueskillarg) | Makes a demon's innate skill known, in a table a mod holds. |
| [`Analyze_ResetNewIconFlag`](#analyze_resetnewiconflag) | Gives a demon's information its "new" sign back. |
| [`Analyze_SetNewIconFlag`](#analyze_setnewiconflag) | Notes that the "new" sign of a demon's information was seen. |
| [`Analyze_SetOpenFlag`](#analyze_setopenflag) | Makes everything about a kind of demon known. |
| [`Analyze_SetOpenFlagArg`](#analyze_setopenflagarg) | Makes everything about a demon known, in a table a mod holds. |
| [`Analyze_TakeOverDefenceAishou`](#analyze_takeoverdefenceaishou) | Makes known about one kind of demon what is known about another: for bosses that are the same demon. |
| [`Analyze_TakeOverDefenceAishouArg`](#analyze_takeoverdefenceaishouarg) | Makes known about one demon what is known about another, in tables a mod holds. |

### Analyze_AllClearByReincarnation

A help for the makers; it does nothing in the retail game.

```lua
smtvv.analyze.Analyze_AllClearByReincarnation()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### Analyze_AllClearByRenewal

A help for the makers; it does nothing in the retail game.

```lua
smtvv.analyze.Analyze_AllClearByRenewal()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### Analyze_CheckIsOpenAnalyze

Tells whether everything about a kind of demon is known.

```lua
smtvv.analyze.Analyze_CheckIsOpenAnalyze(DevilID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** boolean

In the game: `Analyze_CheckIsOpenAnalyze(31)` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleTargetDevilInfoActor`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### Analyze_CheckIsOpenAnalyzeArg

Tells whether everything about a demon is known, in a table a mod holds.

```lua
smtvv.analyze.Analyze_CheckIsOpenAnalyzeArg(DevilID: integer) -> boolean, Data: AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** boolean, `Data` ([AnalyzeData](structs.md#analyzedata))

In the game: `Analyze_CheckIsOpenAnalyzeArg(31)` gave `false, {m_IsNewIconAnalyze = false, m_IsOpenAnalyze = false, m_IsOpenDefenceAishou = {false, false, false, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### Analyze_CheckIsOpenDefenceAisyou

Tells whether a demon's resistance to an element is known.

```lua
smtvv.analyze.Analyze_CheckIsOpenDefenceAisyou(DevilID: integer, Type: E_ATTRIBUTE_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `Type` | [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type) | the element |

**Gives** boolean

In the game: `Analyze_CheckIsOpenDefenceAisyou(31, "E_ATTRIBUTE_TYPE_PHISICS")` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleTargetDevilInfoActor`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### Analyze_CheckIsOpenDefenceAisyouArg

Tells whether a demon's resistance to an element is known, in a table a mod holds.

```lua
smtvv.analyze.Analyze_CheckIsOpenDefenceAisyouArg(DevilID: integer, Type: E_ATTRIBUTE_TYPE) -> boolean, Data: AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `Type` | [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type) | the element |

**Gives** boolean, `Data` ([AnalyzeData](structs.md#analyzedata))

In the game: `Analyze_CheckIsOpenDefenceAisyouArg(31, "E_ATTRIBUTE_TYPE_PHISICS")` gave `false, {m_IsNewIconAnalyze = false, m_IsOpenAnalyze = false, m_IsOpenDefenceAishou = {false, false, false, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### Analyze_CheckIsOpenSkill

Tells whether one of a demon's skills is known.

```lua
smtvv.analyze.Analyze_CheckIsOpenSkill(DevilID: integer, SkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `SkillId` | integer | the skill's number |

**Gives** boolean

In the game: `Analyze_CheckIsOpenSkill(31, 52)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### Analyze_CheckIsOpenSkillArg

Tells whether one of a demon's skills is known, in a table a mod holds.

```lua
smtvv.analyze.Analyze_CheckIsOpenSkillArg(DevilID: integer, SkillId: integer) -> boolean, Data: AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `SkillId` | integer | the skill's number |

**Gives** boolean, `Data` ([AnalyzeData](structs.md#analyzedata))

In the game: `Analyze_CheckIsOpenSkillArg(31, 52)` gave `false, {m_IsNewIconAnalyze = false, m_IsOpenAnalyze = false, m_IsOpenDefenceAishou = {false, false, false, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### Analyze_CheckIsOpenSkillTekisei

Tells whether one of a demon's potentials is known.

```lua
smtvv.analyze.Analyze_CheckIsOpenSkillTekisei(DevilID: integer, category: E_SKILL_TEKISEI_CATEGORY) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `category` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |  |

**Gives** boolean

In the game: `Analyze_CheckIsOpenSkillTekisei(31, "E_SKILL_TEKISEI_CATEGORY_PHISICS")` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BattleSkillActionBase`, `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### Analyze_CheckIsOpenSkillTekiseiArg

Tells whether one of a demon's potentials is known, in a table a mod holds.

```lua
smtvv.analyze.Analyze_CheckIsOpenSkillTekiseiArg(DevilID: integer, category: E_SKILL_TEKISEI_CATEGORY) -> boolean, Data: AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `category` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |  |

**Gives** boolean, `Data` ([AnalyzeData](structs.md#analyzedata))

In the game: `Analyze_CheckIsOpenSkillTekiseiArg(31, "E_SKILL_TEKISEI_CATEGORY_PHISICS")` gave `false, {m_IsNewIconAnalyze = false, m_IsOpenAnalyze = false, m_IsOpenDefenceAishou = {false, false, false, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### Analyze_CheckIsOpenUniqueSkill

Tells whether a demon's innate skill is known.

```lua
smtvv.analyze.Analyze_CheckIsOpenUniqueSkill(DevilID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** boolean

In the game: `Analyze_CheckIsOpenUniqueSkill(31)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### Analyze_CheckIsOpenUniqueSkillArg

Tells whether a demon's innate skill is known, in a table a mod holds.

```lua
smtvv.analyze.Analyze_CheckIsOpenUniqueSkillArg(DevilID: integer) -> boolean, Data: AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** boolean, `Data` ([AnalyzeData](structs.md#analyzedata))

In the game: `Analyze_CheckIsOpenUniqueSkillArg(31)` gave `false, {m_IsNewIconAnalyze = false, m_IsOpenAnalyze = false, m_IsOpenDefenceAishou = {false, false, false, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### Analyze_Clear

Forgets everything about a kind of demon.

```lua
smtvv.analyze.Analyze_Clear(DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Called by** 1 function of the game's Blueprints, in `BP_CampDebug_AnalyzeAllClear`.

*Read in its code. From the game's own Blueprints that use it.*

### Analyze_GetAnalyzeData

Gives what is known about a kind of demon, as one table.

```lua
smtvv.analyze.Analyze_GetAnalyzeData(DevilID: integer) -> AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** [AnalyzeData](structs.md#analyzedata)

In the game: `Analyze_GetAnalyzeData(31)` gave `{m_IsNewIconAnalyze = false, m_IsOpenAnalyze = false, m_IsOpenDefenceAishou = {false, false, false, false, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### Analyze_IsNewIconFlagOn

Tells whether the "new" sign of a demon's information was seen.

```lua
smtvv.analyze.Analyze_IsNewIconFlagOn(DevilID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### Analyze_OpenAutoSkill

Makes one of a demon's automatic skills known.

```lua
smtvv.analyze.Analyze_OpenAutoSkill(DevilID: integer, useAutoSkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `useAutoSkillId` | integer | the skill |

**Called by** no Blueprint of the game.

*Read in its code.*

### Analyze_OpenAutoSkillArg

Makes one of a demon's automatic skills known, in a table a mod holds.

```lua
smtvv.analyze.Analyze_OpenAutoSkillArg(DevilID: integer, useAutoSkillId: integer, swapSkillID: integer) -> Data: AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `useAutoSkillId` | integer | the skill |
| `swapSkillID` | integer | the skill that takes its place in this battle, or 0 |

**Gives** `Data` ([AnalyzeData](structs.md#analyzedata))

**Called by** no Blueprint of the game.

*Read in its code.*

### Analyze_OpenDefenceAishou

Makes a demon's resistance to a skill's element known. The battle does it with every hit.

```lua
smtvv.analyze.Analyze_OpenDefenceAishou(DevilID: integer, hitSkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `hitSkillId` | integer | the skill that hit it |

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### Analyze_OpenDefenceAishouArg

Makes a demon's resistance to a skill's element known, in a table a mod holds.

```lua
smtvv.analyze.Analyze_OpenDefenceAishouArg(DevilID: integer, hitSkillId: integer) -> Data: AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `hitSkillId` | integer | the skill that hit it |

**Gives** `Data` ([AnalyzeData](structs.md#analyzedata))

**Called by** no Blueprint of the game.

*Read in its code.*

### Analyze_OpenDefenceAishouAttr

Makes a demon's resistance to an element known.

```lua
smtvv.analyze.Analyze_OpenDefenceAishouAttr(DevilID: integer, attr: E_ATTRIBUTE_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `attr` | [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type) |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### Analyze_OpenDefenceAishouAttrArg

Makes a demon's resistance to an element known, in a table a mod holds.

```lua
smtvv.analyze.Analyze_OpenDefenceAishouAttrArg(DevilID: integer, attr: E_ATTRIBUTE_TYPE) -> Data: AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `attr` | [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type) |  |

**Gives** `Data` ([AnalyzeData](structs.md#analyzedata))

**Called by** no Blueprint of the game.

*Read in its code.*

### Analyze_OpenSkill

Makes one of a demon's skills known.

```lua
smtvv.analyze.Analyze_OpenSkill(DevilID: integer, useSkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `useSkillId` | integer | the skill |

**Called by** no Blueprint of the game.

*Read in its code.*

### Analyze_OpenSkillArg

Makes one of a demon's skills known, in a table a mod holds.

```lua
smtvv.analyze.Analyze_OpenSkillArg(DevilID: integer, useSkillId: integer, swapSkillID: integer) -> Data: AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `useSkillId` | integer | the skill |
| `swapSkillID` | integer | the skill that takes its place in this battle, or 0 |

**Gives** `Data` ([AnalyzeData](structs.md#analyzedata))

**Called by** no Blueprint of the game.

*Read in its code.*

### Analyze_OpenSkillTekisei

Makes one of a demon's potentials known.

```lua
smtvv.analyze.Analyze_OpenSkillTekisei(DevilID: integer, category: E_SKILL_TEKISEI_CATEGORY)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `category` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### Analyze_OpenSkillTekiseiArg

Makes one of a demon's potentials known, in a table a mod holds.

```lua
smtvv.analyze.Analyze_OpenSkillTekiseiArg(DevilID: integer, category: E_SKILL_TEKISEI_CATEGORY) -> Data: AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `category` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |  |

**Gives** `Data` ([AnalyzeData](structs.md#analyzedata))

**Called by** no Blueprint of the game.

*Read in its code.*

### Analyze_OpenUniqueSkill

Makes a demon's innate skill known.

```lua
smtvv.analyze.Analyze_OpenUniqueSkill(DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Called by** no Blueprint of the game.

*Read in its code.*

### Analyze_OpenUniqueSkillArg

Makes a demon's innate skill known, in a table a mod holds.

```lua
smtvv.analyze.Analyze_OpenUniqueSkillArg(DevilID: integer) -> Data: AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** `Data` ([AnalyzeData](structs.md#analyzedata))

**Called by** no Blueprint of the game.

*Read in its code.*

### Analyze_ResetNewIconFlag

Gives a demon's information its "new" sign back.

```lua
smtvv.analyze.Analyze_ResetNewIconFlag(DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Called by** 1 function of the game's Blueprints, in `BP_CampDebug_AnalyzeAllClear`.

*Read in its code. From the game's own Blueprints that use it.*

### Analyze_SetNewIconFlag

Notes that the "new" sign of a demon's information was seen.

```lua
smtvv.analyze.Analyze_SetNewIconFlag(DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Called by** 1 function of the game's Blueprints, in `BP_StatusUICtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### Analyze_SetOpenFlag

Makes everything about a kind of demon known.

```lua
smtvv.analyze.Analyze_SetOpenFlag(DevilID: integer, IsOpen: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `IsOpen` | boolean | true for known |

```lua
smtvv.analyze.Analyze_SetOpenFlag(59, true)
```

**Called by** 1 function of the game's Blueprints, in `BP_CampDebug_AnalyzeAllOn`.

*Read in its code. From the game's own Blueprints that use it.*

### Analyze_SetOpenFlagArg

Makes everything about a demon known, in a table a mod holds.

```lua
smtvv.analyze.Analyze_SetOpenFlagArg(DevilID: integer, IsOpen: boolean) -> Data: AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `IsOpen` | boolean | true for known |

**Gives** `Data` ([AnalyzeData](structs.md#analyzedata))

**Called by** no Blueprint of the game.

*Read in its code.*

### Analyze_TakeOverDefenceAishou

Makes known about one kind of demon what is known about another: for bosses that are the same demon.

```lua
smtvv.analyze.Analyze_TakeOverDefenceAishou(rootDevilId: integer, targetDevilId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `rootDevilId` | integer | the kind that is known |
| `targetDevilId` | integer | the kind that gets to know it |

**Called by** no Blueprint of the game.

*Read in its code.*

### Analyze_TakeOverDefenceAishouArg

Makes known about one demon what is known about another, in tables a mod holds.

```lua
smtvv.analyze.Analyze_TakeOverDefenceAishouArg(rootDevilId: integer, targetDevilId: integer) -> rootData: AnalyzeData, targetData: AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `rootDevilId` | integer | the kind that is known |
| `targetDevilId` | integer | the kind that gets to know it |

**Gives** `rootData` ([AnalyzeData](structs.md#analyzedata)), `targetData` ([AnalyzeData](structs.md#analyzedata))

**Called by** no Blueprint of the game.

*Read in its code.*
