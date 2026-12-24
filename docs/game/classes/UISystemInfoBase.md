# The game's version on the screen

`/Script/Project.UISystemInfoBase`, a kind of `Widget`.

A line for the makers that slides in and out.

| Function | What it does |
| --- | --- |
| [`ChangeView`](#changeview) | Does nothing in the retail game. |
| [`GetInfoName`](#getinfoname) | Gives the text. |
| [`StartAnim`](#startanim) | Lets it come in or go. |
| [`StartViewAnim`](#startviewanim) | Lets it come in, stay and go. |
| [`StopAnim`](#stopanim) | Ends that. |

### ChangeView

Does nothing in the retail game.

```lua
ChangeView()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### GetInfoName

Gives the text.

```lua
GetInfoName() -> string
```

**Gives** string

**Called by** no Blueprint of the game.

*Read in its code.*

### StartAnim

Lets it come in or go.

```lua
StartAnim(animType: E_SYS_INFO_ANIM)
```

| Takes | Type | |
| --- | --- | --- |
| `animType` | [E_SYS_INFO_ANIM](../enums.md#e_sys_info_anim) | which |

**Called by** no Blueprint of the game.

*Read in its code.*

### StartViewAnim

Lets it come in, stay and go.

```lua
StartViewAnim(animType: E_SYS_INFO_ANIM, waitTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `animType` | [E_SYS_INFO_ANIM](../enums.md#e_sys_info_anim) | which |
| `waitTime` | number | seconds to stay |

**Called by** no Blueprint of the game.

*Read in its code.*

### StopAnim

Ends that.

```lua
StopAnim(animType: E_SYS_INFO_ANIM)
```

| Takes | Type | |
| --- | --- | --- |
| `animType` | [E_SYS_INFO_ANIM](../enums.md#e_sys_info_anim) | which |

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `OnEventDispather_EndView` | function | called when it is gone |  |
| `m_InfoName` | string | its name |  |
| `m_AnimTaskArray` | list of [UIAnimationTaskData](../structs.md#uianimationtaskdata) | its movements: those that run, the one that shows it, their data, and what plays them |  |
| `m_AnimViewTask` | [UIAnimationTaskData](../structs.md#uianimationtaskdata) | its movements: those that run, the one that shows it, their data, and what plays them |  |
| `m_AnimTableDataArray` | list of [UIAnimationTableData](../structs.md#uianimationtabledata) | its movements: those that run, the one that shows it, their data, and what plays them |  |
| `m_pAnimCtrl` | UIAnimtionCtrl | its movements: those that run, the one that shows it, their data, and what plays them |  |
