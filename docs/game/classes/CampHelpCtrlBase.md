# The list of tutorials

`/Script/Project.CampHelpCtrlBase`, a kind of `Actor`.

The menu's window that shows the tutorials again. The Blueprint is `BP_CampHelpCtrl_C`. It shows 11 at once and has groups; each group keeps its own cursor.

| Function | What it does |
| --- | --- |
| [`BIEHelpPanelDispOff`](#biehelppaneldispoff) | The Blueprint hides a line. |
| [`BIEHelpPanelDispOn`](#biehelppaneldispon) | The Blueprint shows a line. |
| [`BIEPanelHelpDarkMaskDispOff`](#biepanelhelpdarkmaskdispoff) | The Blueprint lights a line. |
| [`BIEPanelHelpDarkMaskDispOn`](#biepanelhelpdarkmaskdispon) | The Blueprint darkens a line. |
| [`BIEPanelHelpNoDataTextDispOff`](#biepanelhelpnodatatextdispoff) | The Blueprint takes that away. |
| [`BIEPanelHelpNoDataTextDispOn`](#biepanelhelpnodatatextdispon) | The Blueprint writes that there is nothing. |
| [`BIESetHelpCursorAnimation`](#biesethelpcursoranimation) | The Blueprint shows or hides the cursor on a line. |
| [`BIESetHelpCursorAnimationByUseAnimeType`](#biesethelpcursoranimationbyuseanimetype) | The Blueprint shows the cursor while a tutorial is open. |
| [`BIESetHelpNameColor`](#biesethelpnamecolor) | The Blueprint colours a line. |
| [`BIESetHelpPanel`](#biesethelppanel) | The Blueprint draws a line. |
| [`BIESetInitializeListAnimation`](#biesetinitializelistanimation) | The Blueprint makes a line ready to come in. |
| [`BIEStartNewIconAnimation`](#biestartnewiconanimation) | The Blueprint starts the "new" sign's blinking. |
| [`CalcScrollBarClicked`](#calcscrollbarclicked) | Works out how far a click on the bar scrolls. |
| [`ChangeHelpPanelList`](#changehelppanellist) | Draws them again after the list was scrolled. |
| [`CreateHelpList`](#createhelplist) | Lists the tutorials the player has seen. |
| [`DeleteList`](#deletelist) | Empties the list. |
| [`GetCategoryId`](#getcategoryid) | Tells which group is shown. |
| [`GetCursorDispIndex`](#getcursordispindex) | Gives where the cursor is on the screen. |
| [`GetCursorIndex`](#getcursorindex) | The same for any group. |
| [`GetCursorListIndex`](#getcursorlistindex) | Gives the line the cursor is on, counted from the top of the list. |
| [`GetDisplayCursorIndex`](#getdisplaycursorindex) | The same for any group. |
| [`GetHelpDisplayNumber`](#gethelpdisplaynumber) | Counts the visible ones. |
| [`GetHelpId`](#gethelpid) | Gives the tutorial under the cursor of a group. |
| [`GetHelpIdFromIndex`](#gethelpidfromindex) | Gives the tutorial of a line. |
| [`GetHelpListMax`](#gethelplistmax) | Gives how many it shows at once: 11. |
| [`GetHelpMessageId`](#gethelpmessageid) | Gives the text of the tutorial under the cursor of a group. |
| [`GetHelpNewIcon`](#gethelpnewicon) | Tells whether a line has a "new" sign. |
| [`GetHelpNumber`](#gethelpnumber) | Counts the lines of the group shown. |
| [`GetHelpType`](#gethelptype) | Tells which group is shown. |
| [`HelpMoveCursor`](#helpmovecursor) | Moves the cursor and scrolls if needed. |
| [`HelpMoveCursorOffset`](#helpmovecursoroffset) | Scrolls the list with the mouse wheel. |
| [`InitializeHelpListCursor`](#initializehelplistcursor) | Puts all cursors back to the start. |
| [`IsExistDLCFlag`](#isexistdlcflag) | The Blueprint answers whether the player has an extra. |
| [`IsItPossibleDisclose`](#isitpossibledisclose) | Tells whether a tutorial is listed yet. |
| [`IsListAnimation`](#islistanimation) | Tells whether they are coming in. |
| [`MoveHelpType`](#movehelptype) | Goes to another group. |
| [`ResetHelpNewIcon`](#resethelpnewicon) | Takes the sign away from the line under the cursor. |
| [`ResetHelpTypeMovingCursor`](#resethelptypemovingcursor) | Notes that it has changed. |
| [`ResetMovingCursor`](#resetmovingcursor) | Notes that it stopped. |
| [`SetHelpNewIcon`](#sethelpnewicon) | Gives a line a "new" sign or takes it away. |
| [`SetHelpPanel`](#sethelppanel) | Draws the visible lines. |
| [`SetHelpType`](#sethelptype) | Shows a group. |
| [`SetHelpTypeCursor`](#sethelptypecursor) | Goes to a group with the mouse. |
| [`SetHelpTypeMovingCursor`](#sethelptypemovingcursor) | Notes that the group changes. |
| [`SetMovingCursor`](#setmovingcursor) | Notes that the cursor moves. |
| [`StartFadeOutListAnimation`](#startfadeoutlistanimation) | Lets the lines go away. |
| [`StartListAnimation`](#startlistanimation) | Lets the lines come in, one after the other. |
| [`StopListAnimation`](#stoplistanimation) | Ends that. |
| [`SynchronizedNewIconAnimation`](#synchronizednewiconanimation) | Lets all "new" signs blink together. |

### BIEHelpPanelDispOff

The Blueprint hides a line.

```lua
BIEHelpPanelDispOff(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEHelpPanelDispOn

The Blueprint shows a line.

```lua
BIEHelpPanelDispOn(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEPanelHelpDarkMaskDispOff

The Blueprint lights a line.

```lua
BIEPanelHelpDarkMaskDispOff(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEPanelHelpDarkMaskDispOn

The Blueprint darkens a line.

```lua
BIEPanelHelpDarkMaskDispOn(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEPanelHelpNoDataTextDispOff

The Blueprint takes that away.

```lua
BIEPanelHelpNoDataTextDispOff()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEPanelHelpNoDataTextDispOn

The Blueprint writes that there is nothing.

```lua
BIEPanelHelpNoDataTextDispOn()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetHelpCursorAnimation

The Blueprint shows or hides the cursor on a line.

```lua
BIESetHelpCursorAnimation(InIndex: integer, InType: integer, InAnimeType: integer, InCursorOn: boolean, InNewIcon: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InType` | integer | which look |
| `InAnimeType` | integer | which animation |
| `InCursorOn` | boolean | true to show it |
| `InNewIcon` | boolean | true with a "new" sign |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetHelpCursorAnimationByUseAnimeType

The Blueprint shows the cursor while a tutorial is open.

```lua
BIESetHelpCursorAnimationByUseAnimeType(InIndex: integer, InType: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InType` | integer | which look |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetHelpNameColor

The Blueprint colours a line.

```lua
BIESetHelpNameColor(InIndex: integer, InUseItem: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InUseItem` | integer | which colour |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetHelpPanel

The Blueprint draws a line.

```lua
BIESetHelpPanel(InIndex: integer, InCategoryId: integer, InHelpId: integer, InUseHelpNo: integer, InDispOnFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InCategoryId` | integer | the group |
| `InHelpId` | integer | the tutorial |
| `InUseHelpNo` | integer | its number |
| `InDispOnFlag` | boolean | true to show it |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetInitializeListAnimation

The Blueprint makes a line ready to come in.

```lua
BIESetInitializeListAnimation(InIndex: integer, InType: integer, InAnimeType: integer, InCursorOn: boolean, InCursorLoop: boolean, InNewIcon: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InType` | integer | which look |
| `InAnimeType` | integer | which animation |
| `InCursorOn` | boolean | true to show it |
| `InCursorLoop` | boolean | true if the cursor keeps blinking |
| `InNewIcon` | boolean | true with a "new" sign |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEStartNewIconAnimation

The Blueprint starts the "new" sign's blinking.

```lua
BIEStartNewIconAnimation(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### CalcScrollBarClicked

Works out how far a click on the bar scrolls.

```lua
CalcScrollBarClicked(InRate: number) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InRate` | number | where on the bar, 0 to 1 |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ChangeHelpPanelList

Draws them again after the list was scrolled.

```lua
ChangeHelpPanelList(InType: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 without the cursor, another number with it |

**Called by** no Blueprint of the game.

*Read in its code.*

### CreateHelpList

Lists the tutorials the player has seen.

```lua
CreateHelpList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### DeleteList

Empties the list.

```lua
DeleteList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*From the game's own Blueprints that use it.*

### GetCategoryId

Tells which group is shown.

```lua
GetCategoryId() -> integer
```

**Gives** integer

**Called by** 4 functions of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCursorDispIndex

Gives where the cursor is on the screen.

```lua
GetCursorDispIndex() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCursorIndex

The same for any group.

```lua
GetCursorIndex(InCategory: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCategory` | integer | the group |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCursorListIndex

Gives the line the cursor is on, counted from the top of the list.

```lua
GetCursorListIndex() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDisplayCursorIndex

The same for any group.

```lua
GetDisplayCursorIndex(InCategory: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCategory` | integer | the group |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetHelpDisplayNumber

Counts the visible ones.

```lua
GetHelpDisplayNumber() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetHelpId

Gives the tutorial under the cursor of a group.

```lua
GetHelpId(InCategory: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCategory` | integer | the group |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetHelpIdFromIndex

Gives the tutorial of a line.

```lua
GetHelpIdFromIndex(InCategory: integer, InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCategory` | integer | the group |
| `InIndex` | integer | the line |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetHelpListMax

Gives how many it shows at once: 11.

```lua
GetHelpListMax() -> integer
```

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetHelpMessageId

Gives the text of the tutorial under the cursor of a group.

```lua
GetHelpMessageId(InCategory: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCategory` | integer | the group |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetHelpNewIcon

Tells whether a line has a "new" sign.

```lua
GetHelpNewIcon(InCategory: integer, InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InCategory` | integer | the group |
| `InIndex` | integer | the line |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### GetHelpNumber

Counts the lines of the group shown.

```lua
GetHelpNumber() -> integer
```

**Gives** integer

**Called by** 4 functions of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetHelpType

Tells which group is shown.

```lua
GetHelpType() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### HelpMoveCursor

Moves the cursor and scrolls if needed.

```lua
HelpMoveCursor(InMoveCursor: integer, InScrollStartOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMoveCursor` | integer | how far |
| `InScrollStartOffset` | integer | the line from which the list scrolls instead |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### HelpMoveCursorOffset

Scrolls the list with the mouse wheel.

```lua
HelpMoveCursorOffset(InMoveCursor: integer, InScrollStartOffset: integer, InScrollLock: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMoveCursor` | integer | how far |
| `InScrollStartOffset` | integer | the line from which the list scrolls instead |
| `InScrollLock` | boolean | true to stop at the end |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### InitializeHelpListCursor

Puts all cursors back to the start.

```lua
InitializeHelpListCursor() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsExistDLCFlag

The Blueprint answers whether the player has an extra.

```lua
IsExistDLCFlag(InType: E_CAMPHELPLIST_CONDITIONTYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | [E_CAMPHELPLIST_CONDITIONTYPE](../enums.md#e_camphelplist_conditiontype) | the extra |

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### IsItPossibleDisclose

Tells whether a tutorial is listed yet.

```lua
IsItPossibleDisclose(InconditionId: integer, InMessageTextId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InconditionId` | integer | what it waits for: a flag of the story, a second game, an extra |
| `InMessageTextId` | integer | the tutorial |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsListAnimation

Tells whether they are coming in.

```lua
IsListAnimation() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### MoveHelpType

Goes to another group.

```lua
MoveHelpType(InMoveIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMoveIndex` | integer | how far |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetHelpNewIcon

Takes the sign away from the line under the cursor.

```lua
ResetHelpNewIcon() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetHelpTypeMovingCursor

Notes that it has changed.

```lua
ResetHelpTypeMovingCursor() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetMovingCursor

Notes that it stopped.

```lua
ResetMovingCursor() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetHelpNewIcon

Gives a line a "new" sign or takes it away.

```lua
SetHelpNewIcon(InCategory: integer, InIndex: integer, inFlag: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InCategory` | integer | the group |
| `InIndex` | integer | the line |
| `inFlag` | boolean | true to give it |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### SetHelpPanel

Draws the visible lines.

```lua
SetHelpPanel(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 without the cursor, another number with it |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetHelpType

Shows a group.

```lua
SetHelpType(InHelpType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InHelpType` | integer | the group |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetHelpTypeCursor

Goes to a group with the mouse.

```lua
SetHelpTypeCursor(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the group |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetHelpTypeMovingCursor

Notes that the group changes.

```lua
SetHelpTypeMovingCursor() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMovingCursor

Notes that the cursor moves.

```lua
SetMovingCursor() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartFadeOutListAnimation

Lets the lines go away.

```lua
StartFadeOutListAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*From the game's own Blueprints that use it.*

### StartListAnimation

Lets the lines come in, one after the other.

```lua
StartListAnimation(InCursorAnimation: boolean, InCursorLoop: boolean, InDarkMaskOnFlag: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorAnimation` | boolean | true with the cursor |
| `InCursorLoop` | boolean | true if the cursor keeps blinking |
| `InDarkMaskOnFlag` | boolean | true to darken the others |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StopListAnimation

Ends that.

```lua
StopListAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*From the game's own Blueprints that use it.*

### SynchronizedNewIconAnimation

Lets all "new" signs blink together.

```lua
SynchronizedNewIconAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampHelpCtrl`.

*Read in its code. From the game's own Blueprints that use it.*
