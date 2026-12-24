# The window to choose how a list is sorted

`/Script/Project.SortWindowBase`, a kind of `Actor`.

The Blueprint is `BP_SortWindowCtrl2_C`.

| Function | What it does |
| --- | --- |
| [`GetHelpMsgIdx`](#gethelpmsgidx) | Gives the number of a choice's help text. |
| [`GetSortItemList_All`](#getsortitemlist_all) | Gives all choices. |
| [`GetSortItemList_InRange`](#getsortitemlist_inrange) | Gives some of them. |
| [`LoadSortItemList`](#loadsortitemlist) | Reads the choices for a list. |
| [`ResetSortItemList`](#resetsortitemlist) | Forgets them. |

### GetHelpMsgIdx

Gives the number of a choice's help text.

```lua
GetHelpMsgIdx(InCursorIdx: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorIdx` | integer | the line |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_SortWindowCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSortItemList_All

Gives all choices.

```lua
GetSortItemList_All() -> list of text
```

**Gives** list of text

**Called by** 13 functions of the game's Blueprints, in `BP_SortWindowCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSortItemList_InRange

Gives some of them.

```lua
GetSortItemList_InRange(StartIdx: integer, EndIdx: integer) -> list of text
```

| Takes | Type | |
| --- | --- | --- |
| `StartIdx` | integer | the first line |
| `EndIdx` | integer | the last line |

**Gives** list of text

**Called by** 1 function of the game's Blueprints, in `BP_SortWindowCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*

### LoadSortItemList

Reads the choices for a list.

```lua
LoadSortItemList(InSortScene: E_SORT_WINDOW_SORT_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `InSortScene` | [E_SORT_WINDOW_SORT_TYPE](../enums.md#e_sort_window_sort_type) | which list |

**Called by** 1 function of the game's Blueprints, in `BP_SortWindowCtrl2`.

*From the game's own Blueprints that use it.*

### ResetSortItemList

Forgets them.

```lua
ResetSortItemList()
```

**Called by** 1 function of the game's Blueprints, in `BP_SortWindowCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*
