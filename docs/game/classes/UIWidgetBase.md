# What the game's windows have in common

`/Script/Project.UIWidgetBase`, a kind of `UserWidget`.

A window works at every picture only while it has something to do.

| Function | What it does |
| --- | --- |
| [`AddTickCallTask`](#addtickcalltask) | Notes something to do: an animation, or a key held down. |
| [`ChangeTickCall`](#changetickcall) | Wakes the window or lets it rest. |
| [`DelTickCallTask`](#deltickcalltask) | Takes it out; without any, the window rests. |
| [`TickCallTaskAllClear`](#tickcalltaskallclear) | Takes everything out. |

### AddTickCallTask

Notes something to do: an animation, or a key held down.

```lua
AddTickCallTask(taskType: E_WIDGET_TICK_TASK_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `taskType` | [E_WIDGET_TICK_TASK_TYPE](../enums.md#e_widget_tick_task_type) | what to do |

**Called by** no Blueprint of the game.

*Read in its code.*

### ChangeTickCall

Wakes the window or lets it rest.

```lua
ChangeTickCall(isOn: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isOn` | boolean | true to wake it |

**Called by** no Blueprint of the game.

*Read in its code.*

### DelTickCallTask

Takes it out; without any, the window rests.

```lua
DelTickCallTask(taskType: E_WIDGET_TICK_TASK_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `taskType` | [E_WIDGET_TICK_TASK_TYPE](../enums.md#e_widget_tick_task_type) | what to do |

**Called by** no Blueprint of the game.

*Read in its code.*

### TickCallTaskAllClear

Takes everything out.

```lua
TickCallTaskAllClear()
```

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `isTickCallOn` | boolean | whether it does something in every frame |  |
| `m_TickTaskArray` | list of [E_WIDGET_TICK_TASK_TYPE](../enums.md#e_widget_tick_task_type) | what it does then |  |
