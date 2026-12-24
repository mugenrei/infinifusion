# AnimationSharing

Every function of Unreal's module `AnimationSharing` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## AnimationSharingManager

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/AnimationSharing/UAnimationSharingManager?application_version=4.27).

```lua
AnimationSharingEnabled() -> boolean
CreateAnimationSharingManager(Setup: AnimationSharingSetup) -> boolean
GetAnimationSharingManager() -> AnimationSharingManager
RegisterActorWithSkeletonBP(InActor: Actor, SharingSkeleton: Skeleton)
```

## AnimationSharingStateProcessor

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/AnimationSharing/UAnimationSharingStateProcessor?application_version=4.27).

```lua
GetAnimationStateEnum() -> Enum
ProcessActorState(InActor: Actor, CurrentState: integer, OnDemandState: integer) -> OutState: integer, bShouldProcess: boolean
```

## AnimSharingStateInstance

A kind of [`AnimInstance`](Engine.md#animinstance). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/AnimationSharing/UAnimSharingStateInstance?application_version=4.27).

```lua
GetInstancedActors() -> Actors: list of Actor
```
