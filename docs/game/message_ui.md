# Reading message files

`smtvv.message_ui`, the game's `MessageUI`.

| Function | What it does |
| --- | --- |
| [`GetMessageDataFromId`](#getmessagedatafromid) | Gives a message out of a message file by its number. |
| [`GetMessageDataFromLabel`](#getmessagedatafromlabel) | Gives a message out of a message file by its label. |

### GetMessageDataFromId

Gives a message out of a message file by its number.

```lua
smtvv.message_ui.GetMessageDataFromId(pScriptMessage: ScriptMessageAsset, MessageID: integer) -> MessageData
```

| Takes | Type | |
| --- | --- | --- |
| `pScriptMessage` | ScriptMessageAsset | the file, such as `SystemMess` |
| `MessageID` | integer | the number |

**Gives** [MessageData](structs.md#messagedata)

**Called by** 5 functions of the game's Blueprints, in `BP_FacilityMsgCtrlBase`, `WB_Message_Base`, `WB_Message_Select`, `WB_MsgWindow`.

*From the game's own Blueprints that use it.*

### GetMessageDataFromLabel

Gives a message out of a message file by its label.

```lua
smtvv.message_ui.GetMessageDataFromLabel(pScriptMessage: ScriptMessageAsset, Label: name) -> MessageData
```

| Takes | Type | |
| --- | --- | --- |
| `pScriptMessage` | ScriptMessageAsset | the file, such as `SystemMess` |
| `Label` | name | the label |

**Gives** [MessageData](structs.md#messagedata)

**Called by** 17 functions of the game's Blueprints, among them `BP_FacilityMenuCtrlBase`, `BP_FacilityMsgCtrlBase`, `BP_GardenTalk`, `BP_LvUpEvent`.

*From the game's own Blueprints that use it.*
