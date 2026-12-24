# The tasks of an action

`/Script/Project.BattleActionTaskFactoryBase`, a kind of `BattleActorComponentBase`.

An action in battle is a row of small tasks, such as a camera, a motion, the damage, a message. Each is an actor; a task can wait for others. `BattleActionTaskFactory_C` makes them and runs them, and these functions keep its lists. A mod has no use for them, but [`BattleActionTaskFactory_C`](../blueprints/Battle-FrameWork.md) has orders that show a scene, a camera or a message.

| Function | What it does |
| --- | --- |
| [`AddPoolTaskListInner`](#addpooltasklistinner) | Adds a task to those that wait for the same others. |
| [`FindPoolTaskListKeyInner`](#findpooltasklistkeyinner) | Finds the list of the tasks that wait for the same others. |
| [`FindReadyPoolTaskListInner`](#findreadypooltasklistinner) | Finds a list whose tasks need not wait any longer. |
| [`IsTerminalTaskInner`](#isterminaltaskinner) | Tells whether no other task waits for a task. |
| [`OutputDebugInfo`](#outputdebuginfo) | Did write the tasks to a file for the makers. In the retail game it does nothing and gives true. |
| [`RemoveTaskFromPoolInner`](#removetaskfrompoolinner) | Takes a task out of the lists. |
| [`TaskSort`](#tasksort) | Puts the tasks in the order in which they run. |

### AddPoolTaskListInner

Adds a task to those that wait for the same others.

```lua
AddPoolTaskListInner(inTaskListValue: map of integer to BattleTaskArray, InKey: integer, inTask: BattleActorBase) -> inTaskListValue: map of integer to BattleTaskArray, inTask: BattleActorBase
```

| Takes | Type | |
| --- | --- | --- |
| `inTaskListValue` | map of integer to [BattleTaskArray](../structs.md#battletaskarray) | the lists of tasks |
| `InKey` | integer | which list |
| `inTask` | BattleActorBase | the task |

**Gives** `inTaskListValue` (map of integer to [BattleTaskArray](../structs.md#battletaskarray)), `inTask` (BattleActorBase)

**Called by** 1 function of the game's Blueprints, in `BattleActionTaskFactory`.

*Read in its code. From the game's own Blueprints that use it.*

### FindPoolTaskListKeyInner

Finds the list of the tasks that wait for the same others.

```lua
FindPoolTaskListKeyInner(inTaskListKey: map of integer to BattleIntegerArray, inWaitTaskList: list of integer) -> integer, inTaskListKey: map of integer to BattleIntegerArray, inWaitTaskList: list of integer, outKeyLength: integer
```

| Takes | Type | |
| --- | --- | --- |
| `inTaskListKey` | map of integer to [BattleIntegerArray](../structs.md#battleintegerarray) | for each list, whom it waits for |
| `inWaitTaskList` | list of integer | whom the new task waits for |

**Gives** integer, `inTaskListKey` (map of integer to [BattleIntegerArray](../structs.md#battleintegerarray)), `inWaitTaskList` (list of integer), `outKeyLength` (integer)

**Called by** 1 function of the game's Blueprints, in `BattleActionTaskFactory`.

*From the game's own Blueprints that use it.*

### FindReadyPoolTaskListInner

Finds a list whose tasks need not wait any longer.

```lua
FindReadyPoolTaskListInner(inTaskListKey: map of integer to BattleIntegerArray, inPopedTaskList: list of integer, inValidArray: list of integer) -> integer, inTaskListKey: map of integer to BattleIntegerArray, inPopedTaskList: list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `inTaskListKey` | map of integer to [BattleIntegerArray](../structs.md#battleintegerarray) | for each list, whom it waits for |
| `inPopedTaskList` | list of integer | the lists taken already |
| `inValidArray` | list of integer | the tasks that still run |

**Gives** integer, `inTaskListKey` (map of integer to [BattleIntegerArray](../structs.md#battleintegerarray)), `inPopedTaskList` (list of integer)

**Called by** 1 function of the game's Blueprints, in `BattleActionTaskFactory`.

*From the game's own Blueprints that use it.*

### IsTerminalTaskInner

Tells whether no other task waits for a task.

```lua
IsTerminalTaskInner(inTaskListKey: map of integer to BattleIntegerArray, inPecID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `inTaskListKey` | map of integer to [BattleIntegerArray](../structs.md#battleintegerarray) | for each list, whom it waits for |
| `inPecID` | integer | the task's number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleActionTaskFactory`.

*Read in its code. From the game's own Blueprints that use it.*

### OutputDebugInfo

Did write the tasks to a file for the makers. In the retail game it does nothing and gives true.

```lua
OutputDebugInfo(Data: string, TaskInfo: list of DebugBattleTaskInfo, Path: string, Filename: string) -> boolean, Data: string, TaskInfo: list of DebugBattleTaskInfo
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | string | the table that is asked or changed |
| `TaskInfo` | list of [DebugBattleTaskInfo](../structs.md#debugbattletaskinfo) |  |
| `Path` | string |  |
| `Filename` | string |  |

**Gives** boolean, `Data` (string), `TaskInfo` (list of [DebugBattleTaskInfo](../structs.md#debugbattletaskinfo))

**Called by** 1 function of the game's Blueprints, in `BattleActionTaskFactory`.

*Read in its code.*

### RemoveTaskFromPoolInner

Takes a task out of the lists.

```lua
RemoveTaskFromPoolInner(inTaskListValue: map of integer to BattleTaskArray, inTask: BattleActorBase) -> inTaskListValue: map of integer to BattleTaskArray, inTask: BattleActorBase
```

| Takes | Type | |
| --- | --- | --- |
| `inTaskListValue` | map of integer to [BattleTaskArray](../structs.md#battletaskarray) | the lists of tasks |
| `inTask` | BattleActorBase | the task |

**Gives** `inTaskListValue` (map of integer to [BattleTaskArray](../structs.md#battletaskarray)), `inTask` (BattleActorBase)

**Called by** 1 function of the game's Blueprints, in `BattleActionTaskFactory`.

*Read in its code. From the game's own Blueprints that use it.*

### TaskSort

Puts the tasks in the order in which they run.

```lua
TaskSort(Tasks: list of BattleActorBase, IsOldSystem: boolean) -> Tasks: list of BattleActorBase
```

| Takes | Type | |
| --- | --- | --- |
| `Tasks` | list of BattleActorBase | the tasks |
| `IsOldSystem` | boolean | the makers' earlier way; the game says false |

**Gives** `Tasks` (list of BattleActorBase)

**Called by** 2 functions of the game's Blueprints, in `BattleActionTaskFactory`.

*From the game's own Blueprints that use it.*
