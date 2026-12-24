# GameplayTasks

Every function of Unreal's module `GameplayTasks` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## GameplayTask

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/GameplayTasks/UGameplayTask?application_version=4.27).

```lua
EndTask()
GenericGameplayTaskDelegate__DelegateSignature()
ReadyForActivation()
```

## GameplayTask_ClaimResource

A kind of [`GameplayTask`](GameplayTasks.md#gameplaytask). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/GameplayTasks/Tasks/UGameplayTask_ClaimResource?application_version=4.27).

```lua
ClaimResource(InTaskOwner: Interface, ResourceClass: class of GameplayTaskResource, Priority: integer, TaskInstanceName: name) -> GameplayTask_ClaimResource
ClaimResources(InTaskOwner: Interface, ResourceClasses: list of class of GameplayTaskResource, Priority: integer, TaskInstanceName: name) -> GameplayTask_ClaimResource
```

## GameplayTask_SpawnActor

A kind of [`GameplayTask`](GameplayTasks.md#gameplaytask). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/GameplayTasks/Tasks/UGameplayTask_SpawnActor?application_version=4.27).

```lua
BeginSpawningActor() -> boolean, SpawnedActor: Actor
FinishSpawningActor(SpawnedActor: Actor)
SpawnActor(TaskOwner: Interface, SpawnLocation: Vector, SpawnRotation: Rotator, Class: class of Actor, bSpawnOnlyOnAuthority: boolean) -> GameplayTask_SpawnActor
```

Values: [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## GameplayTask_WaitDelay

A kind of [`GameplayTask`](GameplayTasks.md#gameplaytask). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/GameplayTasks/Tasks/UGameplayTask_WaitDelay?application_version=4.27).

```lua
TaskDelayDelegate__DelegateSignature()
TaskWaitDelay(TaskOwner: Interface, Time: number, Priority: integer) -> GameplayTask_WaitDelay
```

## GameplayTasksComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/GameplayTasks/UGameplayTasksComponent?application_version=4.27).

```lua
K2_RunGameplayTask(TaskOwner: Interface, Task: GameplayTask, Priority: integer, AdditionalRequiredResources: list of class of GameplayTaskResource, AdditionalClaimedResources: list of class of GameplayTaskResource) -> EGameplayTaskRunResult
OnRep_SimulatedTasks()
```

Values: [`EGameplayTaskRunResult`](../values.md#egameplaytaskrunresult).
