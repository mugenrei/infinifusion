# The skill search window

`smtvv.skill_search_sort_window`, the game's `BPL_SkillSearchSortWindow`, a Blueprint the game loads when it needs it.

The window in which the player chooses a skill to search the Essences for, with a tab for each element. A Blueprint.

| Function | What it does |
| --- | --- |
| [`BPL_SkillSearchWindow_CheckInputAndUpdate`](#bpl_skillsearchwindow_checkinputandupdate) | Runs the window for a frame. It has to run every frame while it is open. |
| [`BPL_SkillSearchWindow_CheckMouseWheel`](#bpl_skillsearchwindow_checkmousewheel) | Scrolls as the player turns the mouse wheel. |
| [`BPL_SkillSearchWindow_Close`](#bpl_skillsearchwindow_close) | Closes the window. |
| [`BPL_SkillSearchWindow_DecideCurrentSlot`](#bpl_skillsearchwindow_decidecurrentslot) | Chooses the skill the cursor is on. |
| [`BPL_SkillSearchWindow_GetCurrentListNum`](#bpl_skillsearchwindow_getcurrentlistnum) | Tells how many skills the open tab has. |
| [`BPL_SkillSearchWindow_GetCurrentTabIdx`](#bpl_skillsearchwindow_getcurrenttabidx) | Tells which element's tab is open, from 0. |
| [`BPL_SkillSearchWindow_GetCursorIdx`](#bpl_skillsearchwindow_getcursoridx) | Tells the line the cursor is on, from 0. |
| [`BPL_SkillSearchWindow_GetDecideSkillID`](#bpl_skillsearchwindow_getdecideskillid) | Tells the skill that was chosen, or 0. |
| [`BPL_SkillSearchWindow_GetScrollOffset`](#bpl_skillsearchwindow_getscrolloffset) | Tells how many lines the list is scrolled. |
| [`BPL_SkillSearchWindow_IsActiveWindow`](#bpl_skillsearchwindow_isactivewindow) | Tells whether the window is open and takes the player's keys. |
| [`BPL_SkillSearchWindow_IsEnableMouseWheel`](#bpl_skillsearchwindow_isenablemousewheel) | Tells whether the mouse wheel scrolls the window now. |
| [`BPL_SkillSearchWindow_MoveCursor_Down`](#bpl_skillsearchwindow_movecursor_down) | Moves the cursor down. |
| [`BPL_SkillSearchWindow_MoveCursor_Up`](#bpl_skillsearchwindow_movecursor_up) | Moves the cursor up. |
| [`BPL_SkillSearchWindow_MovePage_Down`](#bpl_skillsearchwindow_movepage_down) | Moves the cursor down by a page. |
| [`BPL_SkillSearchWindow_MovePage_Up`](#bpl_skillsearchwindow_movepage_up) | Moves the cursor up by a page. |
| [`BPL_SkillSearchWindow_Open`](#bpl_skillsearchwindow_open) | Opens the window. |
| [`BPL_SkillSearchWindow_ResetSearchSkillID`](#bpl_skillsearchwindow_resetsearchskillid) | Forgets the skill that was chosen. |
| [`BPL_SkillSearchWindow_ScrollList`](#bpl_skillsearchwindow_scrolllist) | Scrolls the list. |
| [`BPL_SkillSearchWindow_SetCursorAndOffset`](#bpl_skillsearchwindow_setcursorandoffset) | Puts the cursor on a line and scrolls the list. |
| [`BPL_SkillSearchWindow_TabChange`](#bpl_skillsearchwindow_tabchange) | Goes to the next or the previous element. |
| [`BPL_SkillSearchWindow_TabChange_ByIndex`](#bpl_skillsearchwindow_tabchange_byindex) | Goes to an element. |

### BPL_SkillSearchWindow_CheckInputAndUpdate

Runs the window for a frame. It has to run every frame while it is open.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_CheckInputAndUpdate() -> IsDecideSkill: boolean, IsPressedClose: boolean
```

**Gives** whether a skill was chosen, and whether the player closed it

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### BPL_SkillSearchWindow_CheckMouseWheel

Scrolls as the player turns the mouse wheel.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_CheckMouseWheel(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BPL_SkillSearchWindow_Close

Closes the window.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_Close(IsSkipAnimation: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsSkipAnimation` | boolean | true closes it at once |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### BPL_SkillSearchWindow_DecideCurrentSlot

Chooses the skill the cursor is on.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_DecideCurrentSlot(IsPlaySE: boolean) -> DecidedSkillID: integer
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Gives** the skill's number

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### BPL_SkillSearchWindow_GetCurrentListNum

Tells how many skills the open tab has.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_GetCurrentListNum() -> SkillListNum: integer
```

**Gives** `SkillListNum` (integer)

In the game: `BPL_SkillSearchWindow_GetCurrentListNum()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_SkillSearchWindow_GetCurrentTabIdx

Tells which element's tab is open, from 0.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_GetCurrentTabIdx() -> TabIdx: integer
```

**Gives** `TabIdx` (integer)

In the game: `BPL_SkillSearchWindow_GetCurrentTabIdx()` gave `0` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_SkillSearchWindow_GetCursorIdx

Tells the line the cursor is on, from 0.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_GetCursorIdx() -> CursorIdx: integer
```

**Gives** `CursorIdx` (integer)

In the game: `BPL_SkillSearchWindow_GetCursorIdx()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_SkillSearchWindow_GetDecideSkillID

Tells the skill that was chosen, or 0.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_GetDecideSkillID() -> SkillID: integer
```

**Gives** `SkillID` (integer)

In the game: `BPL_SkillSearchWindow_GetDecideSkillID()` gave `0` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_SkillSearchWindow_GetScrollOffset

Tells how many lines the list is scrolled.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_GetScrollOffset() -> ScrollOffset: integer
```

**Gives** `ScrollOffset` (integer)

In the game: `BPL_SkillSearchWindow_GetScrollOffset()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_SkillSearchWindow_IsActiveWindow

Tells whether the window is open and takes the player's keys.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_IsActiveWindow() -> IsActive: boolean
```

**Gives** `IsActive` (boolean)

In the game: `BPL_SkillSearchWindow_IsActiveWindow()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_SkillSearchWindow_IsEnableMouseWheel

Tells whether the mouse wheel scrolls the window now.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_IsEnableMouseWheel() -> IsEnable: boolean
```

**Gives** `IsEnable` (boolean)

In the game: `BPL_SkillSearchWindow_IsEnableMouseWheel()` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_SkillSearchWindow_MoveCursor_Down

Moves the cursor down.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_MoveCursor_Down(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BPL_SkillSearchWindow_MoveCursor_Up

Moves the cursor up.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_MoveCursor_Up(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BPL_SkillSearchWindow_MovePage_Down

Moves the cursor down by a page.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_MovePage_Down(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BPL_SkillSearchWindow_MovePage_Up

Moves the cursor up by a page.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_MovePage_Up(IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BPL_SkillSearchWindow_Open

Opens the window.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_Open(IsSkipAnimation: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsSkipAnimation` | boolean | true opens it at once |

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### BPL_SkillSearchWindow_ResetSearchSkillID

Forgets the skill that was chosen.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_ResetSearchSkillID()
```

**Called by** 5 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`, `BP_UniteCtrl`.

*From the game's own Blueprints that use it.*

### BPL_SkillSearchWindow_ScrollList

Scrolls the list.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_ScrollList(InScrollNum: integer, IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InScrollNum` | integer | by how many lines; negative for up |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### BPL_SkillSearchWindow_SetCursorAndOffset

Puts the cursor on a line and scrolls the list.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_SetCursorAndOffset(InCursorIdx: integer, InScrollOffset: integer, IsISkipListIn: boolean, IsPlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorIdx` | integer | the line, from 0 |
| `InScrollOffset` | integer | how many lines it is scrolled |
| `IsISkipListIn` | boolean | true shows the list at once |
| `IsPlaySE` | boolean | true plays the sound |

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### BPL_SkillSearchWindow_TabChange

Goes to the next or the previous element.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_TabChange(InChangeDirection: E_CATEGORY_CURSOR_MOVE_DIRECTION)
```

| Takes | Type | |
| --- | --- | --- |
| `InChangeDirection` | [E_CATEGORY_CURSOR_MOVE_DIRECTION](enums.md#e_category_cursor_move_direction) | which way |

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### BPL_SkillSearchWindow_TabChange_ByIndex

Goes to an element.

```lua
smtvv.skill_search_sort_window.BPL_SkillSearchWindow_TabChange_ByIndex(InElementIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InElementIndex` | integer | its tab, from 0 |

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*
