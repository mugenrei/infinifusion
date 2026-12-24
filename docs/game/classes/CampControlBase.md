# The menu

`/Script/Project.CampControlBase`, a kind of `Actor`.

Holds the pages of the menu. [`smtvv.camp`](../camp.md) opens and asks it.

| Function | What it does |
| --- | --- |
| [`AddTaskDebugUpDate`](#addtaskdebugupdate) | A help for the makers. |
| [`CheckCampOpenFlag`](#checkcampopenflag) | The Blueprint tells whether it is open. |
| [`IsCampOpen`](#iscampopen) | Tells whether the menu is open. |

### AddTaskDebugUpDate

A help for the makers.

```lua
AddTaskDebugUpDate(taskType: E_CAMP_DEBUG_UPDATE_TASK_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `taskType` | [E_CAMP_DEBUG_UPDATE_TASK_TYPE](../enums.md#e_camp_debug_update_task_type) | what to do |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### CheckCampOpenFlag

The Blueprint tells whether it is open.

```lua
CheckCampOpenFlag() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### IsCampOpen

Tells whether the menu is open.

```lua
IsCampOpen() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BPL_Camp`.

*From the game's own Blueprints that use it.*
