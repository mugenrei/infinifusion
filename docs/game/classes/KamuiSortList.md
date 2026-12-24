# The list of Miracles

`/Script/Project.KamuiSortList`, a kind of `Object`.

The makers call Miracles "Kamui".

| Function | What it does |
| --- | --- |
| [`AddKamuiList`](#addkamuilist) | Adds a Miracle at the end. |
| [`EmptyKamuiList`](#emptykamuilist) | Empties the list. |
| [`GetData`](#getdata) | Gives the Miracle of a line, or 0. |
| [`GetDataIndex`](#getdataindex) | Gives the line of a Miracle, or -1. |
| [`GetList`](#getlist) | Gives the whole list. |
| [`IsExistNewIcon`](#isexistnewicon) | Tells whether a Miracle is new. |
| [`RemoveAtKamuiList`](#removeatkamuilist) | Takes a line out. |
| [`RemoveKamuiList`](#removekamuilist) | Takes a Miracle out. |
| [`ResetKamuiList`](#resetkamuilist) | Empties it and keeps its room. |
| [`SortKamuiList`](#sortkamuilist) | Sorts it. |

### AddKamuiList

Adds a Miracle at the end.

```lua
AddKamuiList(SkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the Miracle |

**Called by** 1 function of the game's Blueprints, in `WB_KamuiWindow`.

*Read in its code. From the game's own Blueprints that use it.*

### EmptyKamuiList

Empties the list.

```lua
EmptyKamuiList()
```

**Called by** 2 functions of the game's Blueprints, in `WB_KamuiWindow`.

*Read in its code. From the game's own Blueprints that use it.*

### GetData

Gives the Miracle of a line, or 0.

```lua
GetData(Index: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the line, from 0 |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetDataIndex

Gives the line of a Miracle, or -1.

```lua
GetDataIndex(SkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the Miracle |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetList

Gives the whole list.

```lua
GetList() -> list of integer
```

**Gives** list of integer

**Called by** 3 functions of the game's Blueprints, in `WB_KamuiWindow`.

*Read in its code. From the game's own Blueprints that use it.*

### IsExistNewIcon

Tells whether a Miracle is new.

```lua
IsExistNewIcon() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `WB_KamuiWindow`.

*Read in its code. From the game's own Blueprints that use it.*

### RemoveAtKamuiList

Takes a line out.

```lua
RemoveAtKamuiList(Index: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the line, from 0 |

**Called by** no Blueprint of the game.

*Read in its code.*

### RemoveKamuiList

Takes a Miracle out.

```lua
RemoveKamuiList(SkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the Miracle |

**Called by** no Blueprint of the game.

*Read in its code.*

### ResetKamuiList

Empties it and keeps its room.

```lua
ResetKamuiList()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### SortKamuiList

Sorts it.

```lua
SortKamuiList(Type: E_KAMUI_SORT_TYPE, bDescending: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_KAMUI_SORT_TYPE](../enums.md#e_kamui_sort_type) | by kind, Glory, whether it is learnt, can be learnt, or is new |
| `bDescending` | boolean | true from large to small |

**Called by** 1 function of the game's Blueprints, in `WB_KamuiWindow`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_KamuiIDList` | list of integer | the Miracles in this order |  |
