# AIModule

Every function of Unreal's module `AIModule` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## AIAsyncTaskBlueprintProxy

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/Blueprint/UAIAsyncTaskBlueprintProxy?application_version=4.27).

```lua
OnMoveCompleted(RequestID: AIRequestID, MovementResult: EPathFollowingResult)
```

Values: [`AIRequestID`](../values.md#airequestid), [`EPathFollowingResult`](../values.md#epathfollowingresult).

## AIBlueprintHelperLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.ai_blueprint_helper`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/Blueprint/UAIBlueprintHelperLibrary?application_version=4.27).

```lua
CreateMoveToProxyObject(Pawn: Pawn, Destination: Vector, TargetActor: Actor, AcceptanceRadius: number, bStopOnOverlap: boolean) -> AIAsyncTaskBlueprintProxy
GetAIController(ControlledActor: Actor) -> AIController
GetBlackboard(target: Actor) -> BlackboardComponent
GetCurrentPath(Controller: Controller) -> NavigationPath
GetCurrentPathIndex(Controller: Controller) -> integer
GetCurrentPathPoints(Controller: Controller) -> list of Vector
GetNextNavLinkIndex(Controller: Controller) -> integer
IsValidAIDirection(DirectionVector: Vector) -> boolean
IsValidAILocation(Location: Vector) -> boolean
IsValidAIRotation(Rotation: Rotator) -> boolean
LockAIResourcesWithAnimation(AnimInstance: AnimInstance, bLockMovement: boolean, LockAILogic: boolean)
SendAIMessage(target: Pawn, Message: name, MessageSource: Object, bSuccess: boolean)
SimpleMoveToActor(Controller: Controller, Goal: Actor)
SimpleMoveToLocation(Controller: Controller, Goal: Vector)
SpawnAIFromClass(PawnClass: class of Pawn, BehaviorTree: BehaviorTree, Location: Vector, Rotation: Rotator, bNoCollisionFail: boolean, Owner: Actor) -> Pawn
UnlockAIResourcesWithAnimation(AnimInstance: AnimInstance, bUnlockMovement: boolean, UnlockAILogic: boolean)
```

Values: [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## AIController

A kind of [`Controller`](Engine.md#controller). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/AAIController?application_version=4.27).

```lua
ClaimTaskResource(ResourceClass: class of GameplayTaskResource)
GetAIPerceptionComponent() -> AIPerceptionComponent
GetFocalPoint() -> Vector
GetFocalPointOnActor(Actor: Actor) -> Vector
GetFocusActor() -> Actor
GetImmediateMoveDestination() -> Vector
GetMoveStatus() -> EPathFollowingStatus
GetPathFollowingComponent() -> PathFollowingComponent
HasPartialPath() -> boolean
K2_ClearFocus()
K2_SetFocalPoint(FP: Vector)
K2_SetFocus(NewFocus: Actor)
MoveToActor(Goal: Actor, AcceptanceRadius: number, bStopOnOverlap: boolean, bUsePathfinding: boolean, bCanStrafe: boolean, FilterClass: class of NavigationQueryFilter, bAllowPartialPath: boolean) -> EPathFollowingRequestResult
MoveToLocation(Dest: Vector, AcceptanceRadius: number, bStopOnOverlap: boolean, bUsePathfinding: boolean, bProjectDestinationToNavigation: boolean, bCanStrafe: boolean, FilterClass: class of NavigationQueryFilter, bAllowPartialPath: boolean) -> EPathFollowingRequestResult
OnGameplayTaskResourcesClaimed(NewlyClaimed: GameplayResourceSet, FreshlyReleased: GameplayResourceSet)
OnUsingBlackBoard(BlackboardComp: BlackboardComponent, BlackboardAsset: BlackboardData)
RunBehaviorTree(BTAsset: BehaviorTree) -> boolean
SetMoveBlockDetection(bEnable: boolean)
SetPathFollowingComponent(NewPFComponent: PathFollowingComponent)
UnclaimTaskResource(ResourceClass: class of GameplayTaskResource)
UseBlackboard(BlackboardAsset: BlackboardData) -> boolean, BlackboardComponent: BlackboardComponent
```

Values: [`EPathFollowingRequestResult`](../values.md#epathfollowingrequestresult), [`EPathFollowingStatus`](../values.md#epathfollowingstatus), [`GameplayResourceSet`](../values.md#gameplayresourceset), [`Vector`](../values.md#vector).

## AIPerceptionComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/Perception/UAIPerceptionComponent?application_version=4.27).

```lua
ForgetAll()
GetActorsPerception(Actor: Actor) -> boolean, Info: ActorPerceptionBlueprintInfo
GetCurrentlyPerceivedActors(SenseToUse: class of AISense) -> OutActors: list of Actor
GetKnownPerceivedActors(SenseToUse: class of AISense) -> OutActors: list of Actor
GetPerceivedActors(SenseToUse: class of AISense) -> OutActors: list of Actor
GetPerceivedHostileActors() -> OutActors: list of Actor
GetPerceivedHostileActorsBySense(SenseToUse: class of AISense) -> OutActors: list of Actor
OnOwnerEndPlay(Actor: Actor, EndPlayReason: EEndPlayReason)
RequestStimuliListenerUpdate()
SetSenseEnabled(SenseClass: class of AISense, bEnable: boolean)
```

Values: [`ActorPerceptionBlueprintInfo`](../values.md#actorperceptionblueprintinfo), [`EEndPlayReason`](../values.md#eendplayreason).

## AIPerceptionStimuliSourceComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent).

```lua
RegisterForSense(SenseClass: class of AISense)
RegisterWithPerceptionSystem()
UnregisterFromPerceptionSystem()
UnregisterFromSense(SenseClass: class of AISense)
```

## AIPerceptionSystem

A kind of `AISubsystem`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/Perception/UAIPerceptionSystem?application_version=4.27).

```lua
GetSenseClassForStimulus(Stimulus: AIStimulus) -> class of AISense
OnPerceptionStimuliSourceEndPlay(Actor: Actor, EndPlayReason: EEndPlayReason)
RegisterPerceptionStimuliSource(Sense: class of AISense, target: Actor) -> boolean
ReportEvent(PerceptionEvent: AISenseEvent)
ReportPerceptionEvent(PerceptionEvent: AISenseEvent)
```

Values: [`AIStimulus`](../values.md#aistimulus), [`EEndPlayReason`](../values.md#eendplayreason).

## AISense_Blueprint

A kind of `AISense`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/Perception/UAISense_Blueprint?application_version=4.27).

```lua
GetAllListenerActors() -> ListenerActors: list of Actor
GetAllListenerComponents() -> ListenerComponents: list of AIPerceptionComponent
K2_OnNewPawn(NewPawn: Pawn)
OnListenerRegistered(ActorListener: Actor, PerceptionComponent: AIPerceptionComponent)
OnListenerUnregistered(ActorListener: Actor, PerceptionComponent: AIPerceptionComponent)
OnListenerUpdated(ActorListener: Actor, PerceptionComponent: AIPerceptionComponent)
OnUpdate(EventsToProcess: list of AISenseEvent) -> number
```

## AISense_Damage

A kind of `AISense`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/Perception/UAISense_Damage?application_version=4.27).

```lua
ReportDamageEvent(DamagedActor: Actor, Instigator: Actor, DamageAmount: number, EventLocation: Vector, HitLocation: Vector, Tag: name)
```

Values: [`Vector`](../values.md#vector).

## AISense_Hearing

A kind of `AISense`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/Perception/UAISense_Hearing?application_version=4.27).

```lua
ReportNoiseEvent(NoiseLocation: Vector, Loudness: number, Instigator: Actor, MaxRange: number, Tag: name)
```

Values: [`Vector`](../values.md#vector).

## AISense_Prediction

A kind of `AISense`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/Perception/UAISense_Prediction?application_version=4.27).

```lua
RequestControllerPredictionEvent(Requestor: AIController, PredictedActor: Actor, PredictionTime: number)
RequestPawnPredictionEvent(Requestor: Pawn, PredictedActor: Actor, PredictionTime: number)
```

## AISystem

A kind of `AISystemBase`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/UAISystem?application_version=4.27).

```lua
AIIgnorePlayers()
AILoggingVerbose()
```

## AITask_MoveTo

A kind of `AITask`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/Tasks/UAITask_MoveTo?application_version=4.27).

```lua
AIMoveTo(Controller: AIController, GoalLocation: Vector, GoalActor: Actor, AcceptanceRadius: number, StopOnOverlap: EAIOptionFlag, AcceptPartialPath: EAIOptionFlag, bUsePathfinding: boolean, bLockAILogic: boolean, bUseContinuosGoalTracking: boolean, ProjectGoalOnNavigation: EAIOptionFlag) -> AITask_MoveTo
```

Values: [`EAIOptionFlag`](../values.md#eaioptionflag), [`Vector`](../values.md#vector).

## AITask_RunEQS

A kind of `AITask`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/Tasks/UAITask_RunEQS?application_version=4.27).

```lua
RunEQS(Controller: AIController, QueryTemplate: EnvQuery) -> AITask_RunEQS
```

## BehaviorTreeComponent

A kind of [`BrainComponent`](AIModule.md#braincomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/BehaviorTree/UBehaviorTreeComponent?application_version=4.27).

```lua
AddCooldownTagDuration(CooldownTag: GameplayTag, CooldownDuration: number, bAddToExistingDuration: boolean)
GetTagCooldownEndTime(CooldownTag: GameplayTag) -> number
SetDynamicSubtree(InjectTag: GameplayTag, BehaviorAsset: BehaviorTree)
```

Values: [`GameplayTag`](../values.md#gameplaytag).

## BlackboardAssetProvider

A kind of `Interface`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/BehaviorTree/UBlackboardAssetProvider?application_version=4.27).

```lua
GetBlackboardAsset() -> BlackboardData
```

## BlackboardComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/BehaviorTree/UBlackboardComponent?application_version=4.27).

```lua
ClearValue(KeyName: name)
GetLocationFromEntry(KeyName: name) -> boolean, ResultLocation: Vector
GetRotationFromEntry(KeyName: name) -> boolean, ResultRotation: Rotator
GetValueAsBool(KeyName: name) -> boolean
GetValueAsClass(KeyName: name) -> class of Object
GetValueAsEnum(KeyName: name) -> integer
GetValueAsFloat(KeyName: name) -> number
GetValueAsInt(KeyName: name) -> integer
GetValueAsName(KeyName: name) -> name
GetValueAsObject(KeyName: name) -> Object
GetValueAsRotator(KeyName: name) -> Rotator
GetValueAsString(KeyName: name) -> string
GetValueAsVector(KeyName: name) -> Vector
IsVectorValueSet(KeyName: name) -> boolean
SetValueAsBool(KeyName: name, BoolValue: boolean)
SetValueAsClass(KeyName: name, ClassValue: class of Object)
SetValueAsEnum(KeyName: name, EnumValue: integer)
SetValueAsFloat(KeyName: name, FloatValue: number)
SetValueAsInt(KeyName: name, IntValue: integer)
SetValueAsName(KeyName: name, NameValue: name)
SetValueAsObject(KeyName: name, ObjectValue: Object)
SetValueAsRotator(KeyName: name, VectorValue: Rotator)
SetValueAsString(KeyName: name, StringValue: string)
SetValueAsVector(KeyName: name, VectorValue: Vector)
```

Values: [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## BrainComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/UBrainComponent?application_version=4.27).

```lua
IsPaused() -> boolean
IsRunning() -> boolean
RestartLogic()
StartLogic()
StopLogic(Reason: string)
```

## BTDecorator_BlueprintBase

A kind of `BTDecorator`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/BehaviorTree/Decorators/UBTDecorator_BlueprintBase?application_version=4.27).

```lua
IsDecoratorExecutionActive() -> boolean
IsDecoratorObserverActive() -> boolean
PerformConditionCheck(OwnerActor: Actor) -> boolean
PerformConditionCheckAI(OwnerController: AIController, ControlledPawn: Pawn) -> boolean
ReceiveExecutionFinish(OwnerActor: Actor, NodeResult: EBTNodeResult)
ReceiveExecutionFinishAI(OwnerController: AIController, ControlledPawn: Pawn, NodeResult: EBTNodeResult)
ReceiveExecutionStart(OwnerActor: Actor)
ReceiveExecutionStartAI(OwnerController: AIController, ControlledPawn: Pawn)
ReceiveObserverActivated(OwnerActor: Actor)
ReceiveObserverActivatedAI(OwnerController: AIController, ControlledPawn: Pawn)
ReceiveObserverDeactivated(OwnerActor: Actor)
ReceiveObserverDeactivatedAI(OwnerController: AIController, ControlledPawn: Pawn)
ReceiveTick(OwnerActor: Actor, DeltaSeconds: number)
ReceiveTickAI(OwnerController: AIController, ControlledPawn: Pawn, DeltaSeconds: number)
```

Values: [`EBTNodeResult`](../values.md#ebtnoderesult).

## BTFunctionLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.bt`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/BehaviorTree/UBTFunctionLibrary?application_version=4.27).

```lua
ClearBlackboardValue(NodeOwner: BTNode, Key: BlackboardKeySelector)
ClearBlackboardValueAsVector(NodeOwner: BTNode, Key: BlackboardKeySelector)
GetBlackboardValueAsActor(NodeOwner: BTNode, Key: BlackboardKeySelector) -> Actor
GetBlackboardValueAsBool(NodeOwner: BTNode, Key: BlackboardKeySelector) -> boolean
GetBlackboardValueAsClass(NodeOwner: BTNode, Key: BlackboardKeySelector) -> class of Object
GetBlackboardValueAsEnum(NodeOwner: BTNode, Key: BlackboardKeySelector) -> integer
GetBlackboardValueAsFloat(NodeOwner: BTNode, Key: BlackboardKeySelector) -> number
GetBlackboardValueAsInt(NodeOwner: BTNode, Key: BlackboardKeySelector) -> integer
GetBlackboardValueAsName(NodeOwner: BTNode, Key: BlackboardKeySelector) -> name
GetBlackboardValueAsObject(NodeOwner: BTNode, Key: BlackboardKeySelector) -> Object
GetBlackboardValueAsRotator(NodeOwner: BTNode, Key: BlackboardKeySelector) -> Rotator
GetBlackboardValueAsString(NodeOwner: BTNode, Key: BlackboardKeySelector) -> string
GetBlackboardValueAsVector(NodeOwner: BTNode, Key: BlackboardKeySelector) -> Vector
GetOwnerComponent(NodeOwner: BTNode) -> BehaviorTreeComponent
GetOwnersBlackboard(NodeOwner: BTNode) -> BlackboardComponent
SetBlackboardValueAsBool(NodeOwner: BTNode, Key: BlackboardKeySelector, Value: boolean)
SetBlackboardValueAsClass(NodeOwner: BTNode, Key: BlackboardKeySelector, Value: class of Object)
SetBlackboardValueAsEnum(NodeOwner: BTNode, Key: BlackboardKeySelector, Value: integer)
SetBlackboardValueAsFloat(NodeOwner: BTNode, Key: BlackboardKeySelector, Value: number)
SetBlackboardValueAsInt(NodeOwner: BTNode, Key: BlackboardKeySelector, Value: integer)
SetBlackboardValueAsName(NodeOwner: BTNode, Key: BlackboardKeySelector, Value: name)
SetBlackboardValueAsObject(NodeOwner: BTNode, Key: BlackboardKeySelector, Value: Object)
SetBlackboardValueAsRotator(NodeOwner: BTNode, Key: BlackboardKeySelector, Value: Rotator)
SetBlackboardValueAsString(NodeOwner: BTNode, Key: BlackboardKeySelector, Value: string)
SetBlackboardValueAsVector(NodeOwner: BTNode, Key: BlackboardKeySelector, Value: Vector)
StartUsingExternalEvent(NodeOwner: BTNode, OwningActor: Actor)
StopUsingExternalEvent(NodeOwner: BTNode)
```

Values: [`BlackboardKeySelector`](../values.md#blackboardkeyselector), [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## BTService_BlueprintBase

A kind of `BTService`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/BehaviorTree/Services/UBTService_BlueprintBase?application_version=4.27).

```lua
IsServiceActive() -> boolean
ReceiveActivation(OwnerActor: Actor)
ReceiveActivationAI(OwnerController: AIController, ControlledPawn: Pawn)
ReceiveDeactivation(OwnerActor: Actor)
ReceiveDeactivationAI(OwnerController: AIController, ControlledPawn: Pawn)
ReceiveSearchStart(OwnerActor: Actor)
ReceiveSearchStartAI(OwnerController: AIController, ControlledPawn: Pawn)
ReceiveTick(OwnerActor: Actor, DeltaSeconds: number)
ReceiveTickAI(OwnerController: AIController, ControlledPawn: Pawn, DeltaSeconds: number)
```

## BTTask_BlueprintBase

A kind of `BTTaskNode`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/BehaviorTree/Tasks/UBTTask_BlueprintBase?application_version=4.27).

```lua
FinishAbort()
FinishExecute(bSuccess: boolean)
IsTaskAborting() -> boolean
IsTaskExecuting() -> boolean
ReceiveAbort(OwnerActor: Actor)
ReceiveAbortAI(OwnerController: AIController, ControlledPawn: Pawn)
ReceiveExecute(OwnerActor: Actor)
ReceiveExecuteAI(OwnerController: AIController, ControlledPawn: Pawn)
ReceiveTick(OwnerActor: Actor, DeltaSeconds: number)
ReceiveTickAI(OwnerController: AIController, ControlledPawn: Pawn, DeltaSeconds: number)
SetFinishOnMessage(MessageName: name)
SetFinishOnMessageWithId(MessageName: name, RequestID: integer)
```

## CrowdFollowingComponent

A kind of [`PathFollowingComponent`](AIModule.md#pathfollowingcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/Navigation/UCrowdFollowingComponent?application_version=4.27).

```lua
SuspendCrowdSteering(bSuspend: boolean)
```

## EnvQueryContext_BlueprintBase

A kind of `EnvQueryContext`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/EnvironmentQuery/Contexts/UEnvQueryContext_BlueprintBase?application_version=4.27).

```lua
ProvideActorsSet(QuerierObject: Object, QuerierActor: Actor) -> ResultingActorsSet: list of Actor
ProvideLocationsSet(QuerierObject: Object, QuerierActor: Actor) -> ResultingLocationSet: list of Vector
ProvideSingleActor(QuerierObject: Object, QuerierActor: Actor) -> ResultingActor: Actor
ProvideSingleLocation(QuerierObject: Object, QuerierActor: Actor) -> ResultingLocation: Vector
```

Values: [`Vector`](../values.md#vector).

## EnvQueryGenerator_BlueprintBase

A kind of `EnvQueryGenerator`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/EnvironmentQuery/Generators/UEnvQueryGenerator_BlueprintBase?application_version=4.27).

```lua
AddGeneratedActor(GeneratedActor: Actor)
AddGeneratedVector(GeneratedVector: Vector)
DoItemGeneration(ContextLocations: list of Vector)
GetQuerier() -> Object
```

Values: [`Vector`](../values.md#vector).

## EnvQueryInstanceBlueprintWrapper

A kind of [`Object`](CoreUObject.md#object).

```lua
EQSQueryDoneSignature__DelegateSignature(QueryInstance: EnvQueryInstanceBlueprintWrapper, QueryStatus: EEnvQueryStatus)
GetItemScore(ItemIndex: integer) -> number
GetQueryResultsAsActors() -> boolean, ResultActors: list of Actor
GetQueryResultsAsLocations() -> boolean, ResultLocations: list of Vector
GetResultsAsActors() -> list of Actor
GetResultsAsLocations() -> list of Vector
SetNamedParam(ParamName: name, Value: number)
```

Values: [`EEnvQueryStatus`](../values.md#eenvquerystatus), [`Vector`](../values.md#vector).

## EnvQueryManager

A kind of `AISubsystem`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/EnvironmentQuery/UEnvQueryManager?application_version=4.27).

```lua
RunEQSQuery(QueryTemplate: EnvQuery, Querier: Object, RunMode: EEnvQueryRunMode, WrapperClass: class of EnvQueryInstanceBlueprintWrapper) -> EnvQueryInstanceBlueprintWrapper
```

Values: [`EEnvQueryRunMode`](../values.md#eenvqueryrunmode).

## NavLinkProxy

A kind of [`Actor`](Engine.md#actor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/Navigation/ANavLinkProxy?application_version=4.27).

```lua
HasMovingAgents() -> boolean
IsSmartLinkEnabled() -> boolean
ReceiveSmartLinkReached(Agent: Actor, Destination: Vector)
ResumePathFollowing(Agent: Actor)
SetSmartLinkEnabled(bEnabled: boolean)
```

Values: [`Vector`](../values.md#vector).

## NavLocalGridManager

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/Navigation/UNavLocalGridManager?application_version=4.27).

```lua
AddLocalNavigationGridForBox(Location: Vector, Extent: Vector, Rotation: Rotator, Radius2D: integer, Height: number, bRebuildGrids: boolean) -> integer
AddLocalNavigationGridForCapsule(Location: Vector, CapsuleRadius: number, CapsuleHalfHeight: number, Radius2D: integer, Height: number, bRebuildGrids: boolean) -> integer
AddLocalNavigationGridForPoint(Location: Vector, Radius2D: integer, Height: number, bRebuildGrids: boolean) -> integer
AddLocalNavigationGridForPoints(Locations: list of Vector, Radius2D: integer, Height: number, bRebuildGrids: boolean) -> integer
FindLocalNavigationGridPath(Start: Vector, End: Vector) -> boolean, PathPoints: list of Vector
RemoveLocalNavigationGrid(GridId: integer, bRebuildGrids: boolean)
SetLocalNavigationGridDensity(CellSize: number) -> boolean
```

Values: [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## PathFollowingComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/Navigation/UPathFollowingComponent?application_version=4.27).

```lua
GetPathActionType() -> EPathFollowingAction
GetPathDestination() -> Vector
OnActorBump(SelfActor: Actor, OtherActor: Actor, NormalImpulse: Vector, Hit: HitResult)
OnNavDataRegistered(NavData: NavigationData)
```

Values: [`EPathFollowingAction`](../values.md#epathfollowingaction), [`HitResult`](../values.md#hitresult), [`Vector`](../values.md#vector).

## PawnAction

A kind of [`Object`](CoreUObject.md#object).

```lua
CreateActionInstance(ActionClass: class of PawnAction) -> PawnAction
Finish(WithResult: EPawnActionResult)
GetActionPriority() -> EAIRequestPriority
```

Values: [`EAIRequestPriority`](../values.md#eairequestpriority), [`EPawnActionResult`](../values.md#epawnactionresult).

## PawnAction_BlueprintBase

A kind of [`PawnAction`](AIModule.md#pawnaction).

```lua
ActionFinished(ControlledPawn: Pawn, WithResult: EPawnActionResult)
ActionPause(ControlledPawn: Pawn)
ActionResume(ControlledPawn: Pawn)
ActionStart(ControlledPawn: Pawn)
ActionTick(ControlledPawn: Pawn, DeltaSeconds: number)
```

Values: [`EPawnActionResult`](../values.md#epawnactionresult).

## PawnActionsComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent).

```lua
K2_AbortAction(ActionToAbort: PawnAction) -> EPawnActionAbortState
K2_ForceAbortAction(ActionToAbort: PawnAction) -> EPawnActionAbortState
K2_PerformAction(Pawn: Pawn, Action: PawnAction, Priority: EAIRequestPriority) -> boolean
K2_PushAction(NewAction: PawnAction, Priority: EAIRequestPriority, Instigator: Object) -> boolean
```

Values: [`EAIRequestPriority`](../values.md#eairequestpriority), [`EPawnActionAbortState`](../values.md#epawnactionabortstate).

## PawnSensingComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AIModule/Perception/UPawnSensingComponent?application_version=4.27).

```lua
GetPeripheralVisionAngle() -> number
GetPeripheralVisionCosine() -> number
HearNoiseDelegate__DelegateSignature(Instigator: Pawn, Location: Vector, Volume: number)
SeePawnDelegate__DelegateSignature(Pawn: Pawn)
SetPeripheralVisionAngle(NewPeripheralVisionAngle: number)
SetSensingInterval(NewSensingInterval: number)
SetSensingUpdatesEnabled(bEnabled: boolean)
```

Values: [`Vector`](../values.md#vector).
