# The controls of the free camera

`/Script/Project.GardenFreeCameraController`, a kind of `CustomPlayerController`.

It has what these have too: [`CustomPlayerController`](CustomPlayerController.md), [`PadController`](PadController.md).

What the player steers while the free camera of the Demon Haunt is on. The Blueprint is `BP_FreeCameraController_C`.

| Function | What it does |
| --- | --- |
| [`DestroyFreeCameraActors`](#destroyfreecameraactors) | Takes the camera away. |
| [`InitFreeCamera`](#initfreecamera) | The Blueprint makes the controls ready. |
| [`MoveForward`](#moveforward) | Flies forward or back. |
| [`MoveRight`](#moveright) | Flies to the side. |
| [`MoveUp`](#moveup) | Flies up or down. |
| [`SetFreeCameraMovementSpeed`](#setfreecameramovementspeed) | Sets how fast the camera flies. |

### DestroyFreeCameraActors

Takes the camera away.

```lua
DestroyFreeCameraActors() -> boolean
```

**Gives** false if it is still in use

**Called by** 1 function of the game's Blueprints, in `BP_GardenFreeCameraManager`.

*Read in its code. From the game's own Blueprints that use it.*

### InitFreeCamera

The Blueprint makes the controls ready.

```lua
InitFreeCamera() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### MoveForward

Flies forward or back.

```lua
MoveForward(Val: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Val` | number | -1 to 1: how far the stick is pressed |

**Called by** 1 function of the game's Blueprints, in `BP_FreeCameraController`.

*Read in its code. From the game's own Blueprints that use it.*

### MoveRight

Flies to the side.

```lua
MoveRight(Val: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Val` | number | -1 to 1: how far the stick is pressed |

**Called by** 1 function of the game's Blueprints, in `BP_FreeCameraController`.

*Read in its code. From the game's own Blueprints that use it.*

### MoveUp

Flies up or down.

```lua
MoveUp(Val: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Val` | number | -1 to 1: how far the stick is pressed |

**Called by** 1 function of the game's Blueprints, in `BP_FreeCameraController`.

*Read in its code. From the game's own Blueprints that use it.*

### SetFreeCameraMovementSpeed

Sets how fast the camera flies.

```lua
SetFreeCameraMovementSpeed(MovementSpeed: number)
```

| Takes | Type | |
| --- | --- | --- |
| `MovementSpeed` | number | how fast |

**Called by** 1 function of the game's Blueprints, in `BP_FreeCameraController`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `OriginalControllerRef` | PlayerController | the player's own controller |  |
| `OriginalPlayer` | Player | the player it belongs to |  |
| `GardenFreeCameraPawnRef` | SpectatorPawn | what it moves |  |
