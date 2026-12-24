# Things on the map

In Unreal a thing on the map is an *actor*: the player, a demon, a chest, a light, also things nobody sees. It is made of *components*: a mesh, a light, a box that notices the player. The place of the actor is that of its first component, the root.

These are functions of an object, so a mod finds the object first and calls them with `unreal.object.call`:

```lua
local shown
infinifusion.tick.on(function()
    local player = unreal.gameplay_statics.GetPlayerPawn(0)
    if shown or not player then return end
    shown = true
    local at = unreal.object.call(player, "K2_GetActorLocation")
    infinifusion.log(at.X, at.Y, at.Z)
end)
```

Names that begin with `K2_` are Unreal's own spelling for Blueprints; the editor shows them without it. A mod writes the name as it is here.

Several functions that move something have the same inputs. `bSweep` true stops at the first thing in the way and fills `SweepHitResult`; `bTeleport` true moves what is simulated along without giving it speed. `false, true` just puts it there.

## Actor

Any thing on a map. [All its 132 functions](all/Engine.md#actor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/AActor?application_version=4.27).

### Where it is

| Function | What it does | Used |
| --- | --- | ---: |
| `K2_GetActorLocation() -> Vector` | Its place on the map, in centimetres. | 697 |
| `K2_GetActorRotation() -> Rotator` | How it is turned. | 433 |
| `GetActorScale3D() -> Vector` | Its size: 1 is normal. | 19 |
| `GetTransform() -> Transform` | All three. | 791 |
| `GetActorForwardVector() -> Vector`<br>`GetActorRightVector() -> Vector`<br>`GetActorUpVector() -> Vector` | Which way its front, right side and top point. | 123 |
| `GetVelocity() -> Vector` | How fast it moves, in centimetres a second, and in which direction. Only for what moves by physics or by a movement component. | 16 |
| `GetDistanceTo(OtherActor: Actor) -> number` | How far another actor is. | 21 |
| `GetActorBounds(bOnlyCollidingComponents: boolean, bIncludeFromChildActors: boolean) -> Origin: Vector, BoxExtent: Vector` | The middle and half the size of the box around all of it. `bOnlyCollidingComponents` counts only what can be touched. | 1 |

### Moving it

| Function | What it does | Used |
| --- | --- | ---: |
| `K2_SetActorLocation(NewLocation: Vector, bSweep: boolean, bTeleport: boolean) -> boolean, SweepHitResult: HitResult`<br>`K2_SetActorRotation(NewRotation: Rotator, bTeleportPhysics: boolean) -> boolean`<br>`K2_SetActorLocationAndRotation(NewLocation: Vector, NewRotation: Rotator, bSweep: boolean, bTeleport: boolean) -> boolean, SweepHitResult: HitResult`<br>`K2_SetActorTransform(NewTransform: Transform, bSweep: boolean, bTeleport: boolean) -> boolean, SweepHitResult: HitResult` | Puts it at a place, turns it, or both. The first, third and fourth tell whether it could. Something that is not *movable* stays where it is. | 433 |
| `SetActorScale3D(NewScale3D: Vector)` | Its size. | 10 |
| `K2_AddActorWorldOffset(DeltaLocation: Vector, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult`<br>`K2_AddActorWorldTransform(DeltaTransform: Transform, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult` | Moves it on from where it is, in the directions of the map. | 13 |
| `K2_AddActorLocalOffset(DeltaLocation: Vector, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult`<br>`K2_AddActorLocalRotation(DeltaRotation: Rotator, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult`<br>`K2_AddActorLocalTransform(NewTransform: Transform, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult` | Moves or turns it on, in its own directions: `X` is forwards. | 7 |
| `K2_SetActorRelativeLocation(NewRelativeLocation: Vector, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult`<br>`K2_SetActorRelativeRotation(NewRelativeRotation: Rotator, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult`<br>`K2_SetActorRelativeTransform(NewRelativeTransform: Transform, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult` | Its place, as seen from what it hangs on. | 5 |

### Seen or not

| Function | What it does | Used |
| --- | --- | ---: |
| `SetActorHiddenInGame(bNewHidden: boolean)` | Hides it, or shows it again. What is hidden can still be touched. | 162 |
| `SetActorEnableCollision(bNewActorEnableCollision: boolean)`<br>`GetActorEnableCollision() -> boolean` | Whether it can be touched and stands in the way. | 69 |
| `WasRecentlyRendered(Tolerance: number) -> boolean` | Whether it was on the screen within the last `Tolerance` seconds. | 6 |
| `K2_DestroyActor()` | Removes it from the map for good. | 997 |

### Holding on to each other

| Function | What it does | Used |
| --- | --- | ---: |
| `K2_AttachToActor(ParentActor: Actor, SocketName: name, LocationRule: EAttachmentRule, RotationRule: EAttachmentRule, ScaleRule: EAttachmentRule, bWeldSimulatedBodies: boolean)`<br>`K2_AttachToComponent(Parent: SceneComponent, SocketName: name, LocationRule: EAttachmentRule, RotationRule: EAttachmentRule, ScaleRule: EAttachmentRule, bWeldSimulatedBodies: boolean)` | Hangs it on another one, at a bone or socket of it (`SocketName`, `"None"` for its root). The three rules say what happens to place, turn and size: `"KeepRelative"` counts them from there, `"KeepWorld"` leaves it where it is, `"SnapToTarget"` puts it onto the socket. | 24 |
| `K2_DetachFromActor(LocationRule: EDetachmentRule, RotationRule: EDetachmentRule, ScaleRule: EDetachmentRule)` | Lets go. The three rules are `"KeepWorld"` to leave it where it is. | 5 |
| `GetAttachParentActor() -> Actor` | What it hangs on. | 3 |
| `GetAttachedActors(bResetArray: boolean) -> OutActors: list of Actor` | What hangs on it. | 13 |
| `GetParentActor() -> Actor` | The actor that has it as a part (a child actor). | 6 |
| `GetAllChildActors(bIncludeDescendants: boolean) -> ChildActors: list of Actor` | Those it has as its own parts. | 2 |
| `GetOwner() -> Actor`<br>`SetOwner(NewOwner: Actor)` | The actor it belongs to. That says nothing about its place. | 78 |

### Its parts

| Function | What it does | Used |
| --- | --- | ---: |
| `K2_GetRootComponent() -> SceneComponent` | Its first component. | 139 |
| `GetComponentByClass(ComponentClass: class of ActorComponent) -> ActorComponent` | Its first component of a class, such as `"/Script/Engine.SkeletalMeshComponent"`. | 142 |
| `K2_GetComponentsByClass(ComponentClass: class of ActorComponent) -> list of ActorComponent`<br>`GetComponentsByTag(ComponentClass: class of ActorComponent, Tag: name) -> list of ActorComponent`<br>`GetComponentsByInterface(Interface: class of Interface) -> list of ActorComponent` | All of a class, those of them with a word, or all that promise a set of functions. | 94 |
| `AddComponentByClass(Class: class of ActorComponent, bManualAttachment: boolean, RelativeTransform: Transform, bDeferredFinish: boolean) -> ActorComponent`<br>`FinishAddComponent(Component: ActorComponent, bManualAttachment: boolean, RelativeTransform: Transform)` | Gives it a new part. With `bDeferredFinish` true its values can be set before the second call starts it. | 9 |
| `AddComponent(TemplateName: name, bManualAttachment: boolean, RelativeTransform: Transform, ComponentTemplateContext: Object, bDeferredFinish: boolean) -> ActorComponent` | The same by a pattern the Blueprint holds. It works only for the class the pattern is made for. | 59 |
| `ActorHasTag(Tag: name) -> boolean` | Whether the makers gave it this word. | 12 |

### Its own time

| Function | What it does | Used |
| --- | --- | ---: |
| `SetActorTickEnabled(bEnabled: boolean)`<br>`IsActorTickEnabled() -> boolean` | Whether it does its work in each frame. Off, it stands still but stays. | 147 |
| `SetActorTickInterval(TickInterval: number)`<br>`GetActorTickInterval() -> number` | How many seconds between two times; 0 is each frame. | 2 |
| `SetTickableWhenPaused(bTickableWhenPaused: boolean)`<br>`GetTickableWhenPaused() -> boolean` | Whether it goes on while the game is paused. | 4 |
| `AddTickPrerequisiteActor(PrerequisiteActor: Actor)`<br>`RemoveTickPrerequisiteActor(PrerequisiteActor: Actor)` | Does its work after another one did, so it sees where that one is now. | 192 |
| `GetGameTimeSinceCreation() -> number` | How many seconds it has been there. | 2 |

### Touching

| Function | What it does | Used |
| --- | --- | ---: |
| `GetOverlappingActors(ClassFilter: class of Actor) -> OverlappingActors: list of Actor`<br>`GetOverlappingComponents() -> OverlappingComponents: list of PrimitiveComponent` | What it touches now. `ClassFilter` keeps only one class. | 7 |

### Buttons

| Function | What it does | Used |
| --- | --- | ---: |
| `EnableInput(PlayerController: PlayerController)`<br>`DisableInput(PlayerController: PlayerController)` | Whether its Blueprint hears the buttons of a player. | 1 |
| `GetInputAxisValue(InputAxisName: name) -> number` | How far a stick or trigger is pushed, by the game's name for it. Only while its input is on. | 1 |

### What the engine calls
A mod watches these with `on`; calling them does the thing's work a second time.

| Function | What it does | Used |
| --- | --- | ---: |
| `ReceiveBeginPlay()` | It begins to live. | 997 |
| `ReceiveTick(DeltaSeconds: number)` | One frame. `DeltaSeconds` is how long. | 47 |
| `ReceiveEndPlay(EndPlayReason: EEndPlayReason)` | It goes; `EndPlayReason` says why. | 55 |
| `ReceiveActorBeginOverlap(OtherActor: Actor)` | Another actor begins to touch it. | 2 |
| `UserConstructionScript()` | It is put together, before it begins to live. | 107 |

Values: [`EAttachmentRule`](values.md#eattachmentrule), [`EDetachmentRule`](values.md#edetachmentrule), [`EEndPlayReason`](values.md#eendplayreason), [`HitResult`](values.md#hitresult), [`Rotator`](values.md#rotator), [`Transform`](values.md#transform), [`Vector`](values.md#vector).

## ActorComponent

Any part of a thing. [All its 26 functions](all/Engine.md#actorcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UActorComponent?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `GetOwner() -> Actor` | The actor it is a part of. | 150 |
| `Activate(bReset: boolean)`<br>`Deactivate()`<br>`SetActive(bNewActive: boolean, bReset: boolean)`<br>`IsActive() -> boolean` | Switches it on or off, or tells which. For a particle effect that starts and ends it; many other parts do not care. `bReset` true starts anew what is already on. | 72 |
| `SetComponentTickEnabled(bEnabled: boolean)` | Whether it does its work in each frame. | 38 |
| `SetComponentTickInterval(TickInterval: number)` | How many seconds between two times. | 3 |
| `SetTickableWhenPaused(bTickableWhenPaused: boolean)` | Whether it goes on while the game is paused. | 1 |
| `AddTickPrerequisiteActor(PrerequisiteActor: Actor)`<br>`AddTickPrerequisiteComponent(PrerequisiteComponent: ActorComponent)` | Does its work after another one did. | 192 |
| `K2_DestroyComponent(Object: Object)` | Removes it from its actor. `Object` is who asks: the actor itself. | 113 |
| `ReceiveBeginPlay()`<br>`ReceiveTick(DeltaSeconds: number)`<br>`ReceiveEndPlay(EndPlayReason: EEndPlayReason)` | What the engine calls: it begins to live, one frame, it goes. A mod only watches them. | 20 |

Values: [`EEndPlayReason`](values.md#eendplayreason).

## SceneComponent

A part that has a place. [All its 62 functions](all/Engine.md#scenecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USceneComponent?application_version=4.27). It has the functions of [`ActorComponent`](actors.md#actorcomponent) too.

### Where it is

| Function | What it does | Used |
| --- | --- | ---: |
| `K2_GetComponentLocation() -> Vector`<br>`K2_GetComponentRotation() -> Rotator`<br>`K2_GetComponentScale() -> Vector`<br>`K2_GetComponentToWorld() -> Transform` | Its place, turn and size on the map; the last one is all three. | 274 |
| `GetForwardVector() -> Vector`<br>`GetUpVector() -> Vector` | Which way its front and its top point. | 40 |
| `GetRelativeTransform() -> Transform` | All three as seen from what it hangs on. | 9 |
| `GetSocketLocation(InSocketName: name) -> Vector`<br>`GetSocketRotation(InSocketName: name) -> Rotator`<br>`GetSocketTransform(InSocketName: name, TransformSpace: ERelativeTransformSpace) -> Transform` | Where a bone or socket is now: a hand, a head, the tip of a sword. A name it does not have gives the component's own place, so ask `DoesSocketExist` first. `TransformSpace` is `"RTS_World"` for the map. | 138 |
| `DoesSocketExist(InSocketName: name) -> boolean` | Whether it has a bone or socket of this name. | 11 |
| `GetAllSocketNames() -> list of name` | The names of all of them. | 2 |

### Moving it

| Function | What it does | Used |
| --- | --- | ---: |
| `K2_SetWorldLocation(NewLocation: Vector, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult`<br>`K2_SetWorldRotation(NewRotation: Rotator, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult`<br>`K2_SetWorldLocationAndRotation(NewLocation: Vector, NewRotation: Rotator, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult`<br>`K2_SetWorldTransform(NewTransform: Transform, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult`<br>`SetWorldScale3D(NewScale: Vector)` | Its place, turn or size on the map. | 143 |
| `K2_SetRelativeLocation(NewLocation: Vector, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult`<br>`K2_SetRelativeRotation`<br>`K2_SetRelativeLocationAndRotation`<br>`K2_SetRelativeTransform`<br>`SetRelativeScale3D` | The same, as seen from what it hangs on. | 114 |
| `ResetRelativeTransform()` | Back onto what it hangs on: no distance, not turned, size 1. | 7 |
| `K2_AddRelativeLocation(DeltaLocation: Vector, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult`<br>`K2_AddRelativeRotation`<br>`K2_AddLocalRotation`<br>`K2_AddLocalTransform`<br>`K2_AddWorldRotation` | Moves or turns it on from where it is: as seen from what it hangs on, in its own directions, or in those of the map. | 6 |
| `SetMobility(NewMobility: EComponentMobility)` | Whether it may move: `"Movable"`, or `"Static"`. A light or mesh from the editor often is `"Static"` and does not move or change before. | 7 |

### Seen or not

| Function | What it does | Used |
| --- | --- | ---: |
| `SetVisibility(bNewVisibility: boolean, bPropagateToChildren: boolean)` | Shows or hides it. `bPropagateToChildren` true does the same with all that hangs on it. | 96 |
| `IsVisible() -> boolean` | Whether it is shown, and all it hangs on. | 23 |
| `SetHiddenInGame(NewHidden: boolean, bPropagateToChildren: boolean)` | Hides it too, by a switch of its own. Something is seen only when neither hides it. | 57 |

### Holding on to each other

| Function | What it does | Used |
| --- | --- | ---: |
| `K2_AttachToComponent(Parent: SceneComponent, SocketName: name, LocationRule: EAttachmentRule, RotationRule: EAttachmentRule, ScaleRule: EAttachmentRule, bWeldSimulatedBodies: boolean) -> boolean` | Hangs it on another part. The rules are those of the [actor's](#actor). | 24 |
| `K2_DetachFromComponent(LocationRule: EDetachmentRule, RotationRule: EDetachmentRule, ScaleRule: EDetachmentRule, bCallModify: boolean)` | Lets go. | 4 |
| `GetAttachParent() -> SceneComponent`<br>`GetParentComponents() -> Parents: list of SceneComponent` | What it hangs on; all of them up to the root. | 6 |
| `GetChildrenComponents(bIncludeAllDescendants: boolean) -> Children: list of SceneComponent`<br>`GetChildComponent(ChildIndex: integer) -> SceneComponent` | What hangs on it. `bIncludeAllDescendants` also gives what hangs on those. | 29 |
| `IsSimulatingPhysics(BoneName: name) -> boolean` | Whether it falls and is pushed by itself. | 1 |

Values: [`EAttachmentRule`](values.md#eattachmentrule), [`EComponentMobility`](values.md#ecomponentmobility), [`EDetachmentRule`](values.md#edetachmentrule), [`ERelativeTransformSpace`](values.md#erelativetransformspace), [`HitResult`](values.md#hitresult), [`Rotator`](values.md#rotator), [`Transform`](values.md#transform), [`Vector`](values.md#vector).

## ChildActorComponent

A whole actor as a part of another. [What it takes and gives](all/Engine.md#childactorcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UChildActorComponent?application_version=4.27). It has the functions of [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetChildActorClass(InClass: class of Actor)` | Puts another kind of actor there. | 3 |

## StaticMeshActor

A thing that is only a mesh. [What it takes and gives](all/Engine.md#staticmeshactor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/AStaticMeshActor?application_version=4.27). It has the functions of [`Actor`](actors.md#actor) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetMobility(InMobility: EComponentMobility)` | Whether it may move: `"Movable"` or `"Static"`. | 3 |

Values: [`EComponentMobility`](values.md#ecomponentmobility).

## Pawn

A figure somebody can play. [All its 29 functions](all/Engine.md#pawn). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/APawn?application_version=4.27). It has the functions of [`Actor`](actors.md#actor) too.

The player, demons and people of the game are Pawns.

| Function | What it does | Used |
| --- | --- | ---: |
| `GetController() -> Controller` | Who moves it. | 1 |
| `IsPlayerControlled() -> boolean` | Whether the player does. | 2 |
| `GetMovementComponent() -> PawnMovementComponent` | Its part for walking. | 9 |
| `AddMovementInput(WorldDirection: Vector, ScaleValue: number, bForce: boolean)` | Pushes it in a direction for this frame, as the stick does. `ScaleValue` 1 is all the way. | 2 |
| `GetLastMovementInputVector() -> Vector` | Where it was pushed last. | 2 |
| `AddControllerYawInput(Val: number)`<br>`AddControllerPitchInput(Val: number)` | Turns the view, as the right stick does. | 2 |
| `ReceivePossessed(NewController: Controller)`<br>`ReceiveUnpossessed(OldController: Controller)` | What the engine calls when somebody begins or stops moving it. A mod only watches them. | 5 |

Values: [`Vector`](values.md#vector).

## Controller

Who moves a figure. [All its 28 functions](all/Engine.md#controller). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/AController?application_version=4.27). It has the functions of [`Actor`](actors.md#actor) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `K2_GetPawn() -> Pawn` | The figure it moves. | 11 |
| `Possess(InPawn: Pawn)` | Takes another figure. The game has its own way for that, [`smtvv.player_manager`](../player_manager.md). | 1 |
| `GetControlRotation() -> Rotator`<br>`SetControlRotation(NewRotation: Rotator)` | Which way it looks; for the player that is the camera's turn on the map. | 12 |
| `GetViewTarget() -> Actor` | What the camera shows: the figure, or a camera in a scene. | 381 |
| `SetIgnoreMoveInput(bNewMoveInput: boolean)`<br>`IsMoveInputIgnored() -> boolean`<br>`SetIgnoreLookInput(bNewLookInput: boolean)`<br>`IsLookInputIgnored() -> boolean` | Whether walking or looking around is switched off. Each `true` needs its own `false`: Unreal counts them. | 6 |

Values: [`Rotator`](values.md#rotator).

## MovementComponent

A part that moves its actor. [All its 22 functions](all/Engine.md#movementcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/UMovementComponent?application_version=4.27). It has the functions of [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `StopMovementImmediately()` | Stops it at once. | 1 |

## NavMovementComponent

One that walks. [All its 7 functions](all/Engine.md#navmovementcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/UNavMovementComponent?application_version=4.27). It has the functions of [`MovementComponent`](actors.md#movementcomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `IsMovingOnGround() -> boolean` | Whether it stands or walks on the ground, not falls. | 7 |

## PawnMovementComponent

One that listens to a player. [All its 7 functions](all/Engine.md#pawnmovementcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/UPawnMovementComponent?application_version=4.27). It has the functions of [`NavMovementComponent`](actors.md#navmovementcomponent), [`MovementComponent`](actors.md#movementcomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `AddInputVector(WorldVector: Vector, bForce: boolean)` | Pushes it in a direction for this frame. | 2 |
| `GetLastInputVector() -> Vector` | Where it was pushed last. | 1 |

Values: [`Vector`](values.md#vector).
