# Meshes and animation

What figures look like and how they move. A figure is a *skeletal mesh*, which has bones; a stone or a sword on the ground is a *static mesh*.

```lua
-- The player's mesh, its materials and what it plays.
local done
infinifusion.tick.on(function()
    local player = unreal.gameplay_statics.GetPlayerPawn(0)
    if done or not player then return end
    done = true
    local mesh = unreal.object.call(player, "GetComponentByClass", "/Script/Engine.SkeletalMeshComponent")
    infinifusion.log(unreal.object.get(mesh, "SkeletalMesh"), unreal.object.call(mesh, "GetMaterialSlotNames"))
    infinifusion.log(unreal.object.call(mesh, "GetAnimInstance"))
end)
```

To change a figure for good, a pak that replaces its mesh is the better way; these functions change one figure that is there now.

## MeshComponent

A part with a mesh. [All its 8 functions](all/Engine.md#meshcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UMeshComponent?application_version=4.27). It has the functions of [`PrimitiveComponent`](collision.md#primitivecomponent), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `GetMaterials() -> list of MaterialInterface` | The material of each part of the mesh, in order, `nil` for none ([`infinifusion.null`](../../REFERENCE.md#infinifusion) in the list). | 212 |
| `GetMaterialSlotNames() -> list of name` | The names of those parts. [`unreal.material`](../../REFERENCE.md#unrealmaterial) takes them. | 2 |

## SkinnedMeshComponent

A part with a mesh that has bones. [All its 42 functions](all/Engine.md#skinnedmeshcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USkinnedMeshComponent?application_version=4.27). It has the functions of [`MeshComponent`](meshes.md#meshcomponent), [`PrimitiveComponent`](collision.md#primitivecomponent), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetSkeletalMesh(NewMesh: SkeletalMesh, bReinitPose: boolean)` | Another mesh. It has to fit the same skeleton, or the figure loses its animation. The materials of the old one stay on it where they were set by hand. | 27 |
| `SetMasterPoseComponent(NewMasterBoneComponent: SkinnedMeshComponent, bForceUpdate: boolean)` | Follows the bones of another mesh: clothes and hair as meshes of their own move with the body that way. | 9 |
| `SetForcedLOD(InNewForcedLOD: integer)` | Always one level of detail: 1 is the finest, 0 leaves it to the distance. | 26 |
| `GetNumLODs() -> integer` | How many levels of detail the mesh has. | 2 |
| `GetParentBone(BoneName: name) -> name` | The bone this bone hangs on; `None` for the first or an unknown one. | 9 |
| `HideBoneByName(BoneName: name, PhysBodyOption: EPhysBodyOp)`<br>`UnHideBoneByName(BoneName: name)` | Makes a bone and all that hangs on it vanish, and brings it back. `PhysBodyOption` is `"PBO_None"`. | 1 |
| `ShowMaterialSection(MaterialID: integer, SectionIndex: integer, bShow: boolean, LODIndex: integer)` | Shows or hides the parts of the mesh that have this material. | 2 |

Values: [`EPhysBodyOp`](values.md#ephysbodyop).

## SkeletalMeshComponent

The same with an animation. [All its 92 functions](all/Engine.md#skeletalmeshcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USkeletalMeshComponent?application_version=4.27). It has the functions of [`SkinnedMeshComponent`](meshes.md#skinnedmeshcomponent), [`MeshComponent`](meshes.md#meshcomponent), [`PrimitiveComponent`](collision.md#primitivecomponent), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

### Playing one animation
This takes the figure away from its own Blueprint for animations until `SetAnimationMode` gives it back.

| Function | What it does | Used |
| --- | --- | ---: |
| `PlayAnimation(NewAnimToPlay: AnimationAsset, bLooping: boolean)` | Plays an animation, once or again and again. | 31 |
| `SetAnimation(NewAnimToPlay: AnimationAsset)`<br>`Play(bLooping: boolean)`<br>`Stop()` | The same in steps: which one, begin, stop. | 5 |
| `OverrideAnimationData(InAnimToPlay: AnimationAsset, bIsLooping: boolean, bIsPlaying: boolean, Position: number, PlayRate: number)` | The same with place and speed at once. | 1 |
| `SetPosition(InPos: number, bFireNotifies: boolean)` | Goes to a second of it. `bFireNotifies` does what is marked in it on the way, such as sounds. | 4 |
| `SetPlayRate(rate: number)`<br>`GetPlayRate() -> number` | How fast: 1 is normal, below 0 backwards. | 21 |
| `IsPlaying() -> boolean` | Whether it plays. | 2 |
| `SetAnimationMode(InAnimationMode: EAnimationMode)`<br>`GetAnimationMode() -> EAnimationMode` | Who moves the figure: `"AnimationBlueprint"` its Blueprint, `"AnimationSingleNode"` the one animation. | 7 |

### Its Blueprint for animations

| Function | What it does | Used |
| --- | --- | ---: |
| `GetAnimInstance() -> AnimInstance` | The object that decides what is played. | 106 |
| `GetPostProcessInstance() -> AnimInstance` | The one that works after it, for hair and cloth, if the mesh has one. | 3 |
| `SetAnimClass(NewClass: class of Object)` | Another Blueprint for its animations. | 5 |

Values: [`EAnimationMode`](values.md#eanimationmode).

## AnimInstance

What decides how a figure moves. [All its 77 functions](all/Engine.md#animinstance). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Animation/UAnimInstance?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `TryGetPawnOwner() -> Pawn` | The figure it moves. | 380 |
| `GetCurveValue(CurveName: name) -> number` | The number an animation gives under this name, such as how far a mouth is open. | 2 |
| `GetCurrentStateName(MachineIndex: integer) -> name` | The name of what the figure does in one of its state machines, such as standing or running. `MachineIndex` counts from 0. | 1 |
| `GetRelevantAnimTimeRemaining(MachineIndex: integer, StateIndex: integer) -> number`<br>`GetInstanceAssetPlayerTimeFromEnd(AssetPlayerIndex: integer) -> number`<br>`GetInstanceAssetPlayerTimeFraction(AssetPlayerIndex: integer) -> number` | How long the animation of a state still goes on, in seconds; or how much of it is over, 0 to 1. The numbers are the Blueprint's own. | 4 |
| `ResetDynamics(InTeleportType: ETeleportType)` | Puts hair and cloth back where they hang by themselves, as after a jump to another place. | 2 |

### Montages
A *montage* is an animation played over what the figure does now: a blow, a gesture. Where a function takes one, no object stands for whatever plays.

| Function | What it does | Used |
| --- | --- | ---: |
| `Montage_Play(MontageToPlay: AnimMontage, InPlayRate: number, ReturnValueType: EMontagePlayReturnType, InTimeToStartMontageAt: number, bStopAllMontages: boolean) -> number` | Plays one. Gives how long it is, 0 when it could not. `ReturnValueType` is `"MontageLength"`; `bStopAllMontages` ends the others. | 2 |
| `Montage_Stop(InBlendOutTime: number, Montage: AnimMontage)` | Ends it, fading out for so many seconds. | 2 |
| `Montage_Pause(Montage: AnimMontage)`<br>`Montage_Resume(Montage: AnimMontage)` | Stops it where it is, and lets it go on. | 4 |
| `Montage_IsPlaying(Montage: AnimMontage) -> boolean`<br>`Montage_IsActive(Montage: AnimMontage) -> boolean`<br>`IsAnyMontagePlaying() -> boolean` | Whether it plays; whether it is there and has not begun to fade out; whether any plays. | 6 |
| `GetCurrentActiveMontage() -> AnimMontage` | The one that plays. | 14 |
| `Montage_GetCurrentSection(Montage: AnimMontage) -> name` | The name of the section it is in. | 8 |
| `Montage_GetPosition(Montage: AnimMontage) -> number`<br>`Montage_SetPosition(Montage: AnimMontage, NewPosition: number)` | Where in it, in seconds. | 4 |
| `Montage_GetPlayRate(Montage: AnimMontage) -> number` | How fast it plays. | 3 |

Values: [`EMontagePlayReturnType`](values.md#emontageplayreturntype), [`ETeleportType`](values.md#eteleporttype).

## AnimSequenceBase

An animation. [What it takes and gives](all/Engine.md#animsequencebase). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Animation/UAnimSequenceBase?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `GetPlayLength() -> number` | How long it is, in seconds. | 8 |

## AnimNotify

A mark in an animation. [All its 2 functions](all/Engine.md#animnotify). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Animation/AnimNotifies/UAnimNotify?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `GetNotifyName() -> string` | Its name. | 1 |

## AnimNotifyState

A mark in an animation that lasts. [All its 4 functions](all/Engine.md#animnotifystate). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Animation/AnimNotifies/UAnimNotifyState?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `Received_NotifyBegin(MeshComp: SkeletalMeshComponent, Animation: AnimSequenceBase, TotalDuration: number) -> boolean`<br>`Received_NotifyEnd(MeshComp: SkeletalMeshComponent, Animation: AnimSequenceBase) -> boolean` | What the engine calls as an animation reaches its begin and its end. A mod only watches them. | 2 |

## StaticMeshComponent

A part with a mesh without bones. [All its 8 functions](all/Engine.md#staticmeshcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UStaticMeshComponent?application_version=4.27). It has the functions of [`MeshComponent`](meshes.md#meshcomponent), [`PrimitiveComponent`](collision.md#primitivecomponent), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetStaticMesh(NewMesh: StaticMesh) -> boolean` | Another mesh. It stays as it was when it is not movable. | 12 |
| `SetLODDistanceScale(NewLODDistanceScale: number)` | How soon it takes a coarser level of detail. | 2 |

## StaticMesh

A mesh without bones. [All its 16 functions](all/Engine.md#staticmesh). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/UStaticMesh?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `GetStaticMaterials() -> list of StaticMaterial` | Its own materials, with the names of its parts. | 1 |

Values: [`StaticMaterial`](values.md#staticmaterial).

## PaperFlipbookComponent

A flat picture that moves. [All its 24 functions](all/Paper2D.md#paperflipbookcomponent). It has the functions of [`MeshComponent`](meshes.md#meshcomponent), [`PrimitiveComponent`](collision.md#primitivecomponent), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetFlipbook(NewFlipbook: PaperFlipbook) -> boolean` | Another row of pictures. | 2 |
