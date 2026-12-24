# What the battle's actors have in common

`/Script/Project.BattleActorBase`, a kind of `Actor`.

Only a help for the makers.

| Function | What it does |
| --- | --- |
| [`DebugWriteTaskInfo`](#debugwritetaskinfo) | Writes down what a step of the battle does. |

### DebugWriteTaskInfo

Writes down what a step of the battle does.

```lua
DebugWriteTaskInfo(PecID: integer, Step: integer, UpdateTimes: integer, ElapsedTime: number, isTerminal: boolean, WaitTaskList: list of integer, Desc: BtlTaskDesc, isOutputLog: boolean) -> string, WaitTaskList: list of integer, Desc: BtlTaskDesc, TaskInfo: DebugBattleTaskInfo
```

| Takes | Type | |
| --- | --- | --- |
| `PecID` | integer | the step's number |
| `Step` | integer | how far it is |
| `UpdateTimes` | integer | how often it ran |
| `ElapsedTime` | number | how long it ran |
| `isTerminal` | boolean | whether it has ended |
| `WaitTaskList` | list of integer | what it waits for |
| `Desc` | [BtlTaskDesc](../structs.md#btltaskdesc) | what it is |
| `isOutputLog` | boolean | whether to write it into the log |

**Gives** string, `WaitTaskList` (list of integer), `Desc` ([BtlTaskDesc](../structs.md#btltaskdesc)), `TaskInfo` ([DebugBattleTaskInfo](../structs.md#debugbattletaskinfo))

**Called by** 1 function of the game's Blueprints, in `BattleActionTask`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `SortWeight` | integer | its place in the order of a scene's steps | `BattleActionTask`, `BattleActionTaskFactory` |
| `SortWeight_WaitSec` | number | how long it waits for its turn, in seconds; 100000 for no wait | `BattleActionTask` |
| `m_ElapsedSec` | number | seconds since it started | `BattleActionTask` |
