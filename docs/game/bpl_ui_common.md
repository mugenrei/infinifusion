# Lists, numbers and the mouse in menus

`smtvv.bpl_ui_common`, the game's `BPLUICommon`.

Small sums the menus' Blueprints share.

| Function | What it does |
| --- | --- |
| [`CalcUseSkillListAnimation`](#calcuseskilllistanimation) | Goes on showing a list line by line, one every 1/30 second. |
| [`GetCursorIndexAtBothEnds`](#getcursorindexatbothends) | Tells how far a list's cursor jumps from one end to the other. |
| [`GetMouseOvered`](#getmouseovered) | Tells whether the pointer is over a part of a window. |
| [`GetMouseWheelParameter`](#getmousewheelparameter) | Turns how the mouse wheel was turned into a step in a list: 1 for down, -1 for up. |
| [`GetNumberItemParam`](#getnumberitemparam) | Fills digits with a sign, as for "?????". |
| [`GetNumberParam`](#getnumberparam) | Splits a number into digits. |
| [`GetPlayerId`](#getplayerid) | Gives a number for the player's figure, by an event flag: 368, or 370 in the game it was tried in. What the two mean is not known. |
| [`IsInsideRectAngle`](#isinsiderectangle) | Tells whether a point is inside a rectangle. |
| [`IsNumberDisplay`](#isnumberdisplay) | Tells whether a digit of a number is shown, or left out as a zero in front. |
| [`ResetParameterAvailabelFlag`](#resetparameteravailabelflag) | Forgets what was remembered. |
| [`SortMouseGetParameter`](#sortmousegetparameter) | Gives what was remembered. |
| [`SortMouseIsParameterAvailabel`](#sortmouseisparameteravailabel) | Tells whether something is remembered. |
| [`SortMouseLockSortMouse`](#sortmouselocksortmouse) | Lets the mouse choose nothing for now. |
| [`SortMouseSetParameter`](#sortmousesetparameter) | Remembers the line the mouse chose, for the next frame. |
| [`SortMouseSetParameterAddElement`](#sortmousesetparameteraddelement) | Remembers the line and the tab the mouse chose, for the next frame. |
| [`SortMouseUnlockSortMouse`](#sortmouseunlocksortmouse) | Lets the mouse choose again. |
| [`StartUseSkillListAnimation`](#startuseskilllistanimation) | Starts showing a list line by line. |
| [`StopUseSkillListAnimation`](#stopuseskilllistanimation) | Ends showing a list line by line. |

### CalcUseSkillListAnimation

Goes on showing a list line by line, one every 1/30 second.

```lua
smtvv.bpl_ui_common.CalcUseSkillListAnimation(InData: ListAnimationBaseData, InDeltaTime: number) -> integer, InData: ListAnimationBaseData
```

| Takes | Type | |
| --- | --- | --- |
| `InData` | [ListAnimationBaseData](structs.md#listanimationbasedata) | where it is |
| `InDeltaTime` | number | the seconds since the last time |

**Gives** integer, `InData` ([ListAnimationBaseData](structs.md#listanimationbasedata))

**Called by** 1 function of the game's Blueprints, in `WB_CampSkillWindow`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCursorIndexAtBothEnds

Tells how far a list's cursor jumps from one end to the other.

```lua
smtvv.bpl_ui_common.GetCursorIndexAtBothEnds(InType: integer, InIndex: integer, InCompareIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 or 1, for up or down |
| `InIndex` | integer | the cursor's line |
| `InCompareIndex` | integer | the last line |

**Gives** integer

In the game: `GetCursorIndexAtBothEnds(1, 1, 1)` gave `-1` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, in `BP_CampItemCtrl`, `BP_CampSkillCtrl`, `BP_CampTopCtrl`, `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMouseOvered

Tells whether the pointer is over a part of a window.

```lua
smtvv.bpl_ui_common.GetMouseOvered(Widget: Widget) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Widget` | Widget | the part |

**Gives** boolean

**Called by** 24 functions of the game's Blueprints, among them `WB_CharaStatus`, `WB_CampHelpWindow`, `WB_CampItemWindow`, `WB_Quest2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMouseWheelParameter

Turns how the mouse wheel was turned into a step in a list: 1 for down, -1 for up.

```lua
smtvv.bpl_ui_common.GetMouseWheelParameter(InParameter: number) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InParameter` | number | how far it was turned |

**Gives** integer

In the game: `GetMouseWheelParameter(0.5)` gave `-1` on the map and in a battle

**Called by** 9 functions of the game's Blueprints, among them `BP_CampHelpCtrl`, `BP_CampItemCtrl`, `BP_CampSkillCtrl`, `BP_DialogCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNumberItemParam

Fills digits with a sign, as for "?????".

```lua
smtvv.bpl_ui_common.GetNumberItemParam(InMax: integer, InDigits: integer, InItemNo: integer, inArray: list of integer) -> boolean, inArray: list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMax` | integer | how many |
| `InDigits` | integer | how many digits there are |
| `InItemNo` | integer | the sign's number |
| `inArray` | list of integer | the list they go into |

**Gives** boolean, `inArray` (list of integer)

In the game: `GetNumberItemParam(1, 1, 1, {1, 2})` gave `true, {1, 2}` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_NNumberIcon03`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNumberParam

Splits a number into digits.

```lua
smtvv.bpl_ui_common.GetNumberParam(InNumber: integer, InDigits: integer, inArray: list of integer) -> boolean, inArray: list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `InNumber` | integer | the number |
| `InDigits` | integer | how many digits |
| `inArray` | list of integer | the list they go into |

**Gives** boolean, `inArray` (list of integer)

In the game: `GetNumberParam(1, 1, {1, 2})` gave `true, {0, 2}` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `WB_NNumberIcon01`, `WB_NNumberIcon03`, `WB_NNumberIcon03D8`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetPlayerId

Gives a number for the player's figure, by an event flag: 368, or 370 in the game it was tried in. What the two mean is not known.

```lua
smtvv.bpl_ui_common.GetPlayerId() -> integer
```

**Gives** integer

In the game: `GetPlayerId()` gave `370` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsInsideRectAngle

Tells whether a point is inside a rectangle.

```lua
smtvv.bpl_ui_common.IsInsideRectAngle(InRectPosX: number, InRectPosY: number, InRectSizeX: number, InRectSizeY: number, InPosX: number, InPosY: number) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InRectPosX` | number | the rectangle's middle, from left to right |
| `InRectPosY` | number | the rectangle's middle, from top to bottom |
| `InRectSizeX` | number | its width |
| `InRectSizeY` | number | its height |
| `InPosX` | number | the point, from left to right |
| `InPosY` | number | the point, from top to bottom |

**Gives** boolean

In the game: `IsInsideRectAngle(0.5, 0.5, 0.5, 0.5, 0.5, 0.5)` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_CampTopWindow`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsNumberDisplay

Tells whether a digit of a number is shown, or left out as a zero in front.

```lua
smtvv.bpl_ui_common.IsNumberDisplay(InNumber: integer, InIndex: integer, InEndIndex: integer, InZeroSpace: boolean, InCheckSpace: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InNumber` | integer | the digit |
| `InIndex` | integer | its place |
| `InEndIndex` | integer | the last place |
| `InZeroSpace` | boolean | true leaves zeros in front out |
| `InCheckSpace` | boolean | true when a digit before it is shown |

**Gives** boolean

In the game: `IsNumberDisplay(1, 1, 1, false, false)` gave `true` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, in `WB_NNumberIcon01`, `WB_NNumberIcon03`, `WB_NNumberIcon03D8`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ResetParameterAvailabelFlag

Forgets what was remembered.

```lua
smtvv.bpl_ui_common.ResetParameterAvailabelFlag(InData: SortMouseBaseData) -> boolean, InData: SortMouseBaseData
```

| Takes | Type | |
| --- | --- | --- |
| `InData` | [SortMouseBaseData](structs.md#sortmousebasedata) |  |

**Gives** boolean, `InData` ([SortMouseBaseData](structs.md#sortmousebasedata))

**Called by** 6 functions of the game's Blueprints, in `BP_CampItemCtrl`, `BP_CampSkillCtrl`, `BP_CampCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SortMouseGetParameter

Gives what was remembered.

```lua
smtvv.bpl_ui_common.SortMouseGetParameter(InData: SortMouseBaseData, InType: integer) -> integer, InData: SortMouseBaseData
```

| Takes | Type | |
| --- | --- | --- |
| `InData` | [SortMouseBaseData](structs.md#sortmousebasedata) |  |
| `InType` | integer | 0 the line, 1 its place, 2 how far the list is scrolled, 3 the tab |

**Gives** integer, `InData` ([SortMouseBaseData](structs.md#sortmousebasedata))

**Called by** 7 functions of the game's Blueprints, in `BP_CampItemCtrl`, `BP_CampSkillCtrl`, `BP_CampCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SortMouseIsParameterAvailabel

Tells whether something is remembered.

```lua
smtvv.bpl_ui_common.SortMouseIsParameterAvailabel(InData: SortMouseBaseData) -> boolean, InData: SortMouseBaseData
```

| Takes | Type | |
| --- | --- | --- |
| `InData` | [SortMouseBaseData](structs.md#sortmousebasedata) |  |

**Gives** boolean, `InData` ([SortMouseBaseData](structs.md#sortmousebasedata))

**Called by** 7 functions of the game's Blueprints, in `BP_CampItemCtrl`, `BP_CampSkillCtrl`, `BP_CampCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SortMouseLockSortMouse

Lets the mouse choose nothing for now.

```lua
smtvv.bpl_ui_common.SortMouseLockSortMouse(InData: SortMouseBaseData) -> boolean, InData: SortMouseBaseData
```

| Takes | Type | |
| --- | --- | --- |
| `InData` | [SortMouseBaseData](structs.md#sortmousebasedata) |  |

**Gives** boolean, `InData` ([SortMouseBaseData](structs.md#sortmousebasedata))

**Called by** 4 functions of the game's Blueprints, in `BP_CampItemCtrl`, `BP_CampSkillCtrl`, `BP_CampCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SortMouseSetParameter

Remembers the line the mouse chose, for the next frame.

```lua
smtvv.bpl_ui_common.SortMouseSetParameter(InData: SortMouseBaseData, InIndex: integer, InDispIndex: integer, InOffsetIndex: integer) -> boolean, InData: SortMouseBaseData
```

| Takes | Type | |
| --- | --- | --- |
| `InData` | [SortMouseBaseData](structs.md#sortmousebasedata) |  |
| `InIndex` | integer | the line's number |
| `InDispIndex` | integer | its place on the screen |
| `InOffsetIndex` | integer | how far the list is scrolled |

**Gives** boolean, `InData` ([SortMouseBaseData](structs.md#sortmousebasedata))

**Called by** 3 functions of the game's Blueprints, in `BP_CampItemCtrl`, `BP_CampSkillCtrl`, `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SortMouseSetParameterAddElement

Remembers the line and the tab the mouse chose, for the next frame.

```lua
smtvv.bpl_ui_common.SortMouseSetParameterAddElement(InData: SortMouseBaseData, InIndex: integer, InDispIndex: integer, InOffsetIndex: integer, InElementIndex: integer) -> boolean, InData: SortMouseBaseData
```

| Takes | Type | |
| --- | --- | --- |
| `InData` | [SortMouseBaseData](structs.md#sortmousebasedata) |  |
| `InIndex` | integer | the line's number |
| `InDispIndex` | integer | its place on the screen |
| `InOffsetIndex` | integer | how far the list is scrolled |
| `InElementIndex` | integer | the tab |

**Gives** boolean, `InData` ([SortMouseBaseData](structs.md#sortmousebasedata))

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SortMouseUnlockSortMouse

Lets the mouse choose again.

```lua
smtvv.bpl_ui_common.SortMouseUnlockSortMouse(InData: SortMouseBaseData) -> boolean, InData: SortMouseBaseData
```

| Takes | Type | |
| --- | --- | --- |
| `InData` | [SortMouseBaseData](structs.md#sortmousebasedata) |  |

**Gives** boolean, `InData` ([SortMouseBaseData](structs.md#sortmousebasedata))

**Called by** 4 functions of the game's Blueprints, in `BP_CampItemCtrl`, `BP_CampSkillCtrl`, `BP_CampCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartUseSkillListAnimation

Starts showing a list line by line.

```lua
smtvv.bpl_ui_common.StartUseSkillListAnimation(InData: ListAnimationBaseData, InDisplayMax: integer) -> boolean, InData: ListAnimationBaseData
```

| Takes | Type | |
| --- | --- | --- |
| `InData` | [ListAnimationBaseData](structs.md#listanimationbasedata) | where it is |
| `InDisplayMax` | integer | how many lines |

**Gives** boolean, `InData` ([ListAnimationBaseData](structs.md#listanimationbasedata))

**Called by** 1 function of the game's Blueprints, in `WB_CampSkillWindow`.

*Read in its code. From the game's own Blueprints that use it.*

### StopUseSkillListAnimation

Ends showing a list line by line.

```lua
smtvv.bpl_ui_common.StopUseSkillListAnimation(InData: ListAnimationBaseData) -> boolean, InData: ListAnimationBaseData
```

| Takes | Type | |
| --- | --- | --- |
| `InData` | [ListAnimationBaseData](structs.md#listanimationbasedata) | where it is |

**Gives** boolean, `InData` ([ListAnimationBaseData](structs.md#listanimationbasedata))

**Called by** 2 functions of the game's Blueprints, in `WB_CampSkillWindow`.

*Read in its code. From the game's own Blueprints that use it.*
