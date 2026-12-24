# The button help

`smtvv.btn_help2`, the game's `BPL_BtnHelp2`, a Blueprint the game loads when it needs it.

The row of buttons with words at the edge of the screen: "Confirm", "Back" and so on. There are two, a flat one and an upright one, told apart by the first input. A Blueprint.

| Function | What it does |
| --- | --- |
| [`BtnHelp_AddWidgetToNormalViewport`](#btnhelp_addwidgettonormalviewport) | Puts the button help straight onto the screen, without the game's order of windows. |
| [`BtnHelp_CancelReserveColors`](#btnhelp_cancelreservecolors) | Forgets the colours kept for the next change. |
| [`BtnHelp_Change`](#btnhelp_change) | Shows other buttons, from one of the game's sets. |
| [`BtnHelp_Change_Manual`](#btnhelp_change_manual) | Shows other buttons, from a list. |
| [`BtnHelp_Close`](#btnhelp_close) | Hides the button help. |
| [`BtnHelp_Close_All`](#btnhelp_close_all) | Hides both button helps. |
| [`BtnHelp_GetActiveColor_byEnum`](#btnhelp_getactivecolor_byenum) | Tells whether the button of an action is bright. |
| [`BtnHelp_GetAnimState`](#btnhelp_getanimstate) | Tells whether the button help is hidden, coming, shown or going. |
| [`BtnHelp_GetTextByEnum`](#btnhelp_gettextbyenum) | Gives one of the button help's words in the player's language, such as "Confirm". |
| [`BtnHelp_GetVisibility`](#btnhelp_getvisibility) | Tells whether the button help is shown. |
| [`BtnHelp_Open`](#btnhelp_open) | Shows the button help. |
| [`BtnHelp_Open_AsChildOfCanvas`](#btnhelp_open_aschildofcanvas) | Shows the button help inside another window. |
| [`BtnHelp_SetActiveColor_byEnum`](#btnhelp_setactivecolor_byenum) | Makes the button of an action bright or grey. |
| [`BtnHelp_SetActiveColor_byIdx`](#btnhelp_setactivecolor_byidx) | Makes a button bright or grey. |
| [`BtnHelp_SetActiveColor_Reserve`](#btnhelp_setactivecolor_reserve) | Keeps a button's colour for the next change of the buttons. |
| [`BtnHelp_SetActiveColors_All`](#btnhelp_setactivecolors_all) | Makes all buttons bright or grey. |
| [`BtnHelp_SetActiveColors_byEnum`](#btnhelp_setactivecolors_byenum) | Makes the buttons of several actions bright or grey. |
| [`BtnHelp_SetActiveColors_byIdx`](#btnhelp_setactivecolors_byidx) | Makes several buttons bright or grey. |
| [`BtnHelp_SetActiveColors_Reserve`](#btnhelp_setactivecolors_reserve) | Keeps several buttons' colours for the next change of the buttons. |
| [`BtnHelp_SetHoldEffect_All`](#btnhelp_setholdeffect_all) | Lets all buttons look pressed, or not. |
| [`BtnHelp_SetHoldEffect_byEnum`](#btnhelp_setholdeffect_byenum) | Lets the button of an action look pressed, or not. |
| [`BtnHelp_SetHoldEffect_byIdx`](#btnhelp_setholdeffect_byidx) | Lets a button look pressed, or not. |
| [`BtnHelp_SetIconMode`](#btnhelp_seticonmode) | Chooses whether the signs are those of a controller or of a keyboard. |
| [`BtnHelp_SetInfo_Manual`](#btnhelp_setinfo_manual) | Sets the buttons from a list, before they are shown. |
| [`BtnHelp_SetInfo_Preset`](#btnhelp_setinfo_preset) | Sets the buttons to one of the game's sets, before they are shown. |
| [`BtnHelp_SetPosType`](#btnhelp_setpostype) | Sets where the button help is. |
| [`BtnHelp_SetVisibility`](#btnhelp_setvisibility) | Shows or hides the button help, and keeps its buttons. |
| [`BtnHelp_SkipAnim`](#btnhelp_skipanim) | Ends the coming or going of the button help at once. |

### BtnHelp_AddWidgetToNormalViewport

Puts the button help straight onto the screen, without the game's order of windows.

```lua
smtvv.btn_help2.BtnHelp_AddWidgetToNormalViewport(InDirectionType: E_BTN_HELP_DIR)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |

**Called by** 1 function of the game's Blueprints, in `BP_TokyoMapUI`.

*From the game's own Blueprints that use it.*

### BtnHelp_CancelReserveColors

Forgets the colours kept for the next change.

```lua
smtvv.btn_help2.BtnHelp_CancelReserveColors(InDirectionType: E_BTN_HELP_DIR)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BtnHelp_Change

Shows other buttons, from one of the game's sets.

```lua
smtvv.btn_help2.BtnHelp_Change(InDirectionType: E_BTN_HELP_DIR, InPositionType: E_BTN_HELP_POS_TYPE, InHelpPattern: E_BTN_HELP_SET, CloseOtherHelp: boolean, SkipAnimation: boolean, ResetNowColor: boolean, ResetReserveColor: boolean, ResetHoldEffect: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `InPositionType` | [E_BTN_HELP_POS_TYPE](enums.md#e_btn_help_pos_type) | where on the screen |
| `InHelpPattern` | [E_BTN_HELP_SET](enums.md#e_btn_help_set) | which set |
| `CloseOtherHelp` | boolean | true hides the other button help |
| `SkipAnimation` | boolean | true changes at once |
| `ResetNowColor` | boolean | true gives the buttons shown now their usual colour |
| `ResetReserveColor` | boolean | true forgets the colours kept for the next ones |
| `ResetHoldEffect` | boolean |  |

**Called by** 37 functions of the game's Blueprints, among them `BattleCommand`, `MapCommonCtrl`, `BP_GardenFreeCameraManager`, `BP_TokyoMapUI`.

*From the game's own Blueprints that use it.*

### BtnHelp_Change_Manual

Shows other buttons, from a list.

```lua
smtvv.btn_help2.BtnHelp_Change_Manual(InDirectionType: E_BTN_HELP_DIR, InPositionType: E_BTN_HELP_POS_TYPE, InHelpInfo: list of BtnHelpInfo, CloseOtherHelp: boolean, SkipAnimation: boolean, ResetNowColor: boolean, ResetReserveColor: boolean, ResetHoldEffect: boolean) -> InHelpInfo: list of BtnHelpInfo
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `InPositionType` | [E_BTN_HELP_POS_TYPE](enums.md#e_btn_help_pos_type) | where on the screen |
| `InHelpInfo` | list of [BtnHelpInfo](structs.md#btnhelpinfo) | the buttons and their words |
| `CloseOtherHelp` | boolean | true hides the other button help |
| `SkipAnimation` | boolean | true changes at once |
| `ResetNowColor` | boolean | true gives the buttons shown now their usual colour |
| `ResetReserveColor` | boolean | true forgets the colours kept for the next ones |
| `ResetHoldEffect` | boolean |  |

**Gives** `InHelpInfo` (list of [BtnHelpInfo](structs.md#btnhelpinfo))

**Called by** 3 functions of the game's Blueprints, in `BP_CampItemCtrl`, `BP_CampQuestCtrl2`, `BP_ShopCtrl2`.

*From the game's own Blueprints that use it.*

### BtnHelp_Close

Hides the button help.

```lua
smtvv.btn_help2.BtnHelp_Close(InDirectionType: E_BTN_HELP_DIR, SkipAnimation: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `SkipAnimation` | boolean | true hides it at once |

**Called by** 22 functions of the game's Blueprints, among them `BattleMain`, `BP_StatusUICtrl`, `BP_DG_RotateSwitch`, `BP_CoasterSpline`.

*From the game's own Blueprints that use it.*

### BtnHelp_Close_All

Hides both button helps.

```lua
smtvv.btn_help2.BtnHelp_Close_All(SkipAnimation: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `SkipAnimation` | boolean | true hides them at once |

**Called by** 77 functions of the game's Blueprints, among them `BattleAutoBattleCtrl`, `BattleCharAction`, `BattleCommand`, `BP_StatusUICtrl`.

*From the game's own Blueprints that use it.*

### BtnHelp_GetActiveColor_byEnum

Tells whether the button of an action is bright.

```lua
smtvv.btn_help2.BtnHelp_GetActiveColor_byEnum(InDirectionType: E_BTN_HELP_DIR, InTargetMapping: E_BTN_HELP_MAPPING_KEY_TYPE) -> IsActive: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `InTargetMapping` | [E_BTN_HELP_MAPPING_KEY_TYPE](enums.md#e_btn_help_mapping_key_type) | the action |

**Gives** `IsActive` (boolean)

In the game: `BtnHelp_GetActiveColor_byEnum("DIR_HORIZONTAL", "Utl_Action")` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_LvUpEvent`, `BPL_MsgCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BtnHelp_GetAnimState

Tells whether the button help is hidden, coming, shown or going.

```lua
smtvv.btn_help2.BtnHelp_GetAnimState(InDirectionType: E_BTN_HELP_DIR) -> AnimState: E_BTN_HELP_UI_STATE
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |

**Gives** `AnimState` ([E_BTN_HELP_UI_STATE](enums.md#e_btn_help_ui_state))

In the game: `BtnHelp_GetAnimState("DIR_HORIZONTAL")` gave `"NOT_ACTIVE"` on the map and in a battle

**Called by** 14 functions of the game's Blueprints, among them `BP_StatusUICtrl`, `BP_TokyoMapUI`, `BP_LvUpEvent`, `BP_CampQuestCtrl2`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BtnHelp_GetTextByEnum

Gives one of the button help's words in the player's language, such as "Confirm".

```lua
smtvv.btn_help2.BtnHelp_GetTextByEnum(InMsgEnum: E_BTN_HELP_MSG_TYPE) -> HelpText: text
```

| Takes | Type | |
| --- | --- | --- |
| `InMsgEnum` | [E_BTN_HELP_MSG_TYPE](enums.md#e_btn_help_msg_type) | which word |

**Gives** `HelpText` (text)

In the game: `BtnHelp_GetTextByEnum("E_BTN_HELP_MSG_TYPE_ACTION")` gave `"Confirm"` on the map and in a battle

**Called by** 17 functions of the game's Blueprints, among them `BP_StatusUICtrl`, `MapCommonCtrl`, `BP_CoasterSpline`, `MapDaathEnemyBase`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BtnHelp_GetVisibility

Tells whether the button help is shown.

```lua
smtvv.btn_help2.BtnHelp_GetVisibility(InDirectionType: E_BTN_HELP_DIR) -> IsVisible: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |

**Gives** `IsVisible` (boolean)

In the game: `BtnHelp_GetVisibility("DIR_HORIZONTAL")` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BtnHelp_Open

Shows the button help.

```lua
smtvv.btn_help2.BtnHelp_Open(InDirectionType: E_BTN_HELP_DIR, InPositionType: E_BTN_HELP_POS_TYPE, SkipAnimation: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `InPositionType` | [E_BTN_HELP_POS_TYPE](enums.md#e_btn_help_pos_type) | where on the screen |
| `SkipAnimation` | boolean | true shows it at once |

```lua
smtvv.btn_help2.BtnHelp_Open(0, 0, false)
```

**Called by** 29 functions of the game's Blueprints, among them `BattleMain`, `BP_StatusUICtrl`, `BP_EventPause`, `BP_MovieCtrl`.

*From the game's own Blueprints that use it.*

### BtnHelp_Open_AsChildOfCanvas

Shows the button help inside another window.

```lua
smtvv.btn_help2.BtnHelp_Open_AsChildOfCanvas(InDirectionType: E_BTN_HELP_DIR, InPositionType: E_BTN_HELP_POS_TYPE, SkipAnimation: boolean, InCanvasPanel: CanvasPanel) -> InCanvasPanel: CanvasPanel
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `InPositionType` | [E_BTN_HELP_POS_TYPE](enums.md#e_btn_help_pos_type) | where on the screen |
| `SkipAnimation` | boolean | true shows it at once |
| `InCanvasPanel` | CanvasPanel | the part of the window it goes into |

**Gives** `InCanvasPanel` (CanvasPanel)

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BtnHelp_SetActiveColor_byEnum

Makes the button of an action bright or grey.

```lua
smtvv.btn_help2.BtnHelp_SetActiveColor_byEnum(InDirectionType: E_BTN_HELP_DIR, InTargetMapping: E_BTN_HELP_MAPPING_KEY_TYPE, IsActiveColor: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `InTargetMapping` | [E_BTN_HELP_MAPPING_KEY_TYPE](enums.md#e_btn_help_mapping_key_type) | the action |
| `IsActiveColor` | boolean | true for bright |

**Called by** 9 functions of the game's Blueprints, among them `MapCommonCtrl`, `BP_GardenManager`, `BP_LvUpEvent`, `BP_ShopCtrl2`.

*From the game's own Blueprints that use it.*

### BtnHelp_SetActiveColor_byIdx

Makes a button bright or grey.

```lua
smtvv.btn_help2.BtnHelp_SetActiveColor_byIdx(InDirectionType: E_BTN_HELP_DIR, InBtnHelpIndex: integer, IsActiveColor: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `InBtnHelpIndex` | integer | its place in the row, from 0 |
| `IsActiveColor` | boolean | true for bright |

**Called by** 11 functions of the game's Blueprints, among them `BP_StatusUICtrl`, `MM_M030_AddVirtualTrainer`, `MM_M030_EM2180`, `MM_M062_EM2120`.

*From the game's own Blueprints that use it.*

### BtnHelp_SetActiveColor_Reserve

Keeps a button's colour for the next change of the buttons.

```lua
smtvv.btn_help2.BtnHelp_SetActiveColor_Reserve(InDirectionType: E_BTN_HELP_DIR, InBtnHelpIndex: integer, IsActiveColor: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `InBtnHelpIndex` | integer | its place in the row, from 0 |
| `IsActiveColor` | boolean | true for bright |

**Called by** 2 functions of the game's Blueprints, in `BP_DifficulitySelectCtrl_2`, `BP_SaveLoadCtrl_2`.

*From the game's own Blueprints that use it.*

### BtnHelp_SetActiveColors_All

Makes all buttons bright or grey.

```lua
smtvv.btn_help2.BtnHelp_SetActiveColors_All(InDirectionType: E_BTN_HELP_DIR, IsActive: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `IsActive` | boolean | true for bright |

**Called by** 22 functions of the game's Blueprints, among them `BattleCommand`, `BP_StatusUICtrl`, `MapCommonCtrl`, `BP_MapTopCamera`.

*From the game's own Blueprints that use it.*

### BtnHelp_SetActiveColors_byEnum

Makes the buttons of several actions bright or grey.

```lua
smtvv.btn_help2.BtnHelp_SetActiveColors_byEnum(InDirectionType: E_BTN_HELP_DIR, InActiveColorInfo: list of ST_BtnHelp_ColorInfo_byEnum)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `InActiveColorInfo` | list of [ST_BtnHelp_ColorInfo_byEnum](structs.md#st_btnhelp_colorinfo_byenum) | for each the action and whether it is bright |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BtnHelp_SetActiveColors_byIdx

Makes several buttons bright or grey.

```lua
smtvv.btn_help2.BtnHelp_SetActiveColors_byIdx(InDirectionType: E_BTN_HELP_DIR, InActiveColorInfo: list of ST_BtnHelp_ColorInfo_byIdx) -> InActiveColorInfo: list of ST_BtnHelp_ColorInfo_byIdx
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `InActiveColorInfo` | list of [ST_BtnHelp_ColorInfo_byIdx](structs.md#st_btnhelp_colorinfo_byidx) | for each its place in the row and whether it is bright |

**Gives** `InActiveColorInfo` (list of [ST_BtnHelp_ColorInfo_byIdx](structs.md#st_btnhelp_colorinfo_byidx))

**Called by** 40 functions of the game's Blueprints, among them `BattleCommand`, `BP_TalkCtrl`, `BP_NameEntry`, `BP_EventScript`.

*From the game's own Blueprints that use it.*

### BtnHelp_SetActiveColors_Reserve

Keeps several buttons' colours for the next change of the buttons.

```lua
smtvv.btn_help2.BtnHelp_SetActiveColors_Reserve(InDirectionType: E_BTN_HELP_DIR, InReserveColorInfo: list of ST_BtnHelp_ColorInfo_byIdx) -> InReserveColorInfo: list of ST_BtnHelp_ColorInfo_byIdx
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `InReserveColorInfo` | list of [ST_BtnHelp_ColorInfo_byIdx](structs.md#st_btnhelp_colorinfo_byidx) | for each its place in the row and whether it is bright |

**Gives** `InReserveColorInfo` (list of [ST_BtnHelp_ColorInfo_byIdx](structs.md#st_btnhelp_colorinfo_byidx))

**Called by** 11 functions of the game's Blueprints, among them `BP_CampQuestCtrl2`, `BP_CampTopCtrl`, `WB_Minimap`, `BP_BattleCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### BtnHelp_SetHoldEffect_All

Lets all buttons look pressed, or not.

```lua
smtvv.btn_help2.BtnHelp_SetHoldEffect_All(InDirectionType: E_BTN_HELP_DIR, IsHold: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `IsHold` | boolean | true for pressed |

**Called by** 18 functions of the game's Blueprints, among them `BattleCommand`, `BattleMain`, `BP_StatusUICtrl`, `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### BtnHelp_SetHoldEffect_byEnum

Lets the button of an action look pressed, or not.

```lua
smtvv.btn_help2.BtnHelp_SetHoldEffect_byEnum(InDirectionType: E_BTN_HELP_DIR, TargetMapping: E_BTN_HELP_MAPPING_KEY_TYPE, IsHold: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `TargetMapping` | [E_BTN_HELP_MAPPING_KEY_TYPE](enums.md#e_btn_help_mapping_key_type) | the action |
| `IsHold` | boolean | true for pressed |

**Called by** 756 functions of the game's Blueprints, among them `BP_TalkCtrl`, `BP_NameEntry`, `BP_EventScript`, `MM_M016_E0871`.

*From the game's own Blueprints that use it.*

### BtnHelp_SetHoldEffect_byIdx

Lets a button look pressed, or not.

```lua
smtvv.btn_help2.BtnHelp_SetHoldEffect_byIdx(InDirectionType: E_BTN_HELP_DIR, HelpIndex: integer, IsHold: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `HelpIndex` | integer | its place in the row, from 0 |
| `IsHold` | boolean | true for pressed |

**Called by** 5 functions of the game's Blueprints, among them `MM_M030_AddVirtualTrainer`, `MM_M030_EM2180`, `MM_M062_EM2120`, `WB_ResultTop`.

*From the game's own Blueprints that use it.*

### BtnHelp_SetIconMode

Chooses whether the signs are those of a controller or of a keyboard.

```lua
smtvv.btn_help2.BtnHelp_SetIconMode(IsGamePad: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsGamePad` | boolean | true for a controller |

**Called by** 2 functions of the game's Blueprints, in `BP_UIDebug_BtnHelp_SetIcon_GamePad`, `BP_UIDebug_BtnHelp_SetIcon_KeyBoard`.

*From the game's own Blueprints that use it.*

### BtnHelp_SetInfo_Manual

Sets the buttons from a list, before they are shown.

```lua
smtvv.btn_help2.BtnHelp_SetInfo_Manual(InDirectionType: E_BTN_HELP_DIR, InHelpInfo: list of BtnHelpInfo)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `InHelpInfo` | list of [BtnHelpInfo](structs.md#btnhelpinfo) | the buttons and their words |

**Called by** 16 functions of the game's Blueprints, among them `BP_StatusUICtrl`, `MapCommonCtrl`, `BP_CoasterSpline`, `MapDaathEnemyBase`.

*From the game's own Blueprints that use it.*

### BtnHelp_SetInfo_Preset

Sets the buttons to one of the game's sets, before they are shown.

```lua
smtvv.btn_help2.BtnHelp_SetInfo_Preset(InDirectionType: E_BTN_HELP_DIR, InHelpPattern: E_BTN_HELP_SET)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `InHelpPattern` | [E_BTN_HELP_SET](enums.md#e_btn_help_set) | which set |

**Called by** 14 functions of the game's Blueprints, among them `BattleMain`, `BP_EventPause`, `BP_MovieCtrl`, `BP_DG_RotateSwitch`.

*From the game's own Blueprints that use it.*

### BtnHelp_SetPosType

Sets where the button help is.

```lua
smtvv.btn_help2.BtnHelp_SetPosType(InDirectionType: E_BTN_HELP_DIR, InPositionType: E_BTN_HELP_POS_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `InPositionType` | [E_BTN_HELP_POS_TYPE](enums.md#e_btn_help_pos_type) | where on the screen |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BtnHelp_SetVisibility

Shows or hides the button help, and keeps its buttons.

```lua
smtvv.btn_help2.BtnHelp_SetVisibility(InDirectionType: E_BTN_HELP_DIR, IsVisible: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |
| `IsVisible` | boolean | true shows it |

**Called by** 26 functions of the game's Blueprints, among them `BP_TalkCtrl`, `BP_EventScript`, `MM_M030_AddVirtualTrainer`, `MM_M030_EM2180`.

*From the game's own Blueprints that use it.*

### BtnHelp_SkipAnim

Ends the coming or going of the button help at once.

```lua
smtvv.btn_help2.BtnHelp_SkipAnim(InDirectionType: E_BTN_HELP_DIR)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirectionType` | [E_BTN_HELP_DIR](enums.md#e_btn_help_dir) | 0 for the flat button help, 1 for the upright one |

**Called by** 3 functions of the game's Blueprints, in `BP_StatusUICtrl`, `BP_OptionCtrl_2`.

*From the game's own Blueprints that use it.*
