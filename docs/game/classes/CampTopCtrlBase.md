# The first page of the menu

`/Script/Project.CampTopCtrlBase`, a kind of `Actor`.

The menu's list of seven pages, and the small list behind "System". The Blueprint is `BP_CampTopCtrl_C`.

| Function | What it does |
| --- | --- |
| [`BIESetInitializeSubMenuAnimation`](#biesetinitializesubmenuanimation) | The Blueprint makes a line of the small list ready to come in. |
| [`BIESetInitializeSubMenuCursorAnimation`](#biesetinitializesubmenucursoranimation) | The Blueprint makes its cursor ready to come in. |
| [`BIESetInitializeTopMenuAnimation`](#biesetinitializetopmenuanimation) | The Blueprint makes a line ready to come in. |
| [`BIESetInitializeTopMenuCursorAnimation`](#biesetinitializetopmenucursoranimation) | The Blueprint makes the cursor ready to come in. |
| [`BIESetInitializeTopMenuCursorOn`](#biesetinitializetopmenucursoron) | The Blueprint draws the cursor on a line. |
| [`BIESetInitializeTopMenuNewIcon`](#biesetinitializetopmenunewicon) | The Blueprint draws the "new" signs. |
| [`BIESetInitializeTopMenuOn`](#biesetinitializetopmenuon) | The Blueprint draws a line. |
| [`CalcSubMenuCursor`](#calcsubmenucursor) | Moves the cursor of the small list. |
| [`CalcTopMenuCursor`](#calctopmenucursor) | Moves the cursor. |
| [`DeleteTopMenuList`](#deletetopmenulist) | Empties the list. |
| [`GetSubMenuColor`](#getsubmenucolor) | Gives the colour of a line of the small list. |
| [`InitializeTopMenuOn`](#initializetopmenuon) | Draws the seven lines. |
| [`IsSubMenuAnimation`](#issubmenuanimation) | Tells whether they are coming in. |
| [`IsTopMenuAnimation`](#istopmenuanimation) | Tells whether they are coming in. |
| [`IsTopMenuSelected`](#istopmenuselected) | Tells whether a page can be opened: 0 no, another number yes. |
| [`ResetMovingCursor`](#resetmovingcursor) | Notes that it stopped. |
| [`SetMovingCursor`](#setmovingcursor) | Notes that a cursor moves. |
| [`SetSubMenuCursorIndex`](#setsubmenucursorindex) | Puts the cursor on a line of the small list. |
| [`SetTopMenuCursorIndex`](#settopmenucursorindex) | Puts the cursor on a line. |
| [`SetTopMenuMode`](#settopmenumode) | Looks which pages can be opened now. |
| [`StartSubMenuAnimation`](#startsubmenuanimation) | The same for the small list. |
| [`StartTopMenuAnimation`](#starttopmenuanimation) | Lets the lines come in, one after the other. |
| [`StopSubMenuAnimation`](#stopsubmenuanimation) | Ends that. |
| [`StopTopMenuAnimation`](#stoptopmenuanimation) | Ends that. |

### BIESetInitializeSubMenuAnimation

The Blueprint makes a line of the small list ready to come in.

```lua
BIESetInitializeSubMenuAnimation(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetInitializeSubMenuCursorAnimation

The Blueprint makes its cursor ready to come in.

```lua
BIESetInitializeSubMenuCursorAnimation(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetInitializeTopMenuAnimation

The Blueprint makes a line ready to come in.

```lua
BIESetInitializeTopMenuAnimation(InIndex: integer, InType: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InType` | integer | whether it can be opened |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetInitializeTopMenuCursorAnimation

The Blueprint makes the cursor ready to come in.

```lua
BIESetInitializeTopMenuCursorAnimation(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetInitializeTopMenuCursorOn

The Blueprint draws the cursor on a line.

```lua
BIESetInitializeTopMenuCursorOn(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetInitializeTopMenuNewIcon

The Blueprint draws the "new" signs.

```lua
BIESetInitializeTopMenuNewIcon()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetInitializeTopMenuOn

The Blueprint draws a line.

```lua
BIESetInitializeTopMenuOn(InIndex: integer, InType: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InType` | integer | whether it can be opened |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### CalcSubMenuCursor

Moves the cursor of the small list.

```lua
CalcSubMenuCursor(InCursor: integer, InCursorMax: integer, InCalcNumber: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCursor` | integer | not used |
| `InCursorMax` | integer | not used |
| `InCalcNumber` | integer | how far |

**Gives** the new line

**Called by** 2 functions of the game's Blueprints, in `BP_CampTopCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcTopMenuCursor

Moves the cursor.

```lua
CalcTopMenuCursor(InCursor: integer, InCursorMax: integer, InCalcNumber: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCursor` | integer | not used |
| `InCursorMax` | integer | not used |
| `InCalcNumber` | integer | how far |

**Gives** the new line

**Called by** 2 functions of the game's Blueprints, in `BP_CampTopCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### DeleteTopMenuList

Empties the list.

```lua
DeleteTopMenuList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampTopCtrl`.

*From the game's own Blueprints that use it.*

### GetSubMenuColor

Gives the colour of a line of the small list.

```lua
GetSubMenuColor(InIndex: integer, InType: integer, InMask: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InType` | integer | 1 for the line under the cursor |
| `InMask` | boolean | true if it cannot be chosen |

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_CampTopCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### InitializeTopMenuOn

Draws the seven lines.

```lua
InitializeTopMenuOn(InCursorFlag: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorFlag` | boolean | true if the cursor is drawn already |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_CampTopCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsSubMenuAnimation

Tells whether they are coming in.

```lua
IsSubMenuAnimation() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsTopMenuAnimation

Tells whether they are coming in.

```lua
IsTopMenuAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampTopCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsTopMenuSelected

Tells whether a page can be opened: 0 no, another number yes.

```lua
IsTopMenuSelected(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the page, from 0 |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampTopCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetMovingCursor

Notes that it stopped.

```lua
ResetMovingCursor(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 for the pages, 1 for the small list |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampTopCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMovingCursor

Notes that a cursor moves.

```lua
SetMovingCursor(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 for the pages, 1 for the small list |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BP_CampTopCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSubMenuCursorIndex

Puts the cursor on a line of the small list.

```lua
SetSubMenuCursorIndex(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_CampTopCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetTopMenuCursorIndex

Puts the cursor on a line.

```lua
SetTopMenuCursorIndex(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_CampTopCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetTopMenuMode

Looks which pages can be opened now.

```lua
SetTopMenuMode() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampTopCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartSubMenuAnimation

The same for the small list.

```lua
StartSubMenuAnimation(InCursorAnimation: boolean, InStartTime: number) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorAnimation` | boolean | true with the cursor |
| `InStartTime` | number | seconds to wait first |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampTopCtrl`.

*From the game's own Blueprints that use it.*

### StartTopMenuAnimation

Lets the lines come in, one after the other.

```lua
StartTopMenuAnimation(InCursorAnimation: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorAnimation` | boolean | true with the cursor |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampTopCtrl`.

*From the game's own Blueprints that use it.*

### StopSubMenuAnimation

Ends that.

```lua
StopSubMenuAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampTopCtrl`.

*From the game's own Blueprints that use it.*

### StopTopMenuAnimation

Ends that.

```lua
StopTopMenuAnimation() -> boolean
```

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_CampTopCtrl`.

*Read in its code. From the game's own Blueprints that use it.*
