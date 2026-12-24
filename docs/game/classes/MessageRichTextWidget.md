# The text of a message

`/Script/Project.MessageRichTextWidget`, a kind of `AtRichText`.

Writes a message letter by letter, page by page. It is the text in every window where somebody speaks.

| Function | What it does |
| --- | --- |
| [`GetCurrentPageData`](#getcurrentpagedata) | Gives the page: its text, who speaks and more. |
| [`GetTextEndOffset`](#gettextendoffset) | Gives where the text ends; the sign for "next" stands there. |
| [`GetVoiceName`](#getvoicename) | Gives the name of the voice that belongs to a message. |
| [`IsMessageCompleted`](#ismessagecompleted) | Tells whether this is the last page. |
| [`IsNextPage`](#isnextpage) | Tells whether there is another page. |
| [`IsPageCompleted`](#ispagecompleted) | Tells whether the page is written. |
| [`IsVoicePlayEnd`](#isvoiceplayend) | Tells whether a page without a voice has been there long enough for its length. |
| [`RevealPageText`](#revealpagetext) | Shows the whole page at once. |
| [`SetDecorator`](#setdecorator) | Prepares pictures and colours in the text. |
| [`SetRevealPerSecond`](#setrevealpersecond) | Sets how fast it writes. |
| [`TickMessage`](#tickmessage) | Writes on. |
| [`ToNextPage`](#tonextpage) | Goes to it. |

### GetCurrentPageData

Gives the page: its text, who speaks and more.

```lua
GetCurrentPageData() -> ScriptMessagePageData
```

**Gives** [ScriptMessagePageData](../structs.md#scriptmessagepagedata)

**Called by** 3 functions of the game's Blueprints, in `WB_Message_Base`, `WB_MsgWindow`.

*Read in its code. From the game's own Blueprints that use it.*

### GetTextEndOffset

Gives where the text ends; the sign for "next" stands there.

```lua
GetTextEndOffset() -> Vector2D
```

**Gives** [Vector2D](../engine/values.md#vector2d)

**Called by** 1 function of the game's Blueprints, in `WB_MsgWindow`.

*Read in its code. From the game's own Blueprints that use it.*

### GetVoiceName

Gives the name of the voice that belongs to a message.

```lua
GetVoiceName(InScriptMessage: ScriptMessageAsset, InMessageId: integer) -> string
```

| Takes | Type | |
| --- | --- | --- |
| `InScriptMessage` | ScriptMessageAsset | the messages |
| `InMessageId` | integer | the number of one |

**Gives** string

**Called by** 2 functions of the game's Blueprints, in `WB_Message_Base`, `WB_MsgWindow`.

*From the game's own Blueprints that use it.*

### IsMessageCompleted

Tells whether this is the last page.

```lua
IsMessageCompleted() -> boolean
```

**Gives** boolean

**Called by** 5 functions of the game's Blueprints, in `WB_Message_Base`, `WB_MsgWindow`.

*Read in its code. From the game's own Blueprints that use it.*

### IsNextPage

Tells whether there is another page.

```lua
IsNextPage() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `WB_Message_Base`.

*Read in its code. From the game's own Blueprints that use it.*

### IsPageCompleted

Tells whether the page is written.

```lua
IsPageCompleted() -> boolean
```

**Gives** boolean

**Called by** 5 functions of the game's Blueprints, in `WB_Message_Base`, `WB_MsgWindow`.

*Read in its code. From the game's own Blueprints that use it.*

### IsVoicePlayEnd

Tells whether a page without a voice has been there long enough for its length.

```lua
IsVoicePlayEnd(VoiceTime: number) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `VoiceTime` | number | how long it has been there |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `WB_Message_Base`.

*Read in its code. From the game's own Blueprints that use it.*

### RevealPageText

Shows the whole page at once.

```lua
RevealPageText()
```

**Called by** 33 functions of the game's Blueprints, among them `WB_Quest2`, `WB_MultiLineRichText`, `WB_CommonHelpWindow`, `WB_DialogSelect`.

*Read in its code. From the game's own Blueprints that use it.*

### SetDecorator

Prepares pictures and colours in the text.

```lua
SetDecorator() -> boolean
```

**Gives** boolean

**Called by** 7 functions of the game's Blueprints, among them `WB_MultiLineRichText`, `WB_CommonHelpWindow`, `WB_Message_Base`, `WB_MsgWindow`.

*From the game's own Blueprints that use it.*

### SetRevealPerSecond

Sets how fast it writes.

```lua
SetRevealPerSecond(InTime: number) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InTime` | number | letters in a second |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `WB_MsgWindow`.

*Read in its code. From the game's own Blueprints that use it.*

### TickMessage

Writes on.

```lua
TickMessage(DeltaTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaTime` | number | seconds since the last picture |

**Called by** 1 function of the game's Blueprints, in `BP_MsgCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ToNextPage

Goes to it.

```lua
ToNextPage()
```

**Called by** 2 functions of the game's Blueprints, in `WB_Message_Base`, `WB_MsgWindow`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `RevealPerSecond` | number | how many letters appear in a second |  |
| `InitialScriptMessageAsset` | ScriptMessageAsset | the text it shows at first: the asset, the message and the page |  |
| `InitialMessageLabel` | name | the text it shows at first: the asset, the message and the page |  |
| `InitialPageIndex` | integer | the text it shows at first: the asset, the message and the page |  |
| `ScriptMessageAsset` | ScriptMessageAsset | where its texts come from now |  |
