# A camera's animation

`/Script/Project.CameraAnimationAsset`, a kind of `Object`.




## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `AnimationTime` | number | how long it is, in seconds | `BattleActionTaskFactory` |
| `LocKeys` | list of [CameraAnimationLocKey](../structs.md#cameraanimationlockey) | where the camera is at which time |  |
| `RotKeys` | list of [CameraAnimationRotKey](../structs.md#cameraanimationrotkey) | where it looks at which time |  |
| `FovKeys` | list of [CameraAnimationFovKey](../structs.md#cameraanimationfovkey) | how wide it sees at which time, in degrees |  |
| `DofKeys` | list of [CameraAnimationDofKey](../structs.md#cameraanimationdofkey) | how far away the picture is sharp at which time, in centimetres |  |
