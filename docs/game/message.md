# The message window itself

`smtvv.message`, the game's `BPL_Message`, a Blueprint the game loads when it needs it.

A Blueprint. A mod that wants to say something uses [`ui_manager`](ui_manager.md).

| Function | What it does |
| --- | --- |
| [`CreateMessageWidget`](#createmessagewidget) | Gives the message window too: the game has just one. |
| [`DeleteMessageWidget`](#deletemessagewidget) | Does nothing in the retail game. |
| [`GetMessageWidget`](#getmessagewidget) | Gives the message window, a `WB_Message`. |

### CreateMessageWidget

Gives the message window too: the game has just one.

```lua
smtvv.message.CreateMessageWidget() -> MessWidget: WB_Message_C
```

**Gives** `MessWidget` (WB_Message_C)

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### DeleteMessageWidget

Does nothing in the retail game.

```lua
smtvv.message.DeleteMessageWidget(MessageWidget: WB_Message_C, IsAllDelete: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `MessageWidget` | WB_Message_C |  |
| `IsAllDelete` | boolean |  |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### GetMessageWidget

Gives the message window, a `WB_Message`.

```lua
smtvv.message.GetMessageWidget() -> Widget: WB_Message_C
```

**Gives** `Widget` (WB_Message_C)

**Called by** 2 functions of the game's Blueprints, in `BP_UIManager`, `BPL_Message`.

*From the game's own Blueprints that use it. Seen in the running game.*
