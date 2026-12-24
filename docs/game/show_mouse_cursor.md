# Showing the mouse pointer

`smtvv.show_mouse_cursor`, the game's `BPL_ShowMouseCursor`.

Every part of the game that shows or hides the pointer puts its wish on a pile under its own name, and takes it off when it ends. The wish on top counts.

| Function | What it does |
| --- | --- |
| [`CallCloseDebugMenu_ShowMouseCursor`](#callclosedebugmenu_showmousecursor) | A help for the makers; it does nothing in the retail game. |
| [`CallOpenDebugMenu_ShowMouseCursor`](#callopendebugmenu_showmousecursor) | A help for the makers; it does nothing in the retail game. |
| [`LogShowMouseCursorStack`](#logshowmousecursorstack) | Writes the pile into the makers' log. |
| [`PeekShowMouseCursor`](#peekshowmousecursor) | Tells the wish on top of the pile. |
| [`PopShowMouseCursor`](#popshowmousecursor) | Takes a wish off the pile. |
| [`PushShowMouseCursor`](#pushshowmousecursor) | Puts a wish on the pile. |
| [`ResetMouseCursorBasePosition`](#resetmousecursorbaseposition) | Counts the pointer's movement from where it is now. |
| [`SetForceShowMouseCursor`](#setforceshowmousecursor) | Shows the pointer whatever the player uses, as when they type the name. |
| [`SetTopShowMouseCursor`](#settopshowmousecursor) | Changes the wish on top of the pile. |
| [`UpdateShowMouseCursor`](#updateshowmousecursor) | Shows or hides the pointer again by the pile. |

### CallCloseDebugMenu_ShowMouseCursor

A help for the makers; it does nothing in the retail game.

```lua
smtvv.show_mouse_cursor.CallCloseDebugMenu_ShowMouseCursor()
```

**Called by** 1 function of the game's Blueprints, in `BP_DebugMenuUI`.

*Read in its code.*

### CallOpenDebugMenu_ShowMouseCursor

A help for the makers; it does nothing in the retail game.

```lua
smtvv.show_mouse_cursor.CallOpenDebugMenu_ShowMouseCursor()
```

**Called by** 1 function of the game's Blueprints, in `BP_DebugMenuUI`.

*Read in its code.*

### LogShowMouseCursorStack

Writes the pile into the makers' log.

```lua
smtvv.show_mouse_cursor.LogShowMouseCursorStack()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIDebug_LogShowMouseCursor`.

*Read in its code. From the game's own Blueprints that use it.*

### PeekShowMouseCursor

Tells the wish on top of the pile.

```lua
smtvv.show_mouse_cursor.PeekShowMouseCursor() -> MouseCursorState
```

**Gives** [MouseCursorState](structs.md#mousecursorstate)

In the game: `PeekShowMouseCursor()` gave `{SceneName = "DialogWindow", bForceShow = false, bShow = true}` on the map; `PeekShowMouseCursor()` gave `{SceneName = "BattleMain", bForceShow = false, bShow = true}` in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_UIDebug_UpdateShowMouseCusor`, `BP_EventScriptCamera`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### PopShowMouseCursor

Takes a wish off the pile.

```lua
smtvv.show_mouse_cursor.PopShowMouseCursor(SceneName: string) -> MouseCursorState
```

| Takes | Type | |
| --- | --- | --- |
| `SceneName` | string | the name it was put there with |

**Gives** the wish that was taken off

**Called by** 75 functions of the game's Blueprints, among them `BattleCommand`, `BattleMain`, `BP_StatusUICtrl`, `PlayerDevilBase`.

*Read in its code. From the game's own Blueprints that use it.*

### PushShowMouseCursor

Puts a wish on the pile.

```lua
smtvv.show_mouse_cursor.PushShowMouseCursor(SceneName: string, bShow: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `SceneName` | string | a name of your own, such as "MyMod" |
| `bShow` | boolean | true shows the pointer |

> [!WARNING]
> Take it off again with `PopShowMouseCursor`.

```lua
smtvv.show_mouse_cursor.PushShowMouseCursor("MyMod", true)
```

**Called by** 72 functions of the game's Blueprints, among them `BattleCommand`, `BattleMain`, `BP_StatusUICtrl`, `PlayerDevilBase`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetMouseCursorBasePosition

Counts the pointer's movement from where it is now.

```lua
smtvv.show_mouse_cursor.ResetMouseCursorBasePosition()
```

**Called by** 18 functions of the game's Blueprints, among them `BP_CampCotrol_2`, `PlayerDevilBase`, `Pla355`, `BP_EventBase`.

*Read in its code. From the game's own Blueprints that use it.*

### SetForceShowMouseCursor

Shows the pointer whatever the player uses, as when they type the name.

```lua
smtvv.show_mouse_cursor.SetForceShowMouseCursor(SceneName: string, bForceShow: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `SceneName` | string | the name the wish was put there with |
| `bForceShow` | boolean | true for always |

**Called by** 1 function of the game's Blueprints, in `WB_NameEntry`.

*Read in its code. From the game's own Blueprints that use it.*

### SetTopShowMouseCursor

Changes the wish on top of the pile.

```lua
smtvv.show_mouse_cursor.SetTopShowMouseCursor(SceneName: string, bShow: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `SceneName` | string | the name it was put there with |
| `bShow` | boolean | true shows the pointer |

**Called by** 11 functions of the game's Blueprints, among them `BP_UIDebug_UpdateShowMouseCusor`, `BP_EventPause`, `BP_MovieCtrl`, `BP_EventScriptCamera`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateShowMouseCursor

Shows or hides the pointer again by the pile.

```lua
smtvv.show_mouse_cursor.UpdateShowMouseCursor()
```

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*
