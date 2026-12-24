# Keys and buttons

`smtvv.key_config`, the game's `BPL_KeyConfig`.

Which key or button does what. An action (`E_ACTION_MAPPING_…`) is something pressed, such as "confirm"; an axis (`E_AXIS_MAPPING_…`) is something held to a degree, such as "walk forward". Each has a main key, a second one and a safety one that always works. A change holds until the game loads its options again.

| Function | What it does |
| --- | --- |
| [`AddActionMappingKey`](#addactionmappingkey) | Gives an action one more key. |
| [`AddAxisMappingKey`](#addaxismappingkey) | Gives an axis one more key. |
| [`ClearActionMappingKey`](#clearactionmappingkey) | Takes all keys from an action, of the kinds asked for. |
| [`ClearAxisMappingKey`](#clearaxismappingkey) | Takes all keys from an axis, of the kinds asked for. |
| [`ConvertKeys_ForController`](#convertkeys_forcontroller) | Keeps only the keys of a list that are of the kinds asked for. |
| [`GetActionMapping_FromKey`](#getactionmapping_fromkey) | Lists the actions a key does. |
| [`GetActionMappingKey_ForHelp`](#getactionmappingkey_forhelp) | Tells the key of an action the button help shows. |
| [`GetActionMappingKeys`](#getactionmappingkeys) | Lists the keys of an action, of the kinds asked for. |
| [`GetAxisMapping_FromKey`](#getaxismapping_fromkey) | Lists the axes a key moves. |
| [`GetAxisMappingKeys`](#getaxismappingkeys) | Lists the keys of an axis, of the kinds asked for, and how strongly each counts. |
| [`GetAxisMappingKeys_ForHelp`](#getaxismappingkeys_forhelp) | Lists the keys of an axis the button help shows. |
| [`GetDefaultActionMappingRows`](#getdefaultactionmappingrows) | Lists all actions with the keys they have at first. |
| [`GetDefaultMainKey_FromActionMapping`](#getdefaultmainkey_fromactionmapping) | Tells the main key an action has at first. |
| [`GetDefaultMainKey_FromAxisMapping`](#getdefaultmainkey_fromaxismapping) | Tells the main key an axis has at first in one direction. |
| [`GetDefaultSubKey_FromActionMapping`](#getdefaultsubkey_fromactionmapping) | Tells the second key an action has at first. |
| [`GetDefaultSubKey_FromAxisMapping`](#getdefaultsubkey_fromaxismapping) | Tells the second key an axis has at first in one direction. |
| [`GetMainKey_FromActionMapping`](#getmainkey_fromactionmapping) | Tells the main key of an action. |
| [`GetMainKey_FromAxisMapping`](#getmainkey_fromaxismapping) | Tells the main key of an axis in one direction. |
| [`GetSafetyKey_FromActionMapping`](#getsafetykey_fromactionmapping) | Tells the key of an action that always works. |
| [`GetSafetyKey_FromAxisMapping`](#getsafetykey_fromaxismapping) | Tells the key of an axis in one direction that always works. |
| [`GetStickSensitivityScale`](#getsticksensitivityscale) | Tells how much stronger than usual the sticks work. |
| [`GetSubKey_FromActionMapping`](#getsubkey_fromactionmapping) | Tells the second key of an action. |
| [`GetSubKey_FromAxisMapping`](#getsubkey_fromaxismapping) | Tells the second key of an axis in one direction. |
| [`LoadActionAxisMapping`](#loadactionaxismapping) | Takes all keys from the options. |
| [`RemoveActionMappingKey`](#removeactionmappingkey) | Takes a key from an action. |
| [`RemoveAxisMappingKey`](#removeaxismappingkey) | Takes a key from an axis. |
| [`ResetActionMappingToDefault`](#resetactionmappingtodefault) | Gives all actions the keys they had at first, of the kinds asked for. |
| [`ResetAxisMappingToDefault`](#resetaxismappingtodefault) | Gives all axes the keys they had at first, of the kinds asked for. |
| [`RewriteActionMapping_ActionAndCancel`](#rewriteactionmapping_actionandcancel) | Swaps the buttons for "confirm" and "cancel", as the option "Confirm Action Settings" does. |
| [`RewriteActionMapping_FieldL3`](#rewriteactionmapping_fieldl3) | Chooses what pushing the left stick does on the map, as the option for it does. |
| [`RewriteActionMapping_FieldR3`](#rewriteactionmapping_fieldr3) | Chooses what pushing the right stick does on the map, as the option for it does. |
| [`RewriteActionMapping_MovieSkip`](#rewriteactionmapping_movieskip) | Chooses which button skips movies, as the option "Skip Event Settings" does. |
| [`SaveActionAxisMapping`](#saveactionaxismapping) | Writes all keys into the options. |
| [`SetMainKey_FromActionMapping`](#setmainkey_fromactionmapping) | Makes a key the main one of an action. |
| [`SetMainKey_FromAxisMapping`](#setmainkey_fromaxismapping) | Makes a key the main one of an axis in one direction. |
| [`SetStickSensitivity`](#setsticksensitivity) | Sets how strongly the sticks work. |
| [`SetSubKey_FromActionMapping`](#setsubkey_fromactionmapping) | Makes a key the second one of an action. |
| [`SetSubKey_FromAxisMapping`](#setsubkey_fromaxismapping) | Makes a key the second one of an axis in one direction. |

### AddActionMappingKey

Gives an action one more key.

```lua
smtvv.key_config.AddActionMappingKey(ActionMapping: E_ACTION_MAPPING_TYPE, Key: Key)
```

| Takes | Type | |
| --- | --- | --- |
| `ActionMapping` | [E_ACTION_MAPPING_TYPE](enums.md#e_action_mapping_type) | the action |
| `Key` | [Key](engine/values.md#key) | the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom" |

**Called by** 4 functions of the game's Blueprints, in `BP_KeyConfigDebug_CampAndMapAttack`, `BP_KeyConfigDebug_ChangeAB`, `BP_KeyConfigDebug_ChangeClick`, `BP_KeyConfigDebug_Preset`.

*Read in its code. From the game's own Blueprints that use it.*

### AddAxisMappingKey

Gives an axis one more key.

```lua
smtvv.key_config.AddAxisMappingKey(AxisMapping: E_AXIS_MAPPING_TYPE, Key: Key, Scale: number)
```

| Takes | Type | |
| --- | --- | --- |
| `AxisMapping` | [E_AXIS_MAPPING_TYPE](enums.md#e_axis_mapping_type) | the axis |
| `Key` | [Key](engine/values.md#key) | the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom" |
| `Scale` | number | how strongly it counts; negative for the other direction |

**Called by** 2 functions of the game's Blueprints, in `BP_KeyConfigDebug_ChangeStickLR`, `BP_KeyConfigDebug_Preset`.

*Read in its code. From the game's own Blueprints that use it.*

### ClearActionMappingKey

Takes all keys from an action, of the kinds asked for.

```lua
smtvv.key_config.ClearActionMappingKey(ActionMapping: E_ACTION_MAPPING_TYPE, Gamepad: boolean, Keyboard: boolean, MouseButton: boolean, OtherKey: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ActionMapping` | [E_ACTION_MAPPING_TYPE](enums.md#e_action_mapping_type) | the action |
| `Gamepad` | boolean | true for those of the controller |
| `Keyboard` | boolean | true for those of the keyboard |
| `MouseButton` | boolean | true for those of the mouse |
| `OtherKey` | boolean | true for any other |

**Called by** 3 functions of the game's Blueprints, in `BP_KeyConfigDebug_CampAndMapAttack`, `BP_KeyConfigDebug_ChangeClick`, `BP_KeyConfigDebug_Preset`.

*Read in its code. From the game's own Blueprints that use it.*

### ClearAxisMappingKey

Takes all keys from an axis, of the kinds asked for.

```lua
smtvv.key_config.ClearAxisMappingKey(AxisMapping: E_AXIS_MAPPING_TYPE, Gamepad: boolean, Keyboard: boolean, MouseButton: boolean, OtherKey: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `AxisMapping` | [E_AXIS_MAPPING_TYPE](enums.md#e_axis_mapping_type) | the axis |
| `Gamepad` | boolean | true for those of the controller |
| `Keyboard` | boolean | true for those of the keyboard |
| `MouseButton` | boolean | true for those of the mouse |
| `OtherKey` | boolean | true for any other |

**Called by** 2 functions of the game's Blueprints, in `BP_KeyConfigDebug_ChangeStickLR`, `BP_KeyConfigDebug_Preset`.

*Read in its code. From the game's own Blueprints that use it.*

### ConvertKeys_ForController

Keeps only the keys of a list that are of the kinds asked for.

```lua
smtvv.key_config.ConvertKeys_ForController(InKeys: list of Key, Gamepad: boolean, Keyboard: boolean, Mouse: boolean, OtherKey: boolean) -> outKeys: list of Key
```

| Takes | Type | |
| --- | --- | --- |
| `InKeys` | list of [Key](engine/values.md#key) | the keys |
| `Gamepad` | boolean | true for those of the controller |
| `Keyboard` | boolean | true for those of the keyboard |
| `Mouse` | boolean | true for those of the mouse |
| `OtherKey` | boolean | true for any other |

**Gives** `outKeys` (list of [Key](engine/values.md#key))

**Called by** no Blueprint of the game.

*Read in its code.*

### GetActionMapping_FromKey

Lists the actions a key does.

```lua
smtvv.key_config.GetActionMapping_FromKey(Key: Key) -> ActionMappings: list of E_ACTION_MAPPING_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `Key` | [Key](engine/values.md#key) | the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom" |

**Gives** `ActionMappings` (list of [E_ACTION_MAPPING_TYPE](enums.md#e_action_mapping_type))

**Called by** 1 function of the game's Blueprints, in `BP_KeyConfigDebug_ChangeAB`.

*Read in its code. From the game's own Blueprints that use it.*

### GetActionMappingKey_ForHelp

Tells the key of an action the button help shows.

```lua
smtvv.key_config.GetActionMappingKey_ForHelp(ActionMapping: E_ACTION_MAPPING_TYPE) -> boolean, Key: Key
```

| Takes | Type | |
| --- | --- | --- |
| `ActionMapping` | [E_ACTION_MAPPING_TYPE](enums.md#e_action_mapping_type) | the action |

**Gives** whether there is one, and its name

In the game: `GetActionMappingKey_ForHelp("E_ACTION_MAPPING_ACTION")` gave `true, "F"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetActionMappingKeys

Lists the keys of an action, of the kinds asked for.

```lua
smtvv.key_config.GetActionMappingKeys(ActionMapping: E_ACTION_MAPPING_TYPE, Gamepad: boolean, Keyboard: boolean, MouseButton: boolean, OtherKey: boolean) -> Keys: list of Key
```

| Takes | Type | |
| --- | --- | --- |
| `ActionMapping` | [E_ACTION_MAPPING_TYPE](enums.md#e_action_mapping_type) | the action |
| `Gamepad` | boolean | true for those of the controller |
| `Keyboard` | boolean | true for those of the keyboard |
| `MouseButton` | boolean | true for those of the mouse |
| `OtherKey` | boolean | true for any other |

**Gives** `Keys` (list of [Key](engine/values.md#key))

In the game: `GetActionMappingKeys("E_ACTION_MAPPING_ACTION", false, false, false, false)` gave `{}` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_KeyConfigDebug_ChangeClick`, `BP_KeyConfigDebug_OutputCSV`, `BP_KeyConfigDebug_SettingPrint`, `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetAxisMapping_FromKey

Lists the axes a key moves.

```lua
smtvv.key_config.GetAxisMapping_FromKey(Key: Key) -> AxisMappings: list of E_AXIS_MAPPING_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `Key` | [Key](engine/values.md#key) | the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom" |

**Gives** `AxisMappings` (list of [E_AXIS_MAPPING_TYPE](enums.md#e_axis_mapping_type))

**Called by** no Blueprint of the game.

*Read in its code.*

### GetAxisMappingKeys

Lists the keys of an axis, of the kinds asked for, and how strongly each counts.

```lua
smtvv.key_config.GetAxisMappingKeys(AxisMapping: E_AXIS_MAPPING_TYPE, Gamepad: boolean, Keyboard: boolean, MouseButton: boolean, OtherKey: boolean) -> Keys: list of Key, Scales: list of number
```

| Takes | Type | |
| --- | --- | --- |
| `AxisMapping` | [E_AXIS_MAPPING_TYPE](enums.md#e_axis_mapping_type) | the axis |
| `Gamepad` | boolean | true for those of the controller |
| `Keyboard` | boolean | true for those of the keyboard |
| `MouseButton` | boolean | true for those of the mouse |
| `OtherKey` | boolean | true for any other |

**Gives** `Keys` (list of [Key](engine/values.md#key)), `Scales` (list of number)

In the game: `GetAxisMappingKeys("E_AXIS_MAPPING_MOVE_FORWARD", false, false, false, false)` gave `{}, {0, 0, 0, 0, 0}` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_KeyConfigDebug_OutputCSV`, `BP_KeyConfigDebug_SettingPrint`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetAxisMappingKeys_ForHelp

Lists the keys of an axis the button help shows.

```lua
smtvv.key_config.GetAxisMappingKeys_ForHelp(AxisMapping: E_AXIS_MAPPING_TYPE) -> boolean, Keys: list of Key
```

| Takes | Type | |
| --- | --- | --- |
| `AxisMapping` | [E_AXIS_MAPPING_TYPE](enums.md#e_axis_mapping_type) | the axis |

**Gives** whether there are any, and their names

In the game: `GetAxisMappingKeys_ForHelp("E_AXIS_MAPPING_MOVE_FORWARD")` gave `true, {"S", "W"}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetDefaultActionMappingRows

Lists all actions with the keys they have at first.

```lua
smtvv.key_config.GetDefaultActionMappingRows() -> list of ActionMappingInfoRow
```

**Gives** list of [ActionMappingInfoRow](structs.md#actionmappinginforow)

In the game: `GetDefaultActionMappingRows()` gave `{{ActionMapping = "E_ACTION_MAPPING_ACTION", Key = "Gamepad_FaceButton_Bottom", MainKey = true}, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetDefaultMainKey_FromActionMapping

Tells the main key an action has at first.

```lua
smtvv.key_config.GetDefaultMainKey_FromActionMapping(ActionMapping: E_ACTION_MAPPING_TYPE, Gamepad: boolean) -> boolean, Key: Key
```

| Takes | Type | |
| --- | --- | --- |
| `ActionMapping` | [E_ACTION_MAPPING_TYPE](enums.md#e_action_mapping_type) | the action |
| `Gamepad` | boolean | true for the controller, false for keyboard and mouse |

**Gives** whether there is one, and its name

In the game: `GetDefaultMainKey_FromActionMapping("E_ACTION_MAPPING_ACTION", false)` gave `true, "F"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetDefaultMainKey_FromAxisMapping

Tells the main key an axis has at first in one direction.

```lua
smtvv.key_config.GetDefaultMainKey_FromAxisMapping(AxisMapping: E_AXIS_MAPPING_TYPE, Plus: boolean, Gamepad: boolean) -> boolean, Key: Key
```

| Takes | Type | |
| --- | --- | --- |
| `AxisMapping` | [E_AXIS_MAPPING_TYPE](enums.md#e_axis_mapping_type) | the axis |
| `Plus` | boolean | true for forward or right, false for back or left |
| `Gamepad` | boolean | true for the controller, false for keyboard and mouse |

**Gives** whether there is one, and its name

In the game: `GetDefaultMainKey_FromAxisMapping("E_AXIS_MAPPING_MOVE_FORWARD", false, false)` gave `true, "S"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetDefaultSubKey_FromActionMapping

Tells the second key an action has at first.

```lua
smtvv.key_config.GetDefaultSubKey_FromActionMapping(ActionMapping: E_ACTION_MAPPING_TYPE, Gamepad: boolean) -> boolean, Key: Key
```

| Takes | Type | |
| --- | --- | --- |
| `ActionMapping` | [E_ACTION_MAPPING_TYPE](enums.md#e_action_mapping_type) | the action |
| `Gamepad` | boolean | true for the controller, false for keyboard and mouse |

**Gives** whether there is one, and its name

In the game: `GetDefaultSubKey_FromActionMapping("E_ACTION_MAPPING_ACTION", false)` gave `false, nil` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetDefaultSubKey_FromAxisMapping

Tells the second key an axis has at first in one direction.

```lua
smtvv.key_config.GetDefaultSubKey_FromAxisMapping(AxisMapping: E_AXIS_MAPPING_TYPE, Plus: boolean, Gamepad: boolean) -> boolean, Key: Key
```

| Takes | Type | |
| --- | --- | --- |
| `AxisMapping` | [E_AXIS_MAPPING_TYPE](enums.md#e_axis_mapping_type) | the axis |
| `Plus` | boolean | true for forward or right, false for back or left |
| `Gamepad` | boolean | true for the controller, false for keyboard and mouse |

**Gives** whether there is one, and its name

In the game: `GetDefaultSubKey_FromAxisMapping("E_AXIS_MAPPING_MOVE_FORWARD", false, false)` gave `false, nil` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMainKey_FromActionMapping

Tells the main key of an action.

```lua
smtvv.key_config.GetMainKey_FromActionMapping(ActionMapping: E_ACTION_MAPPING_TYPE, Gamepad: boolean) -> boolean, Key: Key
```

| Takes | Type | |
| --- | --- | --- |
| `ActionMapping` | [E_ACTION_MAPPING_TYPE](enums.md#e_action_mapping_type) | the action |
| `Gamepad` | boolean | true for the controller, false for keyboard and mouse |

**Gives** whether there is one, and its name, such as "F"

```lua
local ok, key = smtvv.key_config.GetMainKey_FromActionMapping("E_ACTION_MAPPING_ACTION", false)
```

In the game: `GetMainKey_FromActionMapping("E_ACTION_MAPPING_ACTION", false)` gave `true, "F"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMainKey_FromAxisMapping

Tells the main key of an axis in one direction.

```lua
smtvv.key_config.GetMainKey_FromAxisMapping(AxisMapping: E_AXIS_MAPPING_TYPE, Plus: boolean, Gamepad: boolean) -> boolean, Key: Key
```

| Takes | Type | |
| --- | --- | --- |
| `AxisMapping` | [E_AXIS_MAPPING_TYPE](enums.md#e_axis_mapping_type) | the axis |
| `Plus` | boolean | true for forward or right, false for back or left |
| `Gamepad` | boolean | true for the controller, false for keyboard and mouse |

**Gives** whether there is one, and its name, such as "S"

In the game: `GetMainKey_FromAxisMapping("E_AXIS_MAPPING_MOVE_FORWARD", false, false)` gave `true, "S"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSafetyKey_FromActionMapping

Tells the key of an action that always works.

```lua
smtvv.key_config.GetSafetyKey_FromActionMapping(ActionMapping: E_ACTION_MAPPING_TYPE) -> boolean, Key: Key
```

| Takes | Type | |
| --- | --- | --- |
| `ActionMapping` | [E_ACTION_MAPPING_TYPE](enums.md#e_action_mapping_type) | the action |

**Gives** whether there is one, and its name

In the game: `GetSafetyKey_FromActionMapping("E_ACTION_MAPPING_ACTION")` gave `true, "Enter"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_KeyConfigDebug_OutputCSV`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetSafetyKey_FromAxisMapping

Tells the key of an axis in one direction that always works.

```lua
smtvv.key_config.GetSafetyKey_FromAxisMapping(AxisMapping: E_AXIS_MAPPING_TYPE, Plus: boolean) -> boolean, Key: Key
```

| Takes | Type | |
| --- | --- | --- |
| `AxisMapping` | [E_AXIS_MAPPING_TYPE](enums.md#e_axis_mapping_type) | the axis |
| `Plus` | boolean | true for forward or right, false for back or left |

**Gives** whether there is one, and its name

In the game: `GetSafetyKey_FromAxisMapping("E_AXIS_MAPPING_MOVE_FORWARD", false)` gave `true, "Down"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_KeyConfigDebug_OutputCSV`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetStickSensitivityScale

Tells how much stronger than usual the sticks work.

```lua
smtvv.key_config.GetStickSensitivityScale() -> number
```

**Gives** 1 for the usual strength

In the game: `GetStickSensitivityScale()` gave `1` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BPL_Pad`, `ProjectPlayerController`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetSubKey_FromActionMapping

Tells the second key of an action.

```lua
smtvv.key_config.GetSubKey_FromActionMapping(ActionMapping: E_ACTION_MAPPING_TYPE, Gamepad: boolean) -> boolean, Key: Key
```

| Takes | Type | |
| --- | --- | --- |
| `ActionMapping` | [E_ACTION_MAPPING_TYPE](enums.md#e_action_mapping_type) | the action |
| `Gamepad` | boolean | true for the controller, false for keyboard and mouse |

**Gives** whether there is one, and its name

In the game: `GetSubKey_FromActionMapping("E_ACTION_MAPPING_ACTION", false)` gave `false, nil` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSubKey_FromAxisMapping

Tells the second key of an axis in one direction.

```lua
smtvv.key_config.GetSubKey_FromAxisMapping(AxisMapping: E_AXIS_MAPPING_TYPE, Plus: boolean, Gamepad: boolean) -> boolean, Key: Key
```

| Takes | Type | |
| --- | --- | --- |
| `AxisMapping` | [E_AXIS_MAPPING_TYPE](enums.md#e_axis_mapping_type) | the axis |
| `Plus` | boolean | true for forward or right, false for back or left |
| `Gamepad` | boolean | true for the controller, false for keyboard and mouse |

**Gives** whether there is one, and its name

In the game: `GetSubKey_FromAxisMapping("E_AXIS_MAPPING_MOVE_FORWARD", false, false)` gave `false, nil` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### LoadActionAxisMapping

Takes all keys from the options.

```lua
smtvv.key_config.LoadActionAxisMapping(systemSaveLoad: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `systemSaveLoad` | boolean | true for the ones in the file of the options |

**Called by** 2 functions of the game's Blueprints, in `BP_KeyConfigDebug_Load`, `BP_KeyConfigDebug_OutputCSV`.

*Read in its code. From the game's own Blueprints that use it.*

### RemoveActionMappingKey

Takes a key from an action.

```lua
smtvv.key_config.RemoveActionMappingKey(ActionMapping: E_ACTION_MAPPING_TYPE, Key: Key)
```

| Takes | Type | |
| --- | --- | --- |
| `ActionMapping` | [E_ACTION_MAPPING_TYPE](enums.md#e_action_mapping_type) | the action |
| `Key` | [Key](engine/values.md#key) | the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom" |

**Called by** 1 function of the game's Blueprints, in `BP_KeyConfigDebug_ChangeAB`.

*Read in its code. From the game's own Blueprints that use it.*

### RemoveAxisMappingKey

Takes a key from an axis.

```lua
smtvv.key_config.RemoveAxisMappingKey(AxisMapping: E_AXIS_MAPPING_TYPE, Key: Key)
```

| Takes | Type | |
| --- | --- | --- |
| `AxisMapping` | [E_AXIS_MAPPING_TYPE](enums.md#e_axis_mapping_type) | the axis |
| `Key` | [Key](engine/values.md#key) | the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom" |

**Called by** no Blueprint of the game.

*Read in its code.*

### ResetActionMappingToDefault

Gives all actions the keys they had at first, of the kinds asked for.

```lua
smtvv.key_config.ResetActionMappingToDefault(Gamepad: boolean, Keyboard: boolean, MouseButton: boolean, OtherKey: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Gamepad` | boolean | true for those of the controller |
| `Keyboard` | boolean | true for those of the keyboard |
| `MouseButton` | boolean | true for those of the mouse |
| `OtherKey` | boolean | true for any other |

**Called by** 3 functions of the game's Blueprints, in `BP_KeyConfigDebug_Load`, `BP_KeyConfigDebug_Preset`, `BP_KeyConfigDebug_ReturnDefault`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetAxisMappingToDefault

Gives all axes the keys they had at first, of the kinds asked for.

```lua
smtvv.key_config.ResetAxisMappingToDefault(Gamepad: boolean, Keyboard: boolean, MouseButton: boolean, OtherKey: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Gamepad` | boolean | true for those of the controller |
| `Keyboard` | boolean | true for those of the keyboard |
| `MouseButton` | boolean | true for those of the mouse |
| `OtherKey` | boolean | true for any other |

**Called by** 3 functions of the game's Blueprints, in `BP_KeyConfigDebug_Load`, `BP_KeyConfigDebug_Preset`, `BP_KeyConfigDebug_ReturnDefault`.

*Read in its code. From the game's own Blueprints that use it.*

### RewriteActionMapping_ActionAndCancel

Swaps the buttons for "confirm" and "cancel", as the option "Confirm Action Settings" does.

```lua
smtvv.key_config.RewriteActionMapping_ActionAndCancel(reverse: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `reverse` | boolean | true swaps them, false puts them back |

**Called by** no Blueprint of the game.

*Read in its code.*

### RewriteActionMapping_FieldL3

Chooses what pushing the left stick does on the map, as the option for it does.

```lua
smtvv.key_config.RewriteActionMapping_FieldL3(StickButtonAction: E_StickButtonAction)
```

| Takes | Type | |
| --- | --- | --- |
| `StickButtonAction` | [E_StickButtonAction](enums.md#e_stickbuttonaction) | nothing, keep running or put the camera behind the player |

**Called by** no Blueprint of the game.

*Read in its code.*

### RewriteActionMapping_FieldR3

Chooses what pushing the right stick does on the map, as the option for it does.

```lua
smtvv.key_config.RewriteActionMapping_FieldR3(StickButtonAction: E_StickButtonAction)
```

| Takes | Type | |
| --- | --- | --- |
| `StickButtonAction` | [E_StickButtonAction](enums.md#e_stickbuttonaction) | nothing, keep running or put the camera behind the player |

**Called by** no Blueprint of the game.

*Read in its code.*

### RewriteActionMapping_MovieSkip

Chooses which button skips movies, as the option "Skip Event Settings" does.

```lua
smtvv.key_config.RewriteActionMapping_MovieSkip(reverse: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `reverse` | boolean | true for the other button |

**Called by** no Blueprint of the game.

*Read in its code.*

### SaveActionAxisMapping

Writes all keys into the options.

```lua
smtvv.key_config.SaveActionAxisMapping(SystemSave: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `SystemSave` | boolean | true also saves the file of the options |

**Called by** 2 functions of the game's Blueprints, in `BP_KeyConfigDebug_OutputCSV`, `BP_KeyConfigDebug_Save`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMainKey_FromActionMapping

Makes a key the main one of an action.

```lua
smtvv.key_config.SetMainKey_FromActionMapping(ActionMapping: E_ACTION_MAPPING_TYPE, Key: Key) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ActionMapping` | [E_ACTION_MAPPING_TYPE](enums.md#e_action_mapping_type) | the action |
| `Key` | [Key](engine/values.md#key) | the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom" |

**Gives** whether it could

**Called by** no Blueprint of the game.

*Read in its code.*

### SetMainKey_FromAxisMapping

Makes a key the main one of an axis in one direction.

```lua
smtvv.key_config.SetMainKey_FromAxisMapping(AxisMapping: E_AXIS_MAPPING_TYPE, Plus: boolean, Key: Key) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `AxisMapping` | [E_AXIS_MAPPING_TYPE](enums.md#e_axis_mapping_type) | the axis |
| `Plus` | boolean | true for forward or right, false for back or left |
| `Key` | [Key](engine/values.md#key) | the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom" |

**Gives** whether it could

**Called by** no Blueprint of the game.

*Read in its code.*

### SetStickSensitivity

Sets how strongly the sticks work.

```lua
smtvv.key_config.SetStickSensitivity(Volume: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Volume` | integer | 0 to 10, 5 is usual |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetSubKey_FromActionMapping

Makes a key the second one of an action.

```lua
smtvv.key_config.SetSubKey_FromActionMapping(ActionMapping: E_ACTION_MAPPING_TYPE, Key: Key) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ActionMapping` | [E_ACTION_MAPPING_TYPE](enums.md#e_action_mapping_type) | the action |
| `Key` | [Key](engine/values.md#key) | the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom" |

**Gives** whether it could

**Called by** no Blueprint of the game.

*Read in its code.*

### SetSubKey_FromAxisMapping

Makes a key the second one of an axis in one direction.

```lua
smtvv.key_config.SetSubKey_FromAxisMapping(AxisMapping: E_AXIS_MAPPING_TYPE, Plus: boolean, Key: Key) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `AxisMapping` | [E_AXIS_MAPPING_TYPE](enums.md#e_axis_mapping_type) | the axis |
| `Plus` | boolean | true for forward or right, false for back or left |
| `Key` | [Key](engine/values.md#key) | the key's name as Unreal has it, such as "F" or "Gamepad_FaceButton_Bottom" |

**Gives** whether it could

**Called by** no Blueprint of the game.

*Read in its code.*
