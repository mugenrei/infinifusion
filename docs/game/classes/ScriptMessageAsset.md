# A file of messages

`/Script/Project.ScriptMessageAsset`, a kind of `Object`.

The game's texts lie in these. A mod changes them with [`smtvv.script_message`](../../TEXT-SERVICES.md).

| Function | What it does |
| --- | --- |
| [`GetMessageIdByLabel`](#getmessageidbylabel) | Gives the number of a label. |
| [`GetTextByLabel`](#gettextbylabel) | Gives the text of a label. |
| [`SetCharaNameByID`](#setcharanamebyid) | Lets somebody else be the speaker, by the number of a name. |
| [`SetCharaNameByLabel`](#setcharanamebylabel) | Lets somebody else be the speaker, by the label of a name. |

### GetMessageIdByLabel

Gives the number of a label.

```lua
GetMessageIdByLabel(InMessageLabel: name) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMessageLabel` | name | the label |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `WB_TutorialWindow2`.

*From the game's own Blueprints that use it.*

### GetTextByLabel

Gives the text of a label.

```lua
GetTextByLabel(MessageLabel: name) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `MessageLabel` | name | the label |

**Gives** text

**Called by** 36 functions of the game's Blueprints, among them `WB_CharaStatus`, `BP_NameEntry`, `BP_TokyoMap_PlaceChange`, `MEH_LargeMapPlace`.

*From the game's own Blueprints that use it.*

### SetCharaNameByID

Lets somebody else be the speaker, by the number of a name.

```lua
SetCharaNameByID(CharaNameIndex: integer, MessageID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `CharaNameIndex` | integer | which of the speakers |
| `MessageID` | integer | the name's number |

**Called by** 2 functions of the game's Blueprints, in `BP_GardenTalk`.

*From the game's own Blueprints that use it.*

### SetCharaNameByLabel

Lets somebody else be the speaker, by the label of a name.

```lua
SetCharaNameByLabel(CharaNameIndex: integer, MessageLabel: name)
```

| Takes | Type | |
| --- | --- | --- |
| `CharaNameIndex` | integer | which of the speakers |
| `MessageLabel` | name | the label |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `Messages` | list of [ScriptMessage](../structs.md#scriptmessage) | its messages: a label and its pages. Change them with `smtvv.script_message` | `BP_EventBase`, `BP_EventKeyFree`, `BP_EventLipSync`, `BP_EventMiman` and 15 more |
