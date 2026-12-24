# The tutorial window

`smtvv.tutorial_window_ctrl2`, the game's `BPL_TutorialWindowCtrl2`, a Blueprint the game loads when it needs it.

The large window with a title and a text to scroll, which the game uses for tutorials, rewards and add-ons. Open it, set its texts, let `BPL_TutorialWIndow2_CheckInputAndUpdateScroll` run every frame, and close it. A Blueprint.

| Function | What it does |
| --- | --- |
| [`BPL_TutorialWIndow2_CheckInputAndUpdateScroll`](#bpl_tutorialwindow2_checkinputandupdatescroll) | Lets the player scroll the text. It has to run every frame while the window is open. |
| [`BPL_TutorialWIndow2_Close`](#bpl_tutorialwindow2_close) | Closes the window. |
| [`BPL_TutorialWIndow2_GetAnimState`](#bpl_tutorialwindow2_getanimstate) | Tells whether the window is closed, opening, open or closing. |
| [`BPL_TutorialWIndow2_GetScrollState`](#bpl_tutorialwindow2_getscrollstate) | Tells whether the text is too long for the window, and how far it is scrolled, 0 to 1. |
| [`BPL_TutorialWIndow2_IsClickedByMouse`](#bpl_tutorialwindow2_isclickedbymouse) | Tells whether the player clicked the window's button. |
| [`BPL_TutorialWIndow2_IsNeedAmuletTutorial`](#bpl_tutorialwindow2_isneedamulettutorial) | Tells whether a new Talisman still has to be explained. |
| [`BPL_TutorialWIndow2_Move_Bottom`](#bpl_tutorialwindow2_move_bottom) | Scrolls to the end. |
| [`BPL_TutorialWIndow2_Move_Top`](#bpl_tutorialwindow2_move_top) | Scrolls to the start. |
| [`BPL_TutorialWIndow2_Open`](#bpl_tutorialwindow2_open) | Opens the window. |
| [`BPL_TutorialWIndow2_Page_Down`](#bpl_tutorialwindow2_page_down) | Scrolls down by a page. |
| [`BPL_TutorialWIndow2_Page_Up`](#bpl_tutorialwindow2_page_up) | Scrolls up by a page. |
| [`BPL_TutorialWIndow2_Scroll_Down`](#bpl_tutorialwindow2_scroll_down) | Scrolls down by a line. |
| [`BPL_TutorialWIndow2_Scroll_Up`](#bpl_tutorialwindow2_scroll_up) | Scrolls up by a line. |
| [`BPL_TutorialWIndow2_SetInfo_AmuletMsg`](#bpl_tutorialwindow2_setinfo_amuletmsg) | Sets title and text to the ones for a new Talisman. |
| [`BPL_TutorialWIndow2_SetInfo_ApplyDLC`](#bpl_tutorialwindow2_setinfo_applydlc) | Sets title and text to the add-ons that are new. |
| [`BPL_TutorialWIndow2_SetInfo_BenefitDevil`](#bpl_tutorialwindow2_setinfo_benefitdevil) | Sets title and text to the demons a finished game gives. |
| [`BPL_TutorialWIndow2_SetInfo_BenefitItem`](#bpl_tutorialwindow2_setinfo_benefititem) | Sets title and text to the items a finished game gives. |
| [`BPL_TutorialWIndow2_SetInfo_IconHelp`](#bpl_tutorialwindow2_setinfo_iconhelp) | Sets title and text to the ones that explain the icons. |
| [`BPL_TutorialWIndow2_SetInfo_InvalidDLC`](#bpl_tutorialwindow2_setinfo_invaliddlc) | Sets title and text to the add-ons that are gone. |
| [`BPL_TutorialWIndow2_SetInfo_MimanReward`](#bpl_tutorialwindow2_setinfo_mimanreward) | Sets title and text to the rewards for the Miman. |
| [`BPL_TutorialWIndow2_SetInfo_PresetPattern`](#bpl_tutorialwindow2_setinfo_presetpattern) | Sets title and text to one of the game's tutorials. |
| [`BPL_TutorialWIndow2_SetInfo_ReleasedKamui`](#bpl_tutorialwindow2_setinfo_releasedkamui) | Sets title and text to the list of Miracles that can be learned now. |
| [`BPL_TutorialWIndow2_SetMainText_byID`](#bpl_tutorialwindow2_setmaintext_byid) | Sets the text from a message file. |
| [`BPL_TutorialWIndow2_SetMainText_byLabel`](#bpl_tutorialwindow2_setmaintext_bylabel) | Sets the text from a message file. |
| [`BPL_TutorialWIndow2_SetScrollOffset`](#bpl_tutorialwindow2_setscrolloffset) | Scrolls to a line. |
| [`BPL_TutorialWIndow2_SetTextJustification`](#bpl_tutorialwindow2_settextjustification) | Sets whether the text stands left, in the middle or right. |
| [`BPL_TutorialWIndow2_SetTitle_byID`](#bpl_tutorialwindow2_settitle_byid) | Sets the title from a message file. |
| [`BPL_TutorialWIndow2_SetTitle_byLabel`](#bpl_tutorialwindow2_settitle_bylabel) | Sets the title from a message file. |

### BPL_TutorialWIndow2_CheckInputAndUpdateScroll

Lets the player scroll the text. It has to run every frame while the window is open.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_CheckInputAndUpdateScroll(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** 136 functions of the game's Blueprints, among them `BattleActionTask`, `BattleCommand`, `BP_StatusUICtrl`, `BP_DLCAnnouncer`.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_Close

Closes the window.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_Close(IsPlaySE: boolean, IsSkipAnimation: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |
| `IsSkipAnimation` | boolean | true closes it at once |

**Called by** 137 functions of the game's Blueprints, among them `BattleActionTask`, `BattleCommand`, `BP_StatusUICtrl`, `BP_DLCAnnouncer`.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_GetAnimState

Tells whether the window is closed, opening, open or closing.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_GetAnimState() -> AnimState: E_TutorialWindow_WidgetState
```

**Gives** `AnimState` ([E_TutorialWindow_WidgetState](enums.md#e_tutorialwindow_widgetstate))

In the game: `BPL_TutorialWIndow2_GetAnimState()` gave `"NOT_ACTIVE"` on the map and in a battle

**Called by** 35 functions of the game's Blueprints, among them `BattleActionTask`, `BattleCommand`, `BP_StatusUICtrl`, `BP_DLCAnnouncer`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_TutorialWIndow2_GetScrollState

Tells whether the text is too long for the window, and how far it is scrolled, 0 to 1.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_GetScrollState() -> IsRequiredScroll: boolean, ScrollPosRate: number
```

**Gives** `IsRequiredScroll` (boolean), `ScrollPosRate` (number)

In the game: `BPL_TutorialWIndow2_GetScrollState()` gave `false, 0` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_TutorialWIndow2_IsClickedByMouse

Tells whether the player clicked the window's button.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_IsClickedByMouse() -> IsClicked: boolean
```

**Gives** `IsClicked` (boolean)

In the game: `BPL_TutorialWIndow2_IsClickedByMouse()` gave `false` on the map and in a battle

**Called by** 134 functions of the game's Blueprints, among them `BattleCommand`, `BP_StatusUICtrl`, `BP_DLCAnnouncer`, `BP_EventScript`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_TutorialWIndow2_IsNeedAmuletTutorial

Tells whether a new Talisman still has to be explained.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_IsNeedAmuletTutorial(NowGetAmuletType: E_AmuletTutorial_MsgType) -> IsNeedTutorial: boolean, IsReifu: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NowGetAmuletType` | [E_AmuletTutorial_MsgType](enums.md#e_amulettutorial_msgtype) | which Talisman |

**Gives** `IsNeedTutorial` (boolean), `IsReifu` (boolean)

In the game: `BPL_TutorialWIndow2_IsNeedAmuletTutorial("00_DUMMY")` gave `false, false` on the map and in a battle

**Called by** 59 functions of the game's Blueprints, among them `BP_EventScript`, `MM_M060_E0763`, `MM_M060_E0764`, `MM_M060_E3001_Direct`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_TutorialWIndow2_Move_Bottom

Scrolls to the end.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_Move_Bottom(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_Move_Top

Scrolls to the start.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_Move_Top(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_Open

Opens the window.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_Open(InWidgetPrio: E_WIDGET_PRIO, IsPlaySE: boolean, IsSkipAnimation: boolean, IsDrawBlackCurtain: boolean, IsEscClose: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InWidgetPrio` | [E_WIDGET_PRIO](enums.md#e_widget_prio) | how far in front it is; the game uses 19 and 27 |
| `IsPlaySE` | boolean | true plays the sound |
| `IsSkipAnimation` | boolean | true opens it at once |
| `IsDrawBlackCurtain` | boolean | true makes the rest of the screen darker |
| `IsEscClose` | boolean | true lets the Escape key close it |

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_Open(27, true, false, true, false)
```

**Called by** 138 functions of the game's Blueprints, among them `BattleActionTask`, `BattleCommand`, `BP_StatusUICtrl`, `BP_DLCAnnouncer`.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_Page_Down

Scrolls down by a page.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_Page_Down(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_Page_Up

Scrolls up by a page.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_Page_Up(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_Scroll_Down

Scrolls down by a line.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_Scroll_Down(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_Scroll_Up

Scrolls up by a line.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_Scroll_Up(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_SetInfo_AmuletMsg

Sets title and text to the ones for a new Talisman.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetInfo_AmuletMsg(InAmuletType: E_AmuletTutorial_MsgType)
```

| Takes | Type | |
| --- | --- | --- |
| `InAmuletType` | [E_AmuletTutorial_MsgType](enums.md#e_amulettutorial_msgtype) | which Talisman |

**Called by** 59 functions of the game's Blueprints, among them `BP_EventScript`, `MM_M060_E0763`, `MM_M060_E0764`, `MM_M060_E3001_Direct`.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_SetInfo_ApplyDLC

Sets title and text to the add-ons that are new.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetInfo_ApplyDLC(InContentsMsgLabel: list of name)
```

| Takes | Type | |
| --- | --- | --- |
| `InContentsMsgLabel` | list of name | the labels of their lines |

**Called by** 1 function of the game's Blueprints, in `BP_DLCAnnouncer`.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_SetInfo_BenefitDevil

Sets title and text to the demons a finished game gives.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetInfo_BenefitDevil(InTitleLabel: name, InDevilMsgList: BenefitDevilMsgDataList)
```

| Takes | Type | |
| --- | --- | --- |
| `InTitleLabel` | name | the title's label |
| `InDevilMsgList` | [BenefitDevilMsgDataList](structs.md#benefitdevilmsgdatalist) | the demons |

**Called by** 1 function of the game's Blueprints, in `BP_BenefitSelectCtrl`.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_SetInfo_BenefitItem

Sets title and text to the items a finished game gives.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetInfo_BenefitItem(InTitleLabel: name, InItemMsgList: BenefitItemMsgDataList)
```

| Takes | Type | |
| --- | --- | --- |
| `InTitleLabel` | name | the title's label |
| `InItemMsgList` | [BenefitItemMsgDataList](structs.md#benefititemmsgdatalist) | the items |

**Called by** 1 function of the game's Blueprints, in `BP_BenefitSelectCtrl`.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_SetInfo_IconHelp

Sets title and text to the ones that explain the icons.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetInfo_IconHelp()
```

**Called by** 10 functions of the game's Blueprints, among them `BattleCommand`, `BP_StatusUICtrl`, `BP_LvUpEvent`, `BPL_UIManager`.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_SetInfo_InvalidDLC

Sets title and text to the add-ons that are gone.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetInfo_InvalidDLC(InContentsMsgLabel: list of name)
```

| Takes | Type | |
| --- | --- | --- |
| `InContentsMsgLabel` | list of name | the labels of their lines |

**Called by** 1 function of the game's Blueprints, in `BP_DLCAnnouncer`.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_SetInfo_MimanReward

Sets title and text to the rewards for the Miman.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetInfo_MimanReward()
```

**Called by** 1 function of the game's Blueprints, in `BP_ShopCtrl2`.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_SetInfo_PresetPattern

Sets title and text to one of the game's tutorials.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetInfo_PresetPattern(InEnumPattern: E_TUTORIAL_WINDOW_MESSAGE_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `InEnumPattern` | [E_TUTORIAL_WINDOW_MESSAGE_TYPE](enums.md#e_tutorial_window_message_type) | which one |

**Called by** 66 functions of the game's Blueprints, among them `BattleActionTask`, `BattleCommand`, `BP_DLCAnnouncer`, `BP_EventScript`.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_SetInfo_ReleasedKamui

Sets title and text to the list of Miracles that can be learned now.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetInfo_ReleasedKamui(IsOpenedByEvent: boolean, InEventMsgLabel: name, InOpenedKamuiID: list of integer)
```

| Takes | Type | |
| --- | --- | --- |
| `IsOpenedByEvent` | boolean | true when the story opened them |
| `InEventMsgLabel` | name | the label of the line above them, or "None" |
| `InOpenedKamuiID` | list of integer | the Miracles' numbers, as in [the list](../ids/miracles.md) |

**Called by** 6 functions of the game's Blueprints, among them `MM_M016_E0890_Direct`, `MM_M094_E3341_Direct`, `MM_M094_E3401_Direct`, `EM_M061_TutorialMagatsuka2`.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_SetMainText_byID

Sets the text from a message file.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetMainText_byID(InMessageAsset: ScriptMessageAsset, InMessageID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InMessageAsset` | ScriptMessageAsset | the message file, such as `TutorialWindow` |
| `InMessageID` | integer | the message's number in it |

**Called by** 5 functions of the game's Blueprints, among them `BP_EventScript`, `BP_JakyoEvent`, `BP_CampHelpCtrl`, `BP_OptionCtrl_2`.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_SetMainText_byLabel

Sets the text from a message file.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetMainText_byLabel(InMessageAsset: ScriptMessageAsset, InMessageLabel: name)
```

| Takes | Type | |
| --- | --- | --- |
| `InMessageAsset` | ScriptMessageAsset | the message file, such as `TutorialWindow` |
| `InMessageLabel` | name | the message's label, such as "E_TUTORIAL_WINDOW_MOONQUEST_MSG" |

**Called by** 59 functions of the game's Blueprints, among them `BP_EventScript`, `MM_M030_TrialStop`, `MM_M0082_E0171_Finish`, `MM_M0082_E0171_First`.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_SetScrollOffset

Scrolls to a line.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetScrollOffset(InScrollOffset: integer, IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InScrollOffset` | integer | the line, from 0 |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_SetTextJustification

Sets whether the text stands left, in the middle or right.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetTextJustification(InJustification: ETextJustify)
```

| Takes | Type | |
| --- | --- | --- |
| `InJustification` | [ETextJustify](engine/values.md#etextjustify) |  |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_SetTitle_byID

Sets the title from a message file.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetTitle_byID(InMessageAsset: ScriptMessageAsset, InMessageID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InMessageAsset` | ScriptMessageAsset | the message file, such as `TutorialWindow` |
| `InMessageID` | integer | the message's number in it |

**Called by** 5 functions of the game's Blueprints, among them `BP_EventScript`, `BP_JakyoEvent`, `BP_CampHelpCtrl`, `BP_OptionCtrl_2`.

*From the game's own Blueprints that use it.*

### BPL_TutorialWIndow2_SetTitle_byLabel

Sets the title from a message file.

```lua
smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetTitle_byLabel(InMessageAsset: ScriptMessageAsset, InMessageLabel: name)
```

| Takes | Type | |
| --- | --- | --- |
| `InMessageAsset` | ScriptMessageAsset | the message file, such as `TutorialWindow` |
| `InMessageLabel` | name | the message's label, such as "E_TUTORIAL_WINDOW_MOONQUEST_TITLE" |

**Called by** 59 functions of the game's Blueprints, among them `BP_EventScript`, `MM_M030_TrialStop`, `MM_M0082_E0171_Finish`, `MM_M0082_E0171_First`.

*From the game's own Blueprints that use it.*
