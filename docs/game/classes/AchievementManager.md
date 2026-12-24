# Achievements

`/Script/Project.AchievementManager`, a kind of `Object`.

Unlocks the achievements of Steam or the console. The game works them out by itself.

| Function | What it does |
| --- | --- |
| [`CallCached`](#callcached) | Reads which the account has. |
| [`CallCheck`](#callcheck) | Looks whether some are earned. |
| [`CallUnlock`](#callunlock) | Unlocks one. |
| [`Get`](#get) | Gives it. |
| [`LockAchievements`](#lockachievements) | Asks to lock all of them again. The game never does. |
| [`UpdateLatestUnlockList`](#updatelatestunlocklist) | Unlocks again those the save has and the account lacks. |

### CallCached

Reads which the account has.

```lua
CallCached()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### CallCheck

Looks whether some are earned.

```lua
CallCheck(_interval: number)
```

| Takes | Type | |
| --- | --- | --- |
| `_interval` | number | seconds to wait |

**Called by** no Blueprint of the game.

*Read in its code.*

### CallUnlock

Unlocks one.

```lua
CallUnlock(_flag: EAchievementFlag, _priority: boolean, _interval: number)
```

| Takes | Type | |
| --- | --- | --- |
| `_flag` | [EAchievementFlag](../enums.md#eachievementflag) | which |
| `_priority` | boolean | true to do it before the others that wait |
| `_interval` | number | seconds to wait |

> [!WARNING]
> It is the player's real account. There is no way back in the game.

**Called by** no Blueprint of the game.

*Read in its code.*

### Get

Gives it.

```lua
Get() -> AchievementManager
```

**Gives** AchievementManager

**Called by** no Blueprint of the game.

*Read in its code.*

### LockAchievements

Asks to lock all of them again. The game never does.

```lua
LockAchievements()
```

> [!WARNING]
> It is the player's real account.

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateLatestUnlockList

Unlocks again those the save has and the account lacks.

```lua
UpdateLatestUnlockList()
```

**Called by** no Blueprint of the game.

*Read in its code.*
