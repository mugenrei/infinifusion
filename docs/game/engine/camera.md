# The camera

What the player sees. The camera on the map is the game's own; a scene or a battle lets the picture look through another camera for a while.

```lua
local done
infinifusion.tick.on(function()
    local camera = unreal.gameplay_statics.GetPlayerCameraManager(0)
    if done or not camera then return end
    done = true
    infinifusion.log(unreal.object.call(camera, "GetCameraLocation"), unreal.object.call(camera, "GetFOVAngle"))
end)
```

## PlayerCameraManager

The camera of the picture. [All its 32 functions](all/Engine.md#playercameramanager). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Camera/APlayerCameraManager?application_version=4.27). It has the functions of [`Actor`](actors.md#actor) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `GetCameraLocation() -> Vector`<br>`GetCameraRotation() -> Rotator` | Where it is and where it looks. | 9 |
| `GetFOVAngle() -> number` | How wide it sees, in degrees. | 7 |
| `StartCameraShake(ShakeClass: class of CameraShakeBase, Scale: number, PlaySpace: ECameraShakePlaySpace, UserPlaySpaceRot: Rotator) -> CameraShakeBase` | Shakes it, by a class of shakes. `Scale` is how strongly; `PlaySpace` is `"CameraLocal"`. Gives the shake, for stopping it. | 2 |
| `StopCameraShake(ShakeInstance: CameraShakeBase, bImmediately: boolean)`<br>`StopAllCameraShakes(bImmediately: boolean)` | Ends one, or all. `bImmediately` false lets it fade. | 2 |

Values: [`ECameraShakePlaySpace`](values.md#ecamerashakeplayspace), [`Rotator`](values.md#rotator), [`Vector`](values.md#vector).

## PlayerController

The player's side of it. [All its 135 functions](all/Engine.md#playercontroller). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/APlayerController?application_version=4.27). It has the functions of [`Controller`](actors.md#controller), [`Actor`](actors.md#actor) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetViewTargetWithBlend(NewViewTarget: Actor, BlendTime: number, BlendFunc: EViewTargetBlendFunction, BlendExp: number, bLockOutgoing: boolean)` | Lets the picture look through another actor's camera, going there in `BlendTime` seconds. Give the player's figure to come back. `BlendFunc` is `"VTBlend_Linear"` or another curve. | 346 |
| `ClientStartCameraShake(Shake: class of CameraShakeBase, Scale: number, PlaySpace: ECameraShakePlaySpace, UserPlaySpaceRot: Rotator)` | The same as `StartCameraShake`. | 11 |
| `GetSpectatorPawn() -> SpectatorPawn` | The figure of somebody who only looks on. | 1 |
| `ProjectWorldLocationToScreen(WorldLocation: Vector, bPlayerViewportRelative: boolean) -> boolean, ScreenLocation: Vector2D` | Where on the screen a place of the map is; false when it is behind the camera. | 7 |
| `DeprojectScreenPositionToWorld(ScreenX: number, ScreenY: number) -> boolean, WorldLocation: Vector, WorldDirection: Vector` | The other way: where the line from a point of the screen into the map begins, and its direction. | 1 |
| `GetViewportSize() -> SizeX: integer, SizeY: integer` | How large the picture is, in points. | 7 |

Values: [`ECameraShakePlaySpace`](values.md#ecamerashakeplayspace), [`EViewTargetBlendFunction`](values.md#eviewtargetblendfunction), [`Rotator`](values.md#rotator), [`Vector`](values.md#vector), [`Vector2D`](values.md#vector2d).

## CameraComponent

A camera. [All its 13 functions](all/Engine.md#cameracomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Camera/UCameraComponent?application_version=4.27). It has the functions of [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetFieldOfView(InFieldOfView: number)` | How wide it sees, in degrees. The game sets that of the player's camera itself in each frame. | 65 |
| `AddOrUpdateBlendable(InBlendableObject: Interface, InWeight: number)`<br>`RemoveBlendable(InBlendableObject: Interface)` | Lays a material over its picture, or takes it away. | 4 |
| `SetPostProcessBlendWeight(InPostProcessBlendWeight: number)` | How strongly its own effects count: 0 to 1. | 1 |

## SpringArmComponent

The arm that holds a camera behind a figure. [All its 3 functions](all/Engine.md#springarmcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/USpringArmComponent?application_version=4.27). It has the functions of [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `GetUnfixedCameraPosition() -> Vector` | Where the camera would be if no wall were in the way. | 1 |

Values: [`Vector`](values.md#vector).

## CineCameraActor

A camera of a scene. [What it takes and gives](all/CinematicCamera.md#cinecameraactor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/CinematicCamera/ACineCameraActor?application_version=4.27). It has the functions of [`Actor`](actors.md#actor) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `GetCineCameraComponent() -> CineCameraComponent` | Its camera, with lens and focus. | 7 |

## MatineeCameraShake

A shake that swings. [All its 6 functions](all/GameplayCameras.md#matineecamerashake). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/GameplayCameras/UMatineeCameraShake?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `StartMatineeCameraShake(PlayerCameraManager: PlayerCameraManager, ShakeClass: class of MatineeCameraShake, Scale: number, PlaySpace: ECameraShakePlaySpace, UserPlaySpaceRot: Rotator) -> MatineeCameraShake` | Shakes the camera of a manager by one of these classes. | 3 |

Values: [`ECameraShakePlaySpace`](values.md#ecamerashakeplayspace), [`Rotator`](values.md#rotator).
