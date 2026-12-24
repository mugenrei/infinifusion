# The free camera of the Demon Haunt

`/Script/Project.GardenFreeCameraManager`, a kind of `ActorComponent`.

Switches between the player and the free camera. The Blueprint is `BP_GardenFreeCameraManager_C`.

| Function | What it does |
| --- | --- |
| [`DisableFreeCamera`](#disablefreecamera) | The Blueprint ends it. |
| [`DisableGardenFreeCamera`](#disablegardenfreecamera) | Gives the controls back to the player. |
| [`EnableFreeCamera`](#enablefreecamera) | The Blueprint starts it. |
| [`EnableGardenFreeCamera`](#enablegardenfreecamera) | Puts the camera there and gives the player its controls. |
| [`Initialize`](#initialize) | Makes the camera ready when the player enters. |
| [`RequestEndFreeCamera`](#requestendfreecamera) | Asks to leave it. |
| [`RequestStartFreeCamera`](#requeststartfreecamera) | Asks for the free camera; it starts a moment later. |
| [`ToggleFreeCameraUI`](#togglefreecameraui) | Shows or hides the help on the screen. |

### DisableFreeCamera

The Blueprint ends it.

```lua
DisableFreeCamera()
```

**Called by** 1 function of the game's Blueprints, in `BP_GardenFreeCameraManager`.

*Only from its name and types: a guess.*

### DisableGardenFreeCamera

Gives the controls back to the player.

```lua
DisableGardenFreeCamera() -> boolean
```

**Gives** false if it was not on

**Called by** 1 function of the game's Blueprints, in `BP_GardenFreeCameraManager`.

*Read in its code. From the game's own Blueprints that use it.*

### EnableFreeCamera

The Blueprint starts it.

```lua
EnableFreeCamera()
```

**Called by** 1 function of the game's Blueprints, in `BP_GardenFreeCameraManager`.

*Only from its name and types: a guess.*

### EnableGardenFreeCamera

Puts the camera there and gives the player its controls.

```lua
EnableGardenFreeCamera(Location: Vector, Rotation: Rotator, CameraTurnSpeed: number, MovementSpeed: number, MovementAcceleration: number, CollisionRadius: number, CollisionProfile: name, MinUpViewAngle: number, MaxUpViewAngle: number) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Location` | [Vector](../engine/values.md#vector) | where |
| `Rotation` | [Rotator](../engine/values.md#rotator) | which way it looks |
| `CameraTurnSpeed` | number | how fast it turns |
| `MovementSpeed` | number | how fast it flies |
| `MovementAcceleration` | number | how fast it gets going |
| `CollisionRadius` | number | how wide it is |
| `CollisionProfile` | name | what stops it |
| `MinUpViewAngle` | number | how far down it looks |
| `MaxUpViewAngle` | number | how far up it looks |

**Gives** false if that failed

**Called by** 1 function of the game's Blueprints, in `BP_GardenFreeCameraManager`.

*Read in its code. From the game's own Blueprints that use it.*

### Initialize

Makes the camera ready when the player enters.

```lua
Initialize(SafeSpawnTransform: Transform)
```

| Takes | Type | |
| --- | --- | --- |
| `SafeSpawnTransform` | [Transform](../engine/values.md#transform) | where it starts if there is no room at the player |

**Called by** 1 function of the game's Blueprints, in `BP_GardenFreeCameraManager`.

*Read in its code. From the game's own Blueprints that use it.*

### RequestEndFreeCamera

Asks to leave it.

```lua
RequestEndFreeCamera()
```

**Called by** 2 functions of the game's Blueprints, in `BP_FreeCameraController`, `BP_GardenFreeCameraManager`.

*Read in its code. From the game's own Blueprints that use it.*

### RequestStartFreeCamera

Asks for the free camera; it starts a moment later.

```lua
RequestStartFreeCamera()
```

**Called by** 2 functions of the game's Blueprints, in `BP_GardenManager`, `BP_GardenFreeCameraManager`.

*Read in its code. From the game's own Blueprints that use it.*

### ToggleFreeCameraUI

Shows or hides the help on the screen.

```lua
ToggleFreeCameraUI()
```

**Called by** 3 functions of the game's Blueprints, in `BP_FreeCameraController`, `BP_GardenFreeCameraManager`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_ShowFreeCamUI` | boolean | whether the help is shown | `BP_GardenFreeCameraManager` |
| `GardenFreeCameraControllerRef` | GardenFreeCameraController | the controller and its class | `BP_GardenFreeCameraManager` |
| `GardenFreeCameraControllerClass` | class of GardenFreeCameraController | the controller and its class | `BP_GardenFreeCameraManager` |
| `m_FreeCameraState` | [E_GARDEN_FREE_CAMERA_STATE](../enums.md#e_garden_free_camera_state) | whether the free camera is off, starting, on or ending | `BP_GardenFreeCameraManager`, `BP_GardenManager` |
