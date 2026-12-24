# Buttons, sticks and the mouse

`/Script/Project.PadController`, a kind of `PlayerController`.

What the player presses. [`smtvv.pad`](../pad.md) has the same and needs no object.

| Function | What it does |
| --- | --- |
| [`CallBeforeOutputDefaultTable`](#callbeforeoutputdefaulttable) | Does nothing in the retail game. |
| [`CallManualActionMapping_Core`](#callmanualactionmapping_core) | Does as if an action's button was pressed. |
| [`CallManualAnalogStickValue`](#callmanualanalogstickvalue) | Does nothing in the retail game. |
| [`CallManualAxisMapping_Core`](#callmanualaxismapping_core) | Does as if a stick was pushed. |
| [`CheckGamePadEnable`](#checkgamepadenable) | Tells whether a controller works now. |
| [`CheckGamePadUI`](#checkgamepadui) | Tells whether the player used a controller last, and so sees its signs. |
| [`CheckKeyConfigLoaded`](#checkkeyconfigloaded) | Tells whether the game has read the player's keys. |
| [`CheckMouseKeyboardEnable`](#checkmousekeyboardenable) | Tells whether mouse and keyboard work now. |
| [`GetActionMappingName`](#getactionmappingname) | Gives the engine's name of an action. |
| [`GetAxisMappingName`](#getaxismappingname) | Gives the engine's name of a stick's direction. |
| [`GetAxisPadCore`](#getaxispadcore) | Gives how far a stick is pushed, -1 to 1. |
| [`GetConnectedGamepadType_ForSteam`](#getconnectedgamepadtype_forsteam) | Tells which kind of gamepad is connected. |
| [`GetInputActionMappingsCore`](#getinputactionmappingscore) | Lists the actions whose buttons are pressed. |
| [`GetMousePos`](#getmousepos) | Gives where the mouse is. |
| [`GetMouseWheelAxis`](#getmousewheelaxis) | Gives how the mouse wheel turned. |
| [`IsActionPadCheckCore`](#isactionpadcheckcore) | Tells whether the button of an action is pressed. |
| [`IsHold_MouseAction`](#ishold_mouseaction) | Tells whether the left mouse button is held. |
| [`IsHold_MouseAnyButton`](#ishold_mouseanybutton) | Tells whether any mouse button is held. |
| [`IsMovedMouseCursor`](#ismovedmousecursor) | Tells whether the mouse moved. |

### CallBeforeOutputDefaultTable

Does nothing in the retail game.

```lua
CallBeforeOutputDefaultTable()
```

**Called by** 1 function of the game's Blueprints, in `BP_KeyConfigDebug_OutputCSV`.

*Read in its code.*

### CallManualActionMapping_Core

Does as if an action's button was pressed.

```lua
CallManualActionMapping_Core(ActionMapping: E_ACTION_MAPPING_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `ActionMapping` | [E_ACTION_MAPPING_TYPE](../enums.md#e_action_mapping_type) | the action |

**Called by** 1 function of the game's Blueprints, in `BPL_Pad`.

*Read in its code. From the game's own Blueprints that use it.*

### CallManualAnalogStickValue

Does nothing in the retail game.

```lua
CallManualAnalogStickValue(IsLeftStick: boolean, IsX: boolean, Value: number)
```

| Takes | Type | |
| --- | --- | --- |
| `IsLeftStick` | boolean | true for the left one |
| `IsX` | boolean | true for left and right |
| `Value` | number | how far |

**Called by** 1 function of the game's Blueprints, in `BP_RandomInputDebugger`.

*Read in its code.*

### CallManualAxisMapping_Core

Does as if a stick was pushed.

```lua
CallManualAxisMapping_Core(AxisMapping: E_AXIS_MAPPING_TYPE, Scale: number)
```

| Takes | Type | |
| --- | --- | --- |
| `AxisMapping` | [E_AXIS_MAPPING_TYPE](../enums.md#e_axis_mapping_type) | the direction |
| `Scale` | number | how far, -1 to 1 |

**Called by** 1 function of the game's Blueprints, in `BPL_Pad`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckGamePadEnable

Tells whether a controller works now.

```lua
CheckGamePadEnable() -> boolean
```

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BPL_Pad`, `ProjectPlayerController`, `WB_KeyConfigDebug_PrioView`, `BP_FreeCameraController`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckGamePadUI

Tells whether the player used a controller last, and so sees its signs.

```lua
CheckGamePadUI() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BPL_Pad`, `WB_KeyConfigDebug_PrioView`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckKeyConfigLoaded

Tells whether the game has read the player's keys.

```lua
CheckKeyConfigLoaded() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BootCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckMouseKeyboardEnable

Tells whether mouse and keyboard work now.

```lua
CheckMouseKeyboardEnable() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BPL_Pad`, `WB_KeyConfigDebug_PrioView`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetActionMappingName

Gives the engine's name of an action.

```lua
GetActionMappingName(ActionMapping: E_ACTION_MAPPING_TYPE) -> name
```

| Takes | Type | |
| --- | --- | --- |
| `ActionMapping` | [E_ACTION_MAPPING_TYPE](../enums.md#e_action_mapping_type) | the action |

**Gives** name

**Called by** no Blueprint of the game.

*Read in its code.*

### GetAxisMappingName

Gives the engine's name of a stick's direction.

```lua
GetAxisMappingName(AxisMapping: E_AXIS_MAPPING_TYPE) -> name
```

| Takes | Type | |
| --- | --- | --- |
| `AxisMapping` | [E_AXIS_MAPPING_TYPE](../enums.md#e_axis_mapping_type) | the direction |

**Gives** name

**Called by** no Blueprint of the game.

*Read in its code.*

### GetAxisPadCore

Gives how far a stick is pushed, -1 to 1.

```lua
GetAxisPadCore(axisMapType: E_AXIS_MAPPING_TYPE) -> Value: number
```

| Takes | Type | |
| --- | --- | --- |
| `axisMapType` | [E_AXIS_MAPPING_TYPE](../enums.md#e_axis_mapping_type) | the direction |

**Gives** `Value` (number)

**Called by** 1 function of the game's Blueprints, in `BPL_Pad`.

*Read in its code. From the game's own Blueprints that use it.*

### GetConnectedGamepadType_ForSteam

Tells which kind of gamepad is connected.

```lua
GetConnectedGamepadType_ForSteam() -> E_GAMEPAD_TYPE
```

**Gives** [E_GAMEPAD_TYPE](../enums.md#e_gamepad_type)

**Called by** 6 functions of the game's Blueprints, in `WB_BtnIcon2`, `WB_CommonHelpWindow`, `BP_TutorialWindowCtrl2`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetInputActionMappingsCore

Lists the actions whose buttons are pressed.

```lua
GetInputActionMappingsCore(InputType: E_INPUT_TYPE) -> ActionMappings: list of E_ACTION_MAPPING_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `InputType` | [E_INPUT_TYPE](../enums.md#e_input_type) | held, just pressed, just let go, or repeating while held |

**Gives** `ActionMappings` (list of [E_ACTION_MAPPING_TYPE](../enums.md#e_action_mapping_type))

**Called by** 1 function of the game's Blueprints, in `BPL_Pad`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMousePos

Gives where the mouse is.

```lua
GetMousePos() -> boolean, X: number, Y: number
```

**Gives** false without a mouse, and the place

**Called by** 1 function of the game's Blueprints, in `BPL_Pad`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMouseWheelAxis

Gives how the mouse wheel turned.

```lua
GetMouseWheelAxis() -> boolean, WheelAxis: number
```

**Gives** false without a mouse, and how far

**Called by** 1 function of the game's Blueprints, in `BPL_Pad`.

*Read in its code. From the game's own Blueprints that use it.*

### IsActionPadCheckCore

Tells whether the button of an action is pressed.

```lua
IsActionPadCheckCore(actionMapType: E_ACTION_MAPPING_TYPE, InputType: E_INPUT_TYPE) -> boolean, Key: Key
```

| Takes | Type | |
| --- | --- | --- |
| `actionMapType` | [E_ACTION_MAPPING_TYPE](../enums.md#e_action_mapping_type) | the action |
| `InputType` | [E_INPUT_TYPE](../enums.md#e_input_type) | held, just pressed, just let go, or repeating while held |

**Gives** whether, and which key it was

**Called by** 2 functions of the game's Blueprints, in `BPL_Pad`.

*Read in its code. From the game's own Blueprints that use it.*

### IsHold_MouseAction

Tells whether the left mouse button is held.

```lua
IsHold_MouseAction() -> boolean, bHold: boolean
```

**Gives** false without a mouse, and whether it is held

**Called by** 1 function of the game's Blueprints, in `BPL_Pad`.

*Read in its code. From the game's own Blueprints that use it.*

### IsHold_MouseAnyButton

Tells whether any mouse button is held.

```lua
IsHold_MouseAnyButton() -> boolean, bHold: boolean
```

**Gives** false without a mouse, and whether one is held

**Called by** 1 function of the game's Blueprints, in `BPL_Pad`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsMovedMouseCursor

Tells whether the mouse moved.

```lua
IsMovedMouseCursor() -> boolean, bMoved: boolean
```

**Gives** false without a mouse, and whether it moved

**Called by** 1 function of the game's Blueprints, in `BPL_Pad`.

*Read in its code. From the game's own Blueprints that use it.*
