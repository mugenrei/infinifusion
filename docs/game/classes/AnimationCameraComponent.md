# A camera that follows an animation

`/Script/Project.AnimationCameraComponent`, a kind of `CameraComponent`.

Moves the camera as an animation says, for skills and scenes.

| Function | What it does |
| --- | --- |
| [`GetCurrentTime`](#getcurrenttime) | Gives how far it is, in seconds. |
| [`IsPlaying`](#isplaying) | Tells whether it plays. |
| [`PlayAnimation`](#playanimation) | Plays it. |
| [`SetPlayRate`](#setplayrate) | Sets how fast it plays. |
| [`StopAnimation`](#stopanimation) | Ends it. |
| [`UpdateAnimation`](#updateanimation) | Moves it on. |

### GetCurrentTime

Gives how far it is, in seconds.

```lua
GetCurrentTime() -> number
```

**Gives** number

**Called by** 1 function of the game's Blueprints, in `BattleActionTask`.

*Read in its code. From the game's own Blueprints that use it.*

### IsPlaying

Tells whether it plays.

```lua
IsPlaying() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### PlayAnimation

Plays it.

```lua
PlayAnimation(InAnimation: CameraAnimationAsset, InAnimation2nd: CameraAnimationAsset, OnEndPlay: function, InPlaySpace: ECameraAnimationSpace, InPlayRate: number, InLerpAlpha: number, bInLoop: boolean, InPlayStartPosition: number)
```

| Takes | Type | |
| --- | --- | --- |
| `InAnimation` | CameraAnimationAsset | the animation |
| `InAnimation2nd` | CameraAnimationAsset | a second one, mixed in |
| `OnEndPlay` | function | runs at its end |
| `InPlaySpace` | [ECameraAnimationSpace](../enums.md#ecameraanimationspace) | whether it is seen from the component or from the world |
| `InPlayRate` | number | how fast; 1 is normal |
| `InLerpAlpha` | number | how much of the second one is mixed in, 0 to 1 |
| `bInLoop` | boolean | true to repeat it |
| `InPlayStartPosition` | number | seconds to skip at its start |

**Called by** 2 functions of the game's Blueprints, in `BattleAnimationCamera`, `MapDaathEnemyBase`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPlayRate

Sets how fast it plays.

```lua
SetPlayRate(InPlayRate: number)
```

| Takes | Type | |
| --- | --- | --- |
| `InPlayRate` | number | how fast; 1 is normal |

**Called by** 1 function of the game's Blueprints, in `BattleAnimationCamera`.

*From the game's own Blueprints that use it.*

### StopAnimation

Ends it.

```lua
StopAnimation()
```

**Called by** 1 function of the game's Blueprints, in `MapDaathEnemyBase`.

*From the game's own Blueprints that use it.*

### UpdateAnimation

Moves it on.

```lua
UpdateAnimation(DeltaTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaTime` | number | seconds since the last picture |

**Called by** 1 function of the game's Blueprints, in `BattleAnimationCamera`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `FovAdjuster` | number | added to the angle of view in degrees; the short stop at a hit uses it | `BattleHitStopCtrl` |
| `Animation` | CameraAnimationAsset | the animation it plays, a `CameraAnimationAsset` |  |
