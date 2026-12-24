# The healing window of a Leyline Fount

`/Script/Project.HealCharaPanelCtrlBase`, a kind of `Actor`.

The window that heals the party for Macca. The Blueprint `BP_HealCharaPanelCtrl_C` draws it; this class works out the prices and heals.

**The price**: missing HP + 4 × missing MP, times 4 × the protagonist's level + 94, divided by 392, rounded up. A dead demon costs 20 Macca more. Each of the two Miracles for Leyline Founts takes off 25 % of it. So 100 missing HP cost 25 Macca at level 1 and 125 at level 99. Checked in the game: four prices, one of them for a dead demon, equal to the last Macca; the two Miracles are read in the code. A mod changes the price in `SetHealCost`, which the window calls for everybody when it opens:

```lua
unreal.class("/Script/Project.HealCharaPanelCtrlBase").SetHealCost.on("pre", function(call)
    call.InCost = call.InCost // 2
end)
```

| Function | What it does |
| --- | --- |
| [`AddPartyListFlag`](#addpartylistflag) | Puts a mark on a place. |
| [`BIESetCostFontColor`](#biesetcostfontcolor) | The Blueprint writes a price in its colour. |
| [`BIESetFadeOutPanelAnimation`](#biesetfadeoutpanelanimation) | The Blueprint lets a panel fade out. |
| [`BIESetInitializePanelAnimation`](#biesetinitializepanelanimation) | The Blueprint lets a panel appear. |
| [`CalcHealCost`](#calchealcost) | Works out what it costs to heal the one at a place. |
| [`CalcHealCostFontColorAll`](#calchealcostfontcolorall) | Shows the prices again after Macca was spent. |
| [`CalcScrollBarClickedByParty`](#calcscrollbarclickedbyparty) | Works out how far a click on the bar scrolls. |
| [`CalcTargetHeal`](#calctargetheal) | Heals the one at a place completely; a dead demon lives again. |
| [`CalcTargetHealAll`](#calctargethealall) | Heals everybody who was noted. It takes no Macca; the Blueprint does. |
| [`CanBeSelectedTarget`](#canbeselectedtarget) | Tells whether the one at a place can be healed. |
| [`CanBeUseSelected`](#canbeuseselected) | Notes that again and tells whether anybody needs healing. |
| [`CreateUseHealTargetList`](#createusehealtargetlist) | Notes who needs healing: wounded, dead or out of MP, with a price above 0. |
| [`DeletePanelList`](#deletepanellist) | Empties the list when the window closes. |
| [`DelPartyListFlag`](#delpartylistflag) | Takes a mark off a place. |
| [`EntryNkmList`](#entrynkmlist) | Sets which demon stands at a place of the list. |
| [`EntryPartyList`](#entrypartylist) | Sets what one place of the list is, and nothing else. |
| [`GetCursorIndexByUseTargetList`](#getcursorindexbyusetargetlist) | Gives the next place of somebody who needs healing. |
| [`GetHealCost`](#gethealcost) | Gives that price. |
| [`GetHealCostAllChara`](#gethealcostallchara) | Gives what it costs to heal everybody. |
| [`GetHealHp`](#gethealhp) | Gives how many HP the one at a place got. |
| [`GetHealMp`](#gethealmp) | Gives how many MP the one at a place got. |
| [`GetMaxStockNumber`](#getmaxstocknumber) | The same as `GetStockDispNumber`. |
| [`GetMoveCursorPositionIndex`](#getmovecursorpositionindex) | Moves the cursor of the party window and scrolls if needed. |
| [`GetMoveOffsetCursorPositionIndex`](#getmoveoffsetcursorpositionindex) | Scrolls the summon window with the mouse wheel. |
| [`GetMoveOffsetCursorPositionIndexByScrollBar`](#getmoveoffsetcursorpositionindexbyscrollbar) | Scrolls the summon window with its bar. |
| [`GetNkmIndexOfUseTargetList`](#getnkmindexofusetargetlist) | Gives the demon at a place of the window as it is scrolled now. |
| [`GetPanelPositionByIndex`](#getpanelpositionbyindex) | Works out where a panel is on the screen. |
| [`GetPartyDispNumber`](#getpartydispnumber) | Gives how many places the window has with the four who fight. |
| [`GetPartyListOffsetIndex`](#getpartylistoffsetindex) | Gives how far the party is scrolled. |
| [`GetPartyMaxDisplayCount`](#getpartymaxdisplaycount) | Gives how many of the stock are visible as the window is scrolled now, at most 12. |
| [`GetStockDispNumber`](#getstockdispnumber) | Gives how many places the stock has in the window: its size, or the number of demons if that is more. |
| [`GetStockNumber`](#getstocknumber) | Counts the demons of the stock that can be shown. |
| [`GetTargetListOffsetIndex`](#gettargetlistoffsetindex) | Gives how far the choice of who is healed is scrolled. |
| [`InitializeCharaPanelCursor`](#initializecharapanelcursor) | Puts the cursor and the scrolling back to the start. |
| [`InitializeEntryPartyList`](#initializeentrypartylist) | Fills the list from the party and the stock when a window opens. |
| [`IsCharaPanelAnimation`](#ischarapanelanimation) | Tells whether the panels still appear. |
| [`IsEmptyPanel`](#isemptypanel) | Tells whether nobody can be chosen at a place. |
| [`RebuildStatusCharaList`](#rebuildstatuscharalist) | Gives the status window the party to turn the pages of. |
| [`ResetMovingCursor`](#resetmovingcursor) | Notes that the cursor stopped. |
| [`SetHealCost`](#sethealcost) | Sets that price. |
| [`SetHealCostAll`](#sethealcostall) | Sets the price of all places. |
| [`SetMovingCursor`](#setmovingcursor) | Notes that the cursor of the sorting window moves, so that a held button repeats. |
| [`SetPartyInitializeCursorPositionIndex`](#setpartyinitializecursorpositionindex) | Finds the panel of one of those who fight. |
| [`SetPartyListOffsetIndex`](#setpartylistoffsetindex) | Scrolls the window. |
| [`SetStockInitializeCursorPositionIndex`](#setstockinitializecursorpositionindex) | Finds the panel of a demon of the stock and scrolls there. |
| [`SetTargetListOffsetIndex`](#settargetlistoffsetindex) | Scrolls the window while a target is chosen. |
| [`StartCharaPanelAnimation`](#startcharapanelanimation) | Lets the panels appear one after another. |
| [`StartCharaPanelFadeOutAnimation`](#startcharapanelfadeoutanimation) | Lets the panels fade out. |
| [`StopCharaPanelAnimation`](#stopcharapanelanimation) | Ends that. |

### AddPartyListFlag

Puts a mark on a place.

```lua
AddPartyListFlag(InIndex: integer, InType: E_HEALCHARAPANELFLAG, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InType` | [E_HEALCHARAPANELFLAG](../enums.md#e_healcharapanelflag) | which mark |
| `InCursorOffset` | integer | how far the window is scrolled |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### BIESetCostFontColor

The Blueprint writes a price in its colour.

```lua
BIESetCostFontColor(InIndex: integer, InCost: integer, InUseCost: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InCost` | integer | the price |
| `InUseCost` | integer | what was spent |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetFadeOutPanelAnimation

The Blueprint lets a panel fade out.

```lua
BIESetFadeOutPanelAnimation(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetInitializePanelAnimation

The Blueprint lets a panel appear.

```lua
BIESetInitializePanelAnimation(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### CalcHealCost

Works out what it costs to heal the one at a place.

```lua
CalcHealCost(InIndex: integer, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InCursorOffset` | integer | how far the window is scrolled |

**Gives** Macca; 0 if nothing is missing

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CalcHealCostFontColorAll

Shows the prices again after Macca was spent.

```lua
CalcHealCostFontColorAll(InUseCost: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InUseCost` | integer | what was spent |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### CalcScrollBarClickedByParty

Works out how far a click on the bar scrolls.

```lua
CalcScrollBarClickedByParty(InRate: number) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InRate` | number | where on the bar, 0 to 1 |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcTargetHeal

Heals the one at a place completely; a dead demon lives again.

```lua
CalcTargetHeal(InIndex: integer, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InCursorOffset` | integer | how far the window is scrolled |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### CalcTargetHealAll

Heals everybody who was noted. It takes no Macca; the Blueprint does.

```lua
CalcTargetHealAll() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeSelectedTarget

Tells whether the one at a place can be healed.

```lua
CanBeSelectedTarget(InIndex: integer, InAllHealFlag: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InAllHealFlag` | boolean | true to ask for everybody together |

**Gives** 0 yes, 1 not enough Macca, 2 nobody needs it

**Called by** 2 functions of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeUseSelected

Notes that again and tells whether anybody needs healing.

```lua
CanBeUseSelected() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateUseHealTargetList

Notes who needs healing: wounded, dead or out of MP, with a price above 0.

```lua
CreateUseHealTargetList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### DeletePanelList

Empties the list when the window closes.

```lua
DeletePanelList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### DelPartyListFlag

Takes a mark off a place.

```lua
DelPartyListFlag(InIndex: integer, InType: E_HEALCHARAPANELFLAG, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InType` | [E_HEALCHARAPANELFLAG](../enums.md#e_healcharapanelflag) | which mark |
| `InCursorOffset` | integer | how far the window is scrolled |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### EntryNkmList

Sets which demon stands at a place of the list.

```lua
EntryNkmList(InIndex: integer, InNkmIndex: integer, InCursorOffset: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InNkmIndex` | integer | the demon's number in the party; 254 for the protagonist, 255 for nobody |
| `InCursorOffset` | integer | added to the place |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### EntryPartyList

Sets what one place of the list is, and nothing else.

```lua
EntryPartyList(InIndex: integer, InType: E_HEALCHARAPANELFLAG, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InType` | [E_HEALCHARAPANELFLAG](../enums.md#e_healcharapanelflag) | what it is: the protagonist, a demon that fights, a free place … |
| `InCursorOffset` | integer | added to the place |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCursorIndexByUseTargetList

Gives the next place of somebody who needs healing.

```lua
GetCursorIndexByUseTargetList(InStartIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InStartIndex` | integer | where to begin |

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### GetHealCost

Gives that price.

```lua
GetHealCost(InIndex: integer, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InCursorOffset` | integer | how far the window is scrolled |

**Gives** integer

**Called by** 8 functions of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetHealCostAllChara

Gives what it costs to heal everybody.

```lua
GetHealCostAllChara() -> integer
```

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetHealHp

Gives how many HP the one at a place got.

```lua
GetHealHp(InIndex: integer, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InCursorOffset` | integer | how far the window is scrolled |

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetHealMp

Gives how many MP the one at a place got.

```lua
GetHealMp(InIndex: integer, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InCursorOffset` | integer | how far the window is scrolled |

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMaxStockNumber

The same as `GetStockDispNumber`.

```lua
GetMaxStockNumber() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMoveCursorPositionIndex

Moves the cursor of the party window and scrolls if needed.

```lua
GetMoveCursorPositionIndex(InIndex: integer, InMoveIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where it is |
| `InMoveIndex` | integer | the direction |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMoveOffsetCursorPositionIndex

Scrolls the summon window with the mouse wheel.

```lua
GetMoveOffsetCursorPositionIndex(InIndex: integer, InMoveIndex: integer, InScrollLock: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where the cursor is |
| `InMoveIndex` | integer | how far |
| `InScrollLock` | boolean | 0 for the first demon of an exchange, 1 for the second |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMoveOffsetCursorPositionIndexByScrollBar

Scrolls the summon window with its bar.

```lua
GetMoveOffsetCursorPositionIndexByScrollBar(InIndex: integer, InOffsetIndex: integer, InMoveIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where the cursor is |
| `InOffsetIndex` | integer | how far it is scrolled |
| `InMoveIndex` | integer | how far |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetNkmIndexOfUseTargetList

Gives the demon at a place of the window as it is scrolled now.

```lua
GetNkmIndexOfUseTargetList(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** the demon's number in the party, 254 for the protagonist, 255 for nobody

**Called by** 5 functions of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPanelPositionByIndex

Works out where a panel is on the screen.

```lua
GetPanelPositionByIndex(InIndex: integer, InVec2D: Vector2D, InCheckType: integer) -> Vector2D
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InVec2D` | [Vector2D](../engine/values.md#vector2d) | where the first one is |
| `InCheckType` | integer | which window |

**Gives** [Vector2D](../engine/values.md#vector2d)

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPartyDispNumber

Gives how many places the window has with the four who fight.

```lua
GetPartyDispNumber() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetPartyListOffsetIndex

Gives how far the party is scrolled.

```lua
GetPartyListOffsetIndex() -> integer
```

**Gives** integer

**Called by** 12 functions of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPartyMaxDisplayCount

Gives how many of the stock are visible as the window is scrolled now, at most 12.

```lua
GetPartyMaxDisplayCount() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetStockDispNumber

Gives how many places the stock has in the window: its size, or the number of demons if that is more.

```lua
GetStockDispNumber() -> integer
```

**Gives** integer

**Called by** 5 functions of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetStockNumber

Counts the demons of the stock that can be shown.

```lua
GetStockNumber() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetTargetListOffsetIndex

Gives how far the choice of who is healed is scrolled.

```lua
GetTargetListOffsetIndex() -> integer
```

**Gives** integer

**Called by** 4 functions of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### InitializeCharaPanelCursor

Puts the cursor and the scrolling back to the start.

```lua
InitializeCharaPanelCursor() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### InitializeEntryPartyList

Fills the list from the party and the stock when a window opens.

```lua
InitializeEntryPartyList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsCharaPanelAnimation

Tells whether the panels still appear.

```lua
IsCharaPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it.*

### IsEmptyPanel

Tells whether nobody can be chosen at a place.

```lua
IsEmptyPanel(InIndex: integer, InCursorOffset: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InCursorOffset` | integer | added to a place of the stock |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### RebuildStatusCharaList

Gives the status window the party to turn the pages of.

```lua
RebuildStatusCharaList(StatusUIDataObj: UIStatusCtrlDataObjCampParty)
```

| Takes | Type | |
| --- | --- | --- |
| `StatusUIDataObj` | UIStatusCtrlDataObjCampParty | the status window's data |

**Called by** 3 functions of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### ResetMovingCursor

Notes that the cursor stopped.

```lua
ResetMovingCursor() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetHealCost

Sets that price.

```lua
SetHealCost(InIndex: integer, InCost: integer, InCursorOffset: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InCost` | integer | Macca |
| `InCursorOffset` | integer | how far the window is scrolled |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetHealCostAll

Sets the price of all places.

```lua
SetHealCostAll(InCost: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InCost` | integer | Macca |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMovingCursor

Notes that the cursor of the sorting window moves, so that a held button repeats.

```lua
SetMovingCursor() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPartyInitializeCursorPositionIndex

Finds the panel of one of those who fight.

```lua
SetPartyInitializeCursorPositionIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | which of them, counted without the free places |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPartyListOffsetIndex

Scrolls the window.

```lua
SetPartyListOffsetIndex(InOffsetIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InOffsetIndex` | integer | the number of the first demon of the stock to show |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetStockInitializeCursorPositionIndex

Finds the panel of a demon of the stock and scrolls there.

```lua
SetStockInitializeCursorPositionIndex(InIndex: integer, InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | which of the stock |
| `InType` | integer | 0 for the first demon of an exchange, 1 for the second |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetTargetListOffsetIndex

Scrolls the window while a target is chosen.

```lua
SetTargetListOffsetIndex(InOffsetIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InOffsetIndex` | integer | the number of the first demon of the stock to show |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### StartCharaPanelAnimation

Lets the panels appear one after another.

```lua
StartCharaPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartCharaPanelFadeOutAnimation

Lets the panels fade out.

```lua
StartCharaPanelFadeOutAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StopCharaPanelAnimation

Ends that.

```lua
StopCharaPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*
