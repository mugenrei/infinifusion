# The list of items

`/Script/Project.CampItemCtrlBase`, a kind of `Actor`.

The menu's window with items, relics and key items. The Blueprint is `BP_CampItemCtrl_C`. It shows 7 at once. A line's place on the screen is 0 to 6; its number in the list is that plus how far the list is scrolled.

| Function | What it does |
| --- | --- |
| [`BackUpForSortItemData`](#backupforsortitemdata) | Remembers the item under the cursor before sorting. |
| [`BIEItemPanelDispOff`](#bieitempaneldispoff) | The Blueprint hides a line. |
| [`BIEItemPanelDispOn`](#bieitempaneldispon) | The Blueprint shows a line. |
| [`BIEPanelItemDarkMaskDispOff`](#biepanelitemdarkmaskdispoff) | The Blueprint lights a line. |
| [`BIEPanelItemDarkMaskDispOn`](#biepanelitemdarkmaskdispon) | The Blueprint darkens a line. |
| [`BIEPanelItemNoDataTextDispOff`](#biepanelitemnodatatextdispoff) | The Blueprint takes that away. |
| [`BIEPanelItemNoDataTextDispOn`](#biepanelitemnodatatextdispon) | The Blueprint writes that there is nothing. |
| [`BIESetInitializeListAnimation`](#biesetinitializelistanimation) | The Blueprint makes a line ready to come in. |
| [`BIESetItemCursorAnimation`](#biesetitemcursoranimation) | The Blueprint shows or hides the cursor on a line. |
| [`BIESetItemCursorAnimationByUseAnimeType`](#biesetitemcursoranimationbyuseanimetype) | The Blueprint shows the cursor while an item is used. |
| [`BIESetItemName`](#biesetitemname) | The Blueprint writes an item's name. |
| [`BIESetItemNameColor`](#biesetitemnamecolor) | The Blueprint colours it. |
| [`BIESetItemNumber`](#biesetitemnumber) | The Blueprint writes how many there are. |
| [`BIESetItemNumberMax`](#biesetitemnumbermax) | The Blueprint writes how many one can have. |
| [`BIESetItemPanel`](#biesetitempanel) | The Blueprint draws a line. |
| [`BIESetItemSelectCursorAnimation`](#biesetitemselectcursoranimation) | The Blueprint shows that a line was chosen. |
| [`CalcCanBeUseItem`](#calccanbeuseitem) | Works out for 20 items of the list whether they can be used. The window calls it once per picture, so a long list does not make the game wait. |
| [`CalcScrollBarClicked`](#calcscrollbarclicked) | Works out how far a click on the bar scrolls. |
| [`CanBeUsedSelectedItem`](#canbeusedselecteditem) | Tells whether the item under the cursor can be used now. |
| [`CanBeUseItem`](#canbeuseitem) | Tells whether an item can be used now. |
| [`ChangeSortAscending`](#changesortascending) | Turns the direction around. |
| [`CreateItemList`](#createitemlist) | Lists what the player has. |
| [`DeleteItemList`](#deleteitemlist) | Empties the list. |
| [`GetCanBeUseItemNumber`](#getcanbeuseitemnumber) | Gives how many it does at once: 20. |
| [`GetCursorDispIndex`](#getcursordispindex) | Gives where the cursor is on the screen. |
| [`GetCursorItemId`](#getcursoritemid) | Gives the item under the cursor. |
| [`GetCursorListIndex`](#getcursorlistindex) | Gives its number in the list. |
| [`GetItemCursorOffset`](#getitemcursoroffset) | Gives how far the list is scrolled. |
| [`GetItemDisplayNumber`](#getitemdisplaynumber) | Counts the visible ones. |
| [`GetItemNumber`](#getitemnumber) | Counts the lines of the page shown. |
| [`GetItemType`](#getitemtype) | Tells which page is shown: 0 items, 1 relics, 2 key items. |
| [`GetReasonForCansel`](#getreasonforcansel) | Tells why the last one could not be used. |
| [`GetSortAscending`](#getsortascending) | Tells the direction of sorting. |
| [`GetSortMovingCursorSpeed`](#getsortmovingcursorspeed) | Gives how fast that cursor moves. |
| [`GetSortType`](#getsorttype) | Tells by what a page is sorted. |
| [`InitializeItemListCursor`](#initializeitemlistcursor) | Puts the cursor and the scrolling back to the start. |
| [`IsListAnimation`](#islistanimation) | Tells whether they are coming in. |
| [`MoveCursor`](#movecursor) | Moves the cursor and scrolls if needed. |
| [`MoveCursorOffset`](#movecursoroffset) | Scrolls the list with the mouse wheel. |
| [`MoveItemType`](#moveitemtype) | Goes to another page. |
| [`MoveSortType`](#movesorttype) | Goes to another way of sorting. |
| [`ResetItemTypeMovingCursor`](#resetitemtypemovingcursor) | Notes that it has changed. |
| [`ResetMovingCursor`](#resetmovingcursor) | Notes that it stopped. |
| [`ResetSortMovingCursor`](#resetsortmovingcursor) | Notes that it stopped. |
| [`ResettingCursorListIndex`](#resettingcursorlistindex) | Puts the cursor right after an item was used up. |
| [`SetCanselType`](#setcanseltype) | Sets that reason. |
| [`SetItemPanel`](#setitempanel) | Draws the visible lines. |
| [`SetItemPanelPositionBySelectItem`](#setitempanelpositionbyselectitem) | Puts the cursor on it again after sorting. |
| [`SetItemType`](#setitemtype) | Shows a page. |
| [`SetItemTypeCursor`](#setitemtypecursor) | Goes to a page with the mouse. |
| [`SetItemTypeMovingCursor`](#setitemtypemovingcursor) | Notes that the page changes. |
| [`SetMovingCursor`](#setmovingcursor) | Notes that the cursor moves. |
| [`SetSelectedDarkmaskOff`](#setselecteddarkmaskoff) | Lights them again. |
| [`SetSelectedDarkmaskOn`](#setselecteddarkmaskon) | Darkens every line but the chosen one. |
| [`SetSortAscending`](#setsortascending) | Sets the direction of sorting. |
| [`SetSortImportantItem`](#setsortimportantitem) | Sorts the key items. |
| [`SetSortMovingCursor`](#setsortmovingcursor) | Notes that the cursor of the sorting moves. |
| [`SetSortRelicItem`](#setsortrelicitem) | Sorts the relics. |
| [`SetSortType`](#setsorttype) | Sets by what a page is sorted. |
| [`SetSortUseItem`](#setsortuseitem) | Sorts the items. |
| [`StartFadeOutListAnimation`](#startfadeoutlistanimation) | Lets the lines go away. |
| [`StartListAnimation`](#startlistanimation) | Lets the lines come in, one after the other. |
| [`StopListAnimation`](#stoplistanimation) | Ends that. |

### BackUpForSortItemData

Remembers the item under the cursor before sorting.

```lua
BackUpForSortItemData(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | not used |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### BIEItemPanelDispOff

The Blueprint hides a line.

```lua
BIEItemPanelDispOff(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEItemPanelDispOn

The Blueprint shows a line.

```lua
BIEItemPanelDispOn(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEPanelItemDarkMaskDispOff

The Blueprint lights a line.

```lua
BIEPanelItemDarkMaskDispOff(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEPanelItemDarkMaskDispOn

The Blueprint darkens a line.

```lua
BIEPanelItemDarkMaskDispOn(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEPanelItemNoDataTextDispOff

The Blueprint takes that away.

```lua
BIEPanelItemNoDataTextDispOff()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEPanelItemNoDataTextDispOn

The Blueprint writes that there is nothing.

```lua
BIEPanelItemNoDataTextDispOn()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetInitializeListAnimation

The Blueprint makes a line ready to come in.

```lua
BIESetInitializeListAnimation(InIndex: integer, InType: integer, InAnimeType: integer, InCursorOn: boolean, InCursorLoop: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InType` | integer | which look |
| `InAnimeType` | integer | which animation |
| `InCursorOn` | boolean | true with the cursor |
| `InCursorLoop` | boolean | true if the cursor keeps blinking |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetItemCursorAnimation

The Blueprint shows or hides the cursor on a line.

```lua
BIESetItemCursorAnimation(InIndex: integer, InType: integer, InAnimeType: integer, InCursorOn: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InType` | integer | which look |
| `InAnimeType` | integer | which animation |
| `InCursorOn` | boolean | true to show it |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetItemCursorAnimationByUseAnimeType

The Blueprint shows the cursor while an item is used.

```lua
BIESetItemCursorAnimationByUseAnimeType(InIndex: integer, InType: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InType` | integer | which look |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetItemName

The Blueprint writes an item's name.

```lua
BIESetItemName(InIndex: integer, InItemId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InItemId` | integer | the item |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetItemNameColor

The Blueprint colours it.

```lua
BIESetItemNameColor(InIndex: integer, InUseItem: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InUseItem` | integer | whether it can be used |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetItemNumber

The Blueprint writes how many there are.

```lua
BIESetItemNumber(InIndex: integer, InItemNumber: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InItemNumber` | integer | how many there are |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetItemNumberMax

The Blueprint writes how many one can have.

```lua
BIESetItemNumberMax(InIndex: integer, InItemNumberMax: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InItemNumberMax` | integer | how many one can have |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetItemPanel

The Blueprint draws a line.

```lua
BIESetItemPanel(InIndex: integer, InItemId: integer, InItemNumber: integer, InItemNumberMax: integer, InUseItem: integer, InDispOnFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InItemId` | integer | the item |
| `InItemNumber` | integer | how many there are |
| `InItemNumberMax` | integer | how many one can have |
| `InUseItem` | integer | whether it can be used |
| `InDispOnFlag` | boolean | true to show it |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetItemSelectCursorAnimation

The Blueprint shows that a line was chosen.

```lua
BIESetItemSelectCursorAnimation(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### CalcCanBeUseItem

Works out for 20 items of the list whether they can be used. The window calls it once per picture, so a long list does not make the game wait.

```lua
CalcCanBeUseItem(InNumber: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InNumber` | integer | the first of the 20 |

**Gives** true once the list is done

**Called by** 3 functions of the game's Blueprints, in `BP_CampItemCtrl`.

*From the game's own Blueprints that use it.*

### CalcScrollBarClicked

Works out how far a click on the bar scrolls.

```lua
CalcScrollBarClicked(InRate: number) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InRate` | number | where on the bar, 0 to 1 |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeUsedSelectedItem

Tells whether the item under the cursor can be used now.

```lua
CanBeUsedSelectedItem() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*From the game's own Blueprints that use it.*

### CanBeUseItem

Tells whether an item can be used now.

```lua
CanBeUseItem(InItemId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InItemId` | integer | the item |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### ChangeSortAscending

Turns the direction around.

```lua
ChangeSortAscending(InItemType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InItemType` | integer | the page |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### CreateItemList

Lists what the player has.

```lua
CreateItemList() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampItemCtrl`.

*From the game's own Blueprints that use it.*

### DeleteItemList

Empties the list.

```lua
DeleteItemList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*From the game's own Blueprints that use it.*

### GetCanBeUseItemNumber

Gives how many it does at once: 20.

```lua
GetCanBeUseItemNumber() -> integer
```

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCursorDispIndex

Gives where the cursor is on the screen.

```lua
GetCursorDispIndex() -> integer
```

**Gives** integer

**Called by** 5 functions of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCursorItemId

Gives the item under the cursor.

```lua
GetCursorItemId() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCursorListIndex

Gives its number in the list.

```lua
GetCursorListIndex() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetItemCursorOffset

Gives how far the list is scrolled.

```lua
GetItemCursorOffset() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetItemDisplayNumber

Counts the visible ones.

```lua
GetItemDisplayNumber() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetItemNumber

Counts the lines of the page shown.

```lua
GetItemNumber() -> integer
```

**Gives** integer

**Called by** 5 functions of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetItemType

Tells which page is shown: 0 items, 1 relics, 2 key items.

```lua
GetItemType() -> integer
```

**Gives** integer

**Called by** 9 functions of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetReasonForCansel

Tells why the last one could not be used.

```lua
GetReasonForCansel() -> E_CAMPITEMLIST_CANSELTYPE
```

**Gives** [E_CAMPITEMLIST_CANSELTYPE](../enums.md#e_campitemlist_canseltype)

**Called by** 4 functions of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSortAscending

Tells the direction of sorting.

```lua
GetSortAscending(InItemType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InItemType` | integer | the page |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### GetSortMovingCursorSpeed

Gives how fast that cursor moves.

```lua
GetSortMovingCursorSpeed(InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 for sideways |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSortType

Tells by what a page is sorted.

```lua
GetSortType(InItemType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InItemType` | integer | the page |

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### InitializeItemListCursor

Puts the cursor and the scrolling back to the start.

```lua
InitializeItemListCursor() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsListAnimation

Tells whether they are coming in.

```lua
IsListAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### MoveCursor

Moves the cursor and scrolls if needed.

```lua
MoveCursor(InMoveCursor: integer, InScrollStartOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMoveCursor` | integer | how far |
| `InScrollStartOffset` | integer | the line from which the list scrolls instead |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*From the game's own Blueprints that use it.*

### MoveCursorOffset

Scrolls the list with the mouse wheel.

```lua
MoveCursorOffset(InMoveCursor: integer, InScrollStartOffset: integer, InScrollLock: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMoveCursor` | integer | how far |
| `InScrollStartOffset` | integer | the line from which the list scrolls instead |
| `InScrollLock` | boolean | true to stop at the end |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### MoveItemType

Goes to another page.

```lua
MoveItemType(InMoveIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMoveIndex` | integer | how far |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### MoveSortType

Goes to another way of sorting.

```lua
MoveSortType(InItemType: integer, InMoveSortType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InItemType` | integer | the page |
| `InMoveSortType` | integer | how far |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetItemTypeMovingCursor

Notes that it has changed.

```lua
ResetItemTypeMovingCursor() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetMovingCursor

Notes that it stopped.

```lua
ResetMovingCursor() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetSortMovingCursor

Notes that it stopped.

```lua
ResetSortMovingCursor(InItemType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InItemType` | integer | the page |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ResettingCursorListIndex

Puts the cursor right after an item was used up.

```lua
ResettingCursorListIndex() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*From the game's own Blueprints that use it.*

### SetCanselType

Sets that reason.

```lua
SetCanselType(InType: E_CAMPITEMLIST_CANSELTYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | [E_CAMPITEMLIST_CANSELTYPE](../enums.md#e_campitemlist_canseltype) | the reason |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetItemPanel

Draws the visible lines.

```lua
SetItemPanel(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 without the cursor, another number with it |

**Gives** boolean

**Called by** 5 functions of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetItemPanelPositionBySelectItem

Puts the cursor on it again after sorting.

```lua
SetItemPanelPositionBySelectItem(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | not used |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetItemType

Shows a page.

```lua
SetItemType(InItemType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InItemType` | integer | the page |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetItemTypeCursor

Goes to a page with the mouse.

```lua
SetItemTypeCursor(InMoveIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMoveIndex` | integer | the page |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetItemTypeMovingCursor

Notes that the page changes.

```lua
SetItemTypeMovingCursor() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*From the game's own Blueprints that use it.*

### SetMovingCursor

Notes that the cursor moves.

```lua
SetMovingCursor() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*From the game's own Blueprints that use it.*

### SetSelectedDarkmaskOff

Lights them again.

```lua
SetSelectedDarkmaskOff(InCanselType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InCanselType` | integer | another number than 0 if the choice was taken back |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSelectedDarkmaskOn

Darkens every line but the chosen one.

```lua
SetSelectedDarkmaskOn() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSortAscending

Sets the direction of sorting.

```lua
SetSortAscending(InItemType: integer, InAscending: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InItemType` | integer | the page |
| `InAscending` | boolean | true for upwards |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSortImportantItem

Sorts the key items.

```lua
SetSortImportantItem(InSortType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSortType` | integer | the line of the sorting window |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_CampItemCtrl`.

*From the game's own Blueprints that use it.*

### SetSortMovingCursor

Notes that the cursor of the sorting moves.

```lua
SetSortMovingCursor(InItemType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InItemType` | integer | the page |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSortRelicItem

Sorts the relics.

```lua
SetSortRelicItem(InSortType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSortType` | integer | the line of the sorting window |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSortType

Sets by what a page is sorted.

```lua
SetSortType(InItemType: integer, InSortType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InItemType` | integer | the page |
| `InSortType` | integer | the line of the sorting window |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSortUseItem

Sorts the items.

```lua
SetSortUseItem(InSortType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSortType` | integer | the line of the sorting window |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartFadeOutListAnimation

Lets the lines go away.

```lua
StartFadeOutListAnimation() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampItemCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_CampItemCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StopListAnimation

Ends that.

```lua
StopListAnimation() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampItemCtrl`.

*From the game's own Blueprints that use it.*
