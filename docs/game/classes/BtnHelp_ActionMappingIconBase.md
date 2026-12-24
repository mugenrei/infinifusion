# The picture of a button

`/Script/Project.BtnHelp_ActionMappingIconBase`, a kind of `UserWidget`.

The picture of a button or key in the menus' lines of help. The Blueprint draws it.

| Function | What it does |
| --- | --- |
| [`GetIconDispMode`](#geticondispmode) | Tells whether it shows a gamepad's button. |
| [`GetKeyboardIconDispNum`](#getkeyboardicondispnum) | Counts the keys it shows. |
| [`GetKeyboardIconFont`](#getkeyboardiconfont) | Gives the font of that. |
| [`GetKeyboardIconSsPlayerFrame`](#getkeyboardiconssplayerframe) | Gives which picture each key uses. |
| [`GetKeyboardIconText`](#getkeyboardicontext) | Gives what is written on the keys. |
| [`SetIconColor`](#seticoncolor) | Sets its colour. |
| [`SetIconColor_ByActiveState`](#seticoncolor_byactivestate) | Colours it as usable or not. |
| [`SetIconDispMode`](#seticondispmode) | Sets whether it shows a gamepad's button or a key. |
| [`SetIconInfo`](#seticoninfo) | Sets which button it shows. |
| [`SetIconSize`](#seticonsize) | Sets its size: 32, 36, 40 or 48. |
| [`SetIconTranslation`](#seticontranslation) | Moves it. |

### GetIconDispMode

Tells whether it shows a gamepad's button.

```lua
GetIconDispMode() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetKeyboardIconDispNum

Counts the keys it shows.

```lua
GetKeyboardIconDispNum() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetKeyboardIconFont

Gives the font of that.

```lua
GetKeyboardIconFont() -> SlateFontInfo
```

**Gives** [SlateFontInfo](../engine/values.md#slatefontinfo)

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetKeyboardIconSsPlayerFrame

Gives which picture each key uses.

```lua
GetKeyboardIconSsPlayerFrame() -> list of integer
```

**Gives** list of integer

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetKeyboardIconText

Gives what is written on the keys.

```lua
GetKeyboardIconText() -> list of string
```

**Gives** list of string

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SetIconColor

Sets its colour.

```lua
SetIconColor(InColor: LinearColor)
```

| Takes | Type | |
| --- | --- | --- |
| `InColor` | [LinearColor](../engine/values.md#linearcolor) | the colour |

**Called by** 4 functions of the game's Blueprints, in `WB_BtnHelpSlot2`, `WB_CategoryWindow`, `WB_ElementCategory`, `WB_CommonWindow`.

*Only from its name and types: a guess.*

### SetIconColor_ByActiveState

Colours it as usable or not.

```lua
SetIconColor_ByActiveState(IsActive: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsActive` | boolean | true for usable |

**Called by** 1 function of the game's Blueprints, in `WB_BtnHelpSlot2`.

*Only from its name and types: a guess.*

### SetIconDispMode

Sets whether it shows a gamepad's button or a key.

```lua
SetIconDispMode(IsGamePad: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsGamePad` | boolean | true for the gamepad |

**Called by** 6 functions of the game's Blueprints, among them `WB_CharaStatus`, `WB_BtnHelpSlot2`, `WB_CategoryWindow`, `WB_ElementCategory`.

*Only from its name and types: a guess.*

### SetIconInfo

Sets which button it shows.

```lua
SetIconInfo(InIconMappingType: E_BTN_HELP_MAPPING_KEY_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `InIconMappingType` | [E_BTN_HELP_MAPPING_KEY_TYPE](../enums.md#e_btn_help_mapping_key_type) | the button |

**Called by** 7 functions of the game's Blueprints, among them `WB_CharaStatus`, `WB_BtnHelpSlot2`, `WB_CategoryWindow`, `WB_ElementCategory`.

*Only from its name and types: a guess.*

### SetIconSize

Sets its size: 32, 36, 40 or 48.

```lua
SetIconSize(InIconSize: E_BTN_ICON_SIZE)
```

| Takes | Type | |
| --- | --- | --- |
| `InIconSize` | [E_BTN_ICON_SIZE](../enums.md#e_btn_icon_size) | which |

**Called by** 1 function of the game's Blueprints, in `WB_CommonWindow`.

*Only from its name and types: a guess.*

### SetIconTranslation

Moves it.

```lua
SetIconTranslation(InTranslation: Vector2D)
```

| Takes | Type | |
| --- | --- | --- |
| `InTranslation` | [Vector2D](../engine/values.md#vector2d) | how far |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*
