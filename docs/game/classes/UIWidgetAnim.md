# A window with small animations

`/Script/Project.UIWidgetAnim`, a kind of `UIWidgetBase`.

It has what these have too: [`UIWidgetBase`](UIWidgetBase.md).

Moves, fades and grows parts of a window. The Blueprint says which movements there are.

| Function | What it does |
| --- | --- |
| [`AddAnimTable`](#addanimtable) | Adds a movement: what changes, from where to where, in which time. |
| [`CallPlayAnimation`](#callplayanimation) | Moves an animation on. |
| [`CallStopAnimation`](#callstopanimation) | Ends an animation. |
| [`ClearAnimTable`](#clearanimtable) | Forgets all movements. |
| [`CreateAnimCtrl`](#createanimctrl) | Makes what runs the animations. |
| [`CreateAnimTable`](#createanimtable) | Adds its movements. |
| [`CreateAnimTaskData`](#createanimtaskdata) | Makes an animation ready to run. |
| [`DeleteAnimCtrl`](#deleteanimctrl) | Lets it go. |
| [`GetAnimTableData`](#getanimtabledata) | Gives a movement. |
| [`GetSetAnimDataTable`](#getsetanimdatatable) | Tells which movements an animation has. |

### AddAnimTable

Adds a movement: what changes, from where to where, in which time.

```lua
AddAnimTable(animTableData: UIAnimationTableData)
```

| Takes | Type | |
| --- | --- | --- |
| `animTableData` | [UIAnimationTableData](../structs.md#uianimationtabledata) | the movement |

**Called by** no Blueprint of the game.

*Read in its code.*

### CallPlayAnimation

Moves an animation on.

```lua
CallPlayAnimation(DeltaTime: number, animTaskData: UIAnimationTaskData) -> UIAnimationTaskData, ret: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaTime` | number | seconds since the last picture |
| `animTaskData` | [UIAnimationTaskData](../structs.md#uianimationtaskdata) | the animation |

**Gives** the animation as it is now, and whether it still runs

**Called by** no Blueprint of the game.

*Read in its code.*

### CallStopAnimation

Ends an animation.

```lua
CallStopAnimation(taskIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `taskIndex` | integer | its number |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearAnimTable

Forgets all movements.

```lua
ClearAnimTable()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### CreateAnimCtrl

Makes what runs the animations.

```lua
CreateAnimCtrl()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### CreateAnimTable

Adds its movements.

```lua
CreateAnimTable()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### CreateAnimTaskData

Makes an animation ready to run.

```lua
CreateAnimTaskData(taskIndex: integer, animTableArray: list of integer, isLoop: boolean, isRev: boolean) -> UIAnimationTaskData
```

| Takes | Type | |
| --- | --- | --- |
| `taskIndex` | integer | its number |
| `animTableArray` | list of integer | its movements |
| `isLoop` | boolean | true to repeat it |
| `isRev` | boolean | true to run it backwards |

**Gives** [UIAnimationTaskData](../structs.md#uianimationtaskdata)

**Called by** no Blueprint of the game.

*Read in its code.*

### DeleteAnimCtrl

Lets it go.

```lua
DeleteAnimCtrl()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### GetAnimTableData

Gives a movement.

```lua
GetAnimTableData(tableType: integer) -> UIAnimationTableData
```

| Takes | Type | |
| --- | --- | --- |
| `tableType` | integer | which |

**Gives** [UIAnimationTableData](../structs.md#uianimationtabledata)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetSetAnimDataTable

Tells which movements an animation has.

```lua
GetSetAnimDataTable(animType: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `animType` | integer | the animation |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_AnimTaskArray` | list of [UIAnimationTaskData](../structs.md#uianimationtaskdata) | its movements: those that run, their data, and what plays them |  |
| `m_AnimTableDataArray` | list of [UIAnimationTableData](../structs.md#uianimationtabledata) | its movements: those that run, their data, and what plays them |  |
| `m_pAnimCtrl` | UIAnimtionCtrl | its movements: those that run, their data, and what plays them |  |
