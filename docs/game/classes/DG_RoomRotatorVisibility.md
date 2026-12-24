# Which turning rooms are drawn

`/Script/Project.DG_RoomRotatorVisibility`, a kind of `Actor`.

In a dungeon with rooms that turn: hides those the player cannot see.

| Function | What it does |
| --- | --- |
| [`RegisterRotators`](#registerrotators) | Notes the turning rooms. |
| [`SetEnabled`](#setenabled) | Lets it work, or not. |
| [`UnregisterRotators`](#unregisterrotators) | Forgets them. |
| [`UpdateVisibility`](#updatevisibility) | Works out which are drawn. |

### RegisterRotators

Notes the turning rooms.

```lua
RegisterRotators(Rotators: list of DG_RoomRotator)
```

| Takes | Type | |
| --- | --- | --- |
| `Rotators` | list of DG_RoomRotator | the rooms |

**Called by** 1 function of the game's Blueprints, in `BP_DG_RotatorVisibility`.

*From the game's own Blueprints that use it.*

### SetEnabled

Lets it work, or not.

```lua
SetEnabled(IsEnabled: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsEnabled` | boolean | true for on |

**Called by** no Blueprint of the game.

*Read in its code.*

### UnregisterRotators

Forgets them.

```lua
UnregisterRotators()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateVisibility

Works out which are drawn.

```lua
UpdateVisibility(PlayerLocation: Vector)
```

| Takes | Type | |
| --- | --- | --- |
| `PlayerLocation` | [Vector](../engine/values.md#vector) | where the player is |

**Called by** no Blueprint of the game.

*Read in its code.*
