# The sort window

`smtvv.sort_window2`, the game's `BPL_SortWindow2`, a Blueprint the game loads when it needs it.

The small window that asks how a list is sorted. A Blueprint.

| Function | What it does |
| --- | --- |
| [`BPL_SortWindow2_CheckInputCursor`](#bpl_sortwindow2_checkinputcursor) | Moves the cursor as the player presses. It has to run every frame while the window is open. |
| [`BPL_SortWindow2_CheckMouseWheel`](#bpl_sortwindow2_checkmousewheel) | Scrolls as the player turns the mouse wheel. It has to run every frame while the window is open. |
| [`BPL_SortWindow2_Close`](#bpl_sortwindow2_close) | Closes the window. |
| [`BPL_SortWindow2_GetAnimState`](#bpl_sortwindow2_getanimstate) | Tells whether the window is closed, opening, open or closing. |
| [`BPL_SortWindow2_GetAppliedSetting`](#bpl_sortwindow2_getappliedsetting) | Tells how a list is sorted now, and whether upwards or downwards. |
| [`BPL_SortWindow2_GetCtrlActor`](#bpl_sortwindow2_getctrlactor) | Gives the object that runs the window. |
| [`BPL_SortWindow2_GetCursorIdx`](#bpl_sortwindow2_getcursoridx) | Tells the line the cursor is on, from 0, or -1. |
| [`BPL_SortWindow2_GetDecideSlot`](#bpl_sortwindow2_getdecideslot) | Tells the line that is chosen, or -1. |
| [`BPL_SortWindow2_GetListNum`](#bpl_sortwindow2_getlistnum) | Tells how many lines the window has. |
| [`BPL_SortWindow2_GetScrollOffset`](#bpl_sortwindow2_getscrolloffset) | Tells how many lines the list is scrolled. |
| [`BPL_SortWindow2_HideDecideSlot`](#bpl_sortwindow2_hidedecideslot) | Hides the mark on the chosen line. |
| [`BPL_SortWindow2_IsEnableMouseWheel`](#bpl_sortwindow2_isenablemousewheel) | Tells whether the mouse wheel scrolls the window now. |
| [`BPL_SortWindow2_MoveBottom`](#bpl_sortwindow2_movebottom) | Moves the cursor to the last line. |
| [`BPL_SortWindow2_MoveCursor_Down`](#bpl_sortwindow2_movecursor_down) | Moves the cursor down. |
| [`BPL_SortWindow2_MoveCursor_Up`](#bpl_sortwindow2_movecursor_up) | Moves the cursor up. |
| [`BPL_SortWindow2_MovePage_Down`](#bpl_sortwindow2_movepage_down) | Moves the cursor down by a page. |
| [`BPL_SortWindow2_MovePage_Up`](#bpl_sortwindow2_movepage_up) | Moves the cursor up by a page. |
| [`BPL_SortWindow2_MoveTop`](#bpl_sortwindow2_movetop) | Moves the cursor to the first line. |
| [`BPL_SortWindow2_Open`](#bpl_sortwindow2_open) | Opens the window for a list. |
| [`BPL_SortWindow2_ScrollList`](#bpl_sortwindow2_scrolllist) | Scrolls the list. |
| [`BPL_SortWindow2_SetCursorAndOffsetIdx`](#bpl_sortwindow2_setcursorandoffsetidx) | Puts the cursor on a line and scrolls the list. |
| [`BPL_SortWindow2_SetCursorAndOffsetPattern`](#bpl_sortwindow2_setcursorandoffsetpattern) | Puts the cursor on a line and scrolls the list by a rule. |
| [`BPL_SortWindow2_SetDecideSlot`](#bpl_sortwindow2_setdecideslot) | Chooses a line, as the player's Confirm does. |
| [`BPL_SortWindow2_SetMouseHitVisibility`](#bpl_sortwindow2_setmousehitvisibility) | Lets the mouse reach the window, or not. |
| [`BPL_SortWindow2_SetScrollOffsetPattern`](#bpl_sortwindow2_setscrolloffsetpattern) | Scrolls the list by a rule. |

### BPL_SortWindow2_CheckInputCursor

Moves the cursor as the player presses. It has to run every frame while the window is open.

```lua
smtvv.sort_window2.BPL_SortWindow2_CheckInputCursor(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** 5 functions of the game's Blueprints, in `BP_ShopCtrl2`, `BP_KamuiWindowCtrl`, `WB_Minimap`, `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### BPL_SortWindow2_CheckMouseWheel

Scrolls as the player turns the mouse wheel. It has to run every frame while the window is open.

```lua
smtvv.sort_window2.BPL_SortWindow2_CheckMouseWheel(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** 3 functions of the game's Blueprints, in `BP_KamuiWindowCtrl`, `WB_Minimap`, `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### BPL_SortWindow2_Close

Closes the window.

```lua
smtvv.sort_window2.BPL_SortWindow2_Close(IsSkipAnimation: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsSkipAnimation` | boolean | true closes it at once |

**Called by** 12 functions of the game's Blueprints, among them `BP_CampItemCtrl`, `BP_CampSkillCtrl`, `BP_ShopCtrl2`, `BP_KamuiWindowCtrl`.

*From the game's own Blueprints that use it.*

### BPL_SortWindow2_GetAnimState

Tells whether the window is closed, opening, open or closing.

```lua
smtvv.sort_window2.BPL_SortWindow2_GetAnimState() -> AnimState: E_SORTWINDOW_ANIM_STATE
```

**Gives** `AnimState` ([E_SORTWINDOW_ANIM_STATE](enums.md#e_sortwindow_anim_state))

In the game: `BPL_SortWindow2_GetAnimState()` gave `"SETUP"` on the map and in a battle

**Called by** 9 functions of the game's Blueprints, among them `BPL_SortWindow2`, `BP_ShopCtrl2`, `BP_KamuiWindowCtrl`, `WB_Minimap`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_SortWindow2_GetAppliedSetting

Tells how a list is sorted now, and whether upwards or downwards.

```lua
smtvv.sort_window2.BPL_SortWindow2_GetAppliedSetting(InSortScene: E_SORT_WINDOW_SORT_TYPE) -> AppliedSetting: integer, AppliedOrder: E_SORT_WINDOW_SORT_ORDER
```

| Takes | Type | |
| --- | --- | --- |
| `InSortScene` | [E_SORT_WINDOW_SORT_TYPE](enums.md#e_sort_window_sort_type) | which list |

**Gives** `AppliedSetting` (integer), `AppliedOrder` ([E_SORT_WINDOW_SORT_ORDER](enums.md#e_sort_window_sort_order))

In the game: `BPL_SortWindow2_GetAppliedSetting("CAMP_SKILL")` gave `0, "ASCENDING"` on the map and in a battle

**Called by** 21 functions of the game's Blueprints, among them `BP_CampItemCtrl`, `BP_CampSkillCtrl`, `BP_ShopCtrl2`, `WB_KamuiWindow`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_SortWindow2_GetCtrlActor

Gives the object that runs the window.

```lua
smtvv.sort_window2.BPL_SortWindow2_GetCtrlActor() -> SortWindowCtrl: BP_SortWindowCtrl2_C
```

**Gives** `SortWindowCtrl` (BP_SortWindowCtrl2_C)

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_SortWindow2_GetCursorIdx

Tells the line the cursor is on, from 0, or -1.

```lua
smtvv.sort_window2.BPL_SortWindow2_GetCursorIdx() -> ListIndex: integer
```

**Gives** `ListIndex` (integer)

In the game: `BPL_SortWindow2_GetCursorIdx()` gave `-1` on the map and in a battle

**Called by** 14 functions of the game's Blueprints, among them `BP_CampItemCtrl`, `BP_CampSkillCtrl`, `BPL_SortWindow2`, `BP_ShopCtrl2`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_SortWindow2_GetDecideSlot

Tells the line that is chosen, or -1.

```lua
smtvv.sort_window2.BPL_SortWindow2_GetDecideSlot() -> ListIndex: integer
```

**Gives** `ListIndex` (integer)

In the game: `BPL_SortWindow2_GetDecideSlot()` gave `-1` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_SortWindow2_GetListNum

Tells how many lines the window has.

```lua
smtvv.sort_window2.BPL_SortWindow2_GetListNum() -> ListNum: integer
```

**Gives** `ListNum` (integer)

In the game: `BPL_SortWindow2_GetListNum()` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_SortWindow2`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_SortWindow2_GetScrollOffset

Tells how many lines the list is scrolled.

```lua
smtvv.sort_window2.BPL_SortWindow2_GetScrollOffset() -> ScrollOffset: integer
```

**Gives** `ScrollOffset` (integer)

In the game: `BPL_SortWindow2_GetScrollOffset()` gave `0` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `WB_Minimap`, `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_SortWindow2_HideDecideSlot

Hides the mark on the chosen line.

```lua
smtvv.sort_window2.BPL_SortWindow2_HideDecideSlot()
```

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*From the game's own Blueprints that use it.*

### BPL_SortWindow2_IsEnableMouseWheel

Tells whether the mouse wheel scrolls the window now.

```lua
smtvv.sort_window2.BPL_SortWindow2_IsEnableMouseWheel() -> IsEnable: boolean
```

**Gives** `IsEnable` (boolean)

In the game: `BPL_SortWindow2_IsEnableMouseWheel()` gave `false` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `WB_Minimap`, `BP_CampCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_SortWindow2_MoveBottom

Moves the cursor to the last line.

```lua
smtvv.sort_window2.BPL_SortWindow2_MoveBottom(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BPL_SortWindow2_MoveCursor_Down

Moves the cursor down.

```lua
smtvv.sort_window2.BPL_SortWindow2_MoveCursor_Down(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** 1 function of the game's Blueprints, in `BPL_SortWindow2`.

*From the game's own Blueprints that use it.*

### BPL_SortWindow2_MoveCursor_Up

Moves the cursor up.

```lua
smtvv.sort_window2.BPL_SortWindow2_MoveCursor_Up(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** 1 function of the game's Blueprints, in `BPL_SortWindow2`.

*From the game's own Blueprints that use it.*

### BPL_SortWindow2_MovePage_Down

Moves the cursor down by a page.

```lua
smtvv.sort_window2.BPL_SortWindow2_MovePage_Down(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** 1 function of the game's Blueprints, in `BPL_SortWindow2`.

*From the game's own Blueprints that use it.*

### BPL_SortWindow2_MovePage_Up

Moves the cursor up by a page.

```lua
smtvv.sort_window2.BPL_SortWindow2_MovePage_Up(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** 1 function of the game's Blueprints, in `BPL_SortWindow2`.

*From the game's own Blueprints that use it.*

### BPL_SortWindow2_MoveTop

Moves the cursor to the first line.

```lua
smtvv.sort_window2.BPL_SortWindow2_MoveTop(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BPL_SortWindow2_Open

Opens the window for a list.

```lua
smtvv.sort_window2.BPL_SortWindow2_Open(InSortScene: E_SORT_WINDOW_SORT_TYPE, InPosType: E_SORTWINDOW_POS_TYPE, IsSkipAnimation: boolean, IsAutoSetupCursor: boolean, IsAutoSetupDecideSlot: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InSortScene` | [E_SORT_WINDOW_SORT_TYPE](enums.md#e_sort_window_sort_type) | which list |
| `InPosType` | [E_SORTWINDOW_POS_TYPE](enums.md#e_sortwindow_pos_type) | where on the screen |
| `IsSkipAnimation` | boolean | true opens it at once |
| `IsAutoSetupCursor` | boolean | true puts the cursor on the sorting in use |
| `IsAutoSetupDecideSlot` | boolean | true marks the sorting in use |

**Called by** 10 functions of the game's Blueprints, among them `BP_CampItemCtrl`, `BP_CampSkillCtrl`, `BP_ShopCtrl2`, `BP_KamuiWindowCtrl`.

*From the game's own Blueprints that use it.*

### BPL_SortWindow2_ScrollList

Scrolls the list.

```lua
smtvv.sort_window2.BPL_SortWindow2_ScrollList(InScrollNum: integer, IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InScrollNum` | integer | by how many lines; negative for up |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BPL_SortWindow2_SetCursorAndOffsetIdx

Puts the cursor on a line and scrolls the list.

```lua
smtvv.sort_window2.BPL_SortWindow2_SetCursorAndOffsetIdx(InListIndex: integer, InScrollOffset: integer, IsInitSetting: boolean, IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InListIndex` | integer | the line, from 0 |
| `InScrollOffset` | integer | how many lines it is scrolled |
| `IsInitSetting` | boolean | true while the window opens |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** 14 functions of the game's Blueprints, among them `BP_CampItemCtrl`, `BP_CampSkillCtrl`, `BP_ShopCtrl2`, `BP_KamuiWindowCtrl`.

*From the game's own Blueprints that use it.*

### BPL_SortWindow2_SetCursorAndOffsetPattern

Puts the cursor on a line and scrolls the list by a rule.

```lua
smtvv.sort_window2.BPL_SortWindow2_SetCursorAndOffsetPattern(InListIndex: integer, InScrollOffsetPattern: E_SORTWINDOW_SCROLL_OFFSET_PATTERN, IsInitSetting: boolean, IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InListIndex` | integer | the line, from 0 |
| `InScrollOffsetPattern` | [E_SORTWINDOW_SCROLL_OFFSET_PATTERN](enums.md#e_sortwindow_scroll_offset_pattern) | the rule |
| `IsInitSetting` | boolean | true while the window opens |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*From the game's own Blueprints that use it.*

### BPL_SortWindow2_SetDecideSlot

Chooses a line, as the player's Confirm does.

```lua
smtvv.sort_window2.BPL_SortWindow2_SetDecideSlot(InListIndex: integer, IsSave_SortSetting: boolean, IsSave_SortOrder: boolean, IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InListIndex` | integer | the line, from 0, or -1 for none |
| `IsSave_SortSetting` | boolean | true remembers how the list is sorted |
| `IsSave_SortOrder` | boolean | true remembers whether upwards or downwards |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** 15 functions of the game's Blueprints, among them `BP_CampItemCtrl`, `BP_CampSkillCtrl`, `BP_ShopCtrl2`, `BP_KamuiWindowCtrl`.

*From the game's own Blueprints that use it.*

### BPL_SortWindow2_SetMouseHitVisibility

Lets the mouse reach the window, or not.

```lua
smtvv.sort_window2.BPL_SortWindow2_SetMouseHitVisibility(EnableMouseHit: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `EnableMouseHit` | boolean | true lets it |

**Called by** 2 functions of the game's Blueprints, in `WB_Minimap`.

*From the game's own Blueprints that use it.*

### BPL_SortWindow2_SetScrollOffsetPattern

Scrolls the list by a rule.

```lua
smtvv.sort_window2.BPL_SortWindow2_SetScrollOffsetPattern(InOffssetPattern: E_SORTWINDOW_SCROLL_OFFSET_PATTERN)
```

| Takes | Type | |
| --- | --- | --- |
| `InOffssetPattern` | [E_SORTWINDOW_SCROLL_OFFSET_PATTERN](enums.md#e_sortwindow_scroll_offset_pattern) | the rule |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*
