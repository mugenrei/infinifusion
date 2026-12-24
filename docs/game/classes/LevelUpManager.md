# Level ups

`/Script/Project.LevelUpManager`, a kind of `Object`.

Works out what happens after a battle to everybody who gained a level: stats, new skills, gifts. The Blueprint `BP_LvUpEvent_C` shows it, one after the other. An incense, a fusion and the Demon Haunt use it too. What a level brings is in [the rules of a level-up](../rules/level-up.md).

| Function | What it does |
| --- | --- |
| [`GetDataObj`](#getdataobj) | Gives the data its status window shows. |
| [`GetDevilID`](#getdevilid) | Gives the demon shown now. |
| [`GetDevilIDRelative`](#getdevilidrelative) | Gives one before or after it. |
| [`GetEmptySlotIndex`](#getemptyslotindex) | Gives a free place for a skill; below 0 if there is none. |
| [`GetExSkillID`](#getexskillid) | Gives the new skill. |
| [`GetGiftID`](#getgiftid) | Gives the gift; -1 for its Essence that you have already. |
| [`GetHeroBonusPointMargin`](#getherobonuspointmargin) | Gives how many points the protagonist can still take: 999 for each of five stats. |
| [`GetLearnableSkillNum`](#getlearnableskillnum) | Counts them. |
| [`GetLearningSkillID`](#getlearningskillid) | Gives the skill it learns now. |
| [`GetRemainingPoint`](#getremainingpoint) | Gives how many points are left to give. |
| [`GetSkillID`](#getskillid) | Gives the skill in one of its places; below 0 for the one it learns. |
| [`GetSkillSlotIndex`](#getskillslotindex) | Gives the place of a line in the status window. |
| [`GetUpLv`](#getuplv) | Gives how many levels the one shown gained. |
| [`GotoNextCharacter`](#gotonextcharacter) | Goes to the next one. |
| [`GrowUpAndCreateEventData`](#growupandcreateeventdata) | Raises the levels after a battle and lists who has something to show. |
| [`GrowUpAndCreateEventDataForCamp`](#growupandcreateeventdataforcamp) | The same for an item from the menu. |
| [`InitGardenResult`](#initgardenresult) | The same for the end of a visit to the Demon Haunt. |
| [`InitShowUpParam`](#initshowupparam) | Puts the stats back to what they were, to let them rise. |
| [`IsEnableGardenSkillExEvent`](#isenablegardenskillexevent) | Tells whether a visit to the Demon Haunt can bring a demon a new skill. |
| [`IsExistEvent`](#isexistevent) | Tells whether anybody is left to show. |
| [`IsExistNextCharacter`](#isexistnextcharacter) | Tells whether another one follows. |
| [`IsGiftDevilSoul`](#isgiftdevilsoul) | Tells whether the gift is its Essence. |
| [`IsHeroEvent`](#isheroevent) | Tells whether the protagonist is shown now. |
| [`IsSoulGiftAlreadyGot`](#issoulgiftalreadygot) | Tells whether you have that Essence already. |
| [`IsValidRelativeData`](#isvalidrelativedata) | Tells whether there is one. |
| [`LearnNextSkill`](#learnnextskill) | Puts the new skill into a place. |
| [`PlayerPointUp`](#playerpointup) | Adds the points the player gave to the protagonist's stats. |
| [`ReturnSkillDataToEventStart`](#returnskilldatatoeventstart) | Takes back what the player did with the skills. |
| [`SetTalkerName`](#settalkername) | Writes the demon's name into a message. |
| [`SkillDataOverride`](#skilldataoverride) | Takes over the skills as the player arranged them. |
| [`TryExSkillEventCreate`](#tryexskilleventcreate) | Looks whether the one shown finds a new skill by itself. [When, and which](../rules/level-up.md#a-new-skill-by-itself). |
| [`TryGiftEventCreateAndGetGiftItem`](#trygifteventcreateandgetgiftitem) | Looks whether the demon has a gift, and takes it. [The chances and the lists](../rules/level-up.md#a-gift). |
| [`TryLvUpEventCreate_ForUnite`](#trylvupeventcreate_forunite) | The same for a demon that was just made and has the experience for more levels. |
| [`TrySkillEventCreate`](#tryskilleventcreate) | Looks whether the one shown learns skills now. |
| [`UpdateSlotLookForSkillEvent`](#updateslotlookforskillevent) | Shows the new skill in the status window. |

### GetDataObj

Gives the data its status window shows.

```lua
GetDataObj() -> UIStatusCtrlDataObjResult
```

**Gives** UIStatusCtrlDataObjResult

**Called by** 20 functions of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDevilID

Gives the demon shown now.

```lua
GetDevilID() -> integer
```

**Gives** integer

**Called by** 9 functions of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDevilIDRelative

Gives one before or after it.

```lua
GetDevilIDRelative(relativePosition: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `relativePosition` | integer | how far: 1 for the next, -1 for the one before |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### GetEmptySlotIndex

Gives a free place for a skill; below 0 if there is none.

```lua
GetEmptySlotIndex() -> integer
```

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### GetExSkillID

Gives the new skill.

```lua
GetExSkillID() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*From the game's own Blueprints that use it.*

### GetGiftID

Gives the gift; -1 for its Essence that you have already.

```lua
GetGiftID() -> integer
```

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_LvUpEvent`.

*From the game's own Blueprints that use it.*

### GetHeroBonusPointMargin

Gives how many points the protagonist can still take: 999 for each of five stats.

```lua
GetHeroBonusPointMargin() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### GetLearnableSkillNum

Counts them.

```lua
GetLearnableSkillNum() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*From the game's own Blueprints that use it.*

### GetLearningSkillID

Gives the skill it learns now.

```lua
GetLearningSkillID() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetRemainingPoint

Gives how many points are left to give.

```lua
GetRemainingPoint() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSkillID

Gives the skill in one of its places; below 0 for the one it learns.

```lua
GetSkillID(Index: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the place |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSkillSlotIndex

Gives the place of a line in the status window.

```lua
GetSkillSlotIndex(totalIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `totalIndex` | integer | the line |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUpLv

Gives how many levels the one shown gained.

```lua
GetUpLv() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### GotoNextCharacter

Goes to the next one.

```lua
GotoNextCharacter() -> boolean
```

**Gives** false after the last

**Called by** 3 functions of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### GrowUpAndCreateEventData

Raises the levels after a battle and lists who has something to show.

```lua
GrowUpAndCreateEventData(ResultData: ResultData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ResultData` | [ResultData](../structs.md#resultdata) | the battle's result |

**Gives** whether there is anything to show

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### GrowUpAndCreateEventDataForCamp

The same for an item from the menu.

```lua
GrowUpAndCreateEventDataForCamp(NkmIndex: integer, upLv: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's number in the party |
| `upLv` | integer | how many levels |

**Gives** whether there is anything to show

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### InitGardenResult

The same for the end of a visit to the Demon Haunt.

```lua
InitGardenResult(NkmIndex: integer, in_UpParam: UIStatusDataUpParam, in_ExSkillEvent: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's number in the party |
| `in_UpParam` | [UIStatusDataUpParam](../structs.md#uistatusdataupparam) | what was added |
| `in_ExSkillEvent` | boolean | true if it can get a new skill by itself |

**Gives** whether there is anything to show

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### InitShowUpParam

Puts the stats back to what they were, to let them rise.

```lua
InitShowUpParam()
```

**Called by** 2 functions of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### IsEnableGardenSkillExEvent

Tells whether a visit to the Demon Haunt can bring a demon a new skill.

```lua
IsEnableGardenSkillExEvent(NkmIndex: integer, addRank: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's number in the party |
| `addRank` | integer | how many ranks above those for its level |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsExistEvent

Tells whether anybody is left to show.

```lua
IsExistEvent() -> boolean
```

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_LvUpEvent`.

*From the game's own Blueprints that use it.*

### IsExistNextCharacter

Tells whether another one follows.

```lua
IsExistNextCharacter() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*From the game's own Blueprints that use it.*

### IsGiftDevilSoul

Tells whether the gift is its Essence.

```lua
IsGiftDevilSoul() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### IsHeroEvent

Tells whether the protagonist is shown now.

```lua
IsHeroEvent() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### IsSoulGiftAlreadyGot

Tells whether you have that Essence already.

```lua
IsSoulGiftAlreadyGot() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### IsValidRelativeData

Tells whether there is one.

```lua
IsValidRelativeData(relativePosition: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `relativePosition` | integer | how far: 1 for the next, -1 for the one before |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### LearnNextSkill

Puts the new skill into a place.

```lua
LearnNextSkill(destIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `destIndex` | integer | the place; below 0 to do without it |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### PlayerPointUp

Adds the points the player gave to the protagonist's stats.

```lua
PlayerPointUp(addParam: AbilData) -> addParam: AbilData
```

| Takes | Type | |
| --- | --- | --- |
| `addParam` | [AbilData](../structs.md#abildata) | the points for each stat |

**Gives** `addParam` ([AbilData](../structs.md#abildata))

**Called by** 2 functions of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### ReturnSkillDataToEventStart

Takes back what the player did with the skills.

```lua
ReturnSkillDataToEventStart()
```

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### SetTalkerName

Writes the demon's name into a message.

```lua
SetTalkerName(ScriptMessageAsset: ScriptMessageAsset, MessageLabel: name, DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ScriptMessageAsset` | ScriptMessageAsset | the texts |
| `MessageLabel` | name | the message |
| `DevilID` | integer | the demon |

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### SkillDataOverride

Takes over the skills as the player arranged them.

```lua
SkillDataOverride()
```

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### TryExSkillEventCreate

Looks whether the one shown finds a new skill by itself. [When, and which](../rules/level-up.md#a-new-skill-by-itself).

```lua
TryExSkillEventCreate(addRank: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `addRank` | integer | how many ranks above those for its level: 0 at a level-up |

**Gives** boolean

**Called by** 6 functions of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### TryGiftEventCreateAndGetGiftItem

Looks whether the demon has a gift, and takes it. [The chances and the lists](../rules/level-up.md#a-gift).

```lua
TryGiftEventCreateAndGetGiftItem() -> boolean
```

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_LvUpEvent`.

*From the game's own Blueprints that use it.*

### TryLvUpEventCreate_ForUnite

The same for a demon that was just made and has the experience for more levels.

```lua
TryLvUpEventCreate_ForUnite(NkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's number in the party |

**Gives** whether there is anything to show

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### TrySkillEventCreate

Looks whether the one shown learns skills now.

```lua
TrySkillEventCreate() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateSlotLookForSkillEvent

Shows the new skill in the status window.

```lua
UpdateSlotLookForSkillEvent()
```

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_CtrlData` | UIStatusCtrlDataObjResult | who the screens of a level go through |  |
