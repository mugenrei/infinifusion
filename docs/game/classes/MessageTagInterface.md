# What a text must be able to do

`/Script/Project.MessageTagInterface`, a kind of `Interface`.

Texts with places to fill, such as a name or a number, answer these.

| Function | What it does |
| --- | --- |
| [`BuildText`](#buildtext) | Puts the text together. |
| [`GetValueParam`](#getvalueparam) | Gives the number of a place. |
| [`SetItemHelpItemId`](#setitemhelpitemid) | Says which item the text explains. |
| [`SetProgramValue`](#setprogramvalue) | Fills a place with a text. |
| [`SetProgramValueNum`](#setprogramvaluenum) | Fills a place with a number. |
| [`SetScriptMessageByID`](#setscriptmessagebyid) | Shows a message by its number. |
| [`SetScriptMessageByLabel`](#setscriptmessagebylabel) | Shows a message by its label. |
| [`SetSkillHelpSkillId`](#setskillhelpskillid) | Says which skill the text explains. |
| [`SetValueParam`](#setvalueparam) | Keeps a number for a place. |

### BuildText

Puts the text together.

```lua
BuildText()
```

**Called by** 25 functions of the game's Blueprints, among them `WB_NameEntry`, `WB_BtlListMenuPart`, `WB_BtlMessage`, `WB_StatusSkillList`.

*Only from its name and types: a guess.*

### GetValueParam

Gives the number of a place.

```lua
GetValueParam(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `WB_DialogSelect`, `WB_MsgSelect`.

*Only from its name and types: a guess.*

### SetItemHelpItemId

Says which item the text explains.

```lua
SetItemHelpItemId(InItemId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InItemId` | integer | the item |

**Called by** 1 function of the game's Blueprints, in `WB_CommonHelpWindow`.

*Only from its name and types: a guess.*

### SetProgramValue

Fills a place with a text.

```lua
SetProgramValue(InIndex: integer, InValue: string)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InValue` | string | the text |

**Called by** 6 functions of the game's Blueprints, among them `WB_NameEntry`, `WB_BtlMessage`, `WB_CommonHelpWindow`, `WB_DialogWindow`.

*Only from its name and types: a guess.*

### SetProgramValueNum

Fills a place with a number.

```lua
SetProgramValueNum(InIndex: integer, InNumber: integer, InFigure: integer, bInZeroFill: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InNumber` | integer | the number |
| `InFigure` | integer | how many digits |
| `bInZeroFill` | boolean | true to fill up with zeros |

**Called by** 1 function of the game's Blueprints, in `WB_BtlMessage`.

*Only from its name and types: a guess.*

### SetScriptMessageByID

Shows a message by its number.

```lua
SetScriptMessageByID(InAsset: ScriptMessageAsset, InMessageId: integer, bBuildText: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InAsset` | ScriptMessageAsset | the messages |
| `InMessageId` | integer | the message |
| `bBuildText` | boolean | true to put the text together at once |

**Called by** 32 functions of the game's Blueprints, among them `WB_BtlMessage`, `WB_CampHelpList`, `WB_Quest2`, `WB_QuestSlot2`.

*Read in its code.*

### SetScriptMessageByLabel

Shows a message by its label.

```lua
SetScriptMessageByLabel(InAsset: ScriptMessageAsset, InMessageLabel: name, bBuildText: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InAsset` | ScriptMessageAsset | the messages |
| `InMessageLabel` | name | the label |
| `bBuildText` | boolean | true to put the text together at once |

**Called by** 41 functions of the game's Blueprints, among them `WB_NameEntry`, `WB_BtlListMenuPart`, `WB_BtlMessage`, `WB_StatusSkillList`.

*Only from its name and types: a guess.*

### SetSkillHelpSkillId

Says which skill the text explains.

```lua
SetSkillHelpSkillId(InSkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InSkillId` | integer | the skill |

**Called by** 1 function of the game's Blueprints, in `WB_CommonHelpWindow`.

*Only from its name and types: a guess.*

### SetValueParam

Keeps a number for a place.

```lua
SetValueParam(InIndex: integer, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `Value` | integer | the number |

**Called by** 19 functions of the game's Blueprints, among them `WB_BtlListMenuPart`, `WB_BtlMessage`, `WB_StatusSkillList`, `WB_CampItemList`.

*Only from its name and types: a guess.*
