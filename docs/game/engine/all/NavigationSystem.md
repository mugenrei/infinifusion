# NavigationSystem

Every function of Unreal's module `NavigationSystem` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## NavigationPath

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/NavigationSystem/UNavigationPath?application_version=4.27).

```lua
EnableDebugDrawing(bShouldDrawDebugData: boolean, PathColor: LinearColor)
EnableRecalculationOnInvalidation(DoRecalculation: ENavigationOptionFlag)
GetDebugString() -> string
GetPathCost() -> number
GetPathLength() -> number
IsPartial() -> boolean
IsStringPulled() -> boolean
IsValid() -> boolean
```

Values: [`ENavigationOptionFlag`](../values.md#enavigationoptionflag), [`LinearColor`](../values.md#linearcolor).

## NavigationSystemV1

A kind of `NavigationSystemBase`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/NavigationSystem/UNavigationSystemV1?application_version=4.27).

```lua
FindPathToActorSynchronously(PathStart: Vector, GoalActor: Actor, TetherDistance: number, PathfindingContext: Actor, FilterClass: class of NavigationQueryFilter) -> NavigationPath
FindPathToLocationSynchronously(PathStart: Vector, PathEnd: Vector, PathfindingContext: Actor, FilterClass: class of NavigationQueryFilter) -> NavigationPath
GetNavigationSystem() -> NavigationSystemV1
GetPathCost(PathStart: Vector, PathEnd: Vector, NavData: NavigationData, FilterClass: class of NavigationQueryFilter) -> ENavigationQueryResult, PathCost: number
GetPathLength(PathStart: Vector, PathEnd: Vector, NavData: NavigationData, FilterClass: class of NavigationQueryFilter) -> ENavigationQueryResult, PathLength: number
GetRandomPointInNavigableRadius(Origin: Vector, Radius: number, NavData: NavigationData, FilterClass: class of NavigationQueryFilter) -> Vector
GetRandomReachablePointInRadius(Origin: Vector, Radius: number, NavData: NavigationData, FilterClass: class of NavigationQueryFilter) -> Vector
IsNavigationBeingBuilt() -> boolean
IsNavigationBeingBuiltOrLocked() -> boolean
K2_GetRandomLocationInNavigableRadius(Origin: Vector, Radius: number, NavData: NavigationData, FilterClass: class of NavigationQueryFilter) -> boolean, RandomLocation: Vector
K2_GetRandomPointInNavigableRadius(Origin: Vector, Radius: number, NavData: NavigationData, FilterClass: class of NavigationQueryFilter) -> boolean, RandomLocation: Vector
K2_GetRandomReachablePointInRadius(Origin: Vector, Radius: number, NavData: NavigationData, FilterClass: class of NavigationQueryFilter) -> boolean, RandomLocation: Vector
K2_ProjectPointToNavigation(Point: Vector, NavData: NavigationData, FilterClass: class of NavigationQueryFilter, QueryExtent: Vector) -> boolean, ProjectedLocation: Vector
K2_ReplaceAreaInOctreeData(Object: Object, OldArea: class of NavArea, NewArea: class of NavArea) -> boolean
NavigationRaycast(RayStart: Vector, RayEnd: Vector, FilterClass: class of NavigationQueryFilter, Querier: Controller) -> boolean, HitLocation: Vector
OnNavigationBoundsUpdated(NavVolume: NavMeshBoundsVolume)
ProjectPointToNavigation(Point: Vector, NavData: NavigationData, FilterClass: class of NavigationQueryFilter, QueryExtent: Vector) -> Vector
RegisterNavigationInvoker(Invoker: Actor, TileGenerationRadius: number, TileRemovalRadius: number)
ResetMaxSimultaneousTileGenerationJobsCount()
SetGeometryGatheringMode(NewMode: ENavDataGatheringModeConfig)
SetMaxSimultaneousTileGenerationJobsCount(MaxNumberOfJobs: integer)
SimpleMoveToActor(Controller: Controller, Goal: Actor)
SimpleMoveToLocation(Controller: Controller, Goal: Vector)
UnregisterNavigationInvoker(Invoker: Actor)
```

Values: [`ENavDataGatheringModeConfig`](../values.md#enavdatagatheringmodeconfig), [`ENavigationQueryResult`](../values.md#enavigationqueryresult), [`Vector`](../values.md#vector).

## NavModifierComponent

A kind of [`NavRelevantComponent`](NavigationSystem.md#navrelevantcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/NavigationSystem/UNavModifierComponent?application_version=4.27).

```lua
SetAreaClass(NewAreaClass: class of NavArea)
```

## NavModifierVolume

A kind of `Volume`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/NavigationSystem/ANavModifierVolume?application_version=4.27).

```lua
SetAreaClass(NewAreaClass: class of NavArea)
```

## NavRelevantComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/NavigationSystem/UNavRelevantComponent?application_version=4.27).

```lua
SetNavigationRelevancy(bRelevant: boolean)
```

## RecastNavMesh

A kind of `NavigationData`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/NavigationSystem/NavMesh/ARecastNavMesh?application_version=4.27).

```lua
K2_ReplaceAreaInTileBounds(Bounds: Box, OldArea: class of NavArea, NewArea: class of NavArea, ReplaceLinks: boolean) -> boolean
```

Values: [`Box`](../values.md#box).
