# A cursor in a list

`/Script/Project.UIListCursor`, a kind of `Object`.

Counts for a list that is longer than its window: the line under the cursor and the first line shown.

| Function | What it does |
| --- | --- |
| [`AddItemNum`](#additemnum) | Makes the list longer. |
| [`GetCursorData`](#getcursordata) | Gives all of it. |
| [`GetNowIndex`](#getnowindex) | Gives the line under the cursor. |
| [`Init`](#init) | Makes it ready. |
| [`IsLimitLock`](#islimitlock) | Tells whether it stops at the ends now. |
| [`MoveCursor`](#movecursor) | Moves the cursor. |

### AddItemNum

Makes the list longer.

```lua
AddItemNum(Add: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Add` | integer | by how many |

**Called by** 2 functions of the game's Blueprints, in `WB_LevelBootPage`.

*From the game's own Blueprints that use it.*

### GetCursorData

Gives all of it.

```lua
GetCursorData() -> UIListCursorData
```

**Gives** [UIListCursorData](../structs.md#uilistcursordata)

**Called by** 14 functions of the game's Blueprints, among them `EventViewList`, `WB_DebugMenu_Page`, `WB_DebugMenu_PullDown`, `WB_LevelBootPage`.

*From the game's own Blueprints that use it.*

### GetNowIndex

Gives the line under the cursor.

```lua
GetNowIndex() -> integer
```

**Gives** integer

**Called by** 24 functions of the game's Blueprints, among them `EventViewList`, `BP_LvUpEvent`, `WB_DebugMenu_Page`, `WB_DebugMenu_PullDown`.

*Read in its code. From the game's own Blueprints that use it.*

### Init

Makes it ready.

```lua
Init(Index: integer, TopIndex: integer, ViewMax: integer, itemNum: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the line under the cursor |
| `TopIndex` | integer | the first line shown |
| `ViewMax` | integer | how many lines are shown at once |
| `itemNum` | integer | how many there are |

**Called by** 9 functions of the game's Blueprints, among them `EventViewList`, `BP_LvUpEvent`, `WB_DebugMenu_Page`, `WB_DebugMenu_PullDown`.

*From the game's own Blueprints that use it.*

### IsLimitLock

Tells whether it stops at the ends now.

```lua
IsLimitLock() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### MoveCursor

Moves the cursor.

```lua
MoveCursor(Add: integer, set: integer, isLimitStop: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Add` | integer | by how many lines |
| `set` | integer | to which line instead; -1 to use `Add` |
| `isLimitStop` | boolean | true to stop at the ends, false to go around |

**Gives** whether it moved

**Called by** 15 functions of the game's Blueprints, among them `EventViewList`, `BP_LvUpEvent`, `WB_DebugMenu_Page`, `WB_DebugMenu_PullDown`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_IsLimitLock` | boolean | whether the cursor stops at the end of the list instead of going around |  |
