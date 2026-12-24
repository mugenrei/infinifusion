# GameplayCameras

Every function of Unreal's module `GameplayCameras` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## MatineeCameraShake

A kind of [`CameraShakeBase`](Engine.md#camerashakebase). [Explained](../camera.md#matineecamerashake). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/GameplayCameras/UMatineeCameraShake?application_version=4.27).

```lua
BlueprintUpdateCameraShake(DeltaTime: number, Alpha: number, POV: MinimalViewInfo) -> ModifiedPOV: MinimalViewInfo
ReceiveIsFinished() -> boolean
ReceivePlayShake(Scale: number)
ReceiveStopShake(bImmediately: boolean)
StartMatineeCameraShake(PlayerCameraManager: PlayerCameraManager, ShakeClass: class of MatineeCameraShake, Scale: number, PlaySpace: ECameraShakePlaySpace, UserPlaySpaceRot: Rotator) -> MatineeCameraShake  --
StartMatineeCameraShakeFromSource(PlayerCameraManager: PlayerCameraManager, ShakeClass: class of MatineeCameraShake, SourceComponent: CameraShakeSourceComponent, Scale: number, PlaySpace: ECameraShakePlaySpace, UserPlaySpaceRot: Rotator) -> MatineeCameraShake
```

Values: [`ECameraShakePlaySpace`](../values.md#ecamerashakeplayspace), [`MinimalViewInfo`](../values.md#minimalviewinfo), [`Rotator`](../values.md#rotator).

## MatineeCameraShakeFunctionLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.matinee_camera_shake`.

```lua
Conv_MatineeCameraShake(CameraShake: CameraShakeBase) -> MatineeCameraShake
```
