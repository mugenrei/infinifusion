# Signs of keys and buttons

`smtvv.button_help_data`, the game's `BPL_ButtonHelpData`.

Which picture, letter or word stands for a key or button in the button help and in texts. A text names them with a tag such as `Utl_Action`.

| Function | What it does |
| --- | --- |
| [`GetActionMappingIconType_ByRichTextTag`](#getactionmappingicontype_byrichtexttag) | Tells what a tag of a text stands for. |
| [`GetBtnHelpKeyList_ByMappingEnum`](#getbtnhelpkeylist_bymappingenum) | Lists the keys of something in the button help. |
| [`GetBtnHelpMaxNum`](#getbtnhelpmaxnum) | Tells how many buttons fit: 12 in the flat button help, 3 in the upright one. |
| [`GetBtnHelpSortOrder_ByMappingEnum`](#getbtnhelpsortorder_bymappingenum) | Tells where something stands in the button help. |
| [`GetBtnHelpTexUV_ByMappingEnum`](#getbtnhelptexuv_bymappingenum) | Tells which part of the picture stands for something in the button help. |
| [`GetBtnIconWidgetSize_ByRichTextTag`](#getbtniconwidgetsize_byrichtexttag) | Tells how large the sign for a tag of a text is. |
| [`GetButtonHelpMessage`](#getbuttonhelpmessage) | Gives one of the button help's words in the player's language, such as "Confirm". |
| [`GetExternalFontTexUV_ByMappingEnum`](#getexternalfonttexuv_bymappingenum) | Tells which part of the picture stands for a key that is drawn with a letter. |
| [`GetKeyboardHelpSsPlayerFrame`](#getkeyboardhelpssplayerframe) | Tells which frames of the drawn window show the keys of a tag. |
| [`GetKeyboardHelpText_ByMappingEnum`](#getkeyboardhelptext_bymappingenum) | Lists the letters or words of the keys for something in the button help. |
| [`GetKeyboardHelpText_ByRichTextTag`](#getkeyboardhelptext_byrichtexttag) | Lists the letters or words of the keys for a tag of a text. |
| [`GetKeyboardIconDispNum_ByRichTextTag`](#getkeyboardicondispnum_byrichtexttag) | Tells how many keys a tag of a text shows. |
| [`GetKeyboardIconTextFont`](#getkeyboardicontextfont) | Gives the font of a key's letter. |
| [`GetKeyboardIconTexUV`](#getkeyboardicontexuv) | Tells which parts of the picture make up a key of a size. |
| [`GetMouseIconType_ByFKey`](#getmouseicontype_byfkey) | Tells which picture of the mouse stands for a key. |
| [`GetMouseIconType_ByRichTextTag`](#getmouseicontype_byrichtexttag) | Tells which picture of the mouse stands for a tag of a text. |
| [`GetPadBtnTexture_ByOptionSetting`](#getpadbtntexture_byoptionsetting) | Gives the picture with the signs of a controller, by the option "Button Icon Settings". |
| [`GetPadBtnTexturePath_ByOptionSetting`](#getpadbtntexturepath_byoptionsetting) | Gives the path of the picture with the signs of a controller, by the option "Button Icon Settings". |
| [`IsAxisMapping_ByMappingEnum`](#isaxismapping_bymappingenum) | Tells whether something in the button help is an axis and not an action. |
| [`IsExternalFontKey`](#isexternalfontkey) | Tells whether a key's sign is drawn with a letter and not a picture. |
| [`IsKeyboardIconDraw_ByRichTextTag`](#iskeyboardicondraw_byrichtexttag) | Tells whether a tag of a text shows a key now and not a controller's button. |
| [`OnClickedBtnHelpFunc`](#onclickedbtnhelpfunc) | Does what a button of the button help stands for, after a click on it. |

### GetActionMappingIconType_ByRichTextTag

Tells what a tag of a text stands for.

```lua
smtvv.button_help_data.GetActionMappingIconType_ByRichTextTag(InTagName: string) -> E_BTN_HELP_MAPPING_KEY_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `InTagName` | string | the tag in the text |

**Gives** [E_BTN_HELP_MAPPING_KEY_TYPE](enums.md#e_btn_help_mapping_key_type)

In the game: `GetActionMappingIconType_ByRichTextTag("test")` gave `"None"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetBtnHelpKeyList_ByMappingEnum

Lists the keys of something in the button help.

```lua
smtvv.button_help_data.GetBtnHelpKeyList_ByMappingEnum(InMappingType: E_BTN_HELP_MAPPING_KEY_TYPE, IsGamePad: boolean) -> list of Key
```

| Takes | Type | |
| --- | --- | --- |
| `InMappingType` | [E_BTN_HELP_MAPPING_KEY_TYPE](enums.md#e_btn_help_mapping_key_type) | what in the button help |
| `IsGamePad` | boolean | true for the controller, false for keyboard and mouse |

**Gives** list of [Key](engine/values.md#key)

In the game: `GetBtnHelpKeyList_ByMappingEnum("Utl_Action", false)` gave `{"F"}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_BtnHelp_ActionMappingIcon`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetBtnHelpMaxNum

Tells how many buttons fit: 12 in the flat button help, 3 in the upright one.

```lua
smtvv.button_help_data.GetBtnHelpMaxNum(InDirection: E_BTN_HELP_DIR) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InDirection` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) |  |

**Gives** integer

In the game: `GetBtnHelpMaxNum("DIR_HORIZONTAL")` gave `12` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetBtnHelpSortOrder_ByMappingEnum

Tells where something stands in the button help.

```lua
smtvv.button_help_data.GetBtnHelpSortOrder_ByMappingEnum(InDirection: E_BTN_HELP_DIR, InMappingType: E_BTN_HELP_MAPPING_KEY_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InDirection` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | the flat button help or the upright one |
| `InMappingType` | [E_BTN_HELP_MAPPING_KEY_TYPE](enums.md#e_btn_help_mapping_key_type) | what in the button help |

**Gives** integer

In the game: `GetBtnHelpSortOrder_ByMappingEnum("DIR_HORIZONTAL", "Utl_Action")` gave `47` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### GetBtnHelpTexUV_ByMappingEnum

Tells which part of the picture stands for something in the button help.

```lua
smtvv.button_help_data.GetBtnHelpTexUV_ByMappingEnum(InMappingType: E_BTN_HELP_MAPPING_KEY_TYPE) -> Vector2D
```

| Takes | Type | |
| --- | --- | --- |
| `InMappingType` | [E_BTN_HELP_MAPPING_KEY_TYPE](enums.md#e_btn_help_mapping_key_type) | what in the button help |

**Gives** [Vector2D](engine/values.md#vector2d)

In the game: `GetBtnHelpTexUV_ByMappingEnum("Utl_Action")` gave `{X = 1, Y = 0}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_BtnIcon2`.

*From the game's own Blueprints that use it.*

### GetBtnIconWidgetSize_ByRichTextTag

Tells how large the sign for a tag of a text is.

```lua
smtvv.button_help_data.GetBtnIconWidgetSize_ByRichTextTag(InTagName: string, IsGamePad: boolean, InIconSize: integer) -> Vector2D
```

| Takes | Type | |
| --- | --- | --- |
| `InTagName` | string | the tag in the text |
| `IsGamePad` | boolean | true for the controller, false for keyboard and mouse |
| `InIconSize` | integer | how large the sign is |

**Gives** [Vector2D](engine/values.md#vector2d)

In the game: `GetBtnIconWidgetSize_ByRichTextTag("test", false, 1)` gave `{X = 0, Y = 0}` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### GetButtonHelpMessage

Gives one of the button help's words in the player's language, such as "Confirm".

```lua
smtvv.button_help_data.GetButtonHelpMessage(InMsgtype: E_BTN_HELP_MSG_TYPE) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `InMsgtype` | [E_BTN_HELP_MSG_TYPE](enums.md#e_btn_help_msg_type) |  |

**Gives** text

In the game: `GetButtonHelpMessage("E_BTN_HELP_MSG_TYPE_ACTION")` gave `"Confirm"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_BtnHelp2`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetExternalFontTexUV_ByMappingEnum

Tells which part of the picture stands for a key that is drawn with a letter.

```lua
smtvv.button_help_data.GetExternalFontTexUV_ByMappingEnum(InKey: Key) -> LinearColor
```

| Takes | Type | |
| --- | --- | --- |
| `InKey` | [Key](engine/values.md#key) | the key |

**Gives** [LinearColor](engine/values.md#linearcolor)

**Called by** 1 function of the game's Blueprints, in `WB_ExternalFontIcon`.

*From the game's own Blueprints that use it.*

### GetKeyboardHelpSsPlayerFrame

Tells which frames of the drawn window show the keys of a tag.

```lua
smtvv.button_help_data.GetKeyboardHelpSsPlayerFrame(InTagName: string, InIconSize: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `InTagName` | string | the tag in the text |
| `InIconSize` | integer | the size of the sign: 32, 36 or 40 |

**Gives** list of integer

In the game: `GetKeyboardHelpSsPlayerFrame("test", 1)` gave `{}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetKeyboardHelpText_ByMappingEnum

Lists the letters or words of the keys for something in the button help.

```lua
smtvv.button_help_data.GetKeyboardHelpText_ByMappingEnum(InMappingType: E_BTN_HELP_MAPPING_KEY_TYPE) -> list of string
```

| Takes | Type | |
| --- | --- | --- |
| `InMappingType` | [E_BTN_HELP_MAPPING_KEY_TYPE](enums.md#e_btn_help_mapping_key_type) | what in the button help |

**Gives** list of string

In the game: `GetKeyboardHelpText_ByMappingEnum("Utl_Action")` gave `{"F"}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetKeyboardHelpText_ByRichTextTag

Lists the letters or words of the keys for a tag of a text.

```lua
smtvv.button_help_data.GetKeyboardHelpText_ByRichTextTag(InTagName: string) -> list of string
```

| Takes | Type | |
| --- | --- | --- |
| `InTagName` | string | the tag in the text |

**Gives** list of string

In the game: `GetKeyboardHelpText_ByRichTextTag("test")` gave `{}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetKeyboardIconDispNum_ByRichTextTag

Tells how many keys a tag of a text shows.

```lua
smtvv.button_help_data.GetKeyboardIconDispNum_ByRichTextTag(InTagName: string) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InTagName` | string | the tag in the text |

**Gives** integer

In the game: `GetKeyboardIconDispNum_ByRichTextTag("test")` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetKeyboardIconTextFont

Gives the font of a key's letter.

```lua
smtvv.button_help_data.GetKeyboardIconTextFont(InIconSize: integer) -> SlateFontInfo
```

| Takes | Type | |
| --- | --- | --- |
| `InIconSize` | integer | the size of the sign: 32, 36 or 40 |

**Gives** [SlateFontInfo](engine/values.md#slatefontinfo)

In the game: `GetKeyboardIconTextFont(1)` gave `{FontObject = "/Game/Design/Font/NotoSans-Bold_Font.NotoSans-Bold_Font", LetterSpacing = 0, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetKeyboardIconTexUV

Tells which parts of the picture make up a key of a size.

```lua
smtvv.button_help_data.GetKeyboardIconTexUV(InIconSize: E_BTN_ICON_SIZE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIconSize` | [E_BTN_ICON_SIZE](enums.md#e_btn_icon_size) | how large the sign is |

**Gives** list of integer

In the game: `GetKeyboardIconTexUV("SIZE_32")` gave `{6, 3, 7}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMouseIconType_ByFKey

Tells which picture of the mouse stands for a key.

```lua
smtvv.button_help_data.GetMouseIconType_ByFKey(InKey: Key) -> E_BTN_HELP_MOUSE_ICON_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `InKey` | [Key](engine/values.md#key) | the key |

**Gives** [E_BTN_HELP_MOUSE_ICON_TYPE](enums.md#e_btn_help_mouse_icon_type)

**Called by** 1 function of the game's Blueprints, in `WB_MouseAndKeyboardIcon`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMouseIconType_ByRichTextTag

Tells which picture of the mouse stands for a tag of a text.

```lua
smtvv.button_help_data.GetMouseIconType_ByRichTextTag(InTagName: string) -> E_BTN_HELP_MOUSE_ICON_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `InTagName` | string | the tag in the text |

**Gives** [E_BTN_HELP_MOUSE_ICON_TYPE](enums.md#e_btn_help_mouse_icon_type)

In the game: `GetMouseIconType_ByRichTextTag("test")` gave `"NOT_MOUSE_BUTTON"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPadBtnTexture_ByOptionSetting

Gives the picture with the signs of a controller, by the option "Button Icon Settings".

```lua
smtvv.button_help_data.GetPadBtnTexture_ByOptionSetting(InIconType: E_OPTION_CONTENT_BUTTON_ICON_TYPE, InIconSize: E_BTN_ICON_SIZE) -> Object
```

| Takes | Type | |
| --- | --- | --- |
| `InIconType` | [E_OPTION_CONTENT_BUTTON_ICON_TYPE](enums.md#e_option_content_button_icon_type) | which signs |
| `InIconSize` | [E_BTN_ICON_SIZE](enums.md#e_btn_icon_size) | how large the sign is |

**Gives** Object

In the game: `GetPadBtnTexture_ByOptionSetting("E_OPTION_CONTENT_BUTTON_ICON_TYPE_DEFAULT", "SIZE_32")` gave `"/Game/Design/UI/Icon/Button/Textures/icon_button_s32.icon_button_s32"` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_BtnIcon2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetPadBtnTexturePath_ByOptionSetting

Gives the path of the picture with the signs of a controller, by the option "Button Icon Settings".

```lua
smtvv.button_help_data.GetPadBtnTexturePath_ByOptionSetting(InIconType: E_OPTION_CONTENT_BUTTON_ICON_TYPE, InIconSize: E_BTN_ICON_SIZE) -> string
```

| Takes | Type | |
| --- | --- | --- |
| `InIconType` | [E_OPTION_CONTENT_BUTTON_ICON_TYPE](enums.md#e_option_content_button_icon_type) | which signs |
| `InIconSize` | [E_BTN_ICON_SIZE](enums.md#e_btn_icon_size) | how large the sign is |

**Gives** string

In the game: `GetPadBtnTexturePath_ByOptionSetting("E_OPTION_CONTENT_BUTTON_ICON_TYPE_DEFAULT", "SIZE_32")` gave `"/Game/Design/UI/Icon/Button/Textures/icon_button_s32"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsAxisMapping_ByMappingEnum

Tells whether something in the button help is an axis and not an action.

```lua
smtvv.button_help_data.IsAxisMapping_ByMappingEnum(InMappingType: E_BTN_HELP_MAPPING_KEY_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InMappingType` | [E_BTN_HELP_MAPPING_KEY_TYPE](enums.md#e_btn_help_mapping_key_type) | what in the button help |

**Gives** boolean

In the game: `IsAxisMapping_ByMappingEnum("Utl_Action")` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsExternalFontKey

Tells whether a key's sign is drawn with a letter and not a picture.

```lua
smtvv.button_help_data.IsExternalFontKey(InKey: Key) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InKey` | [Key](engine/values.md#key) | the key |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `WB_KeyboardIcon`.

*From the game's own Blueprints that use it.*

### IsKeyboardIconDraw_ByRichTextTag

Tells whether a tag of a text shows a key now and not a controller's button.

```lua
smtvv.button_help_data.IsKeyboardIconDraw_ByRichTextTag(InTagName: string) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InTagName` | string | the tag in the text |

**Gives** boolean

In the game: `IsKeyboardIconDraw_ByRichTextTag("test")` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### OnClickedBtnHelpFunc

Does what a button of the button help stands for, after a click on it.

```lua
smtvv.button_help_data.OnClickedBtnHelpFunc(InMappingType: E_BTN_HELP_MAPPING_KEY_TYPE, InIconIdx: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InMappingType` | [E_BTN_HELP_MAPPING_KEY_TYPE](enums.md#e_btn_help_mapping_key_type) | what in the button help |
| `InIconIdx` | integer | which of its signs was clicked, from 0 |

**Gives** whether it did something

**Called by** 1 function of the game's Blueprints, in `WB_BtnHelpSlot2`.

*Read in its code. From the game's own Blueprints that use it.*
