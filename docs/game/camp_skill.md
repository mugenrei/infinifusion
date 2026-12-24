# Skills in the menu

`smtvv.camp_skill`, the game's `BPL_CampSkill`.

Which skills can be used in the menu, and what they do there. Somebody is named by a place and a sign for whether it is the player.

| Function | What it does |
| --- | --- |
| [`CampSkill_GetUsedCharData`](#campskill_getusedchardata) | Lists the ones a skill would do something for. |
| [`CampSkill_IsAllEffect`](#campskill_isalleffect) | Tells whether a skill works on the whole party. |
| [`CampSkill_IsCureSkill`](#campskill_iscureskill) | Tells whether a skill heals. |
| [`CampSkill_IsUseSkill`](#campskill_isuseskill) | Tells whether somebody can use a skill now: enough MP, and it would do something for somebody. |
| [`CampSkill_Used`](#campskill_used) | Uses a skill on somebody and takes the MP, or tells what it would do. |
| [`CampSkill_UsedAll`](#campskill_usedall) | Uses a skill on the whole party, or tells whether it would do anything. |
| [`CampSkill_UsedNonCost`](#campskill_usednoncost) | Uses a skill on somebody without taking MP, or tells what it would do. |
| [`CanBeUseSkillByScene`](#canbeuseskillbyscene) | Tells whether the scene allows a skill in the menu. |
| [`ExpenditureMp`](#expendituremp) | Takes the MP a skill costs. |

### CampSkill_GetUsedCharData

Lists the ones a skill would do something for.

```lua
smtvv.camp_skill.CampSkill_GetUsedCharData(actCharaData: CampCommonCharaData, SkillId: integer) -> list of CampCommonCharaData
```

| Takes | Type | |
| --- | --- | --- |
| `actCharaData` | [CampCommonCharaData](structs.md#campcommoncharadata) | who uses it |
| `SkillId` | integer | the skill's number |

**Gives** list of [CampCommonCharaData](structs.md#campcommoncharadata)

**Called by** no Blueprint of the game.

*Read in its code.*

### CampSkill_IsAllEffect

Tells whether a skill works on the whole party.

```lua
smtvv.camp_skill.CampSkill_IsAllEffect(SkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |

**Gives** boolean

In the game: `CampSkill_IsAllEffect(52)` gave `false` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CampSkill_IsCureSkill

Tells whether a skill heals.

```lua
smtvv.camp_skill.CampSkill_IsCureSkill(SkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |

**Gives** boolean

In the game: `CampSkill_IsCureSkill(52)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CampSkill_IsUseSkill

Tells whether somebody can use a skill now: enough MP, and it would do something for somebody.

```lua
smtvv.camp_skill.CampSkill_IsUseSkill(actCharaData: CampCommonCharaData, SkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `actCharaData` | [CampCommonCharaData](structs.md#campcommoncharadata) | who uses it |
| `SkillId` | integer | the skill's number |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### CampSkill_Used

Uses a skill on somebody and takes the MP, or tells what it would do.

```lua
smtvv.camp_skill.CampSkill_Used(actCharaData: CampCommonCharaData, tarCharaData: CampCommonCharaData, SkillId: integer, isCheck: boolean) -> CampSkilResult
```

| Takes | Type | |
| --- | --- | --- |
| `actCharaData` | [CampCommonCharaData](structs.md#campcommoncharadata) | who uses it |
| `tarCharaData` | [CampCommonCharaData](structs.md#campcommoncharadata) | for whom it is |
| `SkillId` | integer | the skill's number |
| `isCheck` | boolean | true only tells |

**Gives** [CampSkilResult](structs.md#campskilresult)

**Called by** no Blueprint of the game.

*Read in its code.*

### CampSkill_UsedAll

Uses a skill on the whole party, or tells whether it would do anything.

```lua
smtvv.camp_skill.CampSkill_UsedAll(actCharaData: CampCommonCharaData, SkillId: integer, isCheck: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `actCharaData` | [CampCommonCharaData](structs.md#campcommoncharadata) | who uses it |
| `SkillId` | integer | the skill's number |
| `isCheck` | boolean | true only tells |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### CampSkill_UsedNonCost

Uses a skill on somebody without taking MP, or tells what it would do.

```lua
smtvv.camp_skill.CampSkill_UsedNonCost(actCharaData: CampCommonCharaData, tarCharaData: CampCommonCharaData, SkillId: integer, IsCalcOnly: boolean) -> CampSkilResult
```

| Takes | Type | |
| --- | --- | --- |
| `actCharaData` | [CampCommonCharaData](structs.md#campcommoncharadata) | who uses it |
| `tarCharaData` | [CampCommonCharaData](structs.md#campcommoncharadata) | for whom it is |
| `SkillId` | integer | the skill's number |
| `IsCalcOnly` | boolean | true only tells |

**Gives** [CampSkilResult](structs.md#campskilresult)

**Called by** no Blueprint of the game.

*Read in its code.*

### CanBeUseSkillByScene

Tells whether the scene allows a skill in the menu.

```lua
smtvv.camp_skill.CanBeUseSkillByScene(InSkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSkillId` | integer | the skill's number |

**Gives** boolean

In the game: `CanBeUseSkillByScene(52)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### ExpenditureMp

Takes the MP a skill costs.

```lua
smtvv.camp_skill.ExpenditureMp(actCharaData: CampCommonCharaData, SkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `actCharaData` | [CampCommonCharaData](structs.md#campcommoncharadata) | who uses it |
| `SkillId` | integer | the skill's number |

**Called by** no Blueprint of the game.

*Read in its code.*
