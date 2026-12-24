# The options

`/Script/Project.OptionBase`, a kind of `Actor`.

The window with the options. The Blueprint is `BP_OptionCtrl_2_C`. The options stand in six groups (`category`), each with its lines (`SlotIndex`); each line has choices (`ItemIndex`). Groups 4 and 5 are the keys. The options themselves are kept by [`smtvv.system_data`](../system_data.md).

| Function | What it does |
| --- | --- |
| [`ApplyChangedValue`](#applychangedvalue) | Takes over the changes. |
| [`ApplyTimedItemSettings`](#applytimeditemsettings) | Tries out what has to be confirmed in time. |
| [`DiscardKeySelect`](#discardkeyselect) | Takes back the changes to the keys of a group. |
| [`GetCategoryMax`](#getcategorymax) | Counts the groups: 6. |
| [`GetDetailMainTextID`](#getdetailmaintextid) | Gives the text of a line's long explanation. |
| [`GetDetailTitleID`](#getdetailtitleid) | Gives the title of a line's long explanation. |
| [`GetEtcSaveNeeds`](#getetcsaveneeds) | Tells whether the options must be saved. |
| [`GetHelpMessageId`](#gethelpmessageid) | Gives the text that explains a line. |
| [`GetItemIndex`](#getitemindex) | Gives the choice of a line. |
| [`GetKeySelectSlotSubText`](#getkeyselectslotsubtext) | Gives a line's key. |
| [`GetSelectedVoiceType`](#getselectedvoicetype) | Gives the language of the voices that is chosen. |
| [`GetSelectionNum`](#getselectionnum) | Counts the choices of a line. |
| [`GetSlotBtnIcon`](#getslotbtnicon) | Gives the button shown on a line. |
| [`GetSlotListLength`](#getslotlistlength) | Counts the lines of a group. |
| [`GetSlotMainText`](#getslotmaintext) | Gives a line's name. |
| [`GetSlotSubText`](#getslotsubtext) | Gives the text of its choice. |
| [`GetSlotType`](#getslottype) | Tells what kind of line it is: choices, a bar, a key. |
| [`Initialize`](#initialize) | Fills the window. |
| [`IsAlreadyUsingKey`](#isalreadyusingkey) | Tells whether another line has the key. |
| [`IsChangedItemIndex`](#ischangeditemindex) | Tells whether anything was changed. |
| [`IsChangedKeyboardLayout`](#ischangedkeyboardlayout) | Tells whether the keyboard has another layout now. |
| [`IsChangedSettingsbyExternalControl`](#ischangedsettingsbyexternalcontrol) | Tells whether something outside changed them, such as Alt and Enter. |
| [`IsChangedTimedItemIndex`](#ischangedtimeditemindex) | Tells whether something was changed that has to be confirmed in time, such as the size of the picture. |
| [`IsEnableKey`](#isenablekey) | Tells whether a key can be used for a line. |
| [`IsExistDLC`](#isexistdlc) | The Blueprint answers whether the player has an extra. |
| [`IsExistUnsetMainKeySelect`](#isexistunsetmainkeyselect) | Tells whether something in a group has no first key. |
| [`IsKeySelectCancel`](#iskeyselectcancel) | Tells whether a key means "back" while one is chosen. |
| [`IsMainKeySlot`](#ismainkeyslot) | Tells whether a line is the first key for something, not the second. |
| [`IsMouseOnlyKeySlot`](#ismouseonlykeyslot) | Tells whether a line takes only buttons of the mouse. |
| [`IsSelectableSlot`](#isselectableslot) | Tells whether a line can be changed now. |
| [`RecordCategoryKeySelect`](#recordcategorykeyselect) | Takes over the keys of a group. |
| [`RecordNowWindowsSettings`](#recordnowwindowssettings) | Notes the settings of the picture as they are now. |
| [`RefrectDisplayBrightness`](#refrectdisplaybrightness) | The Blueprint shows a brightness. |
| [`RefrectSettingsDuringOptionControl`](#refrectsettingsduringoptioncontrol) | Lets a change be seen or heard at once, such as a volume. |
| [`ResetKeySelectList`](#resetkeyselectlist) | Reads the keys again. |
| [`SetDefaultValue`](#setdefaultvalue) | Puts a group back to what the game starts with. |
| [`SetItemIndex`](#setitemindex) | Changes the choice of a line. It counts once the window is closed with yes. |
| [`SetSlotKeySelect`](#setslotkeyselect) | Gives a line a key. |
| [`UnsetSlotKeySelect`](#unsetslotkeyselect) | Takes a line's key away. |

### ApplyChangedValue

Takes over the changes.

```lua
ApplyChangedValue()
```

**Called by** 2 functions of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### ApplyTimedItemSettings

Tries out what has to be confirmed in time.

```lua
ApplyTimedItemSettings(Reset: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Reset` | boolean | true to take it back |

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### DiscardKeySelect

Takes back the changes to the keys of a group.

```lua
DiscardKeySelect(category: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group |

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCategoryMax

Counts the groups: 6.

```lua
GetCategoryMax() -> integer
```

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDetailMainTextID

Gives the text of a line's long explanation.

```lua
GetDetailMainTextID(category: integer, SlotIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group |
| `SlotIndex` | integer | the line |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDetailTitleID

Gives the title of a line's long explanation.

```lua
GetDetailTitleID(category: integer, SlotIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group |
| `SlotIndex` | integer | the line |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetEtcSaveNeeds

Tells whether the options must be saved.

```lua
GetEtcSaveNeeds() -> boolean
```

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetHelpMessageId

Gives the text that explains a line.

```lua
GetHelpMessageId(category: integer, SlotIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group |
| `SlotIndex` | integer | the line |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code.*

### GetItemIndex

Gives the choice of a line.

```lua
GetItemIndex(category: integer, SlotIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group |
| `SlotIndex` | integer | the line |

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetKeySelectSlotSubText

Gives a line's key.

```lua
GetKeySelectSlotSubText(dst: Interface, category: integer, SlotIndex: integer, pMsgAsset: ScriptMessageAsset) -> colorType: integer, KeyType: Key
```

| Takes | Type | |
| --- | --- | --- |
| `dst` | Interface | the object that gets the text |
| `category` | integer | the group |
| `SlotIndex` | integer | the line |
| `pMsgAsset` | ScriptMessageAsset | the texts |

**Gives** its colour and the key

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSelectedVoiceType

Gives the language of the voices that is chosen.

```lua
GetSelectedVoiceType() -> E_OPTION_CONTENT_LANGUAGE_TYPE
```

**Gives** [E_OPTION_CONTENT_LANGUAGE_TYPE](../enums.md#e_option_content_language_type)

**Called by** 4 functions of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSelectionNum

Counts the choices of a line.

```lua
GetSelectionNum(category: integer, SlotIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group |
| `SlotIndex` | integer | the line |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSlotBtnIcon

Gives the button shown on a line.

```lua
GetSlotBtnIcon(category: integer, SlotIndex: integer) -> E_BTN_HELP_MAPPING_KEY_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group |
| `SlotIndex` | integer | the line |

**Gives** [E_BTN_HELP_MAPPING_KEY_TYPE](../enums.md#e_btn_help_mapping_key_type)

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSlotListLength

Counts the lines of a group.

```lua
GetSlotListLength(category: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group |

**Gives** integer

**Called by** 5 functions of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSlotMainText

Gives a line's name.

```lua
GetSlotMainText(category: integer, SlotIndex: integer, pMsgAsset: ScriptMessageAsset) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group |
| `SlotIndex` | integer | the line |
| `pMsgAsset` | ScriptMessageAsset | the texts |

**Gives** text

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSlotSubText

Gives the text of its choice.

```lua
GetSlotSubText(dst: Interface, category: integer, SlotIndex: integer, pMsgAsset: ScriptMessageAsset, pDifficultyMsgAsset: ScriptMessageAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `dst` | Interface | the object that gets the text |
| `category` | integer | the group |
| `SlotIndex` | integer | the line |
| `pMsgAsset` | ScriptMessageAsset | the texts |
| `pDifficultyMsgAsset` | ScriptMessageAsset | the texts of the difficulties |

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSlotType

Tells what kind of line it is: choices, a bar, a key.

```lua
GetSlotType(category: integer, SlotIndex: integer) -> E_OPTION_SLOT_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group |
| `SlotIndex` | integer | the line |

**Gives** [E_OPTION_SLOT_TYPE](../enums.md#e_option_slot_type)

**Called by** 2 functions of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### Initialize

Fills the window.

```lua
Initialize(UseType: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `UseType` | integer | from where it is opened: 0 the title, 2 the first start of the game, else the menu |

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsAlreadyUsingKey

Tells whether another line has the key.

```lua
IsAlreadyUsingKey(Key: Key, category: integer, Index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Key` | [Key](../engine/values.md#key) | the key |
| `category` | integer | the group |
| `Index` | integer | the line |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsChangedItemIndex

Tells whether anything was changed.

```lua
IsChangedItemIndex() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*From the game's own Blueprints that use it.*

### IsChangedKeyboardLayout

Tells whether the keyboard has another layout now.

```lua
IsChangedKeyboardLayout() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsChangedSettingsbyExternalControl

Tells whether something outside changed them, such as Alt and Enter.

```lua
IsChangedSettingsbyExternalControl() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsChangedTimedItemIndex

Tells whether something was changed that has to be confirmed in time, such as the size of the picture.

```lua
IsChangedTimedItemIndex() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*From the game's own Blueprints that use it.*

### IsEnableKey

Tells whether a key can be used for a line.

```lua
IsEnableKey(Key: Key, category: integer, Index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Key` | [Key](../engine/values.md#key) | the key |
| `category` | integer | the group |
| `Index` | integer | the line |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsExistDLC

The Blueprint answers whether the player has an extra.

```lua
IsExistDLC(dlcType: E_OPTION_DLC_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `dlcType` | [E_OPTION_DLC_TYPE](../enums.md#e_option_dlc_type) | the extra |

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### IsExistUnsetMainKeySelect

Tells whether something in a group has no first key.

```lua
IsExistUnsetMainKeySelect(category: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsKeySelectCancel

Tells whether a key means "back" while one is chosen.

```lua
IsKeySelectCancel(Key: Key) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Key` | [Key](../engine/values.md#key) | the key |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsMainKeySlot

Tells whether a line is the first key for something, not the second.

```lua
IsMainKeySlot(category: integer, Index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group |
| `Index` | integer | the line |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsMouseOnlyKeySlot

Tells whether a line takes only buttons of the mouse.

```lua
IsMouseOnlyKeySlot(category: integer, Index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group |
| `Index` | integer | the line |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsSelectableSlot

Tells whether a line can be changed now.

```lua
IsSelectableSlot(category: integer, SlotIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group |
| `SlotIndex` | integer | the line |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### RecordCategoryKeySelect

Takes over the keys of a group.

```lua
RecordCategoryKeySelect(category: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group |

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### RecordNowWindowsSettings

Notes the settings of the picture as they are now.

```lua
RecordNowWindowsSettings(Initialize: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Initialize` | boolean | true when the window opens |

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*From the game's own Blueprints that use it.*

### RefrectDisplayBrightness

The Blueprint shows a brightness.

```lua
RefrectDisplayBrightness(Volume: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Volume` | integer | how bright |

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### RefrectSettingsDuringOptionControl

Lets a change be seen or heard at once, such as a volume.

```lua
RefrectSettingsDuringOptionControl(category: integer, SlotIndex: integer) -> E_OPTION_ADDITIONAL_RESPONCE
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group |
| `SlotIndex` | integer | the line |

**Gives** what the window has to do besides

**Called by** 2 functions of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetKeySelectList

Reads the keys again.

```lua
ResetKeySelectList()
```

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### SetDefaultValue

Puts a group back to what the game starts with.

```lua
SetDefaultValue(in_Category: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `in_Category` | integer | the group |

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### SetItemIndex

Changes the choice of a line. It counts once the window is closed with yes.

```lua
SetItemIndex(category: integer, SlotIndex: integer, newItemIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group |
| `SlotIndex` | integer | the line |
| `newItemIndex` | integer | the choice, from 0 |

**Called by** 2 functions of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSlotKeySelect

Gives a line a key.

```lua
SetSlotKeySelect(Key: Key, category: integer, Index: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Key` | [Key](../engine/values.md#key) | the key |
| `category` | integer | the group |
| `Index` | integer | the line |

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### UnsetSlotKeySelect

Takes a line's key away.

```lua
UnsetSlotKeySelect(category: integer, Index: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group |
| `Index` | integer | the line |

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*
