# The status screen

`smtvv.chara_status_object`, the game's `BPL_CharaStatusObject`.

Texts and small answers for the screen that shows a demon or the player.

| Function | What it does |
| --- | --- |
| [`AddViewSlaveLocationBP`](#addviewslavelocationbp) | Loads pictures as if the camera also stood somewhere else. |
| [`ConvertResistancesBadIndex2Index`](#convertresistancesbadindex2index) | Tells an ailment's place in the list of resistances. |
| [`GetConditionText`](#getconditiontext) | Gives the text of a state in battle. |
| [`GetDevilProfile`](#getdevilprofile) | Gives the text about a demon. |
| [`GetDevilSpawnAreaText`](#getdevilspawnareatext) | Tells where a demon is found, as the screen shows it. |
| [`GetPlayerFullName`](#getplayerfullname) | Tells the player's whole name. |
| [`GetPlayerName`](#getplayername) | Tells the player's first name. |
| [`GetPlayerProfile`](#getplayerprofile) | Gives the text about the player, by the story so far. |
| [`GetResistancesBadIconID`](#getresistancesbadiconid) | Tells the icon of an ailment on the screen. |
| [`GetResistancesBadText`](#getresistancesbadtext) | Gives the word for a resistance to an ailment. |
| [`GetSkillNameText`](#getskillnametext) | Gives a skill's name as the screen shows it, with how often it was raised. |
| [`GetSpawnDelayForCharaChanger2DBase`](#getspawndelayforcharachanger2dbase) | How long the screen's model waits before it appears: always 0 in the retail game. |
| [`GetSpawnEarlyDelayForCharaChanger2DBase`](#getspawnearlydelayforcharachanger2dbase) | How long the screen's model waits before it is made: always 0 in the retail game. |
| [`IsCompleteLoadTexture`](#iscompleteloadtexture) | Tells whether the model's pictures are loaded at full size. |
| [`IsMagatsuhiSkillSlot`](#ismagatsuhiskillslot) | Tells whether a line of the screen is a Magatsuhi skill. |
| [`IsSlotAnimSimpleType`](#isslotanimsimpletype) | Tells whether a line of the screen appears in the simple way. |
| [`IsSlotItem`](#isslotitem) | Tells whether a line of the screen is an item. |
| [`IsSlotTitle`](#isslottitle) | Tells whether a line of the screen is a title. |
| [`PreStreamStatusModelTexture`](#prestreamstatusmodeltexture) | Loads the model's pictures at full size before it is shown. |
| [`ReleaseResidentStreamingTexture`](#releaseresidentstreamingtexture) | Lets the model's pictures go again. |
| [`SetBiographyText`](#setbiographytext) | Writes the text about a demon into the lines of the screen. |
| [`Test_LogStatus`](#test_logstatus) | A help for the makers; it does nothing in the retail game. |

### AddViewSlaveLocationBP

Loads pictures as if the camera also stood somewhere else.

```lua
smtvv.chara_status_object.AddViewSlaveLocationBP(SlaveLocation: Vector, BoostFactor: number, bOverrideLocation: boolean, Duration: number)
```

| Takes | Type | |
| --- | --- | --- |
| `SlaveLocation` | [Vector](engine/values.md#vector) | the place |
| `BoostFactor` | number | how much more it counts than usual |
| `bOverrideLocation` | boolean | true counts only that place |
| `Duration` | number | the seconds |

**Called by** 1 function of the game's Blueprints, in `BP_CharaChanger_2DBase`.

*From the game's own Blueprints that use it.*

### ConvertResistancesBadIndex2Index

Tells an ailment's place in the list of resistances.

```lua
smtvv.chara_status_object.ConvertResistancesBadIndex2Index(resistancesBadIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `resistancesBadIndex` | integer | the ailment's place on the screen, 0 to 5 |

**Gives** integer

In the game: `ConvertResistancesBadIndex2Index(1)` gave `20` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_CharaStatus`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetConditionText

Gives the text of a state in battle.

```lua
smtvv.chara_status_object.GetConditionText(conditionMessage: ScriptMessageAsset, textID: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `conditionMessage` | ScriptMessageAsset | the message file of the states |
| `textID` | integer | the message's number in it |

**Gives** text

**Called by** 1 function of the game's Blueprints, in `WB_CharaStatus`.

*From the game's own Blueprints that use it.*

### GetDevilProfile

Gives the text about a demon.

```lua
smtvv.chara_status_object.GetDevilProfile(DevilID: integer, StatusMessage: ScriptMessageAsset, DevilProfile: ScriptMessageAsset) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `StatusMessage` | ScriptMessageAsset | the message file of the status screen |
| `DevilProfile` | ScriptMessageAsset | the message file `DevilProfile` |

**Gives** text

**Called by** no Blueprint of the game.

*Read in its code.*

### GetDevilSpawnAreaText

Tells where a demon is found, as the screen shows it.

```lua
smtvv.chara_status_object.GetDevilSpawnAreaText(DevilID: integer, isTop: boolean, mapAreaMessage: ScriptMessageAsset) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `isTop` | boolean | true for the first line, false for the second |
| `mapAreaMessage` | ScriptMessageAsset | the message file of the places' names |

**Gives** text

**Called by** 1 function of the game's Blueprints, in `WB_CharaStatus`.

*From the game's own Blueprints that use it.*

### GetPlayerFullName

Tells the player's whole name.

```lua
smtvv.chara_status_object.GetPlayerFullName() -> text
```

**Gives** text

**Called by** 2 functions of the game's Blueprints, in `WB_CharaStatus`, `WB_DebugBattleSaveData`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetPlayerName

Tells the player's first name.

```lua
smtvv.chara_status_object.GetPlayerName() -> text
```

**Gives** text

**Called by** 8 functions of the game's Blueprints, among them `BP_StatusUICtrl`, `WB_CharaStatus`, `BP_LvUpEvent`, `WB_ResultTop`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetPlayerProfile

Gives the text about the player, by the story so far.

```lua
smtvv.chara_status_object.GetPlayerProfile(profile: ScriptMessageAsset) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `profile` | ScriptMessageAsset | the message file `DevilProfile` |

**Gives** text

**Called by** no Blueprint of the game.

*Read in its code.*

### GetResistancesBadIconID

Tells the icon of an ailment on the screen.

```lua
smtvv.chara_status_object.GetResistancesBadIconID(resistancesBadIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `resistancesBadIndex` | integer | the ailment's place on the screen, 0 to 5 |

**Gives** integer

In the game: `GetResistancesBadIconID(1)` gave `27` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_CharaStatus`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetResistancesBadText

Gives the word for a resistance to an ailment.

```lua
smtvv.chara_status_object.GetResistancesBadText(Type: E_DEFENCE_RESISTANCE, IsLast: boolean, StatusMessage: ScriptMessageAsset) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_DEFENCE_RESISTANCE](enums.md#e_defence_resistance) | the resistance |
| `IsLast` | boolean | true for the last one of a line |
| `StatusMessage` | ScriptMessageAsset | the message file of the status screen |

**Gives** text

**Called by** 1 function of the game's Blueprints, in `WB_CharaStatus`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSkillNameText

Gives a skill's name as the screen shows it, with how often it was raised.

```lua
smtvv.chara_status_object.GetSkillNameText(SkillId: integer, addNum: integer, systemMessage: ScriptMessageAsset) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |
| `addNum` | integer | how often it was raised |
| `systemMessage` | ScriptMessageAsset | the message file `SystemMess` |

**Gives** text

**Called by** 1 function of the game's Blueprints, in `WB_CharaStatus`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSpawnDelayForCharaChanger2DBase

How long the screen's model waits before it appears: always 0 in the retail game.

```lua
smtvv.chara_status_object.GetSpawnDelayForCharaChanger2DBase(stepNum: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `stepNum` | integer | not used |

**Gives** integer

In the game: `GetSpawnDelayForCharaChanger2DBase(1)` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_CharaChanger_2DBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetSpawnEarlyDelayForCharaChanger2DBase

How long the screen's model waits before it is made: always 0 in the retail game.

```lua
smtvv.chara_status_object.GetSpawnEarlyDelayForCharaChanger2DBase(stepNum: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `stepNum` | integer | not used |

**Gives** integer

In the game: `GetSpawnEarlyDelayForCharaChanger2DBase(1)` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_CharaChanger_2DBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsCompleteLoadTexture

Tells whether the model's pictures are loaded at full size.

```lua
smtvv.chara_status_object.IsCompleteLoadTexture(CustomPawn: CustomPawn) -> boolean, CustomPawn: CustomPawn
```

| Takes | Type | |
| --- | --- | --- |
| `CustomPawn` | CustomPawn | the model |

**Gives** boolean, `CustomPawn` (CustomPawn)

**Called by** no Blueprint of the game.

*Read in its code.*

### IsMagatsuhiSkillSlot

Tells whether a line of the screen is a Magatsuhi skill.

```lua
smtvv.chara_status_object.IsMagatsuhiSkillSlot(slotData: UIStatusSlotItemData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `slotData` | [UIStatusSlotItemData](structs.md#uistatusslotitemdata) | the line |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `WB_CharaStatus`.

*Read in its code. From the game's own Blueprints that use it.*

### IsSlotAnimSimpleType

Tells whether a line of the screen appears in the simple way.

```lua
smtvv.chara_status_object.IsSlotAnimSimpleType(Type: E_UI_STATUS_SLOT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_UI_STATUS_SLOT](enums.md#e_ui_status_slot) | the kind of line |

**Gives** boolean

In the game: `IsSlotAnimSimpleType("E_UI_STATUS_SLOT_TITLE_BTL_CONDITION")` gave `true` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_CharaStatus`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsSlotItem

Tells whether a line of the screen is an item.

```lua
smtvv.chara_status_object.IsSlotItem(Type: E_UI_STATUS_SLOT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_UI_STATUS_SLOT](enums.md#e_ui_status_slot) | the kind of line |

**Gives** boolean

In the game: `IsSlotItem("E_UI_STATUS_SLOT_TITLE_BTL_CONDITION")` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_CharaStatus`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsSlotTitle

Tells whether a line of the screen is a title.

```lua
smtvv.chara_status_object.IsSlotTitle(Type: E_UI_STATUS_SLOT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_UI_STATUS_SLOT](enums.md#e_ui_status_slot) | the kind of line |

**Gives** boolean

In the game: `IsSlotTitle("E_UI_STATUS_SLOT_TITLE_BTL_CONDITION")` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_CharaStatus`.

*From the game's own Blueprints that use it. Seen in the running game.*

### PreStreamStatusModelTexture

Loads the model's pictures at full size before it is shown.

```lua
smtvv.chara_status_object.PreStreamStatusModelTexture(CustomPawn: CustomPawn, second: number) -> CustomPawn: CustomPawn
```

| Takes | Type | |
| --- | --- | --- |
| `CustomPawn` | CustomPawn | the model |
| `second` | number | for how many seconds they stay |

**Gives** `CustomPawn` (CustomPawn)

**Called by** no Blueprint of the game.

*Read in its code.*

### ReleaseResidentStreamingTexture

Lets the model's pictures go again.

```lua
smtvv.chara_status_object.ReleaseResidentStreamingTexture(CustomPawn: CustomPawn) -> CustomPawn: CustomPawn
```

| Takes | Type | |
| --- | --- | --- |
| `CustomPawn` | CustomPawn | the model |

**Gives** `CustomPawn` (CustomPawn)

**Called by** 1 function of the game's Blueprints, in `BP_CharaChanger_2DBase`.

*Read in its code. From the game's own Blueprints that use it.*

### SetBiographyText

Writes the text about a demon into the lines of the screen.

```lua
smtvv.chara_status_object.SetBiographyText(textArr: list of TextBlock, DevilID: integer, StatusMessage: ScriptMessageAsset, DevilProfile: ScriptMessageAsset, Offset: integer) -> newOffset: integer, scrollBarRate: number, rowMax: integer
```

| Takes | Type | |
| --- | --- | --- |
| `textArr` | list of TextBlock | the lines |
| `DevilID` | integer | the kind of demon, by its number |
| `StatusMessage` | ScriptMessageAsset | the message file of the status screen |
| `DevilProfile` | ScriptMessageAsset | the message file `DevilProfile` |
| `Offset` | integer | how far it is scrolled |

**Gives** how far it is scrolled now, how far that is of the whole, and how many lines there are

**Called by** 1 function of the game's Blueprints, in `WB_CharaStatus`.

*From the game's own Blueprints that use it.*

### Test_LogStatus

A help for the makers; it does nothing in the retail game.

```lua
smtvv.chara_status_object.Test_LogStatus(dataObj: UIStatusCtrlDataObjBase)
```

| Takes | Type | |
| --- | --- | --- |
| `dataObj` | UIStatusCtrlDataObjBase |  |

**Called by** 3 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code.*
