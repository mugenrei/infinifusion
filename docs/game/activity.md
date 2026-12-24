# Activity cards

`smtvv.activity`, the game's `BPL_Activity`.

Activity cards belong to the PlayStation. On a PC most of these do nothing.

| Function | What it does |
| --- | --- |
| [`ActivityAvailabilityChange`](#activityavailabilitychange) | A help for the makers; it does nothing in the retail game. |
| [`ActivityEnd`](#activityend) | Ends an activity by its name. It does nothing on a PC. |
| [`ActivityResume`](#activityresume) | A help for the makers; it does nothing in the retail game. |
| [`ActivityStart`](#activitystart) | Starts an activity by its name. It does nothing on a PC. |
| [`ActivityTerminate`](#activityterminate) | A help for the makers; it does nothing in the retail game. |
| [`ConvertActivityId`](#convertactivityid) | Gives the platform's name of an activity, such as "Act001". |
| [`FinishActivity`](#finishactivity) | A help for the makers; it does nothing in the retail game. |
| [`GetActivityCardType`](#getactivitycardtype) | Always gives 0 in the retail game. |
| [`GetProgressActivityID`](#getprogressactivityid) | Always gives 32 in the retail game. |
| [`InstallActivity`](#installactivity) | Reads the table of activities when the game starts. |
| [`IsActivityRequest`](#isactivityrequest) | Always gives false in the retail game. |
| [`LoadActivity`](#loadactivity) | A help for the makers; it does nothing in the retail game. |
| [`MakeCompletedTasksList`](#makecompletedtaskslist) | Lists the names of an activity's parts up to one. |
| [`ResetActivities`](#resetactivities) | A help for the makers; it does nothing in the retail game. |
| [`ResetActivityAvailability`](#resetactivityavailability) | A help for the makers; it does nothing in the retail game. |
| [`ResetActivityRequest`](#resetactivityrequest) | A help for the makers; it does nothing in the retail game. |
| [`SetActivityFromId`](#setactivityfromid) | A help for the makers; it does nothing in the retail game. |
| [`SetActivityFromMapEvent`](#setactivityfrommapevent) | Sets the activity that belongs to an event of the story. It does nothing on a PC. |
| [`StartActivity`](#startactivity) | A help for the makers; it does nothing in the retail game. |

### ActivityAvailabilityChange

A help for the makers; it does nothing in the retail game.

```lua
smtvv.activity.ActivityAvailabilityChange(ActivityId: string, Enable: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ActivityId` | string |  |
| `Enable` | boolean |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### ActivityEnd

Ends an activity by its name. It does nothing on a PC.

```lua
smtvv.activity.ActivityEnd(ActivityId: string)
```

| Takes | Type | |
| --- | --- | --- |
| `ActivityId` | string | the name |

**Called by** no Blueprint of the game.

*Read in its code.*

### ActivityResume

A help for the makers; it does nothing in the retail game.

```lua
smtvv.activity.ActivityResume(ActivityId: string, inProgressTask: string, inCompletedTasks: list of string)
```

| Takes | Type | |
| --- | --- | --- |
| `ActivityId` | string |  |
| `inProgressTask` | string |  |
| `inCompletedTasks` | list of string |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### ActivityStart

Starts an activity by its name. It does nothing on a PC.

```lua
smtvv.activity.ActivityStart(ActivityId: string)
```

| Takes | Type | |
| --- | --- | --- |
| `ActivityId` | string | the name |

**Called by** no Blueprint of the game.

*Read in its code.*

### ActivityTerminate

A help for the makers; it does nothing in the retail game.

```lua
smtvv.activity.ActivityTerminate()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ConvertActivityId

Gives the platform's name of an activity, such as "Act001".

```lua
smtvv.activity.ConvertActivityId(_actType: EActivityType, _actTask: EActivityTaskID) -> string
```

| Takes | Type | |
| --- | --- | --- |
| `_actType` | [EActivityType](enums.md#eactivitytype) | the activity |
| `_actTask` | [EActivityTaskID](enums.md#eactivitytaskid) | its part |

**Gives** string

In the game: `ConvertActivityId("Act_OldRoute", "Activity")` gave `"Act001"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### FinishActivity

A help for the makers; it does nothing in the retail game.

```lua
smtvv.activity.FinishActivity(_activityType: EActivityType)
```

| Takes | Type | |
| --- | --- | --- |
| `_activityType` | [EActivityType](enums.md#eactivitytype) |  |

**Called by** 2 functions of the game's Blueprints, in `BP_PlatformDebug_Activity_Setting`, `BP_EventSave_M096_Direct`.

*Read in its code.*

### GetActivityCardType

Always gives 0 in the retail game.

```lua
smtvv.activity.GetActivityCardType() -> EActivityType
```

**Gives** [EActivityType](enums.md#eactivitytype)

In the game: `GetActivityCardType()` gave `"Act_None"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_PlatformDebug_Activity`.

*Read in its code.*

### GetProgressActivityID

Always gives 32 in the retail game.

```lua
smtvv.activity.GetProgressActivityID() -> EActivityTaskID
```

**Gives** [EActivityTaskID](enums.md#eactivitytaskid)

In the game: `GetProgressActivityID()` gave `"Task_MAX"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_PlatformDebug_Activity`.

*Read in its code.*

### InstallActivity

Reads the table of activities when the game starts.

```lua
smtvv.activity.InstallActivity(_table: DataTable)
```

| Takes | Type | |
| --- | --- | --- |
| `_table` | DataTable | the table |

**Called by** 3 functions of the game's Blueprints, in `BPL_ActivityDebug`, `BP_PlatformDebug_Activity`, `BP_BootCtrl`.

*From the game's own Blueprints that use it.*

### IsActivityRequest

Always gives false in the retail game.

```lua
smtvv.activity.IsActivityRequest() -> boolean
```

**Gives** boolean

In the game: `IsActivityRequest()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `Lv_LevelBoot`.

*Read in its code.*

### LoadActivity

A help for the makers; it does nothing in the retail game.

```lua
smtvv.activity.LoadActivity(_actType: EActivityType, _actTask: EActivityTaskID)
```

| Takes | Type | |
| --- | --- | --- |
| `_actType` | [EActivityType](enums.md#eactivitytype) |  |
| `_actTask` | [EActivityTaskID](enums.md#eactivitytaskid) |  |

**Called by** 2 functions of the game's Blueprints, in `BP_PlatformDebug_Activity`, `BP_PlatformDebug_Activity_Setting`.

*Read in its code.*

### MakeCompletedTasksList

Lists the names of an activity's parts up to one.

```lua
smtvv.activity.MakeCompletedTasksList(_actType: EActivityType, _actTask: EActivityTaskID) -> list of string
```

| Takes | Type | |
| --- | --- | --- |
| `_actType` | [EActivityType](enums.md#eactivitytype) | the activity |
| `_actTask` | [EActivityTaskID](enums.md#eactivitytaskid) | the part |

**Gives** list of string

**Called by** no Blueprint of the game.

*Read in its code.*

### ResetActivities

A help for the makers; it does nothing in the retail game.

```lua
smtvv.activity.ResetActivities()
```

**Called by** 1 function of the game's Blueprints, in `BP_PlatformDebug_Activity`.

*Read in its code.*

### ResetActivityAvailability

A help for the makers; it does nothing in the retail game.

```lua
smtvv.activity.ResetActivityAvailability(_activityType: EActivityType)
```

| Takes | Type | |
| --- | --- | --- |
| `_activityType` | [EActivityType](enums.md#eactivitytype) |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### ResetActivityRequest

A help for the makers; it does nothing in the retail game.

```lua
smtvv.activity.ResetActivityRequest()
```

**Called by** 1 function of the game's Blueprints, in `LV_ActivityTitle`.

*Read in its code.*

### SetActivityFromId

A help for the makers; it does nothing in the retail game.

```lua
smtvv.activity.SetActivityFromId(_activity: EActivityType, _task: EActivityTaskID)
```

| Takes | Type | |
| --- | --- | --- |
| `_activity` | [EActivityType](enums.md#eactivitytype) |  |
| `_task` | [EActivityTaskID](enums.md#eactivitytaskid) |  |

**Called by** 28 functions of the game's Blueprints, among them `BP_PlatformDebug_Activity_Setting`, `MM_M036_E0670`, `MM_M062_E0380`, `MM_M062_E0390`.

*Read in its code.*

### SetActivityFromMapEvent

Sets the activity that belongs to an event of the story. It does nothing on a PC.

```lua
smtvv.activity.SetActivityFromMapEvent(_mapEventID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `_mapEventID` | integer | the story event's number |

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartActivity

A help for the makers; it does nothing in the retail game.

```lua
smtvv.activity.StartActivity(_activityType: EActivityType)
```

| Takes | Type | |
| --- | --- | --- |
| `_activityType` | [EActivityType](enums.md#eactivitytype) |  |

**Called by** 2 functions of the game's Blueprints, in `BP_PlatformDebug_Activity_Setting`, `LV_E2000`.

*Read in its code.*
