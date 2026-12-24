# The count for the moon

`/Script/Project.MoonAgeBase`, a kind of `Actor`.

Counts how long the player walks. The Blueprint is `BP_MoonAgeCtrl_C`. [How the moon moves](../rules/moon.md).

| Function | What it does |
| --- | --- |
| [`addMoonAgeCount`](#addmoonagecount) | Counts one. |
| [`checkUpdateMoonAge`](#checkupdatemoonage) | Tells whether the count is full, and if so starts it anew. |
| [`GetMoonAgeUpdateCount`](#getmoonageupdatecount) | Gives how many steps of the count a phase takes: 15, or 3 on the large map of Tokyo. |

### addMoonAgeCount

Counts one.

```lua
addMoonAgeCount()
```

**Called by** 1 function of the game's Blueprints, in `BP_MoonAgeCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### checkUpdateMoonAge

Tells whether the count is full, and if so starts it anew.

```lua
checkUpdateMoonAge(checkValue: number) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `checkValue` | number | how many steps a phase takes |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_MoonAgeCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMoonAgeUpdateCount

Gives how many steps of the count a phase takes: 15, or 3 on the large map of Tokyo.

```lua
GetMoonAgeUpdateCount(IsTokyo: boolean) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `IsTokyo` | boolean | true for the large map of Tokyo |

**Gives** number

**Called by** 1 function of the game's Blueprints, in `BP_MoonAgeCtrl`.

*Read in its code. From the game's own Blueprints that use it.*
