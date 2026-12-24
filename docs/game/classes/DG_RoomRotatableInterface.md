# What stands in a turning room

`/Script/Project.DG_RoomRotatableInterface`, a kind of `Interface`.

What turns with a room of a dungeon answers these.

| Function | What it does |
| --- | --- |
| [`GetRoomRotator`](#getroomrotator) | Gives that room. |
| [`OnRotateFinished`](#onrotatefinished) | The room has turned. |
| [`OnRotateStarted`](#onrotatestarted) | The room begins to turn. |
| [`SetRoomRotator`](#setroomrotator) | Notes the room it belongs to. |

### GetRoomRotator

Gives that room.

```lua
GetRoomRotator() -> DG_RoomRotator
```

**Gives** DG_RoomRotator

**Called by** 2 functions of the game's Blueprints, in `BP_DG_RotateSwitch`, `BP_wheel_gateA`.

*Only from its name and types: a guess.*

### OnRotateFinished

The room has turned.

```lua
OnRotateFinished(isSkipped: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isSkipped` | boolean | true if the player skipped it |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### OnRotateStarted

The room begins to turn.

```lua
OnRotateStarted()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SetRoomRotator

Notes the room it belongs to.

```lua
SetRoomRotator(RoomRotator: DG_RoomRotator) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `RoomRotator` | DG_RoomRotator | the room |

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*
