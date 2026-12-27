# Skills

`smtvv.skill_data`, the game's `BPL_SkillData`.

Everything about the game's skills. Numbers 401 to 800 are automatic skills, which work by themselves; all others up to 950 are used. [Those of mods](../assets/skills/SkillData.md#a-skill-of-your-own) are 2001 to 3071, and automatic from 3072 on. [The list](../ids/skills.md) has their names.

| Function | What it does |
| --- | --- |
| [`GetMagatsuhiSkillIdByGroupId`](#getmagatsuhiskillidbygroupid) | Tells the Magatsuhi skill of a race at a place. |
| [`GetMagatsuhiSkillIdByPlayer`](#getmagatsuhiskillidbyplayer) | Tells the Magatsuhi skill of the Nahobino at a place. |
| [`GetMultiDevilMagatsuhiSkillData`](#getmultidevilmagatsuhiskilldata) | Gives what a Magatsuhi skill for several demons asks for: the kinds, their traits, a Talisman. |
| [`GetMultiDevilMagatsuhiSkillNkmNum`](#getmultidevilmagatsuhiskillnkmnum) | Tells how many demons a Magatsuhi skill for several needs; 0 for any other skill. |
| [`GetSkillAutoEruptData`](#getskillautoeruptdata) | Gives everything about an automatic skill: the stats, resistances and chances it changes. |
| [`GetSkillAutoEruptExtraEffectValue`](#getskillautoeruptextraeffectvalue) | Tells the number an automatic skill's extra effect works with. |
| [`GetSkillBaseData`](#getskillbasedata) | Gives everything about a skill that is used: MP, power, element, target, hits, ailments, effects. |
| [`GetSkillEffectName`](#getskilleffectname) | Gives the name of the effect the game shows when a skill is used, such as `sk_403`. |
| [`GetSkillExtraEffectValue`](#getskillextraeffectvalue) | Tells the number an extra effect works with, such as 180 percent for `"E_SKILL_EXTRA_EFFECT_BATKX2"`. |
| [`GetSkillHelp`](#getskillhelp) | Gives a skill's explanation in the player's language. |
| [`GetSkillIconIdBySkillId`](#getskilliconidbyskillid) | Tells which icon a skill has; automatic skills have 12. |
| [`GetSkillIconPriority`](#getskilliconpriority) | Gives the number lists sort skills by their icon with. |
| [`GetSkillIdMax`](#getskillidmax) | Tells the highest skill number: 950, or more when a mod added skills. |
| [`GetSkillInfoMessData`](#getskillinfomessdata) | Gives when and how a skill's message shows in battle. |
| [`GetSkillInfoMessText`](#getskillinfomesstext) | Gives a message a skill shows in battle, such as "Attack greatly up!". |
| [`GetSkillName`](#getskillname) | Gives a skill's name in the player's language. |
| [`GetSkillTekiseiCategory`](#getskilltekiseicategory) | Tells which potential counts for a skill. |
| [`GetSkillUniqueType`](#getskilluniquetype) | Tells whose a skill is: everybody's, one kind of demon's, the player's, … |
| [`GetSkillUniqueValue`](#getskilluniquevalue) | Tells the kind of demon a skill belongs to, or -1. |
| [`GetUtsusemiSortSkillIdPriority`](#getutsusemisortskillidpriority) | Gives the number the Essence window sorts skills with. |
| [`IsItPossibletoDisplayToCost`](#isitpossibletodisplaytocost) | Tells whether a list shows an MP cost for a skill: not for automatic and Magatsuhi skills. |
| [`IsMagatsuhiSkill`](#ismagatsuhiskill) | Tells whether a skill is a Magatsuhi skill. |
| [`IsSkillAutoEruptUnique`](#isskillautoeruptunique) | Tells whether an automatic skill is somebody's innate skill. |
| [`SkillAutoEruptGetExtraEffects`](#skillautoeruptgetextraeffects) | Lists the extra effects of an automatic skill. |
| [`SkillAutoEruptGetValue_Attr`](#skillautoeruptgetvalue_attr) | Reads `m_Attr` from an automatic skill's data: the element it works on. |
| [`SkillAutoEruptGetValue_BstRate`](#skillautoeruptgetvalue_bstrate) | Reads `m_BstRate` from an automatic skill's data: by how much it raises the chance of ailments. |
| [`SkillAutoEruptGetValue_ClenchingType`](#skillautoeruptgetvalue_clenchingtype) | Reads `m_ClenchingType` from an automatic skill's data: how it survives a deadly hit. |
| [`SkillAutoEruptGetValue_EruptType`](#skillautoeruptgetvalue_erupttype) | Reads `m_EruptType` from an automatic skill's data: what it does to an element (resist, block, repel, drain, strengthen). |
| [`SkillAutoEruptGetValue_Kantuu`](#skillautoeruptgetvalue_kantuu) | Reads `m_Kantuu` from an automatic skill's data: whether it makes attacks pierce. |
| [`SkillAutoEruptIsHaveExtraEffect`](#skillautoeruptishaveextraeffect) | Tells whether an automatic skill has an extra effect. |
| [`SkillBaseDataGetValue_AbsorbHpRate`](#skillbasedatagetvalue_absorbhprate) | Reads `m_AbsorbHPRate` from a skill's data: the part of the damage it gives back as HP, in percent. |
| [`SkillBaseDataGetValue_AbsorbMpRate`](#skillbasedatagetvalue_absorbmprate) | Reads `m_AbsorbMPRate` from a skill's data: the part of the damage it gives back as MP, in percent. |
| [`SkillBaseDataGetValue_Area`](#skillbasedatagetvalue_area) | Reads `m_Target` from a skill's data: whom it can hit. |
| [`SkillBaseDataGetValue_AtkAttr`](#skillbasedatagetvalue_atkattr) | Reads `m_AtkAttr` from a skill's data: its first element. |
| [`SkillBaseDataGetValue_AtkAttrTArray`](#skillbasedatagetvalue_atkattrtarray) | Reads `m_AtkAttr` from a skill's data: its elements. |
| [`SkillBaseDataGetValue_AtkNum`](#skillbasedatagetvalue_atknum) | Reads `m_AtkNum` from a skill's data: how often it hits at least. |
| [`SkillBaseDataGetValue_AtkNumMax`](#skillbasedatagetvalue_atknummax) | Reads `m_AtkNumMax` from a skill's data: how often it hits at most. |
| [`SkillBaseDataGetValue_AtkVal`](#skillbasedatagetvalue_atkval) | Reads `m_AtkVal` from a skill's data: its power. |
| [`SkillBaseDataGetValue_Bst`](#skillbasedatagetvalue_bst) | Reads `m_Bst` from a skill's data: the ailments it causes, as a sum of bits. |
| [`SkillBaseDataGetValue_BstRate`](#skillbasedatagetvalue_bstrate) | Reads `m_BstRate` from a skill's data: the chance of its ailment in percent. |
| [`SkillBaseDataGetValue_CriticalRate`](#skillbasedatagetvalue_criticalrate) | Reads `m_CriticalRate` from a skill's data: its critical rate in percent. |
| [`SkillBaseDataGetValue_DeadEffect`](#skillbasedatagetvalue_deadeffect) | Reads `m_DeadEffect` from a skill's data: how somebody it defeats falls. |
| [`SkillBaseDataGetValue_Icon`](#skillbasedatagetvalue_icon) | Reads `m_Icon` from a skill's data: its icon. |
| [`SkillBaseDataGetValue_ID`](#skillbasedatagetvalue_id) | Reads `m_Id` from a skill's data: its number. |
| [`SkillBaseDataGetValue_IsDummy`](#skillbasedatagetvalue_isdummy) | Reads `m_Id` from a skill's data: whether it is an unused entry. |
| [`SkillBaseDataGetValue_IsEnableShowSkillName`](#skillbasedatagetvalue_isenableshowskillname) | Reads `m_EnableShowSkillName` from a skill's data: whether its name is shown when it is used. |
| [`SkillBaseDataGetValue_IsEnableSkip`](#skillbasedatagetvalue_isenableskip) | Reads `m_EnableSkip` from a skill's data: whether its animation can be skipped. |
| [`SkillBaseDataGetValue_IsKantuu`](#skillbasedatagetvalue_iskantuu) | Reads `m_Kantuu` from a skill's data: whether it pierces. |
| [`SkillBaseDataGetValue_IsMagatsuhiSkill`](#skillbasedatagetvalue_ismagatsuhiskill) | Reads `m_IsMagatsuhiSkill` from a skill's data: whether it is a Magatsuhi skill. |
| [`SkillBaseDataGetValue_Keishou`](#skillbasedatagetvalue_keishou) | Reads `m_Keishou` from a skill's data: whether fusion can hand it on. |
| [`SkillBaseDataGetValue_LibCost`](#skillbasedatagetvalue_libcost) | Reads `m_LibCost` from a skill's data: its cost in the Compendium. |
| [`SkillBaseDataGetValue_LibEntry`](#skillbasedatagetvalue_libentry) | Reads `m_LibEntry` from a skill's data: whether it is entered in the Compendium. |
| [`SkillBaseDataGetValue_Limited`](#skillbasedatagetvalue_limited) | Reads `m_Limited` from a skill's data: who can use it, by its number in `E_SKILL_LIMITED`: 0, everybody, in every skill of the game. |
| [`SkillBaseDataGetValue_Maka`](#skillbasedatagetvalue_maka) | Reads `m_Maka` from a skill's data: by how many steps it changes magic. |
| [`SkillBaseDataGetValue_MasterCost`](#skillbasedatagetvalue_mastercost) | Reads `m_MasterCost` from a skill's data: what mastering it costs. |
| [`SkillBaseDataGetValue_MP`](#skillbasedatagetvalue_mp) | Reads `m_MP` from a skill's data: its MP cost before potentials. |
| [`SkillBaseDataGetValue_NameSortID`](#skillbasedatagetvalue_namesortid) | Reads `m_NameSortId` from a skill's data: its place by name. |
| [`SkillBaseDataGetValue_Raku`](#skillbasedatagetvalue_raku) | Reads `m_Raku` from a skill's data: by how many steps it changes the defence. |
| [`SkillBaseDataGetValue_Rank`](#skillbasedatagetvalue_rank) | Reads `m_Rank` from a skill's data: its rank. |
| [`SkillBaseDataGetValue_Rate`](#skillbasedatagetvalue_rate) | Reads `m_HitRate` from a skill's data: its accuracy in percent. |
| [`SkillBaseDataGetValue_RecBst`](#skillbasedatagetvalue_recbst) | Reads `m_RecBst` from a skill's data: what it cures: an ailment's number in [E_BAD_STATUS](enums.md#e_bad_status), 1 brings back who has fallen, 100 cures poison, confusion, charm, sleep, seal and mirage, 103 those and the fallen. |
| [`SkillBaseDataGetValue_RecRate`](#skillbasedatagetvalue_recrate) | Reads `m_RecRate` from a skill's data: the part of the HP it heals, in percent. |
| [`SkillBaseDataGetValue_RecType`](#skillbasedatagetvalue_rectype) | Reads `m_RecVal` from a skill's data: how it heals: fully (4000), by a rate or by its power. |
| [`SkillBaseDataGetValue_RecVal`](#skillbasedatagetvalue_recval) | Reads `m_RecVal` from a skill's data: how much it heals. |
| [`SkillBaseDataGetValue_SkillSource`](#skillbasedatagetvalue_skillsource) | Reads `m_GetSkillSource` from a skill's data: what it costs in skill source. |
| [`SkillBaseDataGetValue_Suku`](#skillbasedatagetvalue_suku) | Reads `m_Suku` from a skill's data: by how many steps it changes accuracy and evasion. |
| [`SkillBaseDataGetValue_Taru`](#skillbasedatagetvalue_taru) | Reads `m_Taru` from a skill's data: by how many steps it changes the attack. |
| [`SkillBaseDataGetValue_TekiseiCategory`](#skillbasedatagetvalue_tekiseicategory) | Reads `m_TekiseiCategory` from a skill's data: the potential that counts for it. |
| [`SkillBaseDataGetValue_TekiseiType`](#skillbasedatagetvalue_tekiseitype) | Reads `m_TekiseiType` from a skill's data: the first effect its potential has. |
| [`SkillBaseDataGetValue_TekiseiTypeArray`](#skillbasedatagetvalue_tekiseitypearray) | Reads `m_TekiseiType` from a skill's data: which effects its potential has. |
| [`SkillBaseDataGetValue_Type`](#skillbasedatagetvalue_type) | Reads `m_SkillType` from a skill's data: physical, magical, healing, support, …. |
| [`SkillBaseDataGetValue_UseScene`](#skillbasedatagetvalue_usescene) | Reads `m_UseScene` from a skill's data: where it can be used. |
| [`SkillBaseDataIsAIDSkill`](#skillbasedataisaidskill) | Tells whether a skill supports: it raises or lowers stats or puts up a shield. |
| [`SkillBaseDataIsHaveExtraEffect`](#skillbasedataishaveextraeffect) | Tells whether a skill has an extra effect. |
| [`SkillBaseDataIsRecome`](#skillbasedataisrecome) | Tells whether a skill brings the fallen back. |
| [`SkillBaseDataIsRecoveryType`](#skillbasedataisrecoverytype) | Tells whether a skill heals or supports. |
| [`SkillBaseDataIsTargetAll`](#skillbasedataistargetall) | Tells whether a skill hits everyone on a side. |
| [`SkillBstToNormalBst`](#skillbsttonormalbst) | Always gives 0 in this version of the game. |
| [`SkillGetNKMWhisperVal`](#skillgetnkmwhisperval) | Always gives 0 in this version of the game. |
| [`SkillGetWhisperVal`](#skillgetwhisperval) | Always gives 0 in this version of the game. |
| [`SkillIDGetKind`](#skillidgetkind) | Tells whether a number is a skill that is used, an automatic one or none. |
| [`SkillIsMasicalAttack`](#skillismasicalattack) | Tells whether a skill is a magical attack. |
| [`SkillIsPhysicalAttack`](#skillisphysicalattack) | Tells whether a skill is a physical attack. |
| [`SkillIsUseCamp`](#skillisusecamp) | Tells whether a skill can be used outside a battle. |
| [`SkillMasterIsMasterOn`](#skillmasterismasteron) | Tells whether the mark "mastered" of a skill is set. The camp's lists show an icon for it. |

### GetMagatsuhiSkillIdByGroupId

Tells the Magatsuhi skill of a race at a place.

```lua
smtvv.skill_data.GetMagatsuhiSkillIdByGroupId(InGroupId: integer, InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InGroupId` | integer | the race's number |
| `InIndex` | integer | the place, from 0 |

**Gives** integer

In the game: `GetMagatsuhiSkillIdByGroupId(1, 1)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### GetMagatsuhiSkillIdByPlayer

Tells the Magatsuhi skill of the Nahobino at a place.

```lua
smtvv.skill_data.GetMagatsuhiSkillIdByPlayer(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place, from 0 |

**Gives** integer

In the game: `GetMagatsuhiSkillIdByPlayer(1)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### GetMultiDevilMagatsuhiSkillData

Gives what a Magatsuhi skill for several demons asks for: the kinds, their traits, a Talisman.

```lua
smtvv.skill_data.GetMultiDevilMagatsuhiSkillData(SkillId: integer) -> MultiDevilMagatsuhiSkillData
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |

**Gives** [MultiDevilMagatsuhiSkillData](structs.md#multidevilmagatsuhiskilldata)

In the game: `GetMultiDevilMagatsuhiSkillData(52)` gave `{m_DevilAttr = {{m_Attr1 = 0, m_Attr2 = 0}, {m_Attr1 = 0, m_Attr2 = 0}}, m_DevilID = {0, 0, 0, 0, 0}, …` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleSkillActionBase`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetMultiDevilMagatsuhiSkillNkmNum

Tells how many demons a Magatsuhi skill for several needs; 0 for any other skill.

```lua
smtvv.skill_data.GetMultiDevilMagatsuhiSkillNkmNum(SkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |

**Gives** integer

In the game: `GetMultiDevilMagatsuhiSkillNkmNum(52)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### GetSkillAutoEruptData

Gives everything about an automatic skill: the stats, resistances and chances it changes.

```lua
smtvv.skill_data.GetSkillAutoEruptData(ID: integer) -> SkillAutoErupt
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the skill's number, 400 to 800 |

**Gives** [SkillAutoErupt](structs.md#skillautoerupt)

In the game: `GetSkillAutoEruptData(52)` gave `{m_Agi = 0, m_Attr = 0, m_AutoExtraEffect = {{m_Condition = "E_NONE", m_Value = 0}, {m_Condition = "E_NONE", …` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, in `BattleSkillActionBase`, `BattleCharAction`, `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetSkillAutoEruptExtraEffectValue

Tells the number an automatic skill's extra effect works with.

```lua
smtvv.skill_data.GetSkillAutoEruptExtraEffectValue(pData: SkillAutoErupt, Type: E_AUTO_SKILL_EXTRA_EFFECT) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillAutoErupt](structs.md#skillautoerupt) | from `GetSkillAutoEruptData` |
| `Type` | [E_AUTO_SKILL_EXTRA_EFFECT](enums.md#e_auto_skill_extra_effect) |  |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetSkillBaseData

Gives everything about a skill that is used: MP, power, element, target, hits, ailments, effects.

```lua
smtvv.skill_data.GetSkillBaseData(ID: integer) -> SkillBaseData
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the skill's number |

**Gives** a table such as `{ m_MP = 50, m_AtkVal = 265, m_AtkAttr = { 4, 32, 32, 32 }, ... }`

> [!WARNING]
> It is a copy. To change a skill, change its record in `skill_data` with [`smtvv.tbcr`](../assets/skills/SkillData.md). An automatic skill (401 to 800) has none here: `m_Id` is -1, and `GetSkillAutoEruptData` gives its data.

```lua
infinifusion.log(smtvv.skill_data.GetSkillBaseData(52).m_MP)
```

In the game: `GetSkillBaseData(52)` gave `{m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, m_AidTime = 0, m_AtkAttr = {4, 32, 32, 32}, …` on the map and in a battle

**Called by** 89 functions of the game's Blueprints, among them `BattleSkillActionBase`, `Erase`, `BattleAICommand`, `BattleActionTaskFactory`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetSkillEffectName

Gives the name of the effect the game shows when a skill is used, such as `sk_403`.

```lua
smtvv.skill_data.GetSkillEffectName(ID: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the skill's number |

**Gives** text

> [!WARNING]
> An automatic skill has no effect. For one (401 to 800) it answers that of the skill whose number is 400 lower.

In the game: `GetSkillEffectName(52)` gave `"sk_403"` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BattleSkillActionBase`, `BattleEffectManager`, `BPL_BattleDesignDebug`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetSkillExtraEffectValue

Tells the number an extra effect works with, such as 180 percent for `"E_SKILL_EXTRA_EFFECT_BATKX2"`.

```lua
smtvv.skill_data.GetSkillExtraEffectValue(Type: E_SKILL_EXTRA_EFFECT) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_SKILL_EXTRA_EFFECT](enums.md#e_skill_extra_effect) |  |

**Gives** integer

In the game: `GetSkillExtraEffectValue("E_SKILL_EXTRA_EFFECT_BATKX2")` gave `180` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSkillHelp

Gives a skill's explanation in the player's language.

```lua
smtvv.skill_data.GetSkillHelp(ID: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the skill's number |

**Gives** text

> [!WARNING]
> It has signs such as `<skill_tgt>` in it, which the game's windows replace.

In the game: `GetSkillHelp(52)` gave `"Severe <skill_elm 0> attack to <skill_tgt>."` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSkillIconIdBySkillId

Tells which icon a skill has; automatic skills have 12.

```lua
smtvv.skill_data.GetSkillIconIdBySkillId(InSkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSkillId` | integer | the skill's number |

**Gives** integer

In the game: `GetSkillIconIdBySkillId(52)` gave `4` on the map and in a battle

**Called by** 7 functions of the game's Blueprints, in `WB_StatusSkillList`, `WB_CampSkillList`, `WB_ShopUtsusemiInfo_SkillSlot`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetSkillIconPriority

Gives the number lists sort skills by their icon with.

```lua
smtvv.skill_data.GetSkillIconPriority(InSkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSkillId` | integer | the skill's number |

**Gives** integer

In the game: `GetSkillIconPriority(52)` gave `6` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSkillIdMax

Tells the highest skill number: 950, or more when a mod added skills.

```lua
smtvv.skill_data.GetSkillIdMax() -> integer
```

**Gives** integer

In the game: `GetSkillIdMax()` gave `950` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BPL_BattleDebug`, `BPL_PartyDebug`, `BPL_DebugResult`, `BPL_UIDebugMenu`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetSkillInfoMessData

Gives when and how a skill's message shows in battle.

```lua
smtvv.skill_data.GetSkillInfoMessData(ID: integer) -> SkillInfoMess
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the skill's number |

**Gives** [SkillInfoMess](structs.md#skillinfomess)

In the game: `GetSkillInfoMessData(52)` gave `{m_ActorNameOn = 0, m_Id = -1, m_MsgTime = 0, m_MsgTiming = 0, m_OverwriteCondition = 0, …` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, among them `BattleSkillActionBase`, `BattleActionTask`, `BattleActionTaskFactory`, `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetSkillInfoMessText

Gives a message a skill shows in battle, such as "Attack greatly up!".

```lua
smtvv.skill_data.GetSkillInfoMessText(MessageID: integer, isMaster: boolean) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `MessageID` | integer | the message's number |
| `isMaster` | boolean | true for the other list, which mastered skills use |

**Gives** text

In the game: `GetSkillInfoMessText(1, false)` gave `"Attack greatly up!"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSkillName

Gives a skill's name in the player's language.

```lua
smtvv.skill_data.GetSkillName(ID: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the skill's number |

**Gives** text

```lua
infinifusion.log(smtvv.skill_data.GetSkillName(52))
```

In the game: `GetSkillName(52)` gave `"Zanbarion"` on the map and in a battle

**Called by** 44 functions of the game's Blueprints, among them `BattleSkillActionBase`, `BattleAICommand`, `BattleActionTaskFactory`, `BattleCommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetSkillTekiseiCategory

Tells which potential counts for a skill.

```lua
smtvv.skill_data.GetSkillTekiseiCategory(SkillId: integer) -> E_SKILL_TEKISEI_CATEGORY
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |

**Gives** [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category)

In the game: `GetSkillTekiseiCategory(52)` gave `"E_SKILL_TEKISEI_CATEGORY_WIND"` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BattleSkillActionBase`, `BattleCharAction`, `BattleCommand`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetSkillUniqueType

Tells whose a skill is: everybody's, one kind of demon's, the player's, …

```lua
smtvv.skill_data.GetSkillUniqueType(ID: integer) -> E_SKILL_UNIQUE_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the skill's number |

**Gives** [E_SKILL_UNIQUE_TYPE](enums.md#e_skill_unique_type)

In the game: `GetSkillUniqueType(52)` gave `"E_SKILL_UNIQUE_TYPE_ALL"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSkillUniqueValue

Tells the kind of demon a skill belongs to, or -1.

```lua
smtvv.skill_data.GetSkillUniqueValue(ID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the skill's number |

**Gives** integer

In the game: `GetSkillUniqueValue(52)` gave `-1` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetUtsusemiSortSkillIdPriority

Gives the number the Essence window sorts skills with.

```lua
smtvv.skill_data.GetUtsusemiSortSkillIdPriority(InSkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSkillId` | integer | the skill's number |

**Gives** integer

In the game: `GetUtsusemiSortSkillIdPriority(52)` gave `6` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsItPossibletoDisplayToCost

Tells whether a list shows an MP cost for a skill: not for automatic and Magatsuhi skills.

```lua
smtvv.skill_data.IsItPossibletoDisplayToCost(InSkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSkillId` | integer | the skill's number |

**Gives** boolean

In the game: `IsItPossibletoDisplayToCost(52)` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_CampSkillList`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsMagatsuhiSkill

Tells whether a skill is a Magatsuhi skill.

```lua
smtvv.skill_data.IsMagatsuhiSkill(InSkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSkillId` | integer | the skill's number |

**Gives** boolean

In the game: `IsMagatsuhiSkill(52)` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsSkillAutoEruptUnique

Tells whether an automatic skill is somebody's innate skill.

```lua
smtvv.skill_data.IsSkillAutoEruptUnique(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the skill's number |

**Gives** boolean

In the game: `IsSkillAutoEruptUnique(52)` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BattleActionTask`, `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### SkillAutoEruptGetExtraEffects

Lists the extra effects of an automatic skill.

```lua
smtvv.skill_data.SkillAutoEruptGetExtraEffects(pData: SkillAutoErupt) -> list: list of E_AUTO_SKILL_EXTRA_EFFECT
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillAutoErupt](structs.md#skillautoerupt) | from `GetSkillAutoEruptData` |

**Gives** `list` (list of [E_AUTO_SKILL_EXTRA_EFFECT](enums.md#e_auto_skill_extra_effect))

**Called by** 3 functions of the game's Blueprints, in `BattleSkillActionBase`, `BattleCharAction`, `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### SkillAutoEruptGetValue_Attr

Reads `m_Attr` from an automatic skill's data: the element it works on.

```lua
smtvv.skill_data.SkillAutoEruptGetValue_Attr(pData: SkillAutoErupt) -> E_ATTRIBUTE_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillAutoErupt](structs.md#skillautoerupt) | from `GetSkillAutoEruptData` |

**Gives** [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type)

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SkillAutoEruptGetValue_BstRate

Reads `m_BstRate` from an automatic skill's data: by how much it raises the chance of ailments.

```lua
smtvv.skill_data.SkillAutoEruptGetValue_BstRate(pData: SkillAutoErupt) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillAutoErupt](structs.md#skillautoerupt) | from `GetSkillAutoEruptData` |

**Gives** integer

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SkillAutoEruptGetValue_ClenchingType

Reads `m_ClenchingType` from an automatic skill's data: how it survives a deadly hit.

```lua
smtvv.skill_data.SkillAutoEruptGetValue_ClenchingType(pData: SkillAutoErupt) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillAutoErupt](structs.md#skillautoerupt) | from `GetSkillAutoEruptData` |

**Gives** integer

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SkillAutoEruptGetValue_EruptType

Reads `m_EruptType` from an automatic skill's data: what it does to an element (resist, block, repel, drain, strengthen).

```lua
smtvv.skill_data.SkillAutoEruptGetValue_EruptType(pData: SkillAutoErupt) -> E_AUTO_SKILL_EFT_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillAutoErupt](structs.md#skillautoerupt) | from `GetSkillAutoEruptData` |

**Gives** [E_AUTO_SKILL_EFT_TYPE](enums.md#e_auto_skill_eft_type)

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SkillAutoEruptGetValue_Kantuu

Reads `m_Kantuu` from an automatic skill's data: whether it makes attacks pierce.

```lua
smtvv.skill_data.SkillAutoEruptGetValue_Kantuu(pData: SkillAutoErupt) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillAutoErupt](structs.md#skillautoerupt) | from `GetSkillAutoEruptData` |

**Gives** integer

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SkillAutoEruptIsHaveExtraEffect

Tells whether an automatic skill has an extra effect.

```lua
smtvv.skill_data.SkillAutoEruptIsHaveExtraEffect(pData: SkillAutoErupt, Value: E_AUTO_SKILL_EXTRA_EFFECT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillAutoErupt](structs.md#skillautoerupt) | from `GetSkillAutoEruptData` |
| `Value` | [E_AUTO_SKILL_EXTRA_EFFECT](enums.md#e_auto_skill_extra_effect) |  |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BattleSkillActionBase`, `BattleCharAction`.

*From the game's own Blueprints that use it.*

### SkillBaseDataGetValue_AbsorbHpRate

Reads `m_AbsorbHPRate` from a skill's data: the part of the damage it gives back as HP, in percent.

```lua
smtvv.skill_data.SkillBaseDataGetValue_AbsorbHpRate(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_AbsorbHpRate({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_AbsorbMpRate

Reads `m_AbsorbMPRate` from a skill's data: the part of the damage it gives back as MP, in percent.

```lua
smtvv.skill_data.SkillBaseDataGetValue_AbsorbMpRate(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_AbsorbMpRate({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_Area

Reads `m_Target` from a skill's data: whom it can hit.

```lua
smtvv.skill_data.SkillBaseDataGetValue_Area(pData: SkillBaseData) -> E_SKILL_TARGET
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** [E_SKILL_TARGET](enums.md#e_skill_target)

In the game: `SkillBaseDataGetValue_Area({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `"E_SKILL_TARGET_INV_SIDE_ONE"` on the map and in a battle

**Called by** 15 functions of the game's Blueprints, among them `BattleSkillActionBase`, `Erase`, `BattleCharAction`, `BattleCommand`.

*Seen in the running game.*

### SkillBaseDataGetValue_AtkAttr

Reads `m_AtkAttr` from a skill's data: its first element.

```lua
smtvv.skill_data.SkillBaseDataGetValue_AtkAttr(pData: SkillBaseData) -> E_ATTRIBUTE_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type)

In the game: `SkillBaseDataGetValue_AtkAttr({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `"E_ATTRIBUTE_TYPE_WIND"` on the map and in a battle

**Called by** 25 functions of the game's Blueprints, among them `BattleSkillActionBase`, `BattleAICommand`, `BattleCommand`, `BattleTargetSelect`.

*Seen in the running game.*

### SkillBaseDataGetValue_AtkAttrTArray

Reads `m_AtkAttr` from a skill's data: its elements.

```lua
smtvv.skill_data.SkillBaseDataGetValue_AtkAttrTArray(pData: SkillBaseData) -> list of E_ATTRIBUTE_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** list of [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type)

In the game: `SkillBaseDataGetValue_AtkAttrTArray({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `{"E_ATTRIBUTE_TYPE_WIND"}` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BattleCommand`, `BattleTargetSelect`.

*Seen in the running game.*

### SkillBaseDataGetValue_AtkNum

Reads `m_AtkNum` from a skill's data: how often it hits at least.

```lua
smtvv.skill_data.SkillBaseDataGetValue_AtkNum(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_AtkNum({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `1` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_AtkNumMax

Reads `m_AtkNumMax` from a skill's data: how often it hits at most.

```lua
smtvv.skill_data.SkillBaseDataGetValue_AtkNumMax(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_AtkNumMax({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `1` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_AtkVal

Reads `m_AtkVal` from a skill's data: its power.

```lua
smtvv.skill_data.SkillBaseDataGetValue_AtkVal(pData: SkillBaseData) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** number

In the game: `SkillBaseDataGetValue_AtkVal({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `265` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_Bst

Reads `m_Bst` from a skill's data: the ailments it causes, as a sum of bits.

```lua
smtvv.skill_data.SkillBaseDataGetValue_Bst(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_Bst({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Seen in the running game.*

### SkillBaseDataGetValue_BstRate

Reads `m_BstRate` from a skill's data: the chance of its ailment in percent.

```lua
smtvv.skill_data.SkillBaseDataGetValue_BstRate(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_BstRate({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_CriticalRate

Reads `m_CriticalRate` from a skill's data: its critical rate in percent.

```lua
smtvv.skill_data.SkillBaseDataGetValue_CriticalRate(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_CriticalRate({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_DeadEffect

Reads `m_DeadEffect` from a skill's data: how somebody it defeats falls.

```lua
smtvv.skill_data.SkillBaseDataGetValue_DeadEffect(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_DeadEffect({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `4` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_Icon

Reads `m_Icon` from a skill's data: its icon.

```lua
smtvv.skill_data.SkillBaseDataGetValue_Icon(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_Icon({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `4` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, among them `BattleSkillActionBase`, `BattleActionTaskFactory`, `BattleCharAction`, `BattleCommand`.

*Seen in the running game.*

### SkillBaseDataGetValue_ID

Reads `m_Id` from a skill's data: its number.

```lua
smtvv.skill_data.SkillBaseDataGetValue_ID(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_ID({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `52` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_IsDummy

Reads `m_Id` from a skill's data: whether it is an unused entry.

```lua
smtvv.skill_data.SkillBaseDataGetValue_IsDummy(pData: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** boolean

In the game: `SkillBaseDataGetValue_IsDummy({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_IsEnableShowSkillName

Reads `m_EnableShowSkillName` from a skill's data: whether its name is shown when it is used.

```lua
smtvv.skill_data.SkillBaseDataGetValue_IsEnableShowSkillName(pData: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** boolean

In the game: `SkillBaseDataGetValue_IsEnableShowSkillName({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleSkillActionBase`.

*Seen in the running game.*

### SkillBaseDataGetValue_IsEnableSkip

Reads `m_EnableSkip` from a skill's data: whether its animation can be skipped.

```lua
smtvv.skill_data.SkillBaseDataGetValue_IsEnableSkip(pData: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** boolean

In the game: `SkillBaseDataGetValue_IsEnableSkip({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `true` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BattleSkillActionBase`, `BattleCharAction`.

*Seen in the running game.*

### SkillBaseDataGetValue_IsKantuu

Reads `m_Kantuu` from a skill's data: whether it pierces.

```lua
smtvv.skill_data.SkillBaseDataGetValue_IsKantuu(pData: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** boolean

In the game: `SkillBaseDataGetValue_IsKantuu({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleCommand`.

*Seen in the running game.*

### SkillBaseDataGetValue_IsMagatsuhiSkill

Reads `m_IsMagatsuhiSkill` from a skill's data: whether it is a Magatsuhi skill.

```lua
smtvv.skill_data.SkillBaseDataGetValue_IsMagatsuhiSkill(pData: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** boolean

In the game: `SkillBaseDataGetValue_IsMagatsuhiSkill({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_BtlListMenuPart`.

*Seen in the running game.*

### SkillBaseDataGetValue_Keishou

Reads `m_Keishou` from a skill's data: whether fusion can hand it on.

```lua
smtvv.skill_data.SkillBaseDataGetValue_Keishou(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_Keishou({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `1` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_LibCost

Reads `m_LibCost` from a skill's data: its cost in the Compendium.

```lua
smtvv.skill_data.SkillBaseDataGetValue_LibCost(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_LibCost({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_LibEntry

Reads `m_LibEntry` from a skill's data: whether it is entered in the Compendium.

```lua
smtvv.skill_data.SkillBaseDataGetValue_LibEntry(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_LibEntry({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `1` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_Limited

Reads `m_Limited` from a skill's data: who can use it, by its number in `E_SKILL_LIMITED`: 0, everybody, in every skill of the game.

```lua
smtvv.skill_data.SkillBaseDataGetValue_Limited(pData: SkillBaseData) -> E_SKILL_LIMITED
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** [E_SKILL_LIMITED](enums.md#e_skill_limited)

In the game: `SkillBaseDataGetValue_Limited({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `"E_SKILL_LIMITED_ALL"` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_Maka

Reads `m_Maka` from a skill's data: by how many steps it changes magic.

```lua
smtvv.skill_data.SkillBaseDataGetValue_Maka(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_Maka({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_MasterCost

Reads `m_MasterCost` from a skill's data: what mastering it costs.

```lua
smtvv.skill_data.SkillBaseDataGetValue_MasterCost(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_MasterCost({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `3698` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_MP

Reads `m_MP` from a skill's data: its MP cost before potentials.

```lua
smtvv.skill_data.SkillBaseDataGetValue_MP(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_MP({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `50` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_NameSortID

Reads `m_NameSortId` from a skill's data: its place by name.

```lua
smtvv.skill_data.SkillBaseDataGetValue_NameSortID(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_NameSortID({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `227` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_Raku

Reads `m_Raku` from a skill's data: by how many steps it changes the defence.

```lua
smtvv.skill_data.SkillBaseDataGetValue_Raku(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_Raku({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_Rank

Reads `m_Rank` from a skill's data: its rank.

```lua
smtvv.skill_data.SkillBaseDataGetValue_Rank(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_Rank({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `24` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_Rate

Reads `m_HitRate` from a skill's data: its accuracy in percent.

```lua
smtvv.skill_data.SkillBaseDataGetValue_Rate(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_Rate({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `98` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_RecBst

Reads `m_RecBst` from a skill's data: what it cures: an ailment's number in [E_BAD_STATUS](enums.md#e_bad_status), 1 brings back who has fallen, 100 cures poison, confusion, charm, sleep, seal and mirage, 103 those and the fallen.

```lua
smtvv.skill_data.SkillBaseDataGetValue_RecBst(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_RecBst({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_RecRate

Reads `m_RecRate` from a skill's data: the part of the HP it heals, in percent.

```lua
smtvv.skill_data.SkillBaseDataGetValue_RecRate(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_RecRate({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_RecType

Reads `m_RecVal` from a skill's data: how it heals: fully (4000), by a rate or by its power.

```lua
smtvv.skill_data.SkillBaseDataGetValue_RecType(pData: SkillBaseData) -> E_SKILL_REC_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** [E_SKILL_REC_TYPE](enums.md#e_skill_rec_type)

In the game: `SkillBaseDataGetValue_RecType({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `"E_SKILL_REC_NORMAL"` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_RecVal

Reads `m_RecVal` from a skill's data: how much it heals.

```lua
smtvv.skill_data.SkillBaseDataGetValue_RecVal(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_RecVal({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_SkillSource

Reads `m_GetSkillSource` from a skill's data: what it costs in skill source.

```lua
smtvv.skill_data.SkillBaseDataGetValue_SkillSource(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_SkillSource({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_Suku

Reads `m_Suku` from a skill's data: by how many steps it changes accuracy and evasion.

```lua
smtvv.skill_data.SkillBaseDataGetValue_Suku(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_Suku({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_Taru

Reads `m_Taru` from a skill's data: by how many steps it changes the attack.

```lua
smtvv.skill_data.SkillBaseDataGetValue_Taru(pData: SkillBaseData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** integer

In the game: `SkillBaseDataGetValue_Taru({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_TekiseiCategory

Reads `m_TekiseiCategory` from a skill's data: the potential that counts for it.

```lua
smtvv.skill_data.SkillBaseDataGetValue_TekiseiCategory(pData: SkillBaseData) -> E_SKILL_TEKISEI_CATEGORY
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category)

In the game: `SkillBaseDataGetValue_TekiseiCategory({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `"E_SKILL_TEKISEI_CATEGORY_WIND"` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BPL_Camp`, `BPL_UICommon`.

*Seen in the running game.*

### SkillBaseDataGetValue_TekiseiType

Reads `m_TekiseiType` from a skill's data: the first effect its potential has.

```lua
smtvv.skill_data.SkillBaseDataGetValue_TekiseiType(pData: SkillBaseData) -> E_SKILL_TEKISEI_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** [E_SKILL_TEKISEI_TYPE](enums.md#e_skill_tekisei_type)

In the game: `SkillBaseDataGetValue_TekiseiType({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `"E_SKILL_TEKISEI_TYPE_A"` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_TekiseiTypeArray

Reads `m_TekiseiType` from a skill's data: which effects its potential has.

```lua
smtvv.skill_data.SkillBaseDataGetValue_TekiseiTypeArray(pData: SkillBaseData) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** list of integer

In the game: `SkillBaseDataGetValue_TekiseiTypeArray({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `{1, 2, 5}` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataGetValue_Type

Reads `m_SkillType` from a skill's data: physical, magical, healing, support, ….

```lua
smtvv.skill_data.SkillBaseDataGetValue_Type(pData: SkillBaseData) -> E_SKILL_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** [E_SKILL_TYPE](enums.md#e_skill_type)

In the game: `SkillBaseDataGetValue_Type({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `"E_SKILL_TYPE_MAGIC_ATK"` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, among them `BattleSkillActionBase`, `BattleCommand`, `BtlAI_e047`, `BtlAI_e111`.

*Seen in the running game.*

### SkillBaseDataGetValue_UseScene

Reads `m_UseScene` from a skill's data: where it can be used.

```lua
smtvv.skill_data.SkillBaseDataGetValue_UseScene(pData: SkillBaseData) -> E_SKILL_ENABLE_SCENE
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** [E_SKILL_ENABLE_SCENE](enums.md#e_skill_enable_scene)

In the game: `SkillBaseDataGetValue_UseScene({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `"E_SKILL_ENABLE_SCENE_BATTLE"` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### SkillBaseDataIsAIDSkill

Tells whether a skill supports: it raises or lowers stats or puts up a shield.

```lua
smtvv.skill_data.SkillBaseDataIsAIDSkill(pData: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** boolean

In the game: `SkillBaseDataIsAIDSkill({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BtlAI_e123`, `BtlAI_e124`, `BtlAI_e125`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### SkillBaseDataIsHaveExtraEffect

Tells whether a skill has an extra effect.

```lua
smtvv.skill_data.SkillBaseDataIsHaveExtraEffect(pData: SkillBaseData, Type: E_SKILL_EXTRA_EFFECT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |
| `Type` | [E_SKILL_EXTRA_EFFECT](enums.md#e_skill_extra_effect) |  |

**Gives** boolean

In the game: `SkillBaseDataIsHaveExtraEffect({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### SkillBaseDataIsRecome

Tells whether a skill brings the fallen back.

```lua
smtvv.skill_data.SkillBaseDataIsRecome(pData: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** boolean

In the game: `SkillBaseDataIsRecome({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleCommand`.

*From the game's own Blueprints that use it. Seen in the running game.*

### SkillBaseDataIsRecoveryType

Tells whether a skill heals or supports.

```lua
smtvv.skill_data.SkillBaseDataIsRecoveryType(pData: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** boolean

In the game: `SkillBaseDataIsRecoveryType({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### SkillBaseDataIsTargetAll

Tells whether a skill hits everyone on a side.

```lua
smtvv.skill_data.SkillBaseDataIsTargetAll(pData: SkillBaseData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | from `GetSkillBaseData` |

**Gives** boolean

In the game: `SkillBaseDataIsTargetAll({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `false` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BtlAI_DemiFiendNkmBase`, `BtlAI_SatanNkmAttrBase`, `BtlAI_e172`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### SkillBstToNormalBst

Always gives 0 in this version of the game.

```lua
smtvv.skill_data.SkillBstToNormalBst(skillBst: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `skillBst` | integer |  |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### SkillGetNKMWhisperVal

Always gives 0 in this version of the game.

```lua
smtvv.skill_data.SkillGetNKMWhisperVal(pData: SkillBaseData, whisperCount: integer, valType: E_SKILL_WHISPER_VAL_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | the attack |
| `whisperCount` | integer |  |
| `valType` | [E_SKILL_WHISPER_VAL_TYPE](enums.md#e_skill_whisper_val_type) |  |

**Gives** integer

> [!WARNING]
> It belongs to the skill growth of an earlier game, which this one does not have.

In the game: `SkillGetNKMWhisperVal({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### SkillGetWhisperVal

Always gives 0 in this version of the game.

```lua
smtvv.skill_data.SkillGetWhisperVal(pData: SkillBaseData, whisperCount: integer, valType: E_SKILL_WHISPER_VAL_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [SkillBaseData](structs.md#skillbasedata) | the attack |
| `whisperCount` | integer |  |
| `valType` | [E_SKILL_WHISPER_VAL_TYPE](enums.md#e_skill_whisper_val_type) |  |

**Gives** integer

> [!WARNING]
> It belongs to the skill growth of an earlier game, which this one does not have.

In the game: `SkillGetWhisperVal({m_AbsorbHPRate = 0, m_AbsorbMPRate = 0, m_ActVal = 100, …)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### SkillIDGetKind

Tells whether a number is a skill that is used, an automatic one or none.

```lua
smtvv.skill_data.SkillIDGetKind(ID: integer) -> E_SKILL_KIND
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the skill's number |

**Gives** [E_SKILL_KIND](enums.md#e_skill_kind)

In the game: `SkillIDGetKind(52)` gave `"E_SKILL_KIND_NORMAL"` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, among them `BattleAICommand`, `BPL_Camp`, `BPL_UICommon`, `WB_StatusSkillList`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### SkillIsMasicalAttack

Tells whether a skill is a magical attack.

```lua
smtvv.skill_data.SkillIsMasicalAttack(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the skill's number |

**Gives** boolean

In the game: `SkillIsMasicalAttack(52)` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### SkillIsPhysicalAttack

Tells whether a skill is a physical attack.

```lua
smtvv.skill_data.SkillIsPhysicalAttack(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the skill's number |

**Gives** boolean

In the game: `SkillIsPhysicalAttack(52)` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### SkillIsUseCamp

Tells whether a skill can be used outside a battle.

```lua
smtvv.skill_data.SkillIsUseCamp(InSkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSkillId` | integer | the skill's number |

**Gives** boolean

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### SkillMasterIsMasterOn

Tells whether the mark "mastered" of a skill is set. The camp's lists show an icon for it.

```lua
smtvv.skill_data.SkillMasterIsMasterOn(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the skill's number |

**Gives** boolean

In the game: `SkillMasterIsMasterOn(52)` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_UICommon`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*
