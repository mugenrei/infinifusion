# Demons

`smtvv.devil_data`, the game's `BPL_DevilData`.

Everything about each kind of demon, as an ally and as an enemy. [The list](../ids/demons.md) has their numbers.

| Function | What it does |
| --- | --- |
| [`CheckUniqueSkillEffect`](#checkuniqueskilleffect) | Tells whether a kind's innate skill has an effect. |
| [`DevilBaseDataGetValue_IsDummy`](#devilbasedatagetvalue_isdummy) | Tells whether a row of the demons' table is unused. |
| [`EnemyBaseDataGetValue_IsDummy`](#enemybasedatagetvalue_isdummy) | Tells whether a row of the enemies' table is unused. |
| [`GetAreaPriorityByDevilId`](#getareaprioritybydevilid) | Gives the number the Compendium sorts demons by where they live with. It depends on the story's path. |
| [`GetCreateModeDevilAbilData`](#getcreatemodedevilabildata) | Gives a demon's stats in the mode where demons are made freely ("create mode"). |
| [`GetCreateModeDevilDataArray`](#getcreatemodedevildataarray) | Gives the table of the mode where demons are made freely. |
| [`GetCreateModeDevilRate`](#getcreatemodedevilrate) | Gives the rates of the mode where demons are made freely. |
| [`GetDevilBaseData`](#getdevilbasedata) | Gives everything about a kind of demon as an ally: level, stats, skills, resistances, potentials, what it learns. |
| [`GetDevilBaseTableNum`](#getdevilbasetablenum) | Tells how many rows the table of demons has: 1,201. |
| [`GetDevilName`](#getdevilname) | Gives a demon's name in the player's language. |
| [`GetDevilRaceName`](#getdevilracename) | Gives the race of a kind of demon in the player's language. |
| [`GetDevilRaceNameByRaceID`](#getdevilracenamebyraceid) | Gives a race's name in the player's language. |
| [`GetEmemyBaseTableNum`](#getememybasetablenum) | Tells how many rows the table of enemies has: 1,201. |
| [`GetEnemyBaseData`](#getenemybasedata) | Gives everything about a kind of demon as an enemy: level, HP, stats, skills, drops, experience, its AI, how many turns it has. |
| [`GetEnemyDefaultMagatsuhiSkillId`](#getenemydefaultmagatsuhiskillid) | Tells which Magatsuhi skill enemies without their own one use: 146 in a Godborn game or in Challenge Mode, 60 otherwise. |
| [`GetEnemyMagatsuhiSkillId`](#getenemymagatsuhiskillid) | Tells which Magatsuhi skill an enemy uses. |
| [`GetMapAreaPriority`](#getmapareapriority) | Gives an area's part of that number. |
| [`GetMapPosPriority`](#getmappospriority) | Gives a place's part of that number. |
| [`GetRaceIdByDevilId`](#getraceidbydevilid) | Tells the race of a kind of demon, as a number. |
| [`GetRacePriorityByDevilId`](#getraceprioritybydevilid) | Gives the number lists sort demons by their race with. |
| [`IsGuestByDevilID`](#isguestbydevilid) | Tells whether a kind is a guest of the story. |

### CheckUniqueSkillEffect

Tells whether a kind's innate skill has an effect.

```lua
smtvv.devil_data.CheckUniqueSkillEffect(ID: integer, SkillExtraEffect: E_AUTO_SKILL_EXTRA_EFFECT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the kind of demon, by its number |
| `SkillExtraEffect` | [E_AUTO_SKILL_EXTRA_EFFECT](enums.md#e_auto_skill_extra_effect) |  |

**Gives** boolean

In the game: `CheckUniqueSkillEffect(31, "E_NKM_EXP_UP")` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### DevilBaseDataGetValue_IsDummy

Tells whether a row of the demons' table is unused.

```lua
smtvv.devil_data.DevilBaseDataGetValue_IsDummy(pData: DevilBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [DevilBaseData](structs.md#devilbasedata) | from `GetDevilBaseData` |

**Gives** boolean

**Called by** no Blueprint of the game.

*Seen in the running game.*

### EnemyBaseDataGetValue_IsDummy

Tells whether a row of the enemies' table is unused.

```lua
smtvv.devil_data.EnemyBaseDataGetValue_IsDummy(pData: EnemyData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [EnemyData](structs.md#enemydata) | from `GetEnemyBaseData` |

**Gives** boolean

**Called by** no Blueprint of the game.

*Seen in the running game.*

### GetAreaPriorityByDevilId

Gives the number the Compendium sorts demons by where they live with. It depends on the story's path.

```lua
smtvv.devil_data.GetAreaPriorityByDevilId(InDevilId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the kind of demon, by its number |

**Gives** integer

In the game: `GetAreaPriorityByDevilId(31)` gave `10200` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetCreateModeDevilAbilData

Gives a demon's stats in the mode where demons are made freely ("create mode").

```lua
smtvv.devil_data.GetCreateModeDevilAbilData(DevilID: integer) -> AbilData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** [AbilData](structs.md#abildata)

In the game: `GetCreateModeDevilAbilData(31)` gave `{m_Agi = 235, m_HPMax = 2138, m_Luc = 245, m_MPMax = 154, m_Mgi = 245, m_Str = 245, m_Vit = 264}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetCreateModeDevilDataArray

Gives the table of the mode where demons are made freely.

```lua
smtvv.devil_data.GetCreateModeDevilDataArray() -> list of CreateModeDevilData
```

**Gives** list of [CreateModeDevilData](structs.md#createmodedevildata)

> [!WARNING]
> A mod cannot read what comes back: Unreal does not know the names of its fields.

**Called by** no Blueprint of the game.

*Read in its code.*

### GetCreateModeDevilRate

Gives the rates of the mode where demons are made freely.

```lua
smtvv.devil_data.GetCreateModeDevilRate() -> CreateModeDevilRate
```

**Gives** [CreateModeDevilRate](structs.md#createmodedevilrate)

> [!WARNING]
> A mod cannot read what comes back: Unreal does not know the names of its fields.

**Called by** no Blueprint of the game.

*Read in its code.*

### GetDevilBaseData

Gives everything about a kind of demon as an ally: level, stats, skills, resistances, potentials, what it learns.

```lua
smtvv.devil_data.GetDevilBaseData(ID: integer) -> DevilBaseData
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the kind of demon, by its number |

**Gives** [DevilBaseData](structs.md#devilbasedata)

> [!WARNING]
> It is a copy. To change a demon, change its record: table `base` of `nkm_base` in [`smtvv.tbcr`](../assets/demons/NKMBaseTable.md).

```lua
infinifusion.log(smtvv.devil_data.GetDevilBaseData(38).m_Lv)
```

In the game: `GetDevilBaseData(31)` gave `{m_AccidentLimit = 1, m_AddBst = 0, m_AddGetAutoSkill = {{m_Level = 0, m_Skill = 0}, {m_Level = 0, …` on the map and in a battle

**Called by** 20 functions of the game's Blueprints, among them `BP_TalkCtrl`, `BtlAI_DemiFiendNkmBase`, `BPL_Camp`, `BPL_MapDebug`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetDevilBaseTableNum

Tells how many rows the table of demons has: 1,201.

```lua
smtvv.devil_data.GetDevilBaseTableNum() -> integer
```

**Gives** integer

In the game: `GetDevilBaseTableNum()` gave `1201` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BPL_MapDebug`, `WB_DebugBattleEditParty`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetDevilName

Gives a demon's name in the player's language.

```lua
smtvv.devil_data.GetDevilName(ID: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the kind of demon, by its number |

**Gives** text

```lua
infinifusion.log(smtvv.devil_data.GetDevilName(38))
```

In the game: `GetDevilName(31)` gave `"Artemis"` on the map and in a battle

**Called by** 105 functions of the game's Blueprints, among them `BtlAI_e047`, `BtlAI_e054`, `BtlAI_e111`, `BtlAI_e172`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetDevilRaceName

Gives the race of a kind of demon in the player's language.

```lua
smtvv.devil_data.GetDevilRaceName(ID: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the kind of demon, by its number |

**Gives** text

In the game: `GetDevilRaceName(31)` gave `"Megami"` on the map and in a battle

**Called by** 15 functions of the game's Blueprints, among them `BP_StatusUICtrl`, `WB_CharaStatus`, `WB_ResultTop`, `WB_BtlTargetDevil_Info`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetDevilRaceNameByRaceID

Gives a race's name in the player's language.

```lua
smtvv.devil_data.GetDevilRaceNameByRaceID(raceID: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `raceID` | integer | the race's number |

**Gives** text

In the game: `GetDevilRaceNameByRaceID(1)` gave `"NOT USED:GROUP_ID_SHINREI"` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, among them `BP_BattleCharaPanelCtrl`, `BP_CampCharaPanelCtrl`, `BP_HealCharaPanelCtrl`, `BP_MapCharaPanelCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetEmemyBaseTableNum

Tells how many rows the table of enemies has: 1,201.

```lua
smtvv.devil_data.GetEmemyBaseTableNum() -> integer
```

**Gives** integer

In the game: `GetEmemyBaseTableNum()` gave `1201` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BPL_BattleDebug`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetEnemyBaseData

Gives everything about a kind of demon as an enemy: level, HP, stats, skills, drops, experience, its AI, how many turns it has.

```lua
smtvv.devil_data.GetEnemyBaseData(ID: integer) -> EnemyData
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the kind of demon, by its number |

**Gives** [EnemyData](structs.md#enemydata)

> [!WARNING]
> It is a copy. To change an enemy, change its record: table `enemy` of `nkm_base` in [`smtvv.tbcr`](../assets/demons/NKMBaseTable.md).

In the game: `GetEnemyBaseData(31)` gave `{m_AIID = 55, m_AcquaintanceID = 0, m_ActNum = 1, m_AddBst = 0, m_AddHitRate = 5, m_AddMagatushiSkill = 0, …` on the map and in a battle

**Called by** 13 functions of the game's Blueprints, among them `BattleCharAction`, `BtlAI_e161`, `BtlAI_e169`, `BPL_MapEncount`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetEnemyDefaultMagatsuhiSkillId

Tells which Magatsuhi skill enemies without their own one use: 146 in a Godborn game or in Challenge Mode, 60 otherwise.

```lua
smtvv.devil_data.GetEnemyDefaultMagatsuhiSkillId(DevilID: integer, isChallengeBtl: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `isChallengeBtl` | boolean | true for a battle in the virtual trainer's Challenge Mode |

**Gives** integer

In the game: `GetEnemyDefaultMagatsuhiSkillId(31, false)` gave `146` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetEnemyMagatsuhiSkillId

Tells which Magatsuhi skill an enemy uses.

```lua
smtvv.devil_data.GetEnemyMagatsuhiSkillId(DevilID: integer, Index: integer, isChallengeBtl: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `Index` | integer | 0 for its own one; nothing comes back for any other |
| `isChallengeBtl` | boolean | true for a battle in the virtual trainer's Challenge Mode |

**Gives** the skill's number; 146 (Omagatoki: Pierce) in a Godborn game or in Challenge Mode, 60 (Omagatoki: Critical) otherwise, when it has none of its own

In the game: `GetEnemyMagatsuhiSkillId(31, 1, false)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMapAreaPriority

Gives an area's part of that number.

```lua
smtvv.devil_data.GetMapAreaPriority(InAreaId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InAreaId` | integer | the area's name in the text table |

**Gives** integer

In the game: `GetMapAreaPriority(1)` gave `200` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMapPosPriority

Gives a place's part of that number.

```lua
smtvv.devil_data.GetMapPosPriority(InPosId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InPosId` | integer | the place's name in the text table |

**Gives** integer

In the game: `GetMapPosPriority(1)` gave `9000` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetRaceIdByDevilId

Tells the race of a kind of demon, as a number.

```lua
smtvv.devil_data.GetRaceIdByDevilId(InDevilId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the kind of demon, by its number |

**Gives** integer

In the game: `GetRaceIdByDevilId(31)` gave `3` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `EnemyPlaceInField`, `EncountActor_New`, `BP_EventNaviDevil`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetRacePriorityByDevilId

Gives the number lists sort demons by their race with.

```lua
smtvv.devil_data.GetRacePriorityByDevilId(InDevilId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the kind of demon, by its number |

**Gives** integer

In the game: `GetRacePriorityByDevilId(31)` gave `3` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsGuestByDevilID

Tells whether a kind is a guest of the story.

```lua
smtvv.devil_data.IsGuestByDevilID(DevilID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** boolean

In the game: `IsGuestByDevilID(31)` gave `false` on the map and in a battle

**Called by** 8 functions of the game's Blueprints, among them `BP_CharaChanger_Base`, `BP_DebugParty_AddNkmNameChangeObj`, `BP_DebugMotionTestResultSpawner`, `BP_ResultDebug_FromDevilIdNameChangeObj`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*
