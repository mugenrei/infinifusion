# What the player presses

`smtvv.pad`, the game's `BPL_Pad`, a Blueprint the game loads when it needs it.

Asks for keys and buttons by what they do in the game, whatever the player has set them to. A Blueprint.

| Function | What it does |
| --- | --- |
| [`CallManualActionMapping`](#callmanualactionmapping) | Lets the game believe the player pressed something. |
| [`CallManualAxisMapping`](#callmanualaxismapping) | Lets the game believe the player pushed a stick. |
| [`CheckGamePadEnable`](#checkgamepadenable) | Tells whether a controller works now. |
| [`CheckGamePadUI`](#checkgamepadui) | Tells whether the player used a controller last, and so sees its signs. |
| [`CheckMouseKeyboardEnable`](#checkmousekeyboardenable) | Tells whether mouse and keyboard work now. |
| [`ConvertAxisMovingScale`](#convertaxismovingscale) | Turns how far a stick is pushed into how fast the player walks. |
| [`GetAxisPad`](#getaxispad) | Tells how far the player pushes a stick or holds its keys, -1 to 1. |
| [`GetInputActionMappings`](#getinputactionmappings) | Lists everything the player presses now. |
| [`GetMousePos`](#getmousepos) | Tells where the pointer is on the screen. |
| [`GetMouseWheelAxis`](#getmousewheelaxis) | Tells how far the mouse wheel was turned: 0 for not. |
| [`IsActionPadCheck`](#isactionpadcheck) | Tells whether the player presses something now. |
| [`IsHold_MouseAnyButton`](#ishold_mouseanybutton) | Tells whether any mouse button is held. |
| [`IsHold_MouseLeftButton`](#ishold_mouseleftbutton) | Tells whether the left mouse button is held. |
| [`IsMovedMouseCursor`](#ismovedmousecursor) | Tells whether the pointer moved. |
| [`RepeatActionCheck_ForCrossKey`](#repeatactioncheck_forcrosskey) | Tells whether something counts as pressed again, as a held arrow in a list does. |

### CallManualActionMapping

Lets the game believe the player pressed something.

```lua
smtvv.pad.CallManualActionMapping(ActionMapping: E_ACTION_MAPPING_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `ActionMapping` | [E_ACTION_MAPPING_TYPE](enums.md#e_action_mapping_type) | the action |

**Called by** 1 function of the game's Blueprints, in `BP_RandomInputDebugger`.

*From the game's own Blueprints that use it.*

### CallManualAxisMapping

Lets the game believe the player pushed a stick.

```lua
smtvv.pad.CallManualAxisMapping(AxisMapping: E_AXIS_MAPPING_TYPE, Scale: number)
```

| Takes | Type | |
| --- | --- | --- |
| `AxisMapping` | [E_AXIS_MAPPING_TYPE](enums.md#e_axis_mapping_type) | the axis |
| `Scale` | number | how far, -1 to 1 |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### CheckGamePadEnable

Tells whether a controller works now.

```lua
smtvv.pad.CheckGamePadEnable() -> Enable: boolean
```

**Gives** `Enable` (boolean)

In the game: `CheckGamePadEnable()` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_Pad`.

*From the game's own Blueprints that use it. Seen in the running game.*

### CheckGamePadUI

Tells whether the player used a controller last, and so sees its signs.

```lua
smtvv.pad.CheckGamePadUI() -> Gamepad: boolean
```

**Gives** `Gamepad` (boolean)

In the game: `CheckGamePadUI()` gave `false` on the map and in a battle

**Called by** 16 functions of the game's Blueprints, among them `WB_CharaStatus`, `BP_BtnHelpCtrl2`, `WB_BtnHelpSlot2`, `WB_BtnHelp_ActionMappingIcon`.

*From the game's own Blueprints that use it. Seen in the running game.*

### CheckMouseKeyboardEnable

Tells whether mouse and keyboard work now.

```lua
smtvv.pad.CheckMouseKeyboardEnable() -> Enable: boolean
```

**Gives** `Enable` (boolean)

In the game: `CheckMouseKeyboardEnable()` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### ConvertAxisMovingScale

Turns how far a stick is pushed into how fast the player walks.

```lua
smtvv.pad.ConvertAxisMovingScale(InAxisValue: number) -> OutAxisValue: number
```

| Takes | Type | |
| --- | --- | --- |
| `InAxisValue` | number | how far it is pushed |

**Gives** `OutAxisValue` (number)

**Called by** 2 functions of the game's Blueprints, in `ProjectPlayerController`, `TokyoMapPlayerController`.

*From the game's own Blueprints that use it.*

### GetAxisPad

Tells how far the player pushes a stick or holds its keys, -1 to 1.

```lua
smtvv.pad.GetAxisPad(AxisMapping: E_AXIS_MAPPING_TYPE) -> Value: number
```

| Takes | Type | |
| --- | --- | --- |
| `AxisMapping` | [E_AXIS_MAPPING_TYPE](enums.md#e_axis_mapping_type) | the axis |

**Gives** `Value` (number)

In the game: `GetAxisPad("E_AXIS_MAPPING_MOVE_FORWARD")` gave `0` on the map and in a battle

**Called by** 13 functions of the game's Blueprints, among them `BP_CharaChanger_2DBase`, `BP_CharaChanger_Base`, `BP_MapDebug_LookDownActor`, `BP_MapDebugManualWarpActor`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetInputActionMappings

Lists everything the player presses now.

```lua
smtvv.pad.GetInputActionMappings(InputType: E_INPUT_TYPE) -> ActionMappings: list of E_ACTION_MAPPING_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `InputType` | [E_INPUT_TYPE](enums.md#e_input_type) | held, pressed this moment, let go, or repeated |

**Gives** `ActionMappings` (list of [E_ACTION_MAPPING_TYPE](enums.md#e_action_mapping_type))

In the game: `GetInputActionMappings("E_INPUT_TYPE_HOLD")` gave `{}` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetMousePos

Tells where the pointer is on the screen.

```lua
smtvv.pad.GetMousePos() -> Success: boolean, X: number, Y: number
```

**Gives** whether there is one, and its place in pixels

In the game: `GetMousePos()` gave `true, 0, 0` on the map; `GetMousePos()` gave `true, 1720, 360` in a battle

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetMouseWheelAxis

Tells how far the mouse wheel was turned: 0 for not.

```lua
smtvv.pad.GetMouseWheelAxis() -> Axis: number
```

**Gives** `Axis` (number)

In the game: `GetMouseWheelAxis()` gave `0` on the map and in a battle

**Called by** 53 functions of the game's Blueprints, among them `BattleTargetSelect`, `BP_StatusUICtrl`, `BP_LvUpEvent`, `BP_Result_TopCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsActionPadCheck

Tells whether the player presses something now.

```lua
smtvv.pad.IsActionPadCheck(ActionMapping: E_ACTION_MAPPING_TYPE, InputType: E_INPUT_TYPE) -> Success: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ActionMapping` | [E_ACTION_MAPPING_TYPE](enums.md#e_action_mapping_type) | the action |
| `InputType` | [E_INPUT_TYPE](enums.md#e_input_type) | `"E_INPUT_TYPE_TRIGGER"` for the first moment, `"E_INPUT_TYPE_HOLD"` for as long as it is held |

**Gives** `Success` (boolean)

```lua
if smtvv.pad.IsActionPadCheck("E_ACTION_MAPPING_ACTION", "E_INPUT_TYPE_TRIGGER") then end
```

In the game: `IsActionPadCheck("E_ACTION_MAPPING_ACTION", "E_INPUT_TYPE_HOLD")` gave `false` on the map and in a battle

**Called by** 537 functions of the game's Blueprints, among them `EB_GameOver`, `BattleActionTask`, `BattleAutoBattleCtrl`, `BattleCharAction`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsHold_MouseAnyButton

Tells whether any mouse button is held.

```lua
smtvv.pad.IsHold_MouseAnyButton() -> Hold: boolean
```

**Gives** `Hold` (boolean)

In the game: `IsHold_MouseAnyButton()` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_EventScriptCamera`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsHold_MouseLeftButton

Tells whether the left mouse button is held.

```lua
smtvv.pad.IsHold_MouseLeftButton() -> Hold: boolean
```

**Gives** `Hold` (boolean)

In the game: `IsHold_MouseLeftButton()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsMovedMouseCursor

Tells whether the pointer moved.

```lua
smtvv.pad.IsMovedMouseCursor() -> Moved: boolean
```

**Gives** `Moved` (boolean)

In the game: `IsMovedMouseCursor()` gave `false` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, among them `BP_EventPause`, `BP_MovieCtrl`, `BP_EventScriptCamera`, `BP_TitleCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### RepeatActionCheck_ForCrossKey

Tells whether something counts as pressed again, as a held arrow in a list does.

```lua
smtvv.pad.RepeatActionCheck_ForCrossKey(ActionMapping: E_ACTION_MAPPING_TYPE) -> Success: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ActionMapping` | [E_ACTION_MAPPING_TYPE](enums.md#e_action_mapping_type) | the action |

**Gives** `Success` (boolean)

In the game: `RepeatActionCheck_ForCrossKey("E_ACTION_MAPPING_ACTION")` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*
