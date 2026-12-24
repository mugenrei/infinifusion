# The fade of the screen

`/Script/Project.UIFadePause`, a kind of `UserWidget`.

The fade to black and back that can stop on its way. The Blueprint is `WB_ScreenFade_C`.

| Function | What it does |
| --- | --- |
| [`GetIsPaused`](#getispaused) | Tells whether it is stopped. |
| [`SetIsPaused`](#setispaused) | Stops it or lets it go on. |

### GetIsPaused

Tells whether it is stopped.

```lua
GetIsPaused() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_ScreenFade`.

*Read in its code. From the game's own Blueprints that use it.*

### SetIsPaused

Stops it or lets it go on.

```lua
SetIsPaused(sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `sw` | boolean | true to stop |

**Called by** 2 functions of the game's Blueprints, in `BP_ScreenFade`, `WB_ScreenFade`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `bIsPaused` | boolean | whether the darkening stands still |  |
