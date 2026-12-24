# What a place with an event must be able to do

`/Script/Project.MapEventHitManageInterface`, a kind of `Interface`.

The spots on the map where something begins answer these.

| Function | What it does |
| --- | --- |
| [`EnableHit`](#enablehit) | Lets it work, or not. |
| [`EnableIcon`](#enableicon) | Shows its icon, or not. |
| [`GetMapEventId`](#getmapeventid) | Gives the event's number. |
| [`IsHitEnabled`](#ishitenabled) | Tells whether it works now. |

### EnableHit

Lets it work, or not.

```lua
EnableHit(isEnable: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `isEnable` | boolean | true for on |

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### EnableIcon

Shows its icon, or not.

```lua
EnableIcon(isEnable: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `isEnable` | boolean | true for on |

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetMapEventId

Gives the event's number.

```lua
GetMapEventId() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### IsHitEnabled

Tells whether it works now.

```lua
IsHitEnabled() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*
