# How many pictures a second

`/Script/Project.FrameRateManager`, a kind of `Object`.

Keeps to the player's option. In the menu, at a Leyline Fount, in Gustave's shop, on the title and while loading it stays at 60 or below.

| Function | What it does |
| --- | --- |
| [`Get`](#get) | Gives it. |
| [`GetCurrentFrameRateLimit`](#getcurrentframeratelimit) | Gives the limit now; 0 for none. |
| [`GetDebugMode`](#getdebugmode) | Always false in the retail game. |
| [`OnBGMSceneChanged`](#onbgmscenechanged) | Sets the limit for a part of the game. |
| [`OnMaxFpsOptionChanged`](#onmaxfpsoptionchanged) | Takes a new option over. |
| [`SetDebugMode`](#setdebugmode) | Does nothing in the retail game. |

### Get

Gives it.

```lua
Get() -> FrameRateManager
```

**Gives** FrameRateManager

**Called by** 4 functions of the game's Blueprints, in `BP_Console_FPSDebugMode`, `BP_EventBase`, `WB_Minimap`, `DebugBattleLevel`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCurrentFrameRateLimit

Gives the limit now; 0 for none.

```lua
GetCurrentFrameRateLimit() -> number
```

**Gives** number

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDebugMode

Always false in the retail game.

```lua
GetDebugMode() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### OnBGMSceneChanged

Sets the limit for a part of the game.

```lua
OnBGMSceneChanged(NewScene: EBgmScene)
```

| Takes | Type | |
| --- | --- | --- |
| `NewScene` | [EBgmScene](../enums.md#ebgmscene) | the part |

**Called by** no Blueprint of the game.

*Read in its code.*

### OnMaxFpsOptionChanged

Takes a new option over.

```lua
OnMaxFpsOptionChanged(NewMaxFPS: number)
```

| Takes | Type | |
| --- | --- | --- |
| `NewMaxFPS` | number | pictures a second |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetDebugMode

Does nothing in the retail game.

```lua
SetDebugMode(bActive: boolean, Fps: number)
```

| Takes | Type | |
| --- | --- | --- |
| `bActive` | boolean | true for on |
| `Fps` | number | pictures a second |

**Called by** 3 functions of the game's Blueprints, in `BP_Console_FPSDebugMode`, `BP_EventBase`, `DebugBattleLevel`.

*Read in its code. From the game's own Blueprints that use it.*
