# Engine

Every function of Unreal's module `Engine` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## Actor

A kind of [`Object`](CoreUObject.md#object). [Explained](../actors.md#actor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/AActor?application_version=4.27).

```lua
ActorHasTag(Tag: name) -> boolean  --
AddComponent(TemplateName: name, bManualAttachment: boolean, RelativeTransform: Transform, ComponentTemplateContext: Object, bDeferredFinish: boolean) -> ActorComponent  --
AddComponentByClass(Class: class of ActorComponent, bManualAttachment: boolean, RelativeTransform: Transform, bDeferredFinish: boolean) -> ActorComponent  --
AddTickPrerequisiteActor(PrerequisiteActor: Actor)  --
AddTickPrerequisiteComponent(PrerequisiteComponent: ActorComponent)
DetachRootComponentFromParent(bMaintainWorldPosition: boolean)
DisableInput(PlayerController: PlayerController)  --
EnableInput(PlayerController: PlayerController)  --
FinishAddComponent(Component: ActorComponent, bManualAttachment: boolean, RelativeTransform: Transform)  --
FlushNetDormancy()
ForceNetUpdate()
GetActorBounds(bOnlyCollidingComponents: boolean, bIncludeFromChildActors: boolean) -> Origin: Vector, BoxExtent: Vector  --
GetActorEnableCollision() -> boolean  --
GetActorEyesViewPoint() -> OutLocation: Vector, OutRotation: Rotator
GetActorForwardVector() -> Vector  --
GetActorRelativeScale3D() -> Vector
GetActorRightVector() -> Vector  --
GetActorScale3D() -> Vector  --
GetActorTickInterval() -> number  --
GetActorTimeDilation() -> number
GetActorUpVector() -> Vector  --
GetAllChildActors(bIncludeDescendants: boolean) -> ChildActors: list of Actor  --
GetAttachedActors(bResetArray: boolean) -> OutActors: list of Actor  --
GetAttachParentActor() -> Actor  --
GetAttachParentSocketName() -> name
GetComponentByClass(ComponentClass: class of ActorComponent) -> ActorComponent  --
GetComponentsByInterface(Interface: class of Interface) -> list of ActorComponent  --
GetComponentsByTag(ComponentClass: class of ActorComponent, Tag: name) -> list of ActorComponent  --
GetDistanceTo(OtherActor: Actor) -> number  --
GetDotProductTo(OtherActor: Actor) -> number
GetGameTimeSinceCreation() -> number  --
GetHorizontalDistanceTo(OtherActor: Actor) -> number
GetHorizontalDotProductTo(OtherActor: Actor) -> number
GetInputAxisKeyValue(InputAxisKey: Key) -> number
GetInputAxisValue(InputAxisName: name) -> number  --
GetInputVectorAxisValue(InputAxisKey: Key) -> Vector
GetInstigator() -> Pawn
GetInstigatorController() -> Controller
GetLifeSpan() -> number
GetLocalRole() -> ENetRole
GetOverlappingActors(ClassFilter: class of Actor) -> OverlappingActors: list of Actor  --
GetOverlappingComponents() -> OverlappingComponents: list of PrimitiveComponent  --
GetOwner() -> Actor  --
GetParentActor() -> Actor  --
GetParentComponent() -> ChildActorComponent
GetRemoteRole() -> ENetRole
GetSquaredDistanceTo(OtherActor: Actor) -> number
GetSquaredHorizontalDistanceTo(OtherActor: Actor) -> number
GetTickableWhenPaused() -> boolean  --
GetTransform() -> Transform  --
GetVelocity() -> Vector  --
GetVerticalDistanceTo(OtherActor: Actor) -> number
HasAuthority() -> boolean
IsActorBeingDestroyed() -> boolean
IsActorTickEnabled() -> boolean  --
IsChildActor() -> boolean
IsOverlappingActor(Other: Actor) -> boolean
K2_AddActorLocalOffset(DeltaLocation: Vector, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_AddActorLocalRotation(DeltaRotation: Rotator, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_AddActorLocalTransform(NewTransform: Transform, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_AddActorWorldOffset(DeltaLocation: Vector, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_AddActorWorldRotation(DeltaRotation: Rotator, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult
K2_AddActorWorldTransform(DeltaTransform: Transform, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_AddActorWorldTransformKeepScale(DeltaTransform: Transform, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult
K2_AttachRootComponentTo(InParent: SceneComponent, InSocketName: name, AttachLocationType: EAttachLocation, bWeldSimulatedBodies: boolean)
K2_AttachRootComponentToActor(InParentActor: Actor, InSocketName: name, AttachLocationType: EAttachLocation, bWeldSimulatedBodies: boolean)
K2_AttachToActor(ParentActor: Actor, SocketName: name, LocationRule: EAttachmentRule, RotationRule: EAttachmentRule, ScaleRule: EAttachmentRule, bWeldSimulatedBodies: boolean)  --
K2_AttachToComponent(Parent: SceneComponent, SocketName: name, LocationRule: EAttachmentRule, RotationRule: EAttachmentRule, ScaleRule: EAttachmentRule, bWeldSimulatedBodies: boolean)  --
K2_DestroyActor()  --
K2_DestroyComponent(Component: ActorComponent)
K2_DetachFromActor(LocationRule: EDetachmentRule, RotationRule: EDetachmentRule, ScaleRule: EDetachmentRule)  --
K2_GetActorLocation() -> Vector  --
K2_GetActorRotation() -> Rotator  --
K2_GetComponentsByClass(ComponentClass: class of ActorComponent) -> list of ActorComponent  --
K2_GetRootComponent() -> SceneComponent  --
K2_OnBecomeViewTarget(PC: PlayerController)
K2_OnEndViewTarget(PC: PlayerController)
K2_OnReset()
K2_SetActorLocation(NewLocation: Vector, bSweep: boolean, bTeleport: boolean) -> boolean, SweepHitResult: HitResult  --
K2_SetActorLocationAndRotation(NewLocation: Vector, NewRotation: Rotator, bSweep: boolean, bTeleport: boolean) -> boolean, SweepHitResult: HitResult  --
K2_SetActorRelativeLocation(NewRelativeLocation: Vector, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_SetActorRelativeRotation(NewRelativeRotation: Rotator, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_SetActorRelativeTransform(NewRelativeTransform: Transform, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_SetActorRotation(NewRotation: Rotator, bTeleportPhysics: boolean) -> boolean  --
K2_SetActorTransform(NewTransform: Transform, bSweep: boolean, bTeleport: boolean) -> boolean, SweepHitResult: HitResult  --
K2_TeleportTo(DestLocation: Vector, DestRotation: Rotator) -> boolean
MakeMIDForMaterial(Parent: MaterialInterface) -> MaterialInstanceDynamic
MakeNoise(Loudness: number, NoiseInstigator: Pawn, NoiseLocation: Vector, MaxRange: number, Tag: name)
OnRep_AttachmentReplication()
OnRep_Instigator()
OnRep_Owner()
OnRep_ReplicatedMovement()
OnRep_ReplicateMovement()
PrestreamTextures(Seconds: number, bEnableStreaming: boolean, CinematicTextureGroups: integer)
ReceiveActorBeginCursorOver()
ReceiveActorBeginOverlap(OtherActor: Actor)  --
ReceiveActorEndCursorOver()
ReceiveActorEndOverlap(OtherActor: Actor)
ReceiveActorOnClicked(ButtonPressed: Key)
ReceiveActorOnInputTouchBegin(FingerIndex: ETouchIndex)
ReceiveActorOnInputTouchEnd(FingerIndex: ETouchIndex)
ReceiveActorOnInputTouchEnter(FingerIndex: ETouchIndex)
ReceiveActorOnInputTouchLeave(FingerIndex: ETouchIndex)
ReceiveActorOnReleased(ButtonReleased: Key)
ReceiveAnyDamage(Damage: number, DamageType: DamageType, InstigatedBy: Controller, DamageCauser: Actor)
ReceiveBeginPlay()  --
ReceiveDestroyed()
ReceiveEndPlay(EndPlayReason: EEndPlayReason)  --
ReceiveHit(MyComp: PrimitiveComponent, Other: Actor, OtherComp: PrimitiveComponent, bSelfMoved: boolean, HitLocation: Vector, HitNormal: Vector, NormalImpulse: Vector, Hit: HitResult)
ReceivePointDamage(Damage: number, DamageType: DamageType, HitLocation: Vector, HitNormal: Vector, HitComponent: PrimitiveComponent, BoneName: name, ShotFromDirection: Vector, InstigatedBy: Controller, DamageCauser: Actor, HitInfo: HitResult)
ReceiveRadialDamage(DamageReceived: number, DamageType: DamageType, Origin: Vector, HitInfo: HitResult, InstigatedBy: Controller, DamageCauser: Actor)
ReceiveTick(DeltaSeconds: number)  --
RemoveTickPrerequisiteActor(PrerequisiteActor: Actor)  --
RemoveTickPrerequisiteComponent(PrerequisiteComponent: ActorComponent)
SetActorEnableCollision(bNewActorEnableCollision: boolean)  --
SetActorHiddenInGame(bNewHidden: boolean)  --
SetActorRelativeScale3D(NewRelativeScale: Vector)
SetActorScale3D(NewScale3D: Vector)  --
SetActorTickEnabled(bEnabled: boolean)  --
SetActorTickInterval(TickInterval: number)  --
SetAutoDestroyWhenFinished(bVal: boolean)
SetLifeSpan(InLifespan: number)
SetNetDormancy(NewDormancy: ENetDormancy)
SetOwner(NewOwner: Actor)  --
SetReplicateMovement(bInReplicateMovement: boolean)
SetReplicates(bInReplicates: boolean)
SetTickableWhenPaused(bTickableWhenPaused: boolean)  --
SetTickGroup(NewTickGroup: ETickingGroup)
SnapRootComponentTo(InParentActor: Actor, InSocketName: name)
TearOff()
UserConstructionScript()  --
WasRecentlyRendered(Tolerance: number) -> boolean  --
```

Values: [`EAttachLocation`](../values.md#eattachlocation), [`EAttachmentRule`](../values.md#eattachmentrule), [`EDetachmentRule`](../values.md#edetachmentrule), [`EEndPlayReason`](../values.md#eendplayreason), [`ENetDormancy`](../values.md#enetdormancy), [`ENetRole`](../values.md#enetrole), [`ETickingGroup`](../values.md#etickinggroup), [`ETouchIndex`](../values.md#etouchindex), [`HitResult`](../values.md#hitresult), [`Key`](../values.md#key), [`Rotator`](../values.md#rotator), [`Transform`](../values.md#transform), [`Vector`](../values.md#vector).

## ActorComponent

A kind of [`Object`](CoreUObject.md#object). [Explained](../actors.md#actorcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UActorComponent?application_version=4.27).

```lua
Activate(bReset: boolean)  --
AddTickPrerequisiteActor(PrerequisiteActor: Actor)  --
AddTickPrerequisiteComponent(PrerequisiteComponent: ActorComponent)  --
ComponentHasTag(Tag: name) -> boolean
Deactivate()  --
GetComponentTickInterval() -> number
GetOwner() -> Actor  --
IsActive() -> boolean  --
IsBeingDestroyed() -> boolean
IsComponentTickEnabled() -> boolean
K2_DestroyComponent(Object: Object)  --
OnRep_IsActive()
ReceiveBeginPlay()  --
ReceiveEndPlay(EndPlayReason: EEndPlayReason)  --
ReceiveTick(DeltaSeconds: number)  --
RemoveTickPrerequisiteActor(PrerequisiteActor: Actor)
RemoveTickPrerequisiteComponent(PrerequisiteComponent: ActorComponent)
SetActive(bNewActive: boolean, bReset: boolean)  --
SetAutoActivate(bNewAutoActivate: boolean)
SetComponentTickEnabled(bEnabled: boolean)  --
SetComponentTickInterval(TickInterval: number)  --
SetComponentTickIntervalAndCooldown(TickInterval: number)
SetIsReplicated(ShouldReplicate: boolean)
SetTickableWhenPaused(bTickableWhenPaused: boolean)  --
SetTickGroup(NewTickGroup: ETickingGroup)
ToggleActive()
```

Values: [`EEndPlayReason`](../values.md#eendplayreason), [`ETickingGroup`](../values.md#etickinggroup).

## AmbientSound

A kind of [`Actor`](Engine.md#actor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Sound/AAmbientSound?application_version=4.27).

```lua
AdjustVolume(AdjustVolumeDuration: number, AdjustVolumeLevel: number)
FadeIn(FadeInDuration: number, FadeVolumeLevel: number)
FadeOut(FadeOutDuration: number, FadeVolumeLevel: number)
Play(startTime: number)
Stop()
```

## AnimInstance

A kind of [`Object`](CoreUObject.md#object). [Explained](../meshes.md#animinstance). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Animation/UAnimInstance?application_version=4.27).

```lua
BlueprintBeginPlay()
BlueprintInitializeAnimation()
BlueprintLinkedAnimationLayersInitialized()
BlueprintPostEvaluateAnimation()
BlueprintUpdateAnimation(DeltaTimeX: number)
CalculateDirection(Velocity: Vector, BaseRotation: Rotator) -> number
ClearMorphTargets()
GetActiveCurveNames(CurveType: EAnimCurveType) -> OutNames: list of name
GetAllCurveNames() -> OutNames: list of name
GetCurrentActiveMontage() -> AnimMontage  --
GetCurrentStateName(MachineIndex: integer) -> name  --
GetCurveValue(CurveName: name) -> number  --
GetInstanceAssetPlayerLength(AssetPlayerIndex: integer) -> number
GetInstanceAssetPlayerTime(AssetPlayerIndex: integer) -> number
GetInstanceAssetPlayerTimeFraction(AssetPlayerIndex: integer) -> number  --
GetInstanceAssetPlayerTimeFromEnd(AssetPlayerIndex: integer) -> number  --
GetInstanceAssetPlayerTimeFromEndFraction(AssetPlayerIndex: integer) -> number
GetInstanceCurrentStateElapsedTime(MachineIndex: integer) -> number
GetInstanceMachineWeight(MachineIndex: integer) -> number
GetInstanceStateWeight(MachineIndex: integer, StateIndex: integer) -> number
GetInstanceTransitionCrossfadeDuration(MachineIndex: integer, TransitionIndex: integer) -> number
GetInstanceTransitionTimeElapsed(MachineIndex: integer, TransitionIndex: integer) -> number
GetInstanceTransitionTimeElapsedFraction(MachineIndex: integer, TransitionIndex: integer) -> number
GetLinkedAnimGraphInstanceByTag(InTag: name) -> AnimInstance
GetLinkedAnimGraphInstancesByTag(InTag: name) -> OutLinkedInstances: list of AnimInstance
GetLinkedAnimLayerInstanceByClass(InClass: class of AnimInstance) -> AnimInstance
GetLinkedAnimLayerInstanceByGroup(InGroup: name) -> AnimInstance
GetLinkedAnimLayerInstanceByGroupAndClass(InGroup: name, InClass: class of AnimInstance) -> AnimInstance
GetLinkedAnimLayerInstancesByGroup(InGroup: name) -> OutLinkedInstances: list of AnimInstance
GetOwningActor() -> Actor
GetOwningComponent() -> SkeletalMeshComponent
GetPropagateNotifiesToLinkedInstances() -> boolean
GetReceiveNotifiesFromLinkedInstances() -> boolean
GetRelevantAnimLength(MachineIndex: integer, StateIndex: integer) -> number
GetRelevantAnimTime(MachineIndex: integer, StateIndex: integer) -> number
GetRelevantAnimTimeFraction(MachineIndex: integer, StateIndex: integer) -> number
GetRelevantAnimTimeRemaining(MachineIndex: integer, StateIndex: integer) -> number  --
GetRelevantAnimTimeRemainingFraction(MachineIndex: integer, StateIndex: integer) -> number
GetSyncGroupPosition(InSyncGroupName: name) -> MarkerSyncAnimPosition
GetTimeToClosestMarker(SyncGroup: name, MarkerName: name) -> boolean, OutMarkerTime: number
HasMarkerBeenHitThisFrame(SyncGroup: name, MarkerName: name) -> boolean
IsAnyMontagePlaying() -> boolean  --
IsPlayingSlotAnimation(Asset: AnimSequenceBase, SlotNodeName: name) -> boolean
IsSyncGroupBetweenMarkers(InSyncGroupName: name, PreviousMarker: name, NextMarker: name, bRespectMarkerOrder: boolean) -> boolean
LinkAnimClassLayers(InClass: class of AnimInstance)
LinkAnimGraphByTag(InTag: name, InClass: class of AnimInstance)
LockAIResources(bLockMovement: boolean, LockAILogic: boolean)
Montage_GetBlendTime(Montage: AnimMontage) -> number
Montage_GetCurrentSection(Montage: AnimMontage) -> name  --
Montage_GetIsStopped(Montage: AnimMontage) -> boolean
Montage_GetPlayRate(Montage: AnimMontage) -> number  --
Montage_GetPosition(Montage: AnimMontage) -> number  --
Montage_IsActive(Montage: AnimMontage) -> boolean  --
Montage_IsPlaying(Montage: AnimMontage) -> boolean  --
Montage_JumpToSection(SectionName: name, Montage: AnimMontage)
Montage_JumpToSectionsEnd(SectionName: name, Montage: AnimMontage)
Montage_Pause(Montage: AnimMontage)  --
Montage_Play(MontageToPlay: AnimMontage, InPlayRate: number, ReturnValueType: EMontagePlayReturnType, InTimeToStartMontageAt: number, bStopAllMontages: boolean) -> number  --
Montage_Resume(Montage: AnimMontage)  --
Montage_SetNextSection(SectionNameToChange: name, NextSection: name, Montage: AnimMontage)
Montage_SetPlayRate(Montage: AnimMontage, NewPlayRate: number)
Montage_SetPosition(Montage: AnimMontage, NewPosition: number)  --
Montage_Stop(InBlendOutTime: number, Montage: AnimMontage)  --
Montage_StopGroupByName(InBlendOutTime: number, GroupName: name)
PlaySlotAnimation(Asset: AnimSequenceBase, SlotNodeName: name, BlendInTime: number, BlendOutTime: number, InPlayRate: number, LoopCount: integer) -> number
PlaySlotAnimationAsDynamicMontage(Asset: AnimSequenceBase, SlotNodeName: name, BlendInTime: number, BlendOutTime: number, InPlayRate: number, LoopCount: integer, BlendOutTriggerTime: number, InTimeToStartMontageAt: number) -> AnimMontage
ResetDynamics(InTeleportType: ETeleportType)  --
SavePoseSnapshot(SnapshotName: name)
SetMorphTarget(MorphTargetName: name, Value: number)
SetPropagateNotifiesToLinkedInstances(bSet: boolean)
SetReceiveNotifiesFromLinkedInstances(bSet: boolean)
SetRootMotionMode(Value: ERootMotionMode)
SnapshotPose(Snapshot: PoseSnapshot) -> Snapshot: PoseSnapshot
StopSlotAnimation(InBlendOutTime: number, SlotNodeName: name)
TryGetPawnOwner() -> Pawn  --
UnlinkAnimClassLayers(InClass: class of AnimInstance)
UnlockAIResources(bUnlockMovement: boolean, UnlockAILogic: boolean)
```

Values: [`EAnimCurveType`](../values.md#eanimcurvetype), [`EMontagePlayReturnType`](../values.md#emontageplayreturntype), [`ERootMotionMode`](../values.md#erootmotionmode), [`ETeleportType`](../values.md#eteleporttype), [`MarkerSyncAnimPosition`](../values.md#markersyncanimposition), [`PoseSnapshot`](../values.md#posesnapshot), [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## AnimMontage

A kind of `AnimCompositeBase`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Animation/UAnimMontage?application_version=4.27).

```lua
GetDefaultBlendOutTime() -> number
```

## AnimNotify

A kind of [`Object`](CoreUObject.md#object). [Explained](../meshes.md#animnotify). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Animation/AnimNotifies/UAnimNotify?application_version=4.27).

```lua
GetNotifyName() -> string  --
Received_Notify(MeshComp: SkeletalMeshComponent, Animation: AnimSequenceBase) -> boolean
```

## AnimNotifyState

A kind of [`Object`](CoreUObject.md#object). [Explained](../meshes.md#animnotifystate). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Animation/AnimNotifies/UAnimNotifyState?application_version=4.27).

```lua
GetNotifyName() -> string
Received_NotifyBegin(MeshComp: SkeletalMeshComponent, Animation: AnimSequenceBase, TotalDuration: number) -> boolean  --
Received_NotifyEnd(MeshComp: SkeletalMeshComponent, Animation: AnimSequenceBase) -> boolean  --
Received_NotifyTick(MeshComp: SkeletalMeshComponent, Animation: AnimSequenceBase, FrameDeltaTime: number) -> boolean
```

## AnimNotifyState_Trail

A kind of [`AnimNotifyState`](Engine.md#animnotifystate). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Animation/AnimNotifies/UAnimNotifyState_Trail?application_version=4.27).

```lua
OverridePSTemplate(MeshComp: SkeletalMeshComponent, Animation: AnimSequenceBase) -> ParticleSystem
```

## AnimSequenceBase

A kind of `AnimationAsset`. [Explained](../meshes.md#animsequencebase). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Animation/UAnimSequenceBase?application_version=4.27).

```lua
GetPlayLength() -> number  --
```

## AnimSingleNodeInstance

A kind of [`AnimInstance`](Engine.md#animinstance). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Animation/UAnimSingleNodeInstance?application_version=4.27).

```lua
GetAnimationAsset() -> AnimationAsset
GetLength() -> number
PlayAnim(bIsLooping: boolean, InPlayRate: number, InStartPosition: number)
SetAnimationAsset(NewAsset: AnimationAsset, bIsLooping: boolean, InPlayRate: number)
SetBlendSpaceInput(InBlendInput: Vector)
SetLooping(bIsLooping: boolean)
SetPlaying(bIsPlaying: boolean)
SetPlayRate(InPlayRate: number)
SetPosition(InPosition: number, bFireNotifies: boolean)
SetPositionWithPreviousTime(InPosition: number, InPreviousTime: number, bFireNotifies: boolean)
SetPreviewCurveOverride(PoseName: name, Value: number, bRemoveIfZero: boolean)
SetReverse(bInReverse: boolean)
StopAnim()
```

Values: [`Vector`](../values.md#vector).

## ArrowComponent

A kind of [`PrimitiveComponent`](Engine.md#primitivecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UArrowComponent?application_version=4.27).

```lua
SetArrowColor(NewColor: LinearColor)
```

Values: [`LinearColor`](../values.md#linearcolor).

## AsyncActionChangePrimaryAssetBundles

A kind of `AsyncActionLoadPrimaryAssetBase`.

```lua
AsyncChangeBundleStateForMatchingPrimaryAssets(NewBundles: list of name, OldBundles: list of name) -> AsyncActionChangePrimaryAssetBundles
AsyncChangeBundleStateForPrimaryAssetList(PrimaryAssetList: list of PrimaryAssetId, AddBundles: list of name, RemoveBundles: list of name) -> AsyncActionChangePrimaryAssetBundles
```

Values: [`PrimaryAssetId`](../values.md#primaryassetid).

## AsyncActionHandleSaveGame

A kind of [`BlueprintAsyncActionBase`](Engine.md#blueprintasyncactionbase). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/UAsyncActionHandleSaveGame?application_version=4.27).

```lua
AsyncLoadGameFromSlot(SlotName: string, UserIndex: integer) -> AsyncActionHandleSaveGame
AsyncSaveGameToSlot(SaveGameObject: SaveGame, SlotName: string, UserIndex: integer) -> AsyncActionHandleSaveGame
```

## AsyncActionLoadPrimaryAsset

A kind of `AsyncActionLoadPrimaryAssetBase`. [Explained](../system.md#asyncactionloadprimaryasset).

```lua
AsyncLoadPrimaryAsset(PrimaryAsset: PrimaryAssetId, LoadBundles: list of name) -> AsyncActionLoadPrimaryAsset  --
```

Values: [`PrimaryAssetId`](../values.md#primaryassetid).

## AsyncActionLoadPrimaryAssetClass

A kind of `AsyncActionLoadPrimaryAssetBase`.

```lua
AsyncLoadPrimaryAssetClass(PrimaryAsset: PrimaryAssetId, LoadBundles: list of name) -> AsyncActionLoadPrimaryAssetClass
```

Values: [`PrimaryAssetId`](../values.md#primaryassetid).

## AsyncActionLoadPrimaryAssetClassList

A kind of `AsyncActionLoadPrimaryAssetBase`.

```lua
AsyncLoadPrimaryAssetClassList(PrimaryAssetList: list of PrimaryAssetId, LoadBundles: list of name) -> AsyncActionLoadPrimaryAssetClassList
```

Values: [`PrimaryAssetId`](../values.md#primaryassetid).

## AsyncActionLoadPrimaryAssetList

A kind of `AsyncActionLoadPrimaryAssetBase`. [Explained](../system.md#asyncactionloadprimaryassetlist).

```lua
AsyncLoadPrimaryAssetList(PrimaryAssetList: list of PrimaryAssetId, LoadBundles: list of name) -> AsyncActionLoadPrimaryAssetList  --
```

Values: [`PrimaryAssetId`](../values.md#primaryassetid).

## AtmosphericFogComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Explained](../look.md#atmosphericfogcomponent).

```lua
DisableGroundScattering(NewGroundScattering: boolean)
DisableSunDisk(NewSunDisk: boolean)
SetAltitudeScale(NewAltitudeScale: number)
SetDefaultBrightness(NewBrightness: number)
SetDefaultLightColor(NewLightColor: LinearColor)  --
SetDensityMultiplier(NewDensityMultiplier: number)
SetDensityOffset(NewDensityOffset: number)
SetDistanceOffset(NewDistanceOffset: number)
SetDistanceScale(NewDistanceScale: number)
SetFogMultiplier(NewFogMultiplier: number)
SetPrecomputeParams(DensityHeight: number, MaxScatteringOrder: integer, InscatterAltitudeSampleNum: integer)
SetStartDistance(NewStartDistance: number)
SetSunMultiplier(NewSunMultiplier: number)
StartPrecompute()
```

Values: [`LinearColor`](../values.md#linearcolor).

## AudioComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UAudioComponent?application_version=4.27).

```lua
AdjustAttenuation(InAttenuationSettings: SoundAttenuationSettings)
AdjustVolume(AdjustVolumeDuration: number, AdjustVolumeLevel: number, FadeCurve: EAudioFaderCurve)
BP_GetAttenuationSettingsToApply() -> boolean, OutAttenuationSettings: SoundAttenuationSettings
FadeIn(FadeInDuration: number, FadeVolumeLevel: number, startTime: number, FadeCurve: EAudioFaderCurve)
FadeOut(FadeOutDuration: number, FadeVolumeLevel: number, FadeCurve: EAudioFaderCurve)
GetCookedEnvelopeData() -> boolean, OutEnvelopeData: number
GetCookedEnvelopeDataForAllPlayingSounds() -> boolean, OutEnvelopeData: list of SoundWaveEnvelopeDataPerSound
GetCookedFFTData(FrequenciesToGet: list of number) -> boolean, OutSoundWaveSpectralData: list of SoundWaveSpectralData
GetCookedFFTDataForAllPlayingSounds() -> boolean, OutSoundWaveSpectralData: list of SoundWaveSpectralDataPerSound
GetPlayState() -> EAudioComponentPlayState
HasCookedAmplitudeEnvelopeData() -> boolean
HasCookedFFTData() -> boolean
IsPlaying() -> boolean
IsVirtualized() -> boolean
Play(startTime: number)
PlayQuantized(InClockHandle: QuartzClockHandle, InQuantizationBoundary: QuartzQuantizationBoundary, InDelegate: function, InStartTime: number, InFadeInDuration: number, InFadeVolumeLevel: number, InFadeCurve: EAudioFaderCurve) -> InClockHandle: QuartzClockHandle, InQuantizationBoundary: QuartzQuantizationBoundary
SetAudioBusSendPostEffect(AudioBus: AudioBus, AudioBusSendLevel: number)
SetAudioBusSendPreEffect(AudioBus: AudioBus, AudioBusSendLevel: number)
SetBoolParameter(InName: name, InBool: boolean)
SetFloatParameter(InName: name, InFloat: number)
SetIntParameter(InName: name, inInt: integer)
SetLowPassFilterEnabled(InLowPassFilterEnabled: boolean)
SetLowPassFilterFrequency(InLowPassFilterFrequency: number)
SetOutputToBusOnly(bInOutputToBusOnly: boolean)
SetPaused(bPause: boolean)
SetPitchMultiplier(NewPitchMultiplier: number)
SetSound(NewSound: SoundBase)
SetSourceBusSendPostEffect(SoundSourceBus: SoundSourceBus, SourceBusSendLevel: number)
SetSourceBusSendPreEffect(SoundSourceBus: SoundSourceBus, SourceBusSendLevel: number)
SetSubmixSend(Submix: SoundSubmixBase, SendLevel: number)
SetUISound(bInUISound: boolean)
SetVolumeMultiplier(NewVolumeMultiplier: number)
SetWaveParameter(InName: name, InWave: SoundWave)
Stop()
StopDelayed(DelayTime: number)
```

Values: [`EAudioComponentPlayState`](../values.md#eaudiocomponentplaystate), [`EAudioFaderCurve`](../values.md#eaudiofadercurve), [`QuartzQuantizationBoundary`](../values.md#quartzquantizationboundary), [`SoundAttenuationSettings`](../values.md#soundattenuationsettings), [`SoundWaveEnvelopeDataPerSound`](../values.md#soundwaveenvelopedatapersound), [`SoundWaveSpectralData`](../values.md#soundwavespectraldata), [`SoundWaveSpectralDataPerSound`](../values.md#soundwavespectraldatapersound).

## AudioVolume

A kind of `Volume`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Sound/AAudioVolume?application_version=4.27).

```lua
OnRep_bEnabled()
SetEnabled(bNewEnabled: boolean)
SetInteriorSettings(NewInteriorSettings: InteriorSettings)
SetPriority(NewPriority: number)
SetReverbSettings(NewReverbSettings: ReverbSettings)
SetSubmixOverrideSettings(NewSubmixOverrideSettings: list of AudioVolumeSubmixOverrideSettings)
SetSubmixSendSettings(NewSubmixSendSettings: list of AudioVolumeSubmixSendSettings)
```

Values: [`AudioVolumeSubmixOverrideSettings`](../values.md#audiovolumesubmixoverridesettings), [`AudioVolumeSubmixSendSettings`](../values.md#audiovolumesubmixsendsettings), [`InteriorSettings`](../values.md#interiorsettings), [`ReverbSettings`](../values.md#reverbsettings).

## AutoDestroySubsystem

A kind of `TickableWorldSubsystem`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/UAutoDestroySubsystem?application_version=4.27).

```lua
OnActorEndPlay(Actor: Actor, EndPlayReason: EEndPlayReason)
```

Values: [`EEndPlayReason`](../values.md#eendplayreason).

## AvoidanceManager

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/AI/Navigation/UAvoidanceManager?application_version=4.27).

```lua
GetAvoidanceVelocityForComponent(MovementComp: MovementComponent) -> Vector
GetNewAvoidanceUID() -> integer
GetObjectCount() -> integer
RegisterMovementComponent(MovementComp: MovementComponent, AvoidanceWeight: number) -> boolean
```

Values: [`Vector`](../values.md#vector).

## BillboardComponent

A kind of [`PrimitiveComponent`](Engine.md#primitivecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UBillboardComponent?application_version=4.27).

```lua
SetSprite(NewSprite: Texture2D)
SetSpriteAndUV(NewSprite: Texture2D, NewU: integer, NewUL: integer, NewV: integer, NewVL: integer)
SetUV(NewU: integer, NewUL: integer, NewV: integer, NewVL: integer)
```

## BlueprintAsyncActionBase

A kind of [`Object`](CoreUObject.md#object). [Explained](../system.md#blueprintasyncactionbase). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UBlueprintAsyncActionBase?application_version=4.27).

```lua
Activate()  --
```

## BlueprintMapLibrary

A kind of `BlueprintFunctionLibrary`. [Explained](../lists.md#blueprintmaplibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UBlueprintMapLibrary?application_version=4.27).

```lua
Map_Add(TargetMap: map of integer to integer, Key: integer, Value: integer)  --
Map_Clear(TargetMap: map of integer to integer)  --
Map_Contains(TargetMap: map of integer to integer, Key: integer) -> boolean  --
Map_Find(TargetMap: map of integer to integer, Key: integer) -> boolean, Value: integer  --
Map_Keys(TargetMap: map of integer to integer) -> Keys: list of integer  --
Map_Length(TargetMap: map of integer to integer) -> integer  --
Map_Remove(TargetMap: map of integer to integer, Key: integer) -> boolean  --
Map_Values(TargetMap: map of integer to integer) -> Values: list of integer  --
SetMapPropertyByName(Object: Object, PropertyName: name, Value: map of integer to integer)  --
```

## BlueprintPathsLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.paths`. [Explained](../text.md#blueprintpathslibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UBlueprintPathsLibrary?application_version=4.27).

```lua
AutomationDir() -> string
AutomationLogDir() -> string
AutomationTransientDir() -> string
BugItDir() -> string
ChangeExtension(InPath: string, InNewExtension: string) -> string
CloudDir() -> string
CollapseRelativeDirectories(InPath: string) -> boolean, OutPath: string
Combine(InPaths: list of string) -> string
ConvertFromSandboxPath(InPath: string, InSandboxName: string) -> string
ConvertRelativePathToFull(InPath: string, InBasePath: string) -> string
ConvertToSandboxPath(InPath: string, InSandboxName: string) -> string
CreateTempFilename(Path: string, Prefix: string, Extension: string) -> string
DiffDir() -> string
DirectoryExists(InPath: string) -> boolean
EngineConfigDir() -> string
EngineContentDir() -> string
EngineDir() -> string
EngineIntermediateDir() -> string
EnginePluginsDir() -> string
EngineSavedDir() -> string
EngineSourceDir() -> string
EngineUserDir() -> string
EngineVersionAgnosticUserDir() -> string
EnterpriseDir() -> string
EnterpriseFeaturePackDir() -> string
EnterprisePluginsDir() -> string
FeaturePackDir() -> string
FileExists(InPath: string) -> boolean
GameAgnosticSavedDir() -> string
GameDevelopersDir() -> string
GameSourceDir() -> string
GameUserDeveloperDir() -> string
GeneratedConfigDir() -> string
GetBaseFilename(InPath: string, bRemovePath: boolean) -> string  --
GetCleanFilename(InPath: string) -> string
GetEditorLocalizationPaths() -> list of string
GetEngineLocalizationPaths() -> list of string
GetExtension(InPath: string, bIncludeDot: boolean) -> string
GetGameLocalizationPaths() -> list of string
GetInvalidFileSystemChars() -> string
GetPath(InPath: string) -> string
GetProjectFilePath() -> string
GetPropertyNameLocalizationPaths() -> list of string
GetRelativePathToRoot() -> string
GetRestrictedFolderNames() -> list of string
GetToolTipLocalizationPaths() -> list of string
HasProjectPersistentDownloadDir() -> boolean
IsDrive(InPath: string) -> boolean
IsProjectFilePathSet() -> boolean
IsRelative(InPath: string) -> boolean
IsRestrictedPath(InPath: string) -> boolean
IsSamePath(PathA: string, PathB: string) -> boolean
LaunchDir() -> string
MakePathRelativeTo(InPath: string, InRelativeTo: string) -> boolean, OutPath: string
MakePlatformFilename(InPath: string) -> OutPath: string
MakeStandardFilename(InPath: string) -> OutPath: string
MakeValidFileName(inString: string, InReplacementChar: string) -> string
NormalizeDirectoryName(InPath: string) -> OutPath: string
NormalizeFilename(InPath: string) -> OutPath: string
ProfilingDir() -> string
ProjectConfigDir() -> string
ProjectContentDir() -> string
ProjectDir() -> string
ProjectIntermediateDir() -> string
ProjectLogDir() -> string
ProjectModsDir() -> string
ProjectPersistentDownloadDir() -> string
ProjectPluginsDir() -> string
ProjectSavedDir() -> string
ProjectUserDir() -> string
RemoveDuplicateSlashes(InPath: string) -> OutPath: string
RootDir() -> string
SandboxesDir() -> string
ScreenShotDir() -> string
SetExtension(InPath: string, InNewExtension: string) -> string
SetProjectFilePath(NewGameProjectFilePath: string)
ShaderWorkingDir() -> string
ShouldSaveToUserDir() -> boolean
SourceConfigDir() -> string
Split(InPath: string) -> PathPart: string, FilenamePart: string, ExtensionPart: string  --
ValidatePath(InPath: string) -> bDidSucceed: boolean, OutReason: text
VideoCaptureDir() -> string
```

## BlueprintPlatformLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.platform`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UBlueprintPlatformLibrary?application_version=4.27).

```lua
CancelLocalNotification(ActivationEvent: string)
CancelLocalNotificationById(NotificationId: integer)
ClearAllLocalNotifications()
GetDeviceOrientation() -> EScreenOrientation
GetLaunchNotification() -> NotificationLaunchedApp: boolean, ActivationEvent: string, FireDate: integer
ScheduleLocalNotificationAtTime(FireDateTime: DateTime, LocalTime: boolean, Title: text, Body: text, Action: text, ActivationEvent: string) -> integer
ScheduleLocalNotificationBadgeAtTime(FireDateTime: DateTime, LocalTime: boolean, ActivationEvent: string) -> integer
ScheduleLocalNotificationBadgeFromNow(inSecondsFromNow: integer, ActivationEvent: string)
ScheduleLocalNotificationFromNow(inSecondsFromNow: integer, Title: text, Body: text, Action: text, ActivationEvent: string) -> integer
```

Values: [`DateTime`](../values.md#datetime), [`EScreenOrientation`](../values.md#escreenorientation).

## BlueprintSetLibrary

A kind of `BlueprintFunctionLibrary`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UBlueprintSetLibrary?application_version=4.27).

```lua
Set_Add(TargetSet: set of integer, NewItem: integer)
Set_AddItems(TargetSet: set of integer, NewItems: list of integer)
Set_Clear(TargetSet: set of integer)
Set_Contains(TargetSet: set of integer, ItemToFind: integer) -> boolean
Set_Difference(A: set of integer, B: set of integer) -> result: set of integer
Set_Intersection(A: set of integer, B: set of integer) -> result: set of integer
Set_Length(TargetSet: set of integer) -> integer
Set_Remove(TargetSet: set of integer, Item: integer) -> boolean
Set_RemoveItems(TargetSet: set of integer, Items: list of integer)
Set_ToArray(A: set of integer) -> result: list of integer
Set_Union(A: set of integer, B: set of integer) -> result: set of integer
SetSetPropertyByName(Object: Object, PropertyName: name, Value: set of integer)
```

## BoxComponent

A kind of `ShapeComponent`. [Explained](../collision.md#boxcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UBoxComponent?application_version=4.27).

```lua
GetScaledBoxExtent() -> Vector  --
GetUnscaledBoxExtent() -> Vector  --
SetBoxExtent(InBoxExtent: Vector, bUpdateOverlaps: boolean)  --
```

Values: [`Vector`](../values.md#vector).

## CameraActor

A kind of [`Actor`](Engine.md#actor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Camera/ACameraActor?application_version=4.27).

```lua
GetAutoActivatePlayerIndex() -> integer
```

## CameraAnimInst

A kind of [`Object`](CoreUObject.md#object).

```lua
SetDuration(NewDuration: number)
SetScale(NewDuration: number)
Stop(bImmediate: boolean)
```

## CameraComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Explained](../camera.md#cameracomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Camera/UCameraComponent?application_version=4.27).

```lua
AddOrUpdateBlendable(InBlendableObject: Interface, InWeight: number)  --
GetCameraView(DeltaTime: number) -> DesiredView: MinimalViewInfo
OnCameraMeshHiddenChanged()
RemoveBlendable(InBlendableObject: Interface)  --
SetAspectRatio(InAspectRatio: number)
SetConstraintAspectRatio(bInConstrainAspectRatio: boolean)
SetFieldOfView(InFieldOfView: number)  --
SetOrthoFarClipPlane(InOrthoFarClipPlane: number)
SetOrthoNearClipPlane(InOrthoNearClipPlane: number)
SetOrthoWidth(InOrthoWidth: number)
SetPostProcessBlendWeight(InPostProcessBlendWeight: number)  --
SetProjectionMode(InProjectionMode: ECameraProjectionMode)
SetUseFieldOfViewForLOD(bInUseFieldOfViewForLOD: boolean)
```

Values: [`ECameraProjectionMode`](../values.md#ecameraprojectionmode), [`MinimalViewInfo`](../values.md#minimalviewinfo).

## CameraModifier

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Camera/UCameraModifier?application_version=4.27).

```lua
BlueprintModifyCamera(DeltaTime: number, ViewLocation: Vector, ViewRotation: Rotator, FOV: number) -> NewViewLocation: Vector, NewViewRotation: Rotator, NewFOV: number
BlueprintModifyPostProcess(DeltaTime: number) -> PostProcessBlendWeight: number, PostProcessSettings: PostProcessSettings
DisableModifier(bImmediate: boolean)
EnableModifier()
GetViewTarget() -> Actor
IsDisabled() -> boolean
```

Values: [`PostProcessSettings`](../values.md#postprocesssettings), [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## CameraShakeBase

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Camera/UCameraShakeBase?application_version=4.27).

```lua
GetRootShakePattern() -> CameraShakePattern
SetRootShakePattern(InPattern: CameraShakePattern)
```

## CameraShakeSourceComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Camera/UCameraShakeSourceComponent?application_version=4.27).

```lua
GetAttenuationFactor(Location: Vector) -> number
Start()
StartCameraShake(InCameraShake: class of CameraShakeBase, Scale: number, PlaySpace: ECameraShakePlaySpace, UserPlaySpaceRot: Rotator)
StopAllCameraShakes(bImmediately: boolean)
StopAllCameraShakesOfType(InCameraShake: class of CameraShakeBase, bImmediately: boolean)
```

Values: [`ECameraShakePlaySpace`](../values.md#ecamerashakeplayspace), [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## Canvas

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/UCanvas?application_version=4.27).

```lua
K2_Deproject(ScreenPosition: Vector2D) -> WorldOrigin: Vector, WorldDirection: Vector
K2_DrawBorder(BorderTexture: Texture, BackgroundTexture: Texture, LeftBorderTexture: Texture, RightBorderTexture: Texture, TopBorderTexture: Texture, BottomBorderTexture: Texture, ScreenPosition: Vector2D, ScreenSize: Vector2D, CoordinatePosition: Vector2D, CoordinateSize: Vector2D, RenderColor: LinearColor, BorderScale: Vector2D, BackgroundScale: Vector2D, Rotation: number, PivotPoint: Vector2D, CornerSize: Vector2D)
K2_DrawBox(ScreenPosition: Vector2D, ScreenSize: Vector2D, Thickness: number, RenderColor: LinearColor)
K2_DrawLine(ScreenPositionA: Vector2D, ScreenPositionB: Vector2D, Thickness: number, RenderColor: LinearColor)
K2_DrawMaterial(RenderMaterial: MaterialInterface, ScreenPosition: Vector2D, ScreenSize: Vector2D, CoordinatePosition: Vector2D, CoordinateSize: Vector2D, Rotation: number, PivotPoint: Vector2D)
K2_DrawMaterialTriangle(RenderMaterial: MaterialInterface, Triangles: list of CanvasUVTri)
K2_DrawPolygon(RenderTexture: Texture, ScreenPosition: Vector2D, Radius: Vector2D, NumberOfSides: integer, RenderColor: LinearColor)
K2_DrawText(RenderFont: Font, RenderText: string, ScreenPosition: Vector2D, Scale: Vector2D, RenderColor: LinearColor, Kerning: number, ShadowColor: LinearColor, ShadowOffset: Vector2D, bCentreX: boolean, bCentreY: boolean, bOutlined: boolean, OutlineColor: LinearColor)
K2_DrawTexture(RenderTexture: Texture, ScreenPosition: Vector2D, ScreenSize: Vector2D, CoordinatePosition: Vector2D, CoordinateSize: Vector2D, RenderColor: LinearColor, BlendMode: EBlendMode, Rotation: number, PivotPoint: Vector2D)
K2_DrawTriangle(RenderTexture: Texture, Triangles: list of CanvasUVTri)
K2_Project(WorldLocation: Vector) -> Vector
K2_StrLen(RenderFont: Font, RenderText: string) -> Vector2D
K2_TextSize(RenderFont: Font, RenderText: string, Scale: Vector2D) -> Vector2D
```

Values: [`CanvasUVTri`](../values.md#canvasuvtri), [`EBlendMode`](../values.md#eblendmode), [`LinearColor`](../values.md#linearcolor), [`Vector`](../values.md#vector), [`Vector2D`](../values.md#vector2d).

## CanvasRenderTarget2D

A kind of `TextureRenderTarget2D`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/UCanvasRenderTarget2D?application_version=4.27).

```lua
CreateCanvasRenderTarget2D(CanvasRenderTarget2DClass: class of CanvasRenderTarget2D, Width: integer, Height: integer) -> CanvasRenderTarget2D
GetSize() -> Width: integer, Height: integer
ReceiveUpdate(Canvas: Canvas, Width: integer, Height: integer)
UpdateResource()
```

## CapsuleComponent

A kind of `ShapeComponent`. [Explained](../collision.md#capsulecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UCapsuleComponent?application_version=4.27).

```lua
GetScaledCapsuleHalfHeight() -> number  --
GetScaledCapsuleHalfHeight_WithoutHemisphere() -> number  --
GetScaledCapsuleRadius() -> number  --
GetScaledCapsuleSize() -> OutRadius: number, OutHalfHeight: number
GetScaledCapsuleSize_WithoutHemisphere() -> OutRadius: number, OutHalfHeightWithoutHemisphere: number
GetShapeScale() -> number
GetUnscaledCapsuleHalfHeight() -> number  --
GetUnscaledCapsuleHalfHeight_WithoutHemisphere() -> number
GetUnscaledCapsuleRadius() -> number
GetUnscaledCapsuleSize() -> OutRadius: number, OutHalfHeight: number
GetUnscaledCapsuleSize_WithoutHemisphere() -> OutRadius: number, OutHalfHeightWithoutHemisphere: number
SetCapsuleHalfHeight(HalfHeight: number, bUpdateOverlaps: boolean)  --
SetCapsuleRadius(Radius: number, bUpdateOverlaps: boolean)  --
SetCapsuleSize(InRadius: number, InHalfHeight: number, bUpdateOverlaps: boolean)  --
```

## Character

A kind of [`Pawn`](Engine.md#pawn). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/ACharacter?application_version=4.27).

```lua
CacheInitialMeshOffset(MeshRelativeLocation: Vector, MeshRelativeRotation: Rotator)
CanCrouch() -> boolean
CanJump() -> boolean
CanJumpInternal() -> boolean
ClientAckGoodMove(Timestamp: number)
ClientAdjustPosition(Timestamp: number, NewLoc: Vector, NewVel: Vector, NewBase: PrimitiveComponent, NewBaseBoneName: name, bHasBase: boolean, bBaseRelativePosition: boolean, ServerMovementMode: integer)
ClientAdjustRootMotionPosition(Timestamp: number, ServerMontageTrackPosition: number, ServerLoc: Vector, ServerRotation: Vector_NetQuantizeNormal, ServerVelZ: number, ServerBase: PrimitiveComponent, ServerBoneName: name, bHasBase: boolean, bBaseRelativePosition: boolean, ServerMovementMode: integer)
ClientAdjustRootMotionSourcePosition(Timestamp: number, ServerRootMotion: RootMotionSourceGroup, bHasAnimRootMotion: boolean, ServerMontageTrackPosition: number, ServerLoc: Vector, ServerRotation: Vector_NetQuantizeNormal, ServerVelZ: number, ServerBase: PrimitiveComponent, ServerBoneName: name, bHasBase: boolean, bBaseRelativePosition: boolean, ServerMovementMode: integer)
ClientCheatFly()
ClientCheatGhost()
ClientCheatWalk()
ClientMoveResponsePacked(PackedBits: CharacterMoveResponsePackedBits)
ClientVeryShortAdjustPosition(Timestamp: number, NewLoc: Vector, NewBase: PrimitiveComponent, NewBaseBoneName: name, bHasBase: boolean, bBaseRelativePosition: boolean, ServerMovementMode: integer)
Crouch(bClientSimulation: boolean)
GetAnimRootMotionTranslationScale() -> number
GetBaseRotationOffsetRotator() -> Rotator
GetBaseTranslationOffset() -> Vector
GetCurrentMontage() -> AnimMontage
HasAnyRootMotion() -> boolean
IsJumpProvidingForce() -> boolean
IsPlayingNetworkedRootMotionMontage() -> boolean
IsPlayingRootMotion() -> boolean
Jump()
K2_OnEndCrouch(HalfHeightAdjust: number, ScaledHalfHeightAdjust: number)
K2_OnMovementModeChanged(PrevMovementMode: EMovementMode, NewMovementMode: EMovementMode, PrevCustomMode: integer, NewCustomMode: integer)
K2_OnStartCrouch(HalfHeightAdjust: number, ScaledHalfHeightAdjust: number)
K2_UpdateCustomMovement(DeltaTime: number)
LaunchCharacter(LaunchVelocity: Vector, bXYOverride: boolean, bZOverride: boolean)
OnJumped()
OnLanded(Hit: HitResult)
OnLaunched(LaunchVelocity: Vector, bXYOverride: boolean, bZOverride: boolean)
OnRep_IsCrouched()
OnRep_ReplayLastTransformUpdateTimeStamp()
OnRep_ReplicatedBasedMovement()
OnRep_RootMotion()
OnWalkingOffLedge(PreviousFloorImpactNormal: Vector, PreviousFloorContactNormal: Vector, PreviousLocation: Vector, TimeDelta: number)
PlayAnimMontage(AnimMontage: AnimMontage, InPlayRate: number, StartSectionName: name) -> number
RootMotionDebugClientPrintOnScreen(inString: string)
ServerMove(Timestamp: number, InAccel: Vector_NetQuantize10, ClientLoc: Vector_NetQuantize100, CompressedMoveFlags: integer, ClientRoll: integer, View: integer, ClientMovementBase: PrimitiveComponent, ClientBaseBoneName: name, ClientMovementMode: integer)
ServerMoveDual(TimeStamp0: number, InAccel0: Vector_NetQuantize10, PendingFlags: integer, View0: integer, Timestamp: number, InAccel: Vector_NetQuantize10, ClientLoc: Vector_NetQuantize100, NewFlags: integer, ClientRoll: integer, View: integer, ClientMovementBase: PrimitiveComponent, ClientBaseBoneName: name, ClientMovementMode: integer)
ServerMoveDualHybridRootMotion(TimeStamp0: number, InAccel0: Vector_NetQuantize10, PendingFlags: integer, View0: integer, Timestamp: number, InAccel: Vector_NetQuantize10, ClientLoc: Vector_NetQuantize100, NewFlags: integer, ClientRoll: integer, View: integer, ClientMovementBase: PrimitiveComponent, ClientBaseBoneName: name, ClientMovementMode: integer)
ServerMoveDualNoBase(TimeStamp0: number, InAccel0: Vector_NetQuantize10, PendingFlags: integer, View0: integer, Timestamp: number, InAccel: Vector_NetQuantize10, ClientLoc: Vector_NetQuantize100, NewFlags: integer, ClientRoll: integer, View: integer, ClientMovementMode: integer)
ServerMoveNoBase(Timestamp: number, InAccel: Vector_NetQuantize10, ClientLoc: Vector_NetQuantize100, CompressedMoveFlags: integer, ClientRoll: integer, View: integer, ClientMovementMode: integer)
ServerMoveOld(OldTimeStamp: number, OldAccel: Vector_NetQuantize10, OldMoveFlags: integer)
ServerMovePacked(PackedBits: CharacterServerMovePackedBits)
StopAnimMontage(AnimMontage: AnimMontage)
StopJumping()
UnCrouch(bClientSimulation: boolean)
```

Values: [`CharacterMoveResponsePackedBits`](../values.md#charactermoveresponsepackedbits), [`CharacterServerMovePackedBits`](../values.md#characterservermovepackedbits), [`EMovementMode`](../values.md#emovementmode), [`HitResult`](../values.md#hitresult), [`RootMotionSourceGroup`](../values.md#rootmotionsourcegroup), [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector), [`Vector_NetQuantize10`](../values.md#vector_netquantize10), [`Vector_NetQuantize100`](../values.md#vector_netquantize100), [`Vector_NetQuantizeNormal`](../values.md#vector_netquantizenormal).

## CharacterMovementComponent

A kind of [`PawnMovementComponent`](Engine.md#pawnmovementcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/UCharacterMovementComponent?application_version=4.27).

```lua
AddForce(Force: Vector)
AddImpulse(Impulse: Vector, bVelocityChange: boolean)
CalcVelocity(DeltaTime: number, Friction: number, bFluid: boolean, BrakingDeceleration: number)
CapsuleTouched(OverlappedComp: PrimitiveComponent, Other: Actor, OtherComp: PrimitiveComponent, OtherBodyIndex: integer, bFromSweep: boolean, SweepResult: HitResult)
ClearAccumulatedForces()
DisableMovement()
GetAnalogInputModifier() -> number
GetCharacterOwner() -> Character
GetCurrentAcceleration() -> Vector
GetImpartedMovementBaseVelocity() -> Vector
GetLastUpdateLocation() -> Vector
GetLastUpdateRotation() -> Rotator
GetLastUpdateVelocity() -> Vector
GetMaxAcceleration() -> number
GetMaxBrakingDeceleration() -> number
GetMaxJumpHeight() -> number
GetMaxJumpHeightWithJumpTime() -> number
GetMinAnalogSpeed() -> number
GetMovementBase() -> PrimitiveComponent
GetPerchRadiusThreshold() -> number
GetValidPerchRadius() -> number
IsWalkable(Hit: HitResult) -> boolean
IsWalking() -> boolean
K2_ComputeFloorDist(CapsuleLocation: Vector, LineDistance: number, SweepDistance: number, SweepRadius: number) -> FloorResult: FindFloorResult
K2_FindFloor(CapsuleLocation: Vector) -> FloorResult: FindFloorResult
K2_GetModifiedMaxAcceleration() -> number
K2_GetWalkableFloorAngle() -> number
K2_GetWalkableFloorZ() -> number
SetAvoidanceEnabled(bEnable: boolean)
SetAvoidanceGroup(GroupFlags: integer)
SetAvoidanceGroupMask(GroupMask: NavAvoidanceMask)
SetGroupsToAvoid(GroupFlags: integer)
SetGroupsToAvoidMask(GroupMask: NavAvoidanceMask)
SetGroupsToIgnore(GroupFlags: integer)
SetGroupsToIgnoreMask(GroupMask: NavAvoidanceMask)
SetMovementMode(NewMovementMode: EMovementMode, NewCustomMode: integer)
SetWalkableFloorAngle(InWalkableFloorAngle: number)
SetWalkableFloorZ(InWalkableFloorZ: number)
```

Values: [`EMovementMode`](../values.md#emovementmode), [`FindFloorResult`](../values.md#findfloorresult), [`HitResult`](../values.md#hitresult), [`NavAvoidanceMask`](../values.md#navavoidancemask), [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## CheatManager

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/UCheatManager?application_version=4.27).

```lua
BugIt(ScreenShotDescription: string)
BugItGo(X: number, Y: number, Z: number, Pitch: number, Yaw: number, Roll: number)
BugItStringCreator(ViewLocation: Vector, ViewRotation: Rotator) -> GoString: string, LocString: string
ChangeSize(F: number)
CheatScript(ScriptName: string)
DamageTarget(DamageAmount: number)
DebugCapsuleSweep()
DebugCapsuleSweepCapture()
DebugCapsuleSweepChannel(Channel: ECollisionChannel)
DebugCapsuleSweepClear()
DebugCapsuleSweepComplex(bTraceComplex: boolean)
DebugCapsuleSweepPawn()
DebugCapsuleSweepSize(HalfHeight: number, Radius: number)
DestroyAll(aClass: class of Actor)
DestroyAllPawnsExceptTarget()
DestroyPawns(aClass: class of Pawn)
DestroyServerStatReplicator()
DestroyTarget()
DisableDebugCamera()
DumpChatState()
DumpOnlineSessionState()
DumpPartyState()
DumpVoiceMutingState()
EnableDebugCamera()
FlushLog()
Fly()
FreezeFrame(Delay: number)
Ghost()
God()
InvertMouse()
LogLoc()
OnlyLoadLevel(PackageName: name)
PlayersOnly()
ReceiveEndPlay()
ReceiveInitCheatManager()
ServerToggleAILogging()
SetMouseSensitivityToDefault()
SetWorldOrigin()
Slomo(NewTimeDilation: number)
SpawnServerStatReplicator()
StreamLevelIn(PackageName: name)
StreamLevelOut(PackageName: name)
Summon(ClassName: string)
Teleport()
TestCollisionDistance()
ToggleAILogging()
ToggleDebugCamera()
ToggleServerStatReplicatorClientOverwrite()
ToggleServerStatReplicatorUpdateStatNet()
UpdateSafeArea()
ViewActor(ActorName: name)
ViewClass(DesiredClass: class of Actor)
ViewPlayer(S: string)
ViewSelf()
Walk()
```

Values: [`ECollisionChannel`](../values.md#ecollisionchannel), [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## ChildActorComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Explained](../actors.md#childactorcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UChildActorComponent?application_version=4.27).

```lua
SetChildActorClass(InClass: class of Actor)  --
```

## Controller

A kind of [`Actor`](Engine.md#actor). [Explained](../actors.md#controller). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/AController?application_version=4.27).

```lua
CastToPlayerController() -> PlayerController
ClientSetLocation(NewLocation: Vector, NewRotation: Rotator)
ClientSetRotation(NewRotation: Rotator, bResetCamera: boolean)
GetControlRotation() -> Rotator  --
GetDesiredRotation() -> Rotator
GetViewTarget() -> Actor  --
IsLocalController() -> boolean
IsLocalPlayerController() -> boolean
IsLookInputIgnored() -> boolean  --
IsMoveInputIgnored() -> boolean  --
IsPlayerController() -> boolean
K2_GetPawn() -> Pawn  --
LineOfSightTo(Other: Actor, ViewPoint: Vector, bAlternateChecks: boolean) -> boolean
OnRep_Pawn()
OnRep_PlayerState()
Possess(InPawn: Pawn)  --
ReceiveInstigatedAnyDamage(Damage: number, DamageType: DamageType, DamagedActor: Actor, DamageCauser: Actor)
ReceivePossess(PossessedPawn: Pawn)
ReceiveUnPossess(UnpossessedPawn: Pawn)
ResetIgnoreInputFlags()
ResetIgnoreLookInput()
ResetIgnoreMoveInput()
SetControlRotation(NewRotation: Rotator)  --
SetIgnoreLookInput(bNewLookInput: boolean)  --
SetIgnoreMoveInput(bNewMoveInput: boolean)  --
SetInitialLocationAndRotation(NewLocation: Vector, NewRotation: Rotator)
StopMovement()
UnPossess()
```

Values: [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## CurveBase

A kind of [`Object`](CoreUObject.md#object). [Explained](../scenes.md#curvebase). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Curves/UCurveBase?application_version=4.27).

```lua
GetTimeRange() -> MinTime: number, maxTime: number  --
GetValueRange() -> MinValue: number, MaxValue: number
```

## CurveFloat

A kind of [`CurveBase`](Engine.md#curvebase). [Explained](../scenes.md#curvefloat). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Curves/UCurveFloat?application_version=4.27).

```lua
GetFloatValue(InTime: number) -> number  --
```

## CurveLinearColor

A kind of [`CurveBase`](Engine.md#curvebase). [Explained](../scenes.md#curvelinearcolor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Curves/UCurveLinearColor?application_version=4.27).

```lua
GetClampedLinearColorValue(InTime: number) -> LinearColor
GetLinearColorValue(InTime: number) -> LinearColor  --
GetUnadjustedLinearColorValue(InTime: number) -> LinearColor
```

Values: [`LinearColor`](../values.md#linearcolor).

## CurveLinearColorAtlas

A kind of [`Texture2D`](Engine.md#texture2d). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Curves/UCurveLinearColorAtlas?application_version=4.27).

```lua
GetCurvePosition(InCurve: CurveLinearColor) -> boolean, Position: number
```

## CurveSourceInterface

A kind of `Interface`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Animation/UCurveSourceInterface?application_version=4.27).

```lua
GetBindingName() -> name
GetCurves() -> OutValues: list of NamedCurveValue
GetCurveValue(CurveName: name) -> number
```

Values: [`NamedCurveValue`](../values.md#namedcurvevalue).

## CurveVector

A kind of [`CurveBase`](Engine.md#curvebase). [Explained](../scenes.md#curvevector). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Curves/UCurveVector?application_version=4.27).

```lua
GetVectorValue(InTime: number) -> Vector  --
```

Values: [`Vector`](../values.md#vector).

## DataTableFunctionLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.data_table_library`. [Explained](../system.md#datatablefunctionlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UDataTableFunctionLibrary?application_version=4.27).

```lua
DoesDataTableRowExist(Table: DataTable, RowName: name) -> boolean
EvaluateCurveTableRow(CurveTable: CurveTable, RowName: name, InXY: number, ContextString: string) -> outResult: EEvaluateCurveTableResult, OutXY: number
GetDataTableColumnAsString(DataTable: DataTable, PropertyName: name) -> list of string
GetDataTableRowFromName(Table: DataTable, RowName: name) -> boolean, OutRow: TableRowBase  --
GetDataTableRowNames(Table: DataTable) -> OutRowNames: list of name  --
```

Values: [`EEvaluateCurveTableResult`](../values.md#eevaluatecurvetableresult), [`TableRowBase`](../values.md#tablerowbase).

## DebugCameraController

A kind of [`PlayerController`](Engine.md#playercontroller). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/ADebugCameraController?application_version=4.27).

```lua
GetSelectedActor() -> Actor
ReceiveOnActivate(OriginalPC: PlayerController)
ReceiveOnActorSelected(NewSelectedActor: Actor, SelectHitLocation: Vector, SelectHitNormal: Vector, Hit: HitResult)
ReceiveOnDeactivate(RestoredPC: PlayerController)
SetPawnMovementSpeedScale(NewSpeedScale: number)
ShowDebugSelectedInfo()
ToggleDisplay()
```

Values: [`HitResult`](../values.md#hitresult), [`Vector`](../values.md#vector).

## DecalActor

A kind of [`Actor`](Engine.md#actor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/ADecalActor?application_version=4.27).

```lua
CreateDynamicMaterialInstance() -> MaterialInstanceDynamic
GetDecalMaterial() -> MaterialInterface
SetDecalMaterial(NewDecalMaterial: MaterialInterface)
```

## DecalComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Explained](../look.md#decalcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UDecalComponent?application_version=4.27).

```lua
CreateDynamicMaterialInstance() -> MaterialInstanceDynamic  --
GetDecalMaterial() -> MaterialInterface  --
GetFadeDuration() -> number
GetFadeInDuration() -> number
GetFadeInStartDelay() -> number
GetFadeStartDelay() -> number
SetCastOnlyStaticMesh(Enable: boolean)  --
SetDecalMaterial(NewDecalMaterial: MaterialInterface)  --
SetFadeIn(StartDelay: number, Duaration: number)
SetFadeOut(StartDelay: number, Duration: number, DestroyOwnerAfterFade: boolean)  --
SetFadeScreenSize(NewFadeScreenSize: number)
SetSortOrder(Value: integer)
```

## DefaultPawn

A kind of [`Pawn`](Engine.md#pawn). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/ADefaultPawn?application_version=4.27).

```lua
LookUpAtRate(rate: number)
MoveForward(Val: number)
MoveRight(Val: number)
MoveUp_World(Val: number)
TurnAtRate(rate: number)
```

## DirectionalLightComponent

A kind of [`LightComponent`](Engine.md#lightcomponent). [Explained](../look.md#directionallightcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UDirectionalLightComponent?application_version=4.27).

```lua
SetAtmosphereSunLight(bNewValue: boolean)
SetAtmosphereSunLightIndex(NewValue: integer)
SetCascadeDistributionExponent(NewValue: number)
SetCascadeTransitionFraction(NewValue: number)
SetDynamicShadowCascades(NewValue: integer)
SetDynamicShadowDistanceMovableLight(NewValue: number)
SetDynamicShadowDistanceStationaryLight(NewValue: number)
SetEnableLightShaftOcclusion(bNewValue: boolean)
SetLightShaftOverrideDirection(NewValue: Vector)
SetOcclusionMaskDarkness(NewValue: number)  --
SetShadowAmount(NewValue: number)
SetShadowDistanceFadeoutFraction(NewValue: number)
```

Values: [`Vector`](../values.md#vector).

## Emitter

A kind of [`Actor`](Engine.md#actor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Particles/AEmitter?application_version=4.27).

```lua
Activate()
Deactivate()
IsActive() -> boolean
OnParticleSystemFinished(FinishedComponent: ParticleSystemComponent)
OnRep_bCurrentlyActive()
SetActorParameter(ParameterName: name, Param: Actor)
SetColorParameter(ParameterName: name, Param: LinearColor)
SetFloatParameter(ParameterName: name, Param: number)
SetMaterialParameter(ParameterName: name, Param: MaterialInterface)
SetTemplate(NewTemplate: ParticleSystem)
SetVectorParameter(ParameterName: name, Param: Vector)
ToggleActive()
```

Values: [`LinearColor`](../values.md#linearcolor), [`Vector`](../values.md#vector).

## ExponentialHeightFog

A kind of `Info`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/AExponentialHeightFog?application_version=4.27).

```lua
OnRep_bEnabled()
```

## ExponentialHeightFogComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Explained](../look.md#exponentialheightfogcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UExponentialHeightFogComponent?application_version=4.27).

```lua
SetDirectionalInscatteringColor(Value: LinearColor)  --
SetDirectionalInscatteringExponent(Value: number)  --
SetDirectionalInscatteringStartDistance(Value: number)  --
SetFogCutoffDistance(Value: number)  --
SetFogDensity(Value: number)  --
SetFogHeightFalloff(Value: number)  --
SetFogInscatteringColor(Value: LinearColor)  --
SetFogMaxOpacity(Value: number)  --
SetFullyDirectionalInscatteringColorDistance(Value: number)
SetInscatteringColorCubemap(Value: TextureCube)
SetInscatteringColorCubemapAngle(Value: number)
SetInscatteringTextureTint(Value: LinearColor)
SetNonDirectionalInscatteringColorDistance(Value: number)
SetStartDistance(Value: number)  --
SetVolumetricFog(bNewValue: boolean)
SetVolumetricFogAlbedo(NewValue: Color)
SetVolumetricFogDistance(NewValue: number)
SetVolumetricFogEmissive(NewValue: LinearColor)
SetVolumetricFogExtinctionScale(NewValue: number)
SetVolumetricFogScatteringDistribution(NewValue: number)
```

Values: [`Color`](../values.md#color), [`LinearColor`](../values.md#linearcolor).

## Exporter

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Exporters/UExporter?application_version=4.27).

```lua
RunAssetExportTask(Task: AssetExportTask) -> boolean
RunAssetExportTasks(ExportTasks: list of AssetExportTask) -> boolean
ScriptRunAssetExportTask(Task: AssetExportTask) -> boolean
```

## ForceFeedbackComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UForceFeedbackComponent?application_version=4.27).

```lua
AdjustAttenuation(InAttenuationSettings: ForceFeedbackAttenuationSettings)
BP_GetAttenuationSettingsToApply() -> boolean, OutAttenuationSettings: ForceFeedbackAttenuationSettings
Play(startTime: number)
SetForceFeedbackEffect(NewForceFeedbackEffect: ForceFeedbackEffect)
SetIntensityMultiplier(NewIntensityMultiplier: number)
Stop()
```

Values: [`ForceFeedbackAttenuationSettings`](../values.md#forcefeedbackattenuationsettings).

## FXSystemComponent

A kind of [`PrimitiveComponent`](Engine.md#primitivecomponent). [Explained](../look.md#fxsystemcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Particles/UFXSystemComponent?application_version=4.27).

```lua
GetFXSystemAsset() -> FXSystemAsset
ReleaseToPool()
SetActorParameter(ParameterName: name, Param: Actor)  --
SetAutoAttachmentParameters(Parent: SceneComponent, SocketName: name, LocationRule: EAttachmentRule, RotationRule: EAttachmentRule, ScaleRule: EAttachmentRule)
SetBoolParameter(ParameterName: name, Param: boolean)
SetColorParameter(ParameterName: name, Param: LinearColor)  --
SetEmitterEnable(EmitterName: name, bNewEnableState: boolean)
SetFloatParameter(ParameterName: name, Param: number)  --
SetIntParameter(ParameterName: name, Param: integer)
SetUseAutoManageAttachment(bAutoManage: boolean)
SetVectorParameter(ParameterName: name, Param: Vector)  --
```

Values: [`EAttachmentRule`](../values.md#eattachmentrule), [`LinearColor`](../values.md#linearcolor), [`Vector`](../values.md#vector).

## GameInstance

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/UGameInstance?application_version=4.27).

```lua
DebugCreatePlayer(ControllerId: integer)
DebugRemovePlayer(ControllerId: integer)
HandleNetworkError(FailureType: ENetworkFailure, bIsServer: boolean)
HandleTravelError(FailureType: ETravelFailure)
ReceiveInit()
ReceiveShutdown()
```

Values: [`ENetworkFailure`](../values.md#enetworkfailure), [`ETravelFailure`](../values.md#etravelfailure).

## GameMode

A kind of [`GameModeBase`](Engine.md#gamemodebase). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/AGameMode?application_version=4.27).

```lua
AbortMatch()
EndMatch()
GetMatchState() -> name
IsMatchInProgress() -> boolean
K2_OnSetMatchState(NewState: name)
ReadyToEndMatch() -> boolean
ReadyToStartMatch() -> boolean
RestartGame()
Say(Msg: string)
SetBandwidthLimit(AsyncIOBandwidthLimit: number)
StartMatch()
```

## GameModeBase

A kind of `Info`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/AGameModeBase?application_version=4.27).

```lua
CanSpectate(Viewer: PlayerController, ViewTarget: PlayerState) -> boolean
ChangeName(Controller: Controller, NewName: string, bNameChange: boolean)
ChoosePlayerStart(Player: Controller) -> Actor
FindPlayerStart(Player: Controller, IncomingName: string) -> Actor
GetDefaultPawnClassForController(InController: Controller) -> class of Object
GetNumPlayers() -> integer
GetNumSpectators() -> integer
HandleStartingNewPlayer(NewPlayer: PlayerController)
HasMatchEnded() -> boolean
HasMatchStarted() -> boolean
InitializeHUDForPlayer(NewPlayer: PlayerController)
InitStartSpot(StartSpot: Actor, NewPlayer: Controller)
K2_FindPlayerStart(Player: Controller, IncomingName: string) -> Actor
K2_OnChangeName(Other: Controller, NewName: string, bNameChange: boolean)
K2_OnLogout(ExitingController: Controller)
K2_OnRestartPlayer(NewPlayer: Controller)
K2_OnSwapPlayerControllers(OldPC: PlayerController, NewPC: PlayerController)
K2_PostLogin(NewPlayer: PlayerController)
MustSpectate(NewPlayerController: PlayerController) -> boolean
PlayerCanRestart(Player: PlayerController) -> boolean
ResetLevel()
RestartPlayer(NewPlayer: Controller)
RestartPlayerAtPlayerStart(NewPlayer: Controller, StartSpot: Actor)
RestartPlayerAtTransform(NewPlayer: Controller, SpawnTransform: Transform)
ReturnToMainMenuHost()
ShouldReset(ActorToReset: Actor) -> boolean
SpawnDefaultPawnAtTransform(NewPlayer: Controller, SpawnTransform: Transform) -> Pawn
SpawnDefaultPawnFor(NewPlayer: Controller, StartSpot: Actor) -> Pawn
StartPlay()
```

Values: [`Transform`](../values.md#transform).

## GameplayStatics

A kind of `BlueprintFunctionLibrary`. `unreal.gameplay_statics`. [Explained](../world.md#gameplaystatics). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UGameplayStatics?application_version=4.27).

```lua
ActivateReverbEffect(ReverbEffect: ReverbEffect, TagName: name, Priority: number, Volume: number, FadeTime: number)
AnnounceAccessibleString(AnnouncementString: string)
ApplyDamage(DamagedActor: Actor, BaseDamage: number, EventInstigator: Controller, DamageCauser: Actor, DamageTypeClass: class of DamageType) -> number
ApplyPointDamage(DamagedActor: Actor, BaseDamage: number, HitFromDirection: Vector, HitInfo: HitResult, EventInstigator: Controller, DamageCauser: Actor, DamageTypeClass: class of DamageType) -> number
ApplyRadialDamage(BaseDamage: number, Origin: Vector, DamageRadius: number, DamageTypeClass: class of DamageType, IgnoreActors: list of Actor, DamageCauser: Actor, InstigatedByController: Controller, bDoFullDamage: boolean, DamagePreventionChannel: ECollisionChannel) -> boolean
ApplyRadialDamageWithFalloff(BaseDamage: number, MinimumDamage: number, Origin: Vector, DamageInnerRadius: number, DamageOuterRadius: number, DamageFalloff: number, DamageTypeClass: class of DamageType, IgnoreActors: list of Actor, DamageCauser: Actor, InstigatedByController: Controller, DamagePreventionChannel: ECollisionChannel) -> boolean
AreAnyListenersWithinRange(Location: Vector, MaximumRange: number) -> boolean
AreSubtitlesEnabled() -> boolean
BeginDeferredActorSpawnFromClass(ActorClass: class of Actor, SpawnTransform: Transform, CollisionHandlingOverride: ESpawnActorCollisionHandlingMethod, Owner: Actor) -> Actor  --
BeginSpawningActorFromBlueprint(Blueprint: Blueprint, SpawnTransform: Transform, bNoCollisionFail: boolean) -> Actor
BeginSpawningActorFromClass(ActorClass: class of Actor, SpawnTransform: Transform, bNoCollisionFail: boolean, Owner: Actor) -> Actor
Blueprint_PredictProjectilePath_Advanced(PredictParams: PredictProjectilePathParams) -> boolean, PredictResult: PredictProjectilePathResult
Blueprint_PredictProjectilePath_ByObjectType(StartPos: Vector, LaunchVelocity: Vector, bTracePath: boolean, ProjectileRadius: number, ObjectTypes: list of EObjectTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, DrawDebugTime: number, SimFrequency: number, MaxSimTime: number, OverrideGravityZ: number) -> boolean, OutHit: HitResult, OutPathPositions: list of Vector, OutLastTraceDestination: Vector
Blueprint_PredictProjectilePath_ByTraceChannel(StartPos: Vector, LaunchVelocity: Vector, bTracePath: boolean, ProjectileRadius: number, TraceChannel: ECollisionChannel, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, DrawDebugTime: number, SimFrequency: number, MaxSimTime: number, OverrideGravityZ: number) -> boolean, OutHit: HitResult, OutPathPositions: list of Vector, OutLastTraceDestination: Vector
BlueprintSuggestProjectileVelocity(StartLocation: Vector, EndLocation: Vector, LaunchSpeed: number, OverrideGravityZ: number, TraceOption: ESuggestProjVelocityTraceOption, CollisionRadius: number, bFavorHighArc: boolean, bDrawDebug: boolean) -> boolean, TossVelocity: Vector
BreakHitResult(Hit: HitResult) -> bBlockingHit: boolean, bInitialOverlap: boolean, Time: number, Distance: number, Location: Vector, ImpactPoint: Vector, Normal: Vector, ImpactNormal: Vector, PhysMat: PhysicalMaterial, HitActor: Actor, HitComponent: PrimitiveComponent, HitBoneName: name, HitItem: integer, ElementIndex: integer, FaceIndex: integer, TraceStart: Vector, TraceEnd: Vector  --
CancelAsyncLoading()
ClearSoundMixClassOverride(InSoundMixModifier: SoundMix, InSoundClass: SoundClass, FadeOutTime: number)
ClearSoundMixModifiers()
CreatePlayer(ControllerId: integer, bSpawnPlayerController: boolean) -> PlayerController
CreateSaveGameObject(SaveGameClass: class of SaveGame) -> SaveGame
CreateSound2D(Sound: SoundBase, VolumeMultiplier: number, PitchMultiplier: number, startTime: number, ConcurrencySettings: SoundConcurrency, bPersistAcrossLevelTransition: boolean, bAutoDestroy: boolean) -> AudioComponent
DeactivateReverbEffect(TagName: name)
DeleteGameInSlot(SlotName: string, UserIndex: integer) -> boolean
DeprojectScreenToWorld(Player: PlayerController, ScreenPosition: Vector2D) -> boolean, WorldPosition: Vector, WorldDirection: Vector
DoesSaveGameExist(SlotName: string, UserIndex: integer) -> boolean
EnableLiveStreaming(Enable: boolean)
FindCollisionUV(Hit: HitResult, UVChannel: integer) -> boolean, UV: Vector2D
FindNearestActor(Origin: Vector, ActorsToCheck: list of Actor) -> Actor, Distance: number
FinishSpawningActor(Actor: Actor, SpawnTransform: Transform) -> Actor  --
FlushLevelStreaming()  --
GetAccurateRealTime() -> Seconds: integer, PartialSeconds: number
GetActorArrayAverageLocation(Actors: list of Actor) -> Vector
GetActorArrayBounds(Actors: list of Actor, bOnlyCollidingComponents: boolean) -> Center: Vector, BoxExtent: Vector
GetActorOfClass(ActorClass: class of Actor) -> Actor  --
GetAllActorsOfClass(ActorClass: class of Actor) -> OutActors: list of Actor  --
GetAllActorsOfClassWithTag(ActorClass: class of Actor, Tag: name) -> OutActors: list of Actor  --
GetAllActorsWithInterface(Interface: class of Interface) -> OutActors: list of Actor  --
GetAllActorsWithTag(Tag: name) -> OutActors: list of Actor  --
GetAudioTimeSeconds() -> number
GetClosestListenerLocation(Location: Vector, MaximumRange: number, bAllowAttenuationOverride: boolean) -> boolean, ListenerPosition: Vector
GetCurrentLevelName(bRemovePrefixString: boolean) -> string  --
GetCurrentReverbEffect() -> ReverbEffect
GetEnableWorldRendering() -> boolean
GetGameInstance() -> GameInstance  --
GetGameMode() -> GameModeBase  --
GetGameState() -> GameStateBase
GetGlobalTimeDilation() -> number  --
GetIntOption(options: string, Key: string, DefaultValue: integer) -> integer
GetKeyValue(Pair: string) -> Key: string, Value: string
GetMaxAudioChannelCount() -> integer
GetObjectClass(Object: Object) -> class of Object  --
GetPlatformName() -> string
GetPlayerCameraManager(PlayerIndex: integer) -> PlayerCameraManager  --
GetPlayerCharacter(PlayerIndex: integer) -> Character
GetPlayerController(PlayerIndex: integer) -> PlayerController  --
GetPlayerControllerFromID(ControllerId: integer) -> PlayerController
GetPlayerControllerID(Player: PlayerController) -> integer
GetPlayerPawn(PlayerIndex: integer) -> Pawn  --
GetRealTimeSeconds() -> number  --
GetStreamingLevel(PackageName: name) -> LevelStreaming  --
GetSurfaceType(Hit: HitResult) -> EPhysicalSurface
GetTimeSeconds() -> number  --
GetUnpausedTimeSeconds() -> number
GetViewportMouseCaptureMode() -> EMouseCaptureMode
GetViewProjectionMatrix(DesiredView: MinimalViewInfo) -> ViewMatrix: Matrix, ProjectionMatrix: Matrix, ViewProjectionMatrix: Matrix
GetWorldDeltaSeconds() -> number  --
GetWorldOriginLocation() -> IntVector
GrassOverlappingSphereCount(StaticMesh: StaticMesh, CenterPosition: Vector, Radius: number) -> integer
HasLaunchOption(OptionToCheck: string) -> boolean
HasOption(options: string, InKey: string) -> boolean
IsGamePaused() -> boolean  --
IsSplitscreenForceDisabled() -> boolean
LoadGameFromSlot(SlotName: string, UserIndex: integer) -> SaveGame
LoadStreamLevel(LevelName: name, bMakeVisibleAfterLoad: boolean, bShouldBlockOnLoad: boolean, LatentInfo: LatentActionInfo)  --
LoadStreamLevelBySoftObjectPtr(Level: World, bMakeVisibleAfterLoad: boolean, bShouldBlockOnLoad: boolean, LatentInfo: LatentActionInfo)  --
MakeHitResult(bBlockingHit: boolean, bInitialOverlap: boolean, Time: number, Distance: number, Location: Vector, ImpactPoint: Vector, Normal: Vector, ImpactNormal: Vector, PhysMat: PhysicalMaterial, HitActor: Actor, HitComponent: PrimitiveComponent, HitBoneName: name, HitItem: integer, ElementIndex: integer, FaceIndex: integer, TraceStart: Vector, TraceEnd: Vector) -> HitResult
OpenLevel(LevelName: name, bAbsolute: boolean, options: string)  --
OpenLevelBySoftObjectPtr(Level: World, bAbsolute: boolean, options: string)
ParseOption(options: string, Key: string) -> string
PlayDialogue2D(Dialogue: DialogueWave, Context: DialogueContext, VolumeMultiplier: number, PitchMultiplier: number, startTime: number)
PlayDialogueAtLocation(Dialogue: DialogueWave, Context: DialogueContext, Location: Vector, Rotation: Rotator, VolumeMultiplier: number, PitchMultiplier: number, startTime: number, AttenuationSettings: SoundAttenuation)
PlaySound2D(Sound: SoundBase, VolumeMultiplier: number, PitchMultiplier: number, startTime: number, ConcurrencySettings: SoundConcurrency, OwningActor: Actor, bIsUISound: boolean)
PlaySoundAtLocation(Sound: SoundBase, Location: Vector, Rotation: Rotator, VolumeMultiplier: number, PitchMultiplier: number, startTime: number, AttenuationSettings: SoundAttenuation, ConcurrencySettings: SoundConcurrency, OwningActor: Actor)
PlayWorldCameraShake(Shake: class of CameraShakeBase, Epicenter: Vector, InnerRadius: number, OuterRadius: number, Falloff: number, bOrientShakeTowardsEpicenter: boolean)  --
PopSoundMixModifier(InSoundMixModifier: SoundMix)
PrimeAllSoundsInSoundClass(InSoundClass: SoundClass)
PrimeSound(InSound: SoundBase)
ProjectWorldToScreen(Player: PlayerController, WorldPosition: Vector, bPlayerViewportRelative: boolean) -> boolean, ScreenPosition: Vector2D  --
PushSoundMixModifier(InSoundMixModifier: SoundMix)
RebaseLocalOriginOntoZero(WorldLocation: Vector) -> Vector
RebaseZeroOriginOntoLocal(WorldLocation: Vector) -> Vector
RemovePlayer(Player: PlayerController, bDestroyPawn: boolean)
SaveGameToSlot(SaveGameObject: SaveGame, SlotName: string, UserIndex: integer) -> boolean
SetBaseSoundMix(InSoundMix: SoundMix)
SetEnableWorldRendering(bEnable: boolean)
SetForceDisableSplitscreen(bDisable: boolean)
SetGamePaused(bPaused: boolean) -> boolean  --
SetGlobalListenerFocusParameters(FocusAzimuthScale: number, NonFocusAzimuthScale: number, FocusDistanceScale: number, NonFocusDistanceScale: number, FocusVolumeScale: number, NonFocusVolumeScale: number, FocusPriorityScale: number, NonFocusPriorityScale: number)
SetGlobalPitchModulation(PitchModulation: number, TimeSec: number)
SetGlobalTimeDilation(TimeDilation: number)  --
SetMaxAudioChannelsScaled(MaxChannelCountScale: number)
SetPlayerControllerID(Player: PlayerController, ControllerId: integer)
SetSoundClassDistanceScale(SoundClass: SoundClass, DistanceAttenuationScale: number, TimeSec: number)
SetSoundMixClassOverride(InSoundMixModifier: SoundMix, InSoundClass: SoundClass, Volume: number, Pitch: number, FadeInTime: number, bApplyToChildren: boolean)
SetSubtitlesEnabled(bEnabled: boolean)
SetViewportMouseCaptureMode(MouseCaptureMode: EMouseCaptureMode)
SetWorldOriginLocation(NewLocation: IntVector)
SpawnDecalAtLocation(DecalMaterial: MaterialInterface, DecalSize: Vector, Location: Vector, Rotation: Rotator, LifeSpan: number) -> DecalComponent  --
SpawnDecalAttached(DecalMaterial: MaterialInterface, DecalSize: Vector, AttachToComponent: SceneComponent, AttachPointName: name, Location: Vector, Rotation: Rotator, LocationType: EAttachLocation, LifeSpan: number) -> DecalComponent  --
SpawnDialogue2D(Dialogue: DialogueWave, Context: DialogueContext, VolumeMultiplier: number, PitchMultiplier: number, startTime: number, bAutoDestroy: boolean) -> AudioComponent
SpawnDialogueAtLocation(Dialogue: DialogueWave, Context: DialogueContext, Location: Vector, Rotation: Rotator, VolumeMultiplier: number, PitchMultiplier: number, startTime: number, AttenuationSettings: SoundAttenuation, bAutoDestroy: boolean) -> AudioComponent
SpawnDialogueAttached(Dialogue: DialogueWave, Context: DialogueContext, AttachToComponent: SceneComponent, AttachPointName: name, Location: Vector, Rotation: Rotator, LocationType: EAttachLocation, bStopWhenAttachedToDestroyed: boolean, VolumeMultiplier: number, PitchMultiplier: number, startTime: number, AttenuationSettings: SoundAttenuation, bAutoDestroy: boolean) -> AudioComponent
SpawnEmitterAtLocation(EmitterTemplate: ParticleSystem, Location: Vector, Rotation: Rotator, Scale: Vector, bAutoDestroy: boolean, PoolingMethod: EPSCPoolMethod, bAutoActivateSystem: boolean) -> ParticleSystemComponent  --
SpawnEmitterAttached(EmitterTemplate: ParticleSystem, AttachToComponent: SceneComponent, AttachPointName: name, Location: Vector, Rotation: Rotator, Scale: Vector, LocationType: EAttachLocation, bAutoDestroy: boolean, PoolingMethod: EPSCPoolMethod, bAutoActivate: boolean) -> ParticleSystemComponent  --
SpawnForceFeedbackAtLocation(ForceFeedbackEffect: ForceFeedbackEffect, Location: Vector, Rotation: Rotator, bLooping: boolean, IntensityMultiplier: number, startTime: number, AttenuationSettings: ForceFeedbackAttenuation, bAutoDestroy: boolean) -> ForceFeedbackComponent
SpawnForceFeedbackAttached(ForceFeedbackEffect: ForceFeedbackEffect, AttachToComponent: SceneComponent, AttachPointName: name, Location: Vector, Rotation: Rotator, LocationType: EAttachLocation, bStopWhenAttachedToDestroyed: boolean, bLooping: boolean, IntensityMultiplier: number, startTime: number, AttenuationSettings: ForceFeedbackAttenuation, bAutoDestroy: boolean) -> ForceFeedbackComponent
SpawnObject(ObjectClass: class of Object, Outer: Object) -> Object  --
SpawnSound2D(Sound: SoundBase, VolumeMultiplier: number, PitchMultiplier: number, startTime: number, ConcurrencySettings: SoundConcurrency, bPersistAcrossLevelTransition: boolean, bAutoDestroy: boolean) -> AudioComponent
SpawnSoundAtLocation(Sound: SoundBase, Location: Vector, Rotation: Rotator, VolumeMultiplier: number, PitchMultiplier: number, startTime: number, AttenuationSettings: SoundAttenuation, ConcurrencySettings: SoundConcurrency, bAutoDestroy: boolean) -> AudioComponent
SpawnSoundAttached(Sound: SoundBase, AttachToComponent: SceneComponent, AttachPointName: name, Location: Vector, Rotation: Rotator, LocationType: EAttachLocation, bStopWhenAttachedToDestroyed: boolean, VolumeMultiplier: number, PitchMultiplier: number, startTime: number, AttenuationSettings: SoundAttenuation, ConcurrencySettings: SoundConcurrency, bAutoDestroy: boolean) -> AudioComponent
SuggestProjectileVelocity_CustomArc(StartPos: Vector, EndPos: Vector, OverrideGravityZ: number, ArcParam: number) -> boolean, OutLaunchVelocity: Vector
UnloadStreamLevel(LevelName: name, LatentInfo: LatentActionInfo, bShouldBlockOnUnload: boolean)  --
UnloadStreamLevelBySoftObjectPtr(Level: World, LatentInfo: LatentActionInfo, bShouldBlockOnUnload: boolean)  --
UnRetainAllSoundsInSoundClass(InSoundClass: SoundClass)
```

Values: [`DialogueContext`](../values.md#dialoguecontext), [`EAttachLocation`](../values.md#eattachlocation), [`ECollisionChannel`](../values.md#ecollisionchannel), [`EDrawDebugTrace`](../values.md#edrawdebugtrace), [`EMouseCaptureMode`](../values.md#emousecapturemode), [`EObjectTypeQuery`](../values.md#eobjecttypequery), [`EPSCPoolMethod`](../values.md#epscpoolmethod), [`EPhysicalSurface`](../values.md#ephysicalsurface), [`ESpawnActorCollisionHandlingMethod`](../values.md#espawnactorcollisionhandlingmethod), [`ESuggestProjVelocityTraceOption`](../values.md#esuggestprojvelocitytraceoption), [`HitResult`](../values.md#hitresult), [`IntVector`](../values.md#intvector), [`LatentActionInfo`](../values.md#latentactioninfo), [`Matrix`](../values.md#matrix), [`MinimalViewInfo`](../values.md#minimalviewinfo), [`PredictProjectilePathParams`](../values.md#predictprojectilepathparams), [`PredictProjectilePathResult`](../values.md#predictprojectilepathresult), [`Rotator`](../values.md#rotator), [`Transform`](../values.md#transform), [`Vector`](../values.md#vector), [`Vector2D`](../values.md#vector2d).

## GameState

A kind of [`GameStateBase`](Engine.md#gamestatebase). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/AGameState?application_version=4.27).

```lua
OnRep_ElapsedTime()
OnRep_MatchState()
```

## GameStateBase

A kind of `Info`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/AGameStateBase?application_version=4.27).

```lua
GetPlayerRespawnDelay(Controller: Controller) -> number
GetPlayerStartTime(Controller: Controller) -> number
GetServerWorldTimeSeconds() -> number
HasBegunPlay() -> boolean
HasMatchEnded() -> boolean
HasMatchStarted() -> boolean
OnRep_GameModeClass()
OnRep_ReplicatedHasBegunPlay()
OnRep_ReplicatedWorldTimeSeconds()
OnRep_SpectatorClass()
```

## GameUserSettings

A kind of [`Object`](CoreUObject.md#object). [Explained](../world.md#gameusersettings). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/UGameUserSettings?application_version=4.27).

```lua
ApplyHardwareBenchmarkResults()
ApplyNonResolutionSettings()  --
ApplyResolutionSettings(bCheckForCommandLineOverrides: boolean)
ApplySettings(bCheckForCommandLineOverrides: boolean)
ConfirmVideoMode()
EnableHDRDisplayOutput(bEnable: boolean, DisplayNits: integer)
GetAntiAliasingQuality() -> integer
GetAudioQualityLevel() -> integer
GetCurrentHDRDisplayNits() -> integer
GetDefaultResolution() -> IntPoint
GetDefaultResolutionScale() -> number
GetDefaultWindowMode() -> EWindowMode
GetDefaultWindowPosition() -> IntPoint
GetDesktopResolution() -> IntPoint
GetFoliageQuality() -> integer
GetFramePace() -> integer
GetFrameRateLimit() -> number
GetFullscreenMode() -> EWindowMode
GetGameUserSettings() -> GameUserSettings  --
GetLastConfirmedFullscreenMode() -> EWindowMode
GetLastConfirmedScreenResolution() -> IntPoint
GetOverallScalabilityLevel() -> integer
GetPostProcessingQuality() -> integer
GetPreferredFullscreenMode() -> EWindowMode
GetRecommendedResolutionScale() -> number
GetResolutionScaleInformation() -> CurrentScaleNormalized: number, CurrentScaleValue: integer, MinScaleValue: integer, MaxScaleValue: integer
GetResolutionScaleInformationEx() -> CurrentScaleNormalized: number, CurrentScaleValue: number, MinScaleValue: number, MaxScaleValue: number
GetResolutionScaleNormalized() -> number
GetScreenResolution() -> IntPoint
GetShadingQuality() -> integer
GetShadowQuality() -> integer
GetSyncInterval() -> integer
GetTextureQuality() -> integer
GetViewDistanceQuality() -> integer
GetVisualEffectQuality() -> integer
IsDirty() -> boolean
IsDynamicResolutionDirty() -> boolean
IsDynamicResolutionEnabled() -> boolean
IsFullscreenModeDirty() -> boolean
IsHDREnabled() -> boolean
IsScreenResolutionDirty() -> boolean
IsVSyncDirty() -> boolean
IsVSyncEnabled() -> boolean
LoadSettings(bForceReload: boolean)
ResetToCurrentSettings()
RevertVideoMode()
RunHardwareBenchmark(WorkScale: integer, CPUMultiplier: number, GPUMultiplier: number)
SaveSettings()
SetAntiAliasingQuality(Value: integer)
SetAudioQualityLevel(QualityLevel: integer)
SetBenchmarkFallbackValues()
SetDynamicResolutionEnabled(bEnable: boolean)  --
SetFoliageQuality(Value: integer)
SetFrameRateLimit(NewLimit: number)
SetFullscreenMode(InFullscreenMode: EWindowMode)
SetOverallScalabilityLevel(Value: integer)
SetPostProcessingQuality(Value: integer)
SetResolutionScaleNormalized(NewScaleNormalized: number)
SetResolutionScaleValue(NewScaleValue: integer)
SetResolutionScaleValueEx(NewScaleValue: number)
SetScreenResolution(Resolution: IntPoint)
SetShadingQuality(Value: integer)
SetShadowQuality(Value: integer)
SetTextureQuality(Value: integer)
SetToDefaults()
SetViewDistanceQuality(Value: integer)
SetVisualEffectQuality(Value: integer)
SetVSyncEnabled(bEnable: boolean)
SupportsHDRDisplayOutput() -> boolean
ValidateSettings()
```

Values: [`EWindowMode`](../values.md#ewindowmode), [`IntPoint`](../values.md#intpoint).

## GameViewportClient

A kind of `ScriptViewportClient`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/UGameViewportClient?application_version=4.27).

```lua
SetConsoleTarget(PlayerIndex: integer)
ShowTitleSafeArea()
SSSwapControllers()
```

## HealthSnapshotBlueprintLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.health_snapshot`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/ProfilingDebugging/UHealthSnapshotBlueprintLibrary?application_version=4.27).

```lua
LogPerformanceSnapshot(SnapshotTitle: string, bResetStats: boolean)
StartPerformanceSnapshots()
StopPerformanceSnapshots()
```

## HierarchicalInstancedStaticMeshComponent

A kind of [`InstancedStaticMeshComponent`](Engine.md#instancedstaticmeshcomponent).

```lua
RemoveInstances(InstancesToRemove: list of integer) -> boolean
```

## HUD

A kind of [`Actor`](Engine.md#actor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/AHUD?application_version=4.27).

```lua
AddDebugText(DebugText: string, SrcActor: Actor, Duration: number, Offset: Vector, DesiredOffset: Vector, TextColor: Color, bSkipOverwriteCheck: boolean, bAbsoluteLocation: boolean, bKeepAttachedToActor: boolean, InFont: Font, FontScale: number, bDrawShadow: boolean)
AddHitBox(Position: Vector2D, Size: Vector2D, InName: name, bConsumesInput: boolean, Priority: integer)
Deproject(ScreenX: number, ScreenY: number) -> WorldPosition: Vector, WorldDirection: Vector
DrawLine(StartScreenX: number, StartScreenY: number, EndScreenX: number, EndScreenY: number, LineColor: LinearColor, LineThickness: number)
DrawMaterial(Material: MaterialInterface, ScreenX: number, ScreenY: number, ScreenW: number, ScreenH: number, MaterialU: number, MaterialV: number, MaterialUWidth: number, MaterialVHeight: number, Scale: number, bScalePosition: boolean, Rotation: number, RotPivot: Vector2D)
DrawMaterialSimple(Material: MaterialInterface, ScreenX: number, ScreenY: number, ScreenW: number, ScreenH: number, Scale: number, bScalePosition: boolean)
DrawMaterialTriangle(Material: MaterialInterface, V0_Pos: Vector2D, V1_Pos: Vector2D, V2_Pos: Vector2D, V0_UV: Vector2D, V1_UV: Vector2D, V2_UV: Vector2D, V0_Color: LinearColor, V1_Color: LinearColor, V2_Color: LinearColor)
DrawRect(RectColor: LinearColor, ScreenX: number, ScreenY: number, ScreenW: number, ScreenH: number)
DrawText(Text: string, TextColor: LinearColor, ScreenX: number, ScreenY: number, Font: Font, Scale: number, bScalePosition: boolean)
DrawTexture(Texture: Texture, ScreenX: number, ScreenY: number, ScreenW: number, ScreenH: number, TextureU: number, TextureV: number, TextureUWidth: number, TextureVHeight: number, TintColor: LinearColor, BlendMode: EBlendMode, Scale: number, bScalePosition: boolean, Rotation: number, RotPivot: Vector2D)
DrawTextureSimple(Texture: Texture, ScreenX: number, ScreenY: number, Scale: number, bScalePosition: boolean)
GetActorsInSelectionRectangle(ClassFilter: class of Actor, FirstPoint: Vector2D, SecondPoint: Vector2D, bIncludeNonCollidingComponents: boolean, bActorMustBeFullyEnclosed: boolean) -> OutActors: list of Actor
GetOwningPawn() -> Pawn
GetOwningPlayerController() -> PlayerController
GetTextSize(Text: string, Font: Font, Scale: number) -> OutWidth: number, OutHeight: number
NextDebugTarget()
PreviousDebugTarget()
Project(Location: Vector) -> Vector
ReceiveDrawHUD(SizeX: integer, SizeY: integer)
ReceiveHitBoxBeginCursorOver(BoxName: name)
ReceiveHitBoxClick(BoxName: name)
ReceiveHitBoxEndCursorOver(BoxName: name)
ReceiveHitBoxRelease(BoxName: name)
RemoveAllDebugStrings()
RemoveDebugText(SrcActor: Actor, bLeaveDurationText: boolean)
ShowDebug(DebugType: name)
ShowDebugForReticleTargetToggle(DesiredClass: class of Actor)
ShowDebugToggleSubCategory(category: name)
ShowHUD()
```

Values: [`Color`](../values.md#color), [`EBlendMode`](../values.md#eblendmode), [`LinearColor`](../values.md#linearcolor), [`Vector`](../values.md#vector), [`Vector2D`](../values.md#vector2d).

## ImportanceSamplingLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.importance_sampling`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UImportanceSamplingLibrary?application_version=4.27).

```lua
BreakImportanceTexture(ImportanceTexture: ImportanceTexture) -> Texture: Texture2D, WeightingFunc: EImportanceWeight
ImportanceSample(Texture: ImportanceTexture, Rand: Vector2D, Samples: integer, Intensity: number) -> SamplePosition: Vector2D, SampleColor: LinearColor, SampleIntensity: number, SampleSize: number
MakeImportanceTexture(Texture: Texture2D, WeightingFunc: EImportanceWeight) -> ImportanceTexture
NextSobolCell2D(Index: integer, NumCells: integer, PreviousValue: Vector2D) -> Vector2D
NextSobolCell3D(Index: integer, NumCells: integer, PreviousValue: Vector) -> Vector
NextSobolFloat(Index: integer, Dimension: integer, PreviousValue: number) -> number
RandomSobolCell2D(Index: integer, NumCells: integer, Cell: Vector2D, Seed: Vector2D) -> Vector2D
RandomSobolCell3D(Index: integer, NumCells: integer, Cell: Vector, Seed: Vector) -> Vector
RandomSobolFloat(Index: integer, Dimension: integer, Seed: number) -> number
```

Values: [`EImportanceWeight`](../values.md#eimportanceweight), [`ImportanceTexture`](../values.md#importancetexture), [`LinearColor`](../values.md#linearcolor), [`Vector`](../values.md#vector), [`Vector2D`](../values.md#vector2d).

## InputComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UInputComponent?application_version=4.27).

```lua
GetControllerAnalogKeyState(Key: Key) -> number
GetControllerAnalogStickState(WhichStick: EControllerAnalogStick) -> StickX: number, StickY: number
GetControllerKeyTimeDown(Key: Key) -> number
GetControllerMouseDelta() -> DeltaX: number, DeltaY: number
GetControllerVectorKeyState(Key: Key) -> Vector
GetTouchState(FingerIndex: integer) -> LocationX: number, LocationY: number, bIsCurrentlyPressed: boolean
IsControllerKeyDown(Key: Key) -> boolean
WasControllerKeyJustPressed(Key: Key) -> boolean
WasControllerKeyJustReleased(Key: Key) -> boolean
```

Values: [`EControllerAnalogStick`](../values.md#econtrolleranalogstick), [`Key`](../values.md#key), [`Vector`](../values.md#vector).

## InputSettings

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/UInputSettings?application_version=4.27).

```lua
AddActionMapping(KeyMapping: InputActionKeyMapping, bForceRebuildKeymaps: boolean)
AddAxisMapping(KeyMapping: InputAxisKeyMapping, bForceRebuildKeymaps: boolean)
ForceRebuildKeymaps()
GetActionMappingByName(InActionName: name) -> OutMappings: list of InputActionKeyMapping
GetActionNames() -> ActionNames: list of name
GetAxisMappingByName(InAxisName: name) -> OutMappings: list of InputAxisKeyMapping
GetAxisNames() -> AxisNames: list of name
GetInputSettings() -> InputSettings
RemoveActionMapping(KeyMapping: InputActionKeyMapping, bForceRebuildKeymaps: boolean)
RemoveAxisMapping(KeyMapping: InputAxisKeyMapping, bForceRebuildKeymaps: boolean)
SaveKeyMappings()
```

Values: [`InputActionKeyMapping`](../values.md#inputactionkeymapping), [`InputAxisKeyMapping`](../values.md#inputaxiskeymapping).

## InstancedStaticMeshComponent

A kind of [`StaticMeshComponent`](Engine.md#staticmeshcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UInstancedStaticMeshComponent?application_version=4.27).

```lua
AddInstance(InstanceTransform: Transform) -> integer
AddInstances(InstanceTransforms: list of Transform, bShouldReturnIndices: boolean) -> list of integer
AddInstanceWorldSpace(WorldTransform: Transform) -> integer
BatchUpdateInstancesTransform(StartInstanceIndex: integer, NumInstances: integer, NewInstancesTransform: Transform, bWorldSpace: boolean, bMarkRenderStateDirty: boolean, bTeleport: boolean) -> boolean
BatchUpdateInstancesTransforms(StartInstanceIndex: integer, NewInstancesTransforms: list of Transform, bWorldSpace: boolean, bMarkRenderStateDirty: boolean, bTeleport: boolean) -> boolean
ClearInstances()
GetInstanceCount() -> integer
GetInstancesOverlappingBox(Box: Box, bBoxInWorldSpace: boolean) -> list of integer
GetInstancesOverlappingSphere(Center: Vector, Radius: number, bSphereInWorldSpace: boolean) -> list of integer
GetInstanceTransform(InstanceIndex: integer, bWorldSpace: boolean) -> boolean, OutInstanceTransform: Transform
RemoveInstance(InstanceIndex: integer) -> boolean
SetCullDistances(StartCullDistance: integer, EndCullDistance: integer)
SetCustomDataValue(InstanceIndex: integer, CustomDataIndex: integer, CustomDataValue: number, bMarkRenderStateDirty: boolean) -> boolean
UpdateInstanceTransform(InstanceIndex: integer, NewInstanceTransform: Transform, bWorldSpace: boolean, bMarkRenderStateDirty: boolean, bTeleport: boolean) -> boolean
```

Values: [`Box`](../values.md#box), [`Transform`](../values.md#transform), [`Vector`](../values.md#vector).

## InterpToMovementComponent

A kind of [`MovementComponent`](Engine.md#movementcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UInterpToMovementComponent?application_version=4.27).

```lua
AddControlPointPosition(Pos: Vector, bPositionIsRelative: boolean)
FinaliseControlPoints()
OnInterpToResetDelegate__DelegateSignature(ImpactResult: HitResult, Time: number)
OnInterpToReverseDelegate__DelegateSignature(ImpactResult: HitResult, Time: number)
OnInterpToStopDelegate__DelegateSignature(ImpactResult: HitResult, Time: number)
OnInterpToWaitBeginDelegate__DelegateSignature(ImpactResult: HitResult, Time: number)
OnInterpToWaitEndDelegate__DelegateSignature(ImpactResult: HitResult, Time: number)
ResetControlPoints()
RestartMovement(InitialDirection: number)
StopSimulating(HitResult: HitResult)
```

Values: [`HitResult`](../values.md#hitresult), [`Vector`](../values.md#vector).

## KismetArrayLibrary

A kind of `BlueprintFunctionLibrary`. [Explained](../lists.md#kismetarraylibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetArrayLibrary?application_version=4.27).

```lua
Array_Add(TargetArray: list of integer, NewItem: integer) -> integer  --
Array_AddUnique(TargetArray: list of integer, NewItem: integer) -> integer  --
Array_Append(TargetArray: list of integer, SourceArray: list of integer)  --
Array_Clear(TargetArray: list of integer)  --
Array_Contains(TargetArray: list of integer, ItemToFind: integer) -> boolean  --
Array_Find(TargetArray: list of integer, ItemToFind: integer) -> integer  --
Array_Get(TargetArray: list of integer, Index: integer) -> Item: integer  --
Array_Identical(ArrayA: list of integer, ArrayB: list of integer) -> boolean  --
Array_Insert(TargetArray: list of integer, NewItem: integer, Index: integer)  --
Array_IsValidIndex(TargetArray: list of integer, IndexToTest: integer) -> boolean  --
Array_LastIndex(TargetArray: list of integer) -> integer  --
Array_Length(TargetArray: list of integer) -> integer  --
Array_Random(TargetArray: list of integer) -> OutItem: integer, OutIndex: integer  --
Array_RandomFromStream(TargetArray: list of integer, RandomStream: RandomStream) -> RandomStream: RandomStream, OutItem: integer, OutIndex: integer
Array_Remove(TargetArray: list of integer, IndexToRemove: integer)  --
Array_RemoveItem(TargetArray: list of integer, Item: integer) -> boolean  --
Array_Resize(TargetArray: list of integer, Size: integer)  --
Array_Reverse(TargetArray: list of integer)
Array_Set(TargetArray: list of integer, Index: integer, Item: integer, bSizeToFit: boolean)  --
Array_Shuffle(TargetArray: list of integer)  --
Array_Swap(TargetArray: list of integer, FirstIndex: integer, SecondIndex: integer)  --
FilterArray(TargetArray: list of Actor, FilterClass: class of Actor) -> FilteredArray: list of Actor
SetArrayPropertyByName(Object: Object, PropertyName: name, Value: list of integer)  --
```

Values: [`RandomStream`](../values.md#randomstream).

## KismetGuidLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.guid`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetGuidLibrary?application_version=4.27).

```lua
Conv_GuidToString(InGuid: Guid) -> string
EqualEqual_GuidGuid(A: Guid, B: Guid) -> boolean
Invalidate_Guid(InGuid: Guid) -> InGuid: Guid
IsValid_Guid(InGuid: Guid) -> boolean
NewGuid() -> Guid
NotEqual_GuidGuid(A: Guid, B: Guid) -> boolean
Parse_StringToGuid(GuidString: string) -> OutGuid: Guid, Success: boolean
```

Values: [`Guid`](../values.md#guid).

## KismetInputLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.input`. [Explained](../input.md#kismetinputlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetInputLibrary?application_version=4.27).

```lua
CalibrateTilt()
EqualEqual_InputChordInputChord(A: InputChord, B: InputChord) -> boolean
EqualEqual_KeyKey(A: Key, B: Key) -> boolean  --
GetAnalogValue(Input: AnalogInputEvent) -> number
GetKey(Input: KeyEvent) -> Key  --
GetUserIndex(Input: KeyEvent) -> integer
InputChord_GetDisplayName(Key: InputChord) -> text
InputEvent_IsAltDown(Input: InputEvent) -> boolean
InputEvent_IsCommandDown(Input: InputEvent) -> boolean
InputEvent_IsControlDown(Input: InputEvent) -> boolean
InputEvent_IsLeftAltDown(Input: InputEvent) -> boolean
InputEvent_IsLeftCommandDown(Input: InputEvent) -> boolean
InputEvent_IsLeftControlDown(Input: InputEvent) -> boolean
InputEvent_IsLeftShiftDown(Input: InputEvent) -> boolean
InputEvent_IsRepeat(Input: InputEvent) -> boolean
InputEvent_IsRightAltDown(Input: InputEvent) -> boolean
InputEvent_IsRightCommandDown(Input: InputEvent) -> boolean
InputEvent_IsRightControlDown(Input: InputEvent) -> boolean
InputEvent_IsRightShiftDown(Input: InputEvent) -> boolean
InputEvent_IsShiftDown(Input: InputEvent) -> boolean
Key_GetDisplayName(Key: Key) -> text  --
Key_GetNavigationAction(InKey: Key) -> EUINavigationAction
Key_GetNavigationActionFromKey(InKeyEvent: KeyEvent) -> EUINavigationAction
Key_GetNavigationDirectionFromAnalog(InAnalogEvent: AnalogInputEvent) -> EUINavigation
Key_GetNavigationDirectionFromKey(InKeyEvent: KeyEvent) -> EUINavigation
Key_IsAnalog(Key: Key) -> boolean  --
Key_IsAxis1D(Key: Key) -> boolean
Key_IsAxis2D(Key: Key) -> boolean
Key_IsAxis3D(Key: Key) -> boolean
Key_IsButtonAxis(Key: Key) -> boolean
Key_IsDigital(Key: Key) -> boolean
Key_IsGamepadKey(Key: Key) -> boolean  --
Key_IsKeyboardKey(Key: Key) -> boolean  --
Key_IsModifierKey(Key: Key) -> boolean
Key_IsMouseButton(Key: Key) -> boolean  --
Key_IsValid(Key: Key) -> boolean
Key_IsVectorAxis(Key: Key) -> boolean
PointerEvent_GetCursorDelta(Input: PointerEvent) -> Vector2D
PointerEvent_GetEffectingButton(Input: PointerEvent) -> Key
PointerEvent_GetGestureDelta(Input: PointerEvent) -> Vector2D
PointerEvent_GetGestureType(Input: PointerEvent) -> ESlateGesture
PointerEvent_GetLastScreenSpacePosition(Input: PointerEvent) -> Vector2D
PointerEvent_GetPointerIndex(Input: PointerEvent) -> integer
PointerEvent_GetScreenSpacePosition(Input: PointerEvent) -> Vector2D
PointerEvent_GetTouchpadIndex(Input: PointerEvent) -> integer
PointerEvent_GetUserIndex(Input: PointerEvent) -> integer
PointerEvent_GetWheelDelta(Input: PointerEvent) -> number  --
PointerEvent_IsMouseButtonDown(Input: PointerEvent, MouseButton: Key) -> boolean  --
PointerEvent_IsTouchEvent(Input: PointerEvent) -> boolean
```

Values: [`AnalogInputEvent`](../values.md#analoginputevent), [`ESlateGesture`](../values.md#eslategesture), [`EUINavigation`](../values.md#euinavigation), [`EUINavigationAction`](../values.md#euinavigationaction), [`InputChord`](../values.md#inputchord), [`InputEvent`](../values.md#inputevent), [`Key`](../values.md#key), [`KeyEvent`](../values.md#keyevent), [`PointerEvent`](../values.md#pointerevent), [`Vector2D`](../values.md#vector2d).

## KismetInternationalizationLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.internationalization`. [Explained](../text.md#kismetinternationalizationlibrary).

```lua
ClearCurrentAssetGroupCulture(AssetGroup: name, SaveToConfig: boolean)
GetCultureDisplayName(Culture: string, Localized: boolean) -> string
GetCurrentAssetGroupCulture(AssetGroup: name) -> string
GetCurrentCulture() -> string  --
GetCurrentLanguage() -> string  --
GetCurrentLocale() -> string
GetLocalizedCultures(IncludeGame: boolean, IncludeEngine: boolean, IncludeEditor: boolean, IncludeAdditional: boolean) -> list of string
GetLocalizedFontMargin(InFont: SlateFontInfo) -> Margin, InFont: SlateFontInfo
GetNativeCulture(TextCategory: ELocalizedTextSourceCategory) -> string
GetSuitableCulture(AvailableCultures: list of string, CultureToMatch: string, FallbackCulture: string) -> string
SetCurrentAssetGroupCulture(AssetGroup: name, Culture: string, SaveToConfig: boolean) -> boolean  --
SetCurrentCulture(Culture: string, SaveToConfig: boolean) -> boolean
SetCurrentLanguage(Culture: string, SaveToConfig: boolean) -> boolean
SetCurrentLanguageAndLocale(Culture: string, SaveToConfig: boolean) -> boolean
SetCurrentLocale(Culture: string, SaveToConfig: boolean) -> boolean
```

Values: [`ELocalizedTextSourceCategory`](../values.md#elocalizedtextsourcecategory), [`Margin`](../values.md#margin), [`SlateFontInfo`](../values.md#slatefontinfo).

## KismetMaterialLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.material_library`. [Explained](../look.md#kismetmateriallibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetMaterialLibrary?application_version=4.27).

```lua
CreateDynamicMaterialInstance(Parent: MaterialInterface, OptionalName: name, CreationFlags: EMIDCreationFlags) -> MaterialInstanceDynamic  --
GetScalarParameterValue(Collection: MaterialParameterCollection, ParameterName: name) -> number  --
GetVectorParameterValue(Collection: MaterialParameterCollection, ParameterName: name) -> LinearColor  --
SetScalarParameterValue(Collection: MaterialParameterCollection, ParameterName: name, ParameterValue: number)  --
SetVectorParameterValue(Collection: MaterialParameterCollection, ParameterName: name, ParameterValue: LinearColor)  --
```

Values: [`EMIDCreationFlags`](../values.md#emidcreationflags), [`LinearColor`](../values.md#linearcolor).

## KismetMathLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.math`. [Explained](../math.md#kismetmathlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetMathLibrary?application_version=4.27).

```lua
Abs(A: number) -> number  --
Abs_Int(A: integer) -> integer  --
Abs_Int64(A: integer) -> integer
Acos(A: number) -> number  --
Add_ByteByte(A: integer, B: integer) -> integer  --
Add_DateTimeDateTime(A: DateTime, B: DateTime) -> DateTime
Add_DateTimeTimespan(A: DateTime, B: Timespan) -> DateTime
Add_FloatFloat(A: number, B: number) -> number  --
Add_Int64Int64(A: integer, B: integer) -> integer
Add_IntInt(A: integer, B: integer) -> integer  --
Add_IntPointInt(A: IntPoint, B: integer) -> IntPoint
Add_IntPointIntPoint(A: IntPoint, B: IntPoint) -> IntPoint
Add_LinearColorLinearColor(A: LinearColor, B: LinearColor) -> LinearColor  --
Add_MatrixMatrix(A: Matrix, B: Matrix) -> Matrix
Add_QuatQuat(A: Quat, B: Quat) -> Quat
Add_TimespanTimespan(A: Timespan, B: Timespan) -> Timespan
Add_Vector2DFloat(A: Vector2D, B: number) -> Vector2D
Add_Vector2DVector2D(A: Vector2D, B: Vector2D) -> Vector2D  --
Add_Vector4Vector4(A: Vector4, B: Vector4) -> Vector4
Add_VectorFloat(A: Vector, B: number) -> Vector  --
Add_VectorInt(A: Vector, B: integer) -> Vector
Add_VectorVector(A: Vector, B: Vector) -> Vector  --
And_Int64Int64(A: integer, B: integer) -> integer
And_IntInt(A: integer, B: integer) -> integer  --
Asin(A: number) -> number
Atan(A: number) -> number
Atan2(Y: number, X: number) -> number  --
BMax(A: integer, B: integer) -> integer
BMin(A: integer, B: integer) -> integer
BooleanAND(A: boolean, B: boolean) -> boolean  --
BooleanNAND(A: boolean, B: boolean) -> boolean  --
BooleanNOR(A: boolean, B: boolean) -> boolean  --
BooleanOR(A: boolean, B: boolean) -> boolean  --
BooleanXOR(A: boolean, B: boolean) -> boolean  --
BreakColor(InColor: LinearColor) -> R: number, G: number, B: number, A: number  --
BreakDateTime(InDateTime: DateTime) -> Year: integer, Month: integer, Day: integer, Hour: integer, Minute: integer, second: integer, Millisecond: integer  --
BreakFrameRate(InFrameRate: FrameRate) -> Numerator: integer, Denominator: integer
BreakQualifiedFrameTime(InFrameTime: QualifiedFrameTime) -> Frame: FrameNumber, FrameRate: FrameRate, SubFrame: number
BreakRandomStream(InRandomStream: RandomStream) -> InitialSeed: integer
BreakRotator(InRot: Rotator) -> Roll: number, Pitch: number, Yaw: number  --
BreakRotIntoAxes(InRot: Rotator) -> X: Vector, Y: Vector, Z: Vector
BreakTimespan(InTimespan: Timespan) -> Days: integer, Hours: integer, Minutes: integer, Seconds: integer, Milliseconds: integer
BreakTimespan2(InTimespan: Timespan) -> Days: integer, Hours: integer, Minutes: integer, Seconds: integer, FractionNano: integer
BreakTransform(InTransform: Transform) -> Location: Vector, Rotation: Rotator, Scale: Vector  --
BreakVector(InVec: Vector) -> X: number, Y: number, Z: number  --
BreakVector2D(InVec: Vector2D) -> X: number, Y: number  --
BreakVector4(InVec: Vector4) -> X: number, Y: number, Z: number, W: number
CInterpTo(Current: LinearColor, target: LinearColor, DeltaTime: number, InterpSpeed: number) -> LinearColor
Clamp(Value: integer, Min: integer, Max: integer) -> integer  --
ClampAngle(AngleDegrees: number, MinAngleDegrees: number, MaxAngleDegrees: number) -> number  --
ClampAxes2D(A: Vector2D, MinAxisVal: number, MaxAxisVal: number) -> Vector2D
ClampAxis(Angle: number) -> number
ClampInt64(Value: integer, Min: integer, Max: integer) -> integer
ClampVectorSize(A: Vector, Min: number, Max: number) -> Vector
ClassIsChildOf(TestClass: class of Object, ParentClass: class of Object) -> boolean
ComposeRotators(A: Rotator, B: Rotator) -> Rotator  --
ComposeTransforms(A: Transform, B: Transform) -> Transform  --
Conv_BoolToByte(InBool: boolean) -> integer  --
Conv_BoolToFloat(InBool: boolean) -> number  --
Conv_BoolToInt(InBool: boolean) -> integer  --
Conv_ByteToFloat(InByte: integer) -> number  --
Conv_ByteToInt(InByte: integer) -> integer  --
Conv_ColorToLinearColor(InColor: Color) -> LinearColor  --
Conv_FloatToLinearColor(InFloat: number) -> LinearColor
Conv_FloatToVector(InFloat: number) -> Vector  --
Conv_Int64ToByte(inInt: integer) -> integer
Conv_Int64ToInt(inInt: integer) -> integer
Conv_IntPointToVector2D(InIntPoint: IntPoint) -> Vector2D
Conv_IntToBool(inInt: integer) -> boolean  --
Conv_IntToByte(inInt: integer) -> integer  --
Conv_IntToFloat(inInt: integer) -> number  --
Conv_IntToInt64(inInt: integer) -> integer
Conv_IntToIntVector(inInt: integer) -> IntVector
Conv_IntVectorToVector(InIntVector: IntVector) -> Vector
Conv_LinearColorToColor(InLinearColor: LinearColor, InUseSRGB: boolean) -> Color  --
Conv_LinearColorToVector(InLinearColor: LinearColor) -> Vector  --
Conv_MatrixToRotator(InMatrix: Matrix) -> Rotator
Conv_MatrixToTransform(InMatrix: Matrix) -> Transform
Conv_RotatorToTransform(InRotator: Rotator) -> Transform
Conv_RotatorToVector(InRot: Rotator) -> Vector  --
Conv_TransformToMatrix(Transform: Transform) -> Matrix
Conv_Vector2DToIntPoint(InVector2D: Vector2D) -> IntPoint
Conv_Vector2DToVector(InVector2D: Vector2D, Z: number) -> Vector
Conv_Vector4ToQuaternion(InVec: Vector4) -> Quat
Conv_Vector4ToRotator(InVec: Vector4) -> Rotator
Conv_Vector4ToVector(InVector4: Vector4) -> Vector
Conv_VectorToLinearColor(InVec: Vector) -> LinearColor  --
Conv_VectorToQuaternion(InVec: Vector) -> Quat
Conv_VectorToRotator(InVec: Vector) -> Rotator  --
Conv_VectorToTransform(InLocation: Vector) -> Transform  --
Conv_VectorToVector2D(InVector: Vector) -> Vector2D
ConvertTransformToRelative(Transform: Transform, ParentTransform: Transform) -> Transform  --
Cos(A: number) -> number  --
CreateVectorFromYawPitch(Yaw: number, Pitch: number, Length: number) -> Vector
Cross_VectorVector(A: Vector, B: Vector) -> Vector  --
CrossProduct2D(A: Vector2D, B: Vector2D) -> number  --
DateTimeFromIsoString(IsoString: string) -> boolean, result: DateTime
DateTimeFromString(DateTimeString: string) -> boolean, result: DateTime
DateTimeMaxValue() -> DateTime
DateTimeMinValue() -> DateTime
DaysInMonth(Year: integer, Month: integer) -> integer
DaysInYear(Year: integer) -> integer
DegAcos(A: number) -> number  --
DegAsin(A: number) -> number  --
DegAtan(A: number) -> number  --
DegAtan2(Y: number, X: number) -> number  --
DegCos(A: number) -> number  --
DegreesToRadians(A: number) -> number
DegSin(A: number) -> number  --
DegTan(A: number) -> number  --
Distance2D(v1: Vector2D, v2: Vector2D) -> number
DistanceSquared2D(v1: Vector2D, v2: Vector2D) -> number
Divide_ByteByte(A: integer, B: integer) -> integer  --
Divide_FloatFloat(A: number, B: number) -> number  --
Divide_Int64Int64(A: integer, B: integer) -> integer
Divide_IntInt(A: integer, B: integer) -> integer  --
Divide_IntPointInt(A: IntPoint, B: integer) -> IntPoint
Divide_IntPointIntPoint(A: IntPoint, B: IntPoint) -> IntPoint
Divide_LinearColorLinearColor(A: LinearColor, B: LinearColor) -> LinearColor
Divide_TimespanFloat(A: Timespan, Scalar: number) -> Timespan
Divide_Vector2DFloat(A: Vector2D, B: number) -> Vector2D  --
Divide_Vector2DVector2D(A: Vector2D, B: Vector2D) -> Vector2D
Divide_Vector4Vector4(A: Vector4, B: Vector4) -> Vector4
Divide_VectorFloat(A: Vector, B: number) -> Vector  --
Divide_VectorInt(A: Vector, B: integer) -> Vector  --
Divide_VectorVector(A: Vector, B: Vector) -> Vector  --
Dot_VectorVector(A: Vector, B: Vector) -> number  --
DotProduct2D(A: Vector2D, B: Vector2D) -> number  --
DynamicWeightedMovingAverage_Float(CurrentSample: number, PreviousSample: number, MaxDistance: number, MinWeight: number, MaxWeight: number) -> number
DynamicWeightedMovingAverage_FRotator(CurrentSample: Rotator, PreviousSample: Rotator, MaxDistance: number, MinWeight: number, MaxWeight: number) -> Rotator
DynamicWeightedMovingAverage_FVector(CurrentSample: Vector, PreviousSample: Vector, MaxDistance: number, MinWeight: number, MaxWeight: number) -> Vector
Ease(A: number, B: number, Alpha: number, EasingFunc: EEasingFunc, BlendExp: number, Steps: integer) -> number  --
Equal_IntPointIntPoint(A: IntPoint, B: IntPoint) -> boolean
EqualEqual_BoolBool(A: boolean, B: boolean) -> boolean  --
EqualEqual_ByteByte(A: integer, B: integer) -> boolean  --
EqualEqual_ClassClass(A: class of Object, B: class of Object) -> boolean  --
EqualEqual_DateTimeDateTime(A: DateTime, B: DateTime) -> boolean
EqualEqual_FloatFloat(A: number, B: number) -> boolean  --
EqualEqual_Int64Int64(A: integer, B: integer) -> boolean
EqualEqual_IntInt(A: integer, B: integer) -> boolean  --
EqualEqual_LinearColorLinearColor(A: LinearColor, B: LinearColor) -> boolean
EqualEqual_MatrixMatrix(A: Matrix, B: Matrix, Tolerance: number) -> boolean
EqualEqual_NameName(A: name, B: name) -> boolean  --
EqualEqual_ObjectObject(A: Object, B: Object) -> boolean  --
EqualEqual_QuatQuat(A: Quat, B: Quat, Tolerance: number) -> boolean
EqualEqual_RotatorRotator(A: Rotator, B: Rotator, ErrorTolerance: number) -> boolean  --
EqualEqual_TimespanTimespan(A: Timespan, B: Timespan) -> boolean
EqualEqual_TransformTransform(A: Transform, B: Transform) -> boolean  --
EqualEqual_Vector2DVector2D(A: Vector2D, B: Vector2D, ErrorTolerance: number) -> boolean  --
EqualEqual_Vector4Vector4(A: Vector4, B: Vector4, ErrorTolerance: number) -> boolean
EqualEqual_VectorVector(A: Vector, B: Vector, ErrorTolerance: number) -> boolean  --
EqualExactly_Vector2DVector2D(A: Vector2D, B: Vector2D) -> boolean
EqualExactly_Vector4Vector4(A: Vector4, B: Vector4) -> boolean
EqualExactly_VectorVector(A: Vector, B: Vector) -> boolean  --
Exp(A: number) -> number
FCeil(A: number) -> integer  --
FCeil64(A: number) -> integer
FClamp(Value: number, Min: number, Max: number) -> number  --
FFloor(A: number) -> integer  --
FFloor64(A: number) -> integer
FindClosestPointOnLine(Point: Vector, LineOrigin: Vector, LineDirection: Vector) -> Vector
FindClosestPointOnSegment(Point: Vector, SegmentStart: Vector, SegmentEnd: Vector) -> Vector
FindLookAtRotation(Start: Vector, target: Vector) -> Rotator  --
FindNearestPointsOnLineSegments(Segment1Start: Vector, Segment1End: Vector, Segment2Start: Vector, Segment2End: Vector) -> Segment1Point: Vector, Segment2Point: Vector
FInterpEaseInOut(A: number, B: number, Alpha: number, Exponent: number) -> number  --
FInterpTo(Current: number, target: number, DeltaTime: number, InterpSpeed: number) -> number  --
FInterpTo_Constant(Current: number, target: number, DeltaTime: number, InterpSpeed: number) -> number  --
FixedTurn(InCurrent: number, InDesired: number, InDeltaRate: number) -> number
FloatSpringInterp(Current: number, target: number, SpringState: FloatSpringState, Stiffness: number, CriticalDampingFactor: number, DeltaTime: number, Mass: number) -> number, SpringState: FloatSpringState
FMax(A: number, B: number) -> number  --
FMin(A: number, B: number) -> number  --
FMod(Dividend: number, Divisor: number) -> integer, Remainder: number  --
Fraction(A: number) -> number
FromDays(Days: number) -> Timespan
FromHours(Hours: number) -> Timespan
FromMilliseconds(Milliseconds: number) -> Timespan
FromMinutes(Minutes: number) -> Timespan
FromSeconds(Seconds: number) -> Timespan
FTrunc(A: number) -> integer  --
FTrunc64(A: number) -> integer
FTruncVector(InVector: Vector) -> IntVector
FWrap(Value: number, Min: number, Max: number) -> number
GetAbs2D(A: Vector2D) -> Vector2D
GetAbsMax2D(A: Vector2D) -> number
GetAxes(A: Rotator) -> X: Vector, Y: Vector, Z: Vector  --
GetAzimuthAndElevation(InDirection: Vector, ReferenceFrame: Transform) -> Azimuth: number, Elevation: number
GetDate(A: DateTime) -> DateTime
GetDay(A: DateTime) -> integer
GetDayOfYear(A: DateTime) -> integer
GetDays(A: Timespan) -> integer
GetDirectionUnitVector(From: Vector, To: Vector) -> Vector
GetDuration(A: Timespan) -> Timespan
GetForwardVector(InRot: Rotator) -> Vector  --
GetHour(A: DateTime) -> integer
GetHour12(A: DateTime) -> integer
GetHours(A: Timespan) -> integer
GetMax2D(A: Vector2D) -> number
GetMaxElement(A: Vector) -> number  --
GetMillisecond(A: DateTime) -> integer
GetMilliseconds(A: Timespan) -> integer
GetMin2D(A: Vector2D) -> number
GetMinElement(A: Vector) -> number  --
GetMinute(A: DateTime) -> integer
GetMinutes(A: Timespan) -> integer
GetMonth(A: DateTime) -> integer
GetPI() -> number  --
GetPointDistanceToLine(Point: Vector, LineOrigin: Vector, LineDirection: Vector) -> number
GetPointDistanceToSegment(Point: Vector, SegmentStart: Vector, SegmentEnd: Vector) -> number
GetReflectionVector(Direction: Vector, SurfaceNormal: Vector) -> Vector
GetRightVector(InRot: Rotator) -> Vector  --
GetRotated2D(A: Vector2D, AngleDeg: number) -> Vector2D
GetSecond(A: DateTime) -> integer
GetSeconds(A: Timespan) -> integer
GetSlopeDegreeAngles(MyRightYAxis: Vector, FloorNormal: Vector, UpVector: Vector) -> OutSlopePitchDegreeAngle: number, OutSlopeRollDegreeAngle: number
GetTAU() -> number
GetTimeOfDay(A: DateTime) -> Timespan
GetTotalDays(A: Timespan) -> number
GetTotalHours(A: Timespan) -> number
GetTotalMilliseconds(A: Timespan) -> number
GetTotalMinutes(A: Timespan) -> number
GetTotalSeconds(A: Timespan) -> number  --
GetUpVector(InRot: Rotator) -> Vector  --
GetVectorArrayAverage(Vectors: list of Vector) -> Vector
GetYawPitchFromVector(InVec: Vector) -> Yaw: number, Pitch: number
GetYear(A: DateTime) -> integer
Greater_ByteByte(A: integer, B: integer) -> boolean  --
Greater_DateTimeDateTime(A: DateTime, B: DateTime) -> boolean  --
Greater_FloatFloat(A: number, B: number) -> boolean  --
Greater_Int64Int64(A: integer, B: integer) -> boolean
Greater_IntInt(A: integer, B: integer) -> boolean  --
Greater_TimespanTimespan(A: Timespan, B: Timespan) -> boolean
GreaterEqual_ByteByte(A: integer, B: integer) -> boolean  --
GreaterEqual_DateTimeDateTime(A: DateTime, B: DateTime) -> boolean
GreaterEqual_FloatFloat(A: number, B: number) -> boolean  --
GreaterEqual_Int64Int64(A: integer, B: integer) -> boolean
GreaterEqual_IntInt(A: integer, B: integer) -> boolean  --
GreaterEqual_TimespanTimespan(A: Timespan, B: Timespan) -> boolean
GreaterGreater_VectorRotator(A: Vector, B: Rotator) -> Vector  --
GridSnap_Float(Location: number, GridSize: number) -> number
HSVToRGB(H: number, S: number, V: number, A: number) -> LinearColor  --
HSVToRGB_Vector(HSV: LinearColor) -> RGB: LinearColor
HSVToRGBLinear(HSV: LinearColor) -> LinearColor
Hypotenuse(Width: number, Height: number) -> number
InRange_FloatFloat(Value: number, Min: number, Max: number, InclusiveMin: boolean, InclusiveMax: boolean) -> boolean  --
InRange_Int64Int64(Value: integer, Min: integer, Max: integer, InclusiveMin: boolean, InclusiveMax: boolean) -> boolean
InRange_IntInt(Value: integer, Min: integer, Max: integer, InclusiveMin: boolean, InclusiveMax: boolean) -> boolean  --
IntPoint_Down() -> IntPoint
IntPoint_Left() -> IntPoint
IntPoint_One() -> IntPoint
IntPoint_Right() -> IntPoint
IntPoint_Up() -> IntPoint
IntPoint_Zero() -> IntPoint
InverseTransformDirection(T: Transform, Direction: Vector) -> Vector  --
InverseTransformLocation(T: Transform, Location: Vector) -> Vector  --
InverseTransformRotation(T: Transform, Rotation: Rotator) -> Rotator
InvertTransform(T: Transform) -> Transform  --
IsAfternoon(A: DateTime) -> boolean
IsLeapYear(Year: integer) -> boolean
IsMorning(A: DateTime) -> boolean
IsNearlyZero2D(A: Vector2D, Tolerance: number) -> boolean
IsPointInBox(Point: Vector, BoxOrigin: Vector, BoxExtent: Vector) -> boolean
IsPointInBoxWithTransform(Point: Vector, BoxWorldTransform: Transform, BoxExtent: Vector) -> boolean  --
IsZero2D(A: Vector2D) -> boolean
Lerp(A: number, B: number, Alpha: number) -> number  --
Less_ByteByte(A: integer, B: integer) -> boolean  --
Less_DateTimeDateTime(A: DateTime, B: DateTime) -> boolean
Less_FloatFloat(A: number, B: number) -> boolean  --
Less_Int64Int64(A: integer, B: integer) -> boolean
Less_IntInt(A: integer, B: integer) -> boolean  --
Less_TimespanTimespan(A: Timespan, B: Timespan) -> boolean
LessEqual_ByteByte(A: integer, B: integer) -> boolean  --
LessEqual_DateTimeDateTime(A: DateTime, B: DateTime) -> boolean
LessEqual_FloatFloat(A: number, B: number) -> boolean  --
LessEqual_Int64Int64(A: integer, B: integer) -> boolean
LessEqual_IntInt(A: integer, B: integer) -> boolean  --
LessEqual_TimespanTimespan(A: Timespan, B: Timespan) -> boolean
LessLess_VectorRotator(A: Vector, B: Rotator) -> Vector  --
LinearColor_Black() -> LinearColor
LinearColor_Blue() -> LinearColor
LinearColor_Desaturated(InColor: LinearColor, InDesaturation: number) -> LinearColor
LinearColor_Distance(C1: LinearColor, C2: LinearColor) -> number
LinearColor_GetLuminance(InColor: LinearColor) -> number
LinearColor_GetMax(InColor: LinearColor) -> number
LinearColor_GetMin(InColor: LinearColor) -> number
LinearColor_Gray() -> LinearColor
LinearColor_Green() -> LinearColor
LinearColor_IsNearEqual(A: LinearColor, B: LinearColor, Tolerance: number) -> boolean
LinearColor_Quantize(InColor: LinearColor) -> Color
LinearColor_QuantizeRound(InColor: LinearColor) -> Color
LinearColor_Red() -> LinearColor
LinearColor_Set(InOutColor: LinearColor, InColor: LinearColor) -> InOutColor: LinearColor
LinearColor_SetFromHSV(InOutColor: LinearColor, H: number, S: number, V: number, A: number) -> InOutColor: LinearColor
LinearColor_SetFromPow22(InOutColor: LinearColor, InColor: Color) -> InOutColor: LinearColor
LinearColor_SetFromSRGB(InOutColor: LinearColor, InSRGB: Color) -> InOutColor: LinearColor
LinearColor_SetRandomHue(InOutColor: LinearColor) -> InOutColor: LinearColor
LinearColor_SetRGBA(InOutColor: LinearColor, R: number, G: number, B: number, A: number) -> InOutColor: LinearColor
LinearColor_SetTemperature(InOutColor: LinearColor, InTemperature: number) -> InOutColor: LinearColor
LinearColor_ToNewOpacity(InColor: LinearColor, InOpacity: number) -> LinearColor
LinearColor_ToRGBE(InLinearColor: LinearColor) -> Color
LinearColor_Transparent() -> LinearColor
LinearColor_White() -> LinearColor
LinearColor_Yellow() -> LinearColor
LinearColorLerp(A: LinearColor, B: LinearColor, Alpha: number) -> LinearColor  --
LinearColorLerpUsingHSV(A: LinearColor, B: LinearColor, Alpha: number) -> LinearColor
LinePlaneIntersection(LineStart: Vector, LineEnd: Vector, APlane: Plane) -> boolean, T: number, Intersection: Vector
LinePlaneIntersection_OriginNormal(LineStart: Vector, LineEnd: Vector, PlaneOrigin: Vector, PlaneNormal: Vector) -> boolean, T: number, Intersection: Vector  --
Log(A: number, Base: number) -> number
Loge(A: number) -> number
MakeBox(Min: Vector, Max: Vector) -> Box  --
MakeBox2D(Min: Vector2D, Max: Vector2D) -> Box2D
MakeColor(R: number, G: number, B: number, A: number) -> LinearColor  --
MakeDateTime(Year: integer, Month: integer, Day: integer, Hour: integer, Minute: integer, second: integer, Millisecond: integer) -> DateTime
MakeFrameRate(Numerator: integer, Denominator: integer) -> FrameRate
MakePlaneFromPointAndNormal(Point: Vector, Normal: Vector) -> Plane
MakePulsatingValue(InCurrentTime: number, InPulsesPerSecond: number, InPhase: number) -> number
MakeQualifiedFrameTime(Frame: FrameNumber, FrameRate: FrameRate, SubFrame: number) -> QualifiedFrameTime
MakeRandomStream(InitialSeed: integer) -> RandomStream  --
MakeRelativeTransform(A: Transform, RelativeTo: Transform) -> Transform  --
MakeRotationFromAxes(Forward: Vector, Right: Vector, Up: Vector) -> Rotator  --
MakeRotator(Roll: number, Pitch: number, Yaw: number) -> Rotator  --
MakeRotFromX(X: Vector) -> Rotator
MakeRotFromXY(X: Vector, Y: Vector) -> Rotator  --
MakeRotFromXZ(X: Vector, Z: Vector) -> Rotator  --
MakeRotFromY(Y: Vector) -> Rotator
MakeRotFromYX(Y: Vector, X: Vector) -> Rotator  --
MakeRotFromYZ(Y: Vector, Z: Vector) -> Rotator  --
MakeRotFromZ(Z: Vector) -> Rotator  --
MakeRotFromZX(Z: Vector, X: Vector) -> Rotator  --
MakeRotFromZY(Z: Vector, Y: Vector) -> Rotator  --
MakeTimespan(Days: integer, Hours: integer, Minutes: integer, Seconds: integer, Milliseconds: integer) -> Timespan
MakeTimespan2(Days: integer, Hours: integer, Minutes: integer, Seconds: integer, FractionNano: integer) -> Timespan
MakeTransform(Location: Vector, Rotation: Rotator, Scale: Vector) -> Transform  --
MakeVector(X: number, Y: number, Z: number) -> Vector  --
MakeVector2D(X: number, Y: number) -> Vector2D  --
MakeVector4(X: number, Y: number, Z: number, W: number) -> Vector4  --
MapRangeClamped(Value: number, InRangeA: number, InRangeB: number, OutRangeA: number, OutRangeB: number) -> number  --
MapRangeUnclamped(Value: number, InRangeA: number, InRangeB: number, OutRangeA: number, OutRangeB: number) -> number  --
Matrix_ApplyScale(M: Matrix, Scale: number) -> Matrix
Matrix_ConcatenateTranslation(M: Matrix, Translation: Vector) -> Matrix
Matrix_ContainsNaN(M: Matrix) -> boolean
Matrix_GetColumn(M: Matrix, Column: EMatrixColumns) -> Vector
Matrix_GetDeterminant(M: Matrix) -> number
Matrix_GetFrustumBottomPlane(M: Matrix) -> boolean, OutPlane: Plane
Matrix_GetFrustumFarPlane(M: Matrix) -> boolean, OutPlane: Plane
Matrix_GetFrustumLeftPlane(M: Matrix) -> boolean, OutPlane: Plane
Matrix_GetFrustumNearPlane(M: Matrix) -> boolean, OutPlane: Plane
Matrix_GetFrustumRightPlane(M: Matrix) -> boolean, OutPlane: Plane
Matrix_GetFrustumTopPlane(M: Matrix) -> boolean, OutPlane: Plane
Matrix_GetInverse(M: Matrix) -> Matrix
Matrix_GetMatrixWithoutScale(M: Matrix, Tolerance: number) -> Matrix
Matrix_GetMaximumAxisScale(M: Matrix) -> number
Matrix_GetOrigin(InMatrix: Matrix) -> Vector
Matrix_GetRotator(M: Matrix) -> Rotator
Matrix_GetRotDeterminant(M: Matrix) -> number
Matrix_GetScaledAxes(M: Matrix) -> X: Vector, Y: Vector, Z: Vector
Matrix_GetScaledAxis(M: Matrix, Axis: EAxis) -> Vector
Matrix_GetScaleVector(M: Matrix, Tolerance: number) -> Vector
Matrix_GetTransposeAdjoint(M: Matrix) -> Matrix
Matrix_GetTransposed(M: Matrix) -> Matrix
Matrix_GetUnitAxes(M: Matrix) -> X: Vector, Y: Vector, Z: Vector
Matrix_GetUnitAxis(M: Matrix, Axis: EAxis) -> Vector
Matrix_Identity() -> Matrix
Matrix_InverseTransformPosition(M: Matrix, V: Vector) -> Vector
Matrix_InverseTransformVector(M: Matrix, V: Vector) -> Vector
Matrix_Mirror(M: Matrix, MirrorAxis: EAxis, FlipAxis: EAxis) -> Matrix
Matrix_RemoveScaling(M: Matrix, Tolerance: number) -> M: Matrix
Matrix_RemoveTranslation(M: Matrix) -> Matrix
Matrix_ScaleTranslation(M: Matrix, Scale3D: Vector) -> Matrix
Matrix_SetAxis(M: Matrix, Axis: EAxis, AxisVector: Vector) -> M: Matrix
Matrix_SetColumn(M: Matrix, Column: EMatrixColumns, Value: Vector) -> M: Matrix
Matrix_SetOrigin(M: Matrix, NewOrigin: Vector) -> M: Matrix
Matrix_ToQuat(M: Matrix) -> Quat
Matrix_TransformPosition(M: Matrix, V: Vector) -> Vector4
Matrix_TransformVector(M: Matrix, V: Vector) -> Vector4
Matrix_TransformVector4(M: Matrix, V: Vector4) -> Vector4
Max(A: integer, B: integer) -> integer  --
MaxInt64(A: integer, B: integer) -> integer
MaxOfByteArray(ByteArray: list of integer) -> IndexOfMaxValue: integer, MaxValue: integer
MaxOfFloatArray(FloatArray: list of number) -> IndexOfMaxValue: integer, MaxValue: number  --
MaxOfIntArray(IntArray: list of integer) -> IndexOfMaxValue: integer, MaxValue: integer
Min(A: integer, B: integer) -> integer  --
MinimumAreaRectangle(InVerts: list of Vector, SampleSurfaceNormal: Vector, bDebugDraw: boolean) -> OutRectCenter: Vector, OutRectRotation: Rotator, OutSideLengthX: number, OutSideLengthY: number
MinInt64(A: integer, B: integer) -> integer
MinOfByteArray(ByteArray: list of integer) -> IndexOfMinValue: integer, MinValue: integer
MinOfFloatArray(FloatArray: list of number) -> IndexOfMinValue: integer, MinValue: number  --
MinOfIntArray(IntArray: list of integer) -> IndexOfMinValue: integer, MinValue: integer  --
MirrorVectorByNormal(InVect: Vector, InNormal: Vector) -> Vector
Multiply_ByteByte(A: integer, B: integer) -> integer
Multiply_FloatFloat(A: number, B: number) -> number  --
Multiply_Int64Int64(A: integer, B: integer) -> integer
Multiply_IntFloat(A: integer, B: number) -> number  --
Multiply_IntInt(A: integer, B: integer) -> integer  --
Multiply_IntPointInt(A: IntPoint, B: integer) -> IntPoint
Multiply_IntPointIntPoint(A: IntPoint, B: IntPoint) -> IntPoint
Multiply_LinearColorFloat(A: LinearColor, B: number) -> LinearColor  --
Multiply_LinearColorLinearColor(A: LinearColor, B: LinearColor) -> LinearColor  --
Multiply_MatrixFloat(A: Matrix, B: number) -> Matrix
Multiply_MatrixMatrix(A: Matrix, B: Matrix) -> Matrix
Multiply_QuatQuat(A: Quat, B: Quat) -> Quat
Multiply_RotatorFloat(A: Rotator, B: number) -> Rotator  --
Multiply_RotatorInt(A: Rotator, B: integer) -> Rotator
Multiply_TimespanFloat(A: Timespan, Scalar: number) -> Timespan
Multiply_Vector2DFloat(A: Vector2D, B: number) -> Vector2D  --
Multiply_Vector2DVector2D(A: Vector2D, B: Vector2D) -> Vector2D  --
Multiply_Vector4Vector4(A: Vector4, B: Vector4) -> Vector4
Multiply_VectorFloat(A: Vector, B: number) -> Vector  --
Multiply_VectorInt(A: Vector, B: integer) -> Vector  --
Multiply_VectorVector(A: Vector, B: Vector) -> Vector  --
MultiplyByPi(Value: number) -> number
MultiplyMultiply_FloatFloat(Base: number, Exp: number) -> number  --
NearlyEqual_FloatFloat(A: number, B: number, ErrorTolerance: number) -> boolean  --
NearlyEqual_TransformTransform(A: Transform, B: Transform, LocationTolerance: number, RotationTolerance: number, Scale3DTolerance: number) -> boolean  --
Negated2D(A: Vector2D) -> Vector2D
NegateRotator(A: Rotator) -> Rotator  --
NegateVector(A: Vector) -> Vector  --
Normal(A: Vector, Tolerance: number) -> Vector  --
Normal2D(A: Vector2D) -> Vector2D  --
Normalize2D(A: Vector2D, Tolerance: number) -> A: Vector2D
NormalizeAxis(Angle: number) -> number  --
NormalizedDeltaRotator(A: Rotator, B: Rotator) -> Rotator  --
NormalizeToRange(Value: number, RangeMin: number, RangeMax: number) -> number
NormalSafe2D(A: Vector2D, Tolerance: number) -> Vector2D  --
Not_Int(A: integer) -> integer  --
Not_Int64(A: integer) -> integer
Not_PreBool(A: boolean) -> boolean  --
NotEqual_BoolBool(A: boolean, B: boolean) -> boolean  --
NotEqual_ByteByte(A: integer, B: integer) -> boolean  --
NotEqual_ClassClass(A: class of Object, B: class of Object) -> boolean
NotEqual_DateTimeDateTime(A: DateTime, B: DateTime) -> boolean
NotEqual_FloatFloat(A: number, B: number) -> boolean  --
NotEqual_Int64Int64(A: integer, B: integer) -> boolean
NotEqual_IntInt(A: integer, B: integer) -> boolean  --
NotEqual_IntPointIntPoint(A: IntPoint, B: IntPoint) -> boolean
NotEqual_LinearColorLinearColor(A: LinearColor, B: LinearColor) -> boolean
NotEqual_MatrixMatrix(A: Matrix, B: Matrix, Tolerance: number) -> boolean
NotEqual_NameName(A: name, B: name) -> boolean  --
NotEqual_ObjectObject(A: Object, B: Object) -> boolean  --
NotEqual_QuatQuat(A: Quat, B: Quat, ErrorTolerance: number) -> boolean
NotEqual_RotatorRotator(A: Rotator, B: Rotator, ErrorTolerance: number) -> boolean  --
NotEqual_TimespanTimespan(A: Timespan, B: Timespan) -> boolean
NotEqual_Vector2DVector2D(A: Vector2D, B: Vector2D, ErrorTolerance: number) -> boolean
NotEqual_Vector4Vector4(A: Vector4, B: Vector4, ErrorTolerance: number) -> boolean  --
NotEqual_VectorVector(A: Vector, B: Vector, ErrorTolerance: number) -> boolean  --
NotEqualExactly_Vector2DVector2D(A: Vector2D, B: Vector2D) -> boolean
NotEqualExactly_Vector4Vector4(A: Vector4, B: Vector4) -> boolean
NotEqualExactly_VectorVector(A: Vector, B: Vector) -> boolean
Now() -> DateTime  --
Or_Int64Int64(A: integer, B: integer) -> integer
Or_IntInt(A: integer, B: integer) -> integer  --
Percent_ByteByte(A: integer, B: integer) -> integer  --
Percent_FloatFloat(A: number, B: number) -> number  --
Percent_IntInt(A: integer, B: integer) -> integer  --
PerlinNoise1D(Value: number) -> number
PointsAreCoplanar(Points: list of Vector, Tolerance: number) -> boolean
ProjectPointOnToPlane(Point: Vector, PlaneBase: Vector, PlaneNormal: Vector) -> Vector  --
ProjectVectorOnToPlane(V: Vector, PlaneNormal: Vector) -> Vector  --
ProjectVectorOnToVector(V: Vector, target: Vector) -> Vector
Quat_AngularDistance(A: Quat, B: Quat) -> number
Quat_EnforceShortestArcWith(A: Quat, B: Quat) -> A: Quat
Quat_Euler(Q: Quat) -> Vector
Quat_Exp(Q: Quat) -> Quat
Quat_GetAngle(Q: Quat) -> number
Quat_GetAxisX(Q: Quat) -> Vector
Quat_GetAxisY(Q: Quat) -> Vector
Quat_GetAxisZ(Q: Quat) -> Vector
Quat_GetRotationAxis(Q: Quat) -> Vector
Quat_Identity() -> Quat
Quat_Inversed(Q: Quat) -> Quat
Quat_IsFinite(Q: Quat) -> boolean
Quat_IsIdentity(Q: Quat, Tolerance: number) -> boolean
Quat_IsNonFinite(Q: Quat) -> boolean
Quat_IsNormalized(Q: Quat) -> boolean
Quat_Log(Q: Quat) -> Quat
Quat_MakeFromEuler(Euler: Vector) -> Quat
Quat_Normalize(Q: Quat, Tolerance: number) -> Q: Quat
Quat_Normalized(Q: Quat, Tolerance: number) -> Quat
Quat_RotateVector(Q: Quat, V: Vector) -> Vector
Quat_Rotator(Q: Quat) -> Rotator
Quat_SetComponents(Q: Quat, X: number, Y: number, Z: number, W: number) -> Q: Quat
Quat_SetFromEuler(Q: Quat, Euler: Vector) -> Q: Quat
Quat_Size(Q: Quat) -> number
Quat_SizeSquared(Q: Quat) -> number
Quat_UnrotateVector(Q: Quat, V: Vector) -> Vector
Quat_VectorForward(Q: Quat) -> Vector
Quat_VectorRight(Q: Quat) -> Vector
Quat_VectorUp(Q: Quat) -> Vector
RadiansToDegrees(A: number) -> number  --
RandomBool() -> boolean  --
RandomBoolFromStream(Stream: RandomStream) -> boolean
RandomBoolWithWeight(Weight: number) -> boolean  --
RandomBoolWithWeightFromStream(Weight: number, RandomStream: RandomStream) -> boolean
RandomFloat() -> number  --
RandomFloatFromStream(Stream: RandomStream) -> number
RandomFloatInRange(Min: number, Max: number) -> number  --
RandomFloatInRangeFromStream(Min: number, Max: number, Stream: RandomStream) -> number  --
RandomInteger(Max: integer) -> integer  --
RandomInteger64(Max: integer) -> integer
RandomInteger64InRange(Min: integer, Max: integer) -> integer
RandomIntegerFromStream(Max: integer, Stream: RandomStream) -> integer
RandomIntegerInRange(Min: integer, Max: integer) -> integer  --
RandomIntegerInRangeFromStream(Min: integer, Max: integer, Stream: RandomStream) -> integer
RandomPointInBoundingBox(Origin: Vector, BoxExtent: Vector) -> Vector  --
RandomRotator(bRoll: boolean) -> Rotator
RandomRotatorFromStream(bRoll: boolean, Stream: RandomStream) -> Rotator
RandomUnitVector() -> Vector  --
RandomUnitVectorFromStream(Stream: RandomStream) -> Vector
RandomUnitVectorInConeInDegrees(ConeDir: Vector, ConeHalfAngleInDegrees: number) -> Vector
RandomUnitVectorInConeInDegreesFromStream(ConeDir: Vector, ConeHalfAngleInDegrees: number, Stream: RandomStream) -> Vector
RandomUnitVectorInConeInRadians(ConeDir: Vector, ConeHalfAngleInRadians: number) -> Vector
RandomUnitVectorInConeInRadiansFromStream(ConeDir: Vector, ConeHalfAngleInRadians: number, Stream: RandomStream) -> Vector
RandomUnitVectorInEllipticalConeInDegrees(ConeDir: Vector, MaxYawInDegrees: number, MaxPitchInDegrees: number) -> Vector
RandomUnitVectorInEllipticalConeInDegreesFromStream(ConeDir: Vector, MaxYawInDegrees: number, MaxPitchInDegrees: number, Stream: RandomStream) -> Vector
RandomUnitVectorInEllipticalConeInRadians(ConeDir: Vector, MaxYawInRadians: number, MaxPitchInRadians: number) -> Vector
RandomUnitVectorInEllipticalConeInRadiansFromStream(ConeDir: Vector, MaxYawInRadians: number, MaxPitchInRadians: number, Stream: RandomStream) -> Vector
REase(A: Rotator, B: Rotator, Alpha: number, bShortestPath: boolean, EasingFunc: EEasingFunc, BlendExp: number, Steps: integer) -> Rotator  --
ResetFloatSpringState(SpringState: FloatSpringState) -> SpringState: FloatSpringState
ResetRandomStream(Stream: RandomStream)
ResetVectorSpringState(SpringState: VectorSpringState) -> SpringState: VectorSpringState
RGBLinearToHSV(RGB: LinearColor) -> LinearColor
RGBToHSV(InColor: LinearColor) -> H: number, S: number, V: number, A: number
RGBToHSV_Vector(RGB: LinearColor) -> HSV: LinearColor
RInterpTo(Current: Rotator, target: Rotator, DeltaTime: number, InterpSpeed: number) -> Rotator  --
RInterpTo_Constant(Current: Rotator, target: Rotator, DeltaTime: number, InterpSpeed: number) -> Rotator  --
RLerp(A: Rotator, B: Rotator, Alpha: number, bShortestPath: boolean) -> Rotator  --
RotateAngleAxis(InVect: Vector, AngleDeg: number, Axis: Vector) -> Vector  --
RotatorFromAxisAndAngle(Axis: Vector, Angle: number) -> Rotator  --
Round(A: number) -> integer  --
Round64(A: number) -> integer
SafeDivide(A: number, B: number) -> number
SeedRandomStream(Stream: RandomStream) -> Stream: RandomStream
SelectClass(A: class of Object, B: class of Object, bSelectA: boolean) -> class of Object  --
SelectColor(A: LinearColor, B: LinearColor, bPickA: boolean) -> LinearColor  --
SelectFloat(A: number, B: number, bPickA: boolean) -> number  --
SelectInt(A: integer, B: integer, bPickA: boolean) -> integer  --
SelectObject(A: Object, B: Object, bSelectA: boolean) -> Object
SelectRotator(A: Rotator, B: Rotator, bPickA: boolean) -> Rotator  --
SelectString(A: string, B: string, bPickA: boolean) -> string  --
SelectTransform(A: Transform, B: Transform, bPickA: boolean) -> Transform  --
SelectVector(A: Vector, B: Vector, bPickA: boolean) -> Vector  --
Set2D(A: Vector2D, X: number, Y: number) -> A: Vector2D  --
SetRandomStreamSeed(Stream: RandomStream, NewSeed: integer) -> Stream: RandomStream
SignOfFloat(A: number) -> number
SignOfInteger(A: integer) -> integer
SignOfInteger64(A: integer) -> integer
Sin(A: number) -> number  --
Spherical2DToUnitCartesian(A: Vector2D) -> Vector
Sqrt(A: number) -> number  --
Square(A: number) -> number  --
Subtract_ByteByte(A: integer, B: integer) -> integer  --
Subtract_DateTimeDateTime(A: DateTime, B: DateTime) -> Timespan
Subtract_DateTimeTimespan(A: DateTime, B: Timespan) -> DateTime
Subtract_FloatFloat(A: number, B: number) -> number  --
Subtract_Int64Int64(A: integer, B: integer) -> integer
Subtract_IntInt(A: integer, B: integer) -> integer  --
Subtract_IntPointInt(A: IntPoint, B: integer) -> IntPoint
Subtract_IntPointIntPoint(A: IntPoint, B: IntPoint) -> IntPoint
Subtract_LinearColorLinearColor(A: LinearColor, B: LinearColor) -> LinearColor
Subtract_QuatQuat(A: Quat, B: Quat) -> Quat
Subtract_TimespanTimespan(A: Timespan, B: Timespan) -> Timespan
Subtract_Vector2DFloat(A: Vector2D, B: number) -> Vector2D
Subtract_Vector2DVector2D(A: Vector2D, B: Vector2D) -> Vector2D  --
Subtract_Vector4Vector4(A: Vector4, B: Vector4) -> Vector4
Subtract_VectorFloat(A: Vector, B: number) -> Vector  --
Subtract_VectorInt(A: Vector, B: integer) -> Vector
Subtract_VectorVector(A: Vector, B: Vector) -> Vector  --
Tan(A: number) -> number
TEase(A: Transform, B: Transform, Alpha: number, EasingFunc: EEasingFunc, BlendExp: number, Steps: integer) -> Transform  --
TimespanFromString(TimespanString: string) -> boolean, result: Timespan
TimespanMaxValue() -> Timespan
TimespanMinValue() -> Timespan
TimespanRatio(A: Timespan, B: Timespan) -> number
TimespanZeroValue() -> Timespan
TInterpTo(Current: Transform, target: Transform, DeltaTime: number, InterpSpeed: number) -> Transform
TLerp(A: Transform, B: Transform, Alpha: number, InterpMode: ELerpInterpolationMode) -> Transform  --
Today() -> DateTime
ToDirectionAndLength2D(A: Vector2D) -> OutDir: Vector2D, OutLength: number
ToRounded2D(A: Vector2D) -> Vector2D
ToSign2D(A: Vector2D) -> Vector2D
Transform_Determinant(Transform: Transform) -> number
TransformDirection(T: Transform, Direction: Vector) -> Vector  --
TransformLocation(T: Transform, Location: Vector) -> Vector  --
TransformRotation(T: Transform, Rotation: Rotator) -> Rotator  --
TransformVector4(Matrix: Matrix, Vec4: Vector4) -> Vector4
UtcNow() -> DateTime
VEase(A: Vector, B: Vector, Alpha: number, EasingFunc: EEasingFunc, BlendExp: number, Steps: integer) -> Vector  --
Vector2D_One() -> Vector2D
Vector2D_Unit45Deg() -> Vector2D
Vector2D_Zero() -> Vector2D
Vector2DInterpTo(Current: Vector2D, target: Vector2D, DeltaTime: number, InterpSpeed: number) -> Vector2D  --
Vector2DInterpTo_Constant(Current: Vector2D, target: Vector2D, DeltaTime: number, InterpSpeed: number) -> Vector2D  --
Vector4_Assign(A: Vector4, InVector: Vector4) -> A: Vector4
Vector4_CrossProduct3(A: Vector4, B: Vector4) -> Vector4
Vector4_DotProduct(A: Vector4, B: Vector4) -> number
Vector4_DotProduct3(A: Vector4, B: Vector4) -> number
Vector4_IsNAN(A: Vector4) -> boolean
Vector4_IsNearlyZero3(A: Vector4, Tolerance: number) -> boolean
Vector4_IsNormal3(A: Vector4) -> boolean
Vector4_IsUnit3(A: Vector4, SquaredLenthTolerance: number) -> boolean
Vector4_IsZero(A: Vector4) -> boolean
Vector4_MirrorByVector3(Direction: Vector4, SurfaceNormal: Vector4) -> Vector4
Vector4_Negated(A: Vector4) -> Vector4
Vector4_Normal3(A: Vector4, Tolerance: number) -> Vector4
Vector4_Normalize3(A: Vector4, Tolerance: number) -> A: Vector4
Vector4_NormalUnsafe3(A: Vector4) -> Vector4
Vector4_Set(A: Vector4, X: number, Y: number, Z: number, W: number) -> A: Vector4
Vector4_Size(A: Vector4) -> number
Vector4_Size3(A: Vector4) -> number
Vector4_SizeSquared(A: Vector4) -> number
Vector4_SizeSquared3(A: Vector4) -> number
Vector4_Zero() -> Vector4
Vector_AddBounded(A: Vector, InAddVect: Vector, InRadius: number) -> A: Vector
Vector_Assign(A: Vector, InVector: Vector) -> A: Vector
Vector_Backward() -> Vector
Vector_BoundedToBox(InVect: Vector, InBoxMin: Vector, InBoxMax: Vector) -> Vector
Vector_BoundedToCube(InVect: Vector, InRadius: number) -> Vector
Vector_ClampSize2D(A: Vector, Min: number, Max: number) -> Vector
Vector_ClampSizeMax(A: Vector, Max: number) -> Vector
Vector_ClampSizeMax2D(A: Vector, Max: number) -> Vector
Vector_ComponentMax(A: Vector, B: Vector) -> Vector
Vector_ComponentMin(A: Vector, B: Vector) -> Vector
Vector_CosineAngle2D(A: Vector, B: Vector) -> number
Vector_Distance(v1: Vector, v2: Vector) -> number  --
Vector_Distance2D(v1: Vector, v2: Vector) -> number
Vector_Distance2DSquared(v1: Vector, v2: Vector) -> number
Vector_DistanceSquared(v1: Vector, v2: Vector) -> number  --
Vector_Down() -> Vector  --
Vector_Forward() -> Vector
Vector_GetAbs(A: Vector) -> Vector  --
Vector_GetAbsMax(A: Vector) -> number
Vector_GetAbsMin(A: Vector) -> number
Vector_GetProjection(A: Vector) -> Vector
Vector_GetSignVector(A: Vector) -> Vector
Vector_HeadingAngle(A: Vector) -> number
Vector_IsNAN(A: Vector) -> boolean
Vector_IsNearlyZero(A: Vector, Tolerance: number) -> boolean  --
Vector_IsNormal(A: Vector) -> boolean
Vector_IsUniform(A: Vector, Tolerance: number) -> boolean
Vector_IsUnit(A: Vector, SquaredLenthTolerance: number) -> boolean
Vector_IsZero(A: Vector) -> boolean
Vector_Left() -> Vector
Vector_MirrorByPlane(A: Vector, InPlane: Plane) -> Vector
Vector_Normal2D(A: Vector, Tolerance: number) -> Vector  --
Vector_Normalize(A: Vector, Tolerance: number) -> A: Vector
Vector_NormalUnsafe(A: Vector) -> Vector  --
Vector_One() -> Vector  --
Vector_ProjectOnToNormal(V: Vector, InNormal: Vector) -> Vector
Vector_Reciprocal(A: Vector) -> Vector
Vector_Right() -> Vector
Vector_Set(A: Vector, X: number, Y: number, Z: number) -> A: Vector
Vector_SnappedToGrid(InVect: Vector, InGridSize: number) -> Vector
Vector_ToDegrees(A: Vector) -> Vector
Vector_ToRadians(A: Vector) -> Vector
Vector_UnitCartesianToSpherical(A: Vector) -> Vector2D
Vector_UnwindEuler(A: Vector) -> A: Vector
Vector_Up() -> Vector  --
Vector_Zero() -> Vector
VectorSpringInterp(Current: Vector, target: Vector, SpringState: VectorSpringState, Stiffness: number, CriticalDampingFactor: number, DeltaTime: number, Mass: number) -> Vector, SpringState: VectorSpringState
VInterpTo(Current: Vector, target: Vector, DeltaTime: number, InterpSpeed: number) -> Vector  --
VInterpTo_Constant(Current: Vector, target: Vector, DeltaTime: number, InterpSpeed: number) -> Vector  --
VLerp(A: Vector, B: Vector, Alpha: number) -> Vector  --
VSize(A: Vector) -> number  --
VSize2D(A: Vector2D) -> number  --
VSize2DSquared(A: Vector2D) -> number
VSizeSquared(A: Vector) -> number  --
VSizeXY(A: Vector) -> number  --
VSizeXYSquared(A: Vector) -> number
WeightedMovingAverage_Float(CurrentSample: number, PreviousSample: number, Weight: number) -> number
WeightedMovingAverage_FRotator(CurrentSample: Rotator, PreviousSample: Rotator, Weight: number) -> Rotator
WeightedMovingAverage_FVector(CurrentSample: Vector, PreviousSample: Vector, Weight: number) -> Vector
Wrap(Value: integer, Min: integer, Max: integer) -> integer
Xor_Int64Int64(A: integer, B: integer) -> integer
Xor_IntInt(A: integer, B: integer) -> integer  --
```

Values: [`Box`](../values.md#box), [`Box2D`](../values.md#box2d), [`Color`](../values.md#color), [`DateTime`](../values.md#datetime), [`EAxis`](../values.md#eaxis), [`EEasingFunc`](../values.md#eeasingfunc), [`ELerpInterpolationMode`](../values.md#elerpinterpolationmode), [`EMatrixColumns`](../values.md#ematrixcolumns), [`FloatSpringState`](../values.md#floatspringstate), [`FrameNumber`](../values.md#framenumber), [`FrameRate`](../values.md#framerate), [`IntPoint`](../values.md#intpoint), [`IntVector`](../values.md#intvector), [`LinearColor`](../values.md#linearcolor), [`Matrix`](../values.md#matrix), [`Plane`](../values.md#plane), [`QualifiedFrameTime`](../values.md#qualifiedframetime), [`Quat`](../values.md#quat), [`RandomStream`](../values.md#randomstream), [`Rotator`](../values.md#rotator), [`Timespan`](../values.md#timespan), [`Transform`](../values.md#transform), [`Vector`](../values.md#vector), [`Vector2D`](../values.md#vector2d), [`Vector4`](../values.md#vector4), [`VectorSpringState`](../values.md#vectorspringstate).

## KismetNodeHelperLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.node_helper`. [Explained](../system.md#kismetnodehelperlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetNodeHelperLibrary?application_version=4.27).

```lua
BitIsMarked(Data: integer, Index: integer) -> boolean
ClearAllBits() -> Data: integer  --
ClearBit(Index: integer) -> Data: integer
GetEnumeratorName(Enum: Enum, EnumeratorValue: integer) -> name  --
GetEnumeratorUserFriendlyName(Enum: Enum, EnumeratorValue: integer) -> string  --
GetEnumeratorValueFromIndex(Enum: Enum, EnumeratorIndex: integer) -> integer  --
GetFirstUnmarkedBit(Data: integer, StartIdx: integer, NumBits: integer) -> integer
GetRandomUnmarkedBit(Data: integer, StartIdx: integer, NumBits: integer) -> integer
GetUnmarkedBit(Data: integer, StartIdx: integer, NumBits: integer, bRandom: boolean) -> integer  --
GetValidValue(Enum: Enum, EnumeratorValue: integer) -> integer  --
HasMarkedBit(Data: integer, NumBits: integer) -> boolean
HasUnmarkedBit(Data: integer, NumBits: integer) -> boolean  --
MarkBit(Index: integer) -> Data: integer  --
```

## KismetRenderingLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.rendering`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetRenderingLibrary?application_version=4.27).

```lua
BeginDrawCanvasToRenderTarget(TextureRenderTarget: TextureRenderTarget2D) -> Canvas: Canvas, Size: Vector2D, Context: DrawToRenderTargetContext
BreakSkinWeightInfo(InWeight: SkelMeshSkinWeightInfo) -> Bone0: integer, Weight0: integer, Bone1: integer, Weight1: integer, Bone2: integer, Weight2: integer, Bone3: integer, Weight3: integer
ClearRenderTarget2D(TextureRenderTarget: TextureRenderTarget2D, ClearColor: LinearColor)
ConvertRenderTargetToTexture2DEditorOnly(RenderTarget: TextureRenderTarget2D, Texture: Texture2D)
CreateRenderTarget2D(Width: integer, Height: integer, Format: ETextureRenderTargetFormat, ClearColor: LinearColor, bAutoGenerateMipMaps: boolean) -> TextureRenderTarget2D
CreateRenderTarget2DArray(Width: integer, Height: integer, Slices: integer, Format: ETextureRenderTargetFormat, ClearColor: LinearColor, bAutoGenerateMipMaps: boolean) -> TextureRenderTarget2DArray
CreateRenderTargetVolume(Width: integer, Height: integer, Depth: integer, Format: ETextureRenderTargetFormat, ClearColor: LinearColor, bAutoGenerateMipMaps: boolean) -> TextureRenderTargetVolume
DrawMaterialToRenderTarget(TextureRenderTarget: TextureRenderTarget2D, Material: MaterialInterface)
EndDrawCanvasToRenderTarget(Context: DrawToRenderTargetContext)
ExportRenderTarget(TextureRenderTarget: TextureRenderTarget2D, FilePath: string, Filename: string)
ExportTexture2D(Texture: Texture2D, FilePath: string, Filename: string)
ImportBufferAsTexture2D(Buffer: list of integer) -> Texture2D
ImportFileAsTexture2D(Filename: string) -> Texture2D
MakeSkinWeightInfo(Bone0: integer, Weight0: integer, Bone1: integer, Weight1: integer, Bone2: integer, Weight2: integer, Bone3: integer, Weight3: integer) -> SkelMeshSkinWeightInfo
ReadRenderTargetPixel(TextureRenderTarget: TextureRenderTarget2D, X: integer, Y: integer) -> Color
ReadRenderTargetRawPixel(TextureRenderTarget: TextureRenderTarget2D, X: integer, Y: integer) -> LinearColor
ReadRenderTargetRawUV(TextureRenderTarget: TextureRenderTarget2D, U: number, V: number) -> LinearColor
ReadRenderTargetUV(TextureRenderTarget: TextureRenderTarget2D, U: number, V: number) -> Color
ReleaseRenderTarget2D(TextureRenderTarget: TextureRenderTarget2D)
RenderTargetCreateStaticTexture2DEditorOnly(RenderTarget: TextureRenderTarget2D, Name: string, CompressionSettings: TextureCompressionSettings, MipSettings: TextureMipGenSettings) -> Texture2D
SetCastInsetShadowForAllAttachments(PrimitiveComponent: PrimitiveComponent, bCastInsetShadow: boolean, bLightAttachmentsAsGroup: boolean)
```

Values: [`Color`](../values.md#color), [`DrawToRenderTargetContext`](../values.md#drawtorendertargetcontext), [`ETextureRenderTargetFormat`](../values.md#etexturerendertargetformat), [`LinearColor`](../values.md#linearcolor), [`SkelMeshSkinWeightInfo`](../values.md#skelmeshskinweightinfo), [`TextureCompressionSettings`](../values.md#texturecompressionsettings), [`TextureMipGenSettings`](../values.md#texturemipgensettings), [`Vector2D`](../values.md#vector2d).

## KismetStringLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.string`. [Explained](../text.md#kismetstringlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetStringLibrary?application_version=4.27).

```lua
BuildString_Bool(AppendTo: string, Prefix: string, InBool: boolean, Suffix: string) -> string
BuildString_Color(AppendTo: string, Prefix: string, InColor: LinearColor, Suffix: string) -> string
BuildString_Float(AppendTo: string, Prefix: string, InFloat: number, Suffix: string) -> string
BuildString_Int(AppendTo: string, Prefix: string, inInt: integer, Suffix: string) -> string
BuildString_IntVector(AppendTo: string, Prefix: string, InIntVector: IntVector, Suffix: string) -> string
BuildString_Name(AppendTo: string, Prefix: string, InName: name, Suffix: string) -> string
BuildString_Object(AppendTo: string, Prefix: string, InObj: Object, Suffix: string) -> string
BuildString_Rotator(AppendTo: string, Prefix: string, InRot: Rotator, Suffix: string) -> string
BuildString_Vector(AppendTo: string, Prefix: string, InVector: Vector, Suffix: string) -> string
BuildString_Vector2d(AppendTo: string, Prefix: string, InVector2D: Vector2D, Suffix: string) -> string
Concat_StrStr(A: string, B: string) -> string  --
Contains(SearchIn: string, Substring: string, bUseCase: boolean, bSearchFromEnd: boolean) -> boolean  --
Conv_BoolToString(InBool: boolean) -> string  --
Conv_ByteToString(InByte: integer) -> string  --
Conv_ColorToString(InColor: LinearColor) -> string
Conv_FloatToString(InFloat: number) -> string  --
Conv_IntPointToString(InIntPoint: IntPoint) -> string
Conv_IntToString(inInt: integer) -> string  --
Conv_IntVectorToString(InIntVec: IntVector) -> string
Conv_MatrixToString(InMatrix: Matrix) -> string
Conv_NameToString(InName: name) -> string  --
Conv_ObjectToString(InObj: Object) -> string  --
Conv_RotatorToString(InRot: Rotator) -> string  --
Conv_StringToColor(inString: string) -> OutConvertedColor: LinearColor, OutIsValid: boolean
Conv_StringToFloat(inString: string) -> number  --
Conv_StringToInt(inString: string) -> integer  --
Conv_StringToName(inString: string) -> name  --
Conv_StringToRotator(inString: string) -> OutConvertedRotator: Rotator, OutIsValid: boolean
Conv_StringToVector(inString: string) -> OutConvertedVector: Vector, OutIsValid: boolean
Conv_StringToVector2D(inString: string) -> OutConvertedVector2D: Vector2D, OutIsValid: boolean
Conv_TransformToString(InTrans: Transform) -> string  --
Conv_Vector2dToString(InVec: Vector2D) -> string  --
Conv_VectorToString(InVec: Vector) -> string  --
CullArray(SourceString: string) -> integer, inArray: list of string
EndsWith(SourceString: string, InSuffix: string, SearchCase: ESearchCase) -> boolean  --
EqualEqual_StriStri(A: string, B: string) -> boolean  --
EqualEqual_StrStr(A: string, B: string) -> boolean  --
FindSubstring(SearchIn: string, Substring: string, bUseCase: boolean, bSearchFromEnd: boolean, StartPosition: integer) -> integer  --
GetCharacterArrayFromString(SourceString: string) -> list of string  --
GetCharacterAsNumber(SourceString: string, Index: integer) -> integer
GetSubstring(SourceString: string, StartIndex: integer, Length: integer) -> string
IsEmpty(inString: string) -> boolean  --
IsNumeric(SourceString: string) -> boolean  --
JoinStringArray(SourceArray: list of string, Separator: string) -> string
Left(SourceString: string, Count: integer) -> string  --
LeftChop(SourceString: string, Count: integer) -> string  --
LeftPad(SourceString: string, ChCount: integer) -> string  --
Len(S: string) -> integer  --
MatchesWildcard(SourceString: string, Wildcard: string, SearchCase: ESearchCase) -> boolean  --
Mid(SourceString: string, Start: integer, Count: integer) -> string  --
NotEqual_StriStri(A: string, B: string) -> boolean  --
NotEqual_StrStr(A: string, B: string) -> boolean  --
ParseIntoArray(SourceString: string, Delimiter: string, CullEmptyStrings: boolean) -> list of string  --
Replace(SourceString: string, From: string, To: string, SearchCase: ESearchCase) -> string  --
ReplaceInline(SourceString: string, SearchText: string, ReplacementText: string, SearchCase: ESearchCase) -> integer, SourceString: string
reverse(SourceString: string) -> string
Right(SourceString: string, Count: integer) -> string  --
RightChop(SourceString: string, Count: integer) -> string  --
RightPad(SourceString: string, ChCount: integer) -> string
Split(SourceString: string, InStr: string, SearchCase: ESearchCase, SearchDir: ESearchDir) -> boolean, LeftS: string, RightS: string  --
StartsWith(SourceString: string, InPrefix: string, SearchCase: ESearchCase) -> boolean  --
TimeSecondsToString(InSeconds: number) -> string
ToLower(SourceString: string) -> string
ToUpper(SourceString: string) -> string
Trim(SourceString: string) -> string
TrimTrailing(SourceString: string) -> string
```

Values: [`ESearchCase`](../values.md#esearchcase), [`ESearchDir`](../values.md#esearchdir), [`IntPoint`](../values.md#intpoint), [`IntVector`](../values.md#intvector), [`LinearColor`](../values.md#linearcolor), [`Matrix`](../values.md#matrix), [`Rotator`](../values.md#rotator), [`Transform`](../values.md#transform), [`Vector`](../values.md#vector), [`Vector2D`](../values.md#vector2d).

## KismetStringTableLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.string_table`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetStringTableLibrary?application_version=4.27).

```lua
GetKeysFromStringTable(tableID: name) -> list of string
GetMetaDataIdsFromStringTableEntry(tableID: name, Key: string) -> list of name
GetRegisteredStringTables() -> list of name
GetTableEntryMetaData(tableID: name, Key: string, MetaDataId: name) -> string
GetTableEntrySourceString(tableID: name, Key: string) -> string
GetTableNamespace(tableID: name) -> string
IsRegisteredTableEntry(tableID: name, Key: string) -> boolean
IsRegisteredTableId(tableID: name) -> boolean
```

## KismetSystemLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.system`. [Explained](../collision.md#kismetsystemlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetSystemLibrary?application_version=4.27).

```lua
AddFloatHistorySample(Value: number, FloatHistory: DebugFloatHistory) -> DebugFloatHistory
BeginTransaction(Context: string, Description: text, PrimaryObject: Object) -> integer  --
BoxOverlapActors(BoxPos: Vector, BoxExtent: Vector, ObjectTypes: list of EObjectTypeQuery, ActorClassFilter: class of Object, ActorsToIgnore: list of Actor) -> boolean, OutActors: list of Actor
BoxOverlapComponents(BoxPos: Vector, Extent: Vector, ObjectTypes: list of EObjectTypeQuery, ComponentClassFilter: class of Object, ActorsToIgnore: list of Actor) -> boolean, OutComponents: list of PrimitiveComponent
BoxTraceMulti(Start: Vector, End: Vector, HalfSize: Vector, Orientation: Rotator, TraceChannel: ETraceTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHits: list of HitResult  --
BoxTraceMultiByProfile(Start: Vector, End: Vector, HalfSize: Vector, Orientation: Rotator, ProfileName: name, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHits: list of HitResult
BoxTraceMultiForObjects(Start: Vector, End: Vector, HalfSize: Vector, Orientation: Rotator, ObjectTypes: list of EObjectTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHits: list of HitResult  --
BoxTraceSingle(Start: Vector, End: Vector, HalfSize: Vector, Orientation: Rotator, TraceChannel: ETraceTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHit: HitResult  --
BoxTraceSingleByProfile(Start: Vector, End: Vector, HalfSize: Vector, Orientation: Rotator, ProfileName: name, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHit: HitResult  --
BoxTraceSingleForObjects(Start: Vector, End: Vector, HalfSize: Vector, Orientation: Rotator, ObjectTypes: list of EObjectTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHit: HitResult  --
BreakSoftClassPath(InSoftClassPath: SoftClassPath) -> PathString: string
BreakSoftObjectPath(InSoftObjectPath: SoftObjectPath) -> PathString: string
CancelTransaction(Index: integer)
CanLaunchURL(URL: string) -> boolean
CapsuleOverlapActors(CapsulePos: Vector, Radius: number, HalfHeight: number, ObjectTypes: list of EObjectTypeQuery, ActorClassFilter: class of Object, ActorsToIgnore: list of Actor) -> boolean, OutActors: list of Actor
CapsuleOverlapComponents(CapsulePos: Vector, Radius: number, HalfHeight: number, ObjectTypes: list of EObjectTypeQuery, ComponentClassFilter: class of Object, ActorsToIgnore: list of Actor) -> boolean, OutComponents: list of PrimitiveComponent
CapsuleTraceMulti(Start: Vector, End: Vector, Radius: number, HalfHeight: number, TraceChannel: ETraceTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHits: list of HitResult
CapsuleTraceMultiByProfile(Start: Vector, End: Vector, Radius: number, HalfHeight: number, ProfileName: name, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHits: list of HitResult
CapsuleTraceMultiForObjects(Start: Vector, End: Vector, Radius: number, HalfHeight: number, ObjectTypes: list of EObjectTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHits: list of HitResult  --
CapsuleTraceSingle(Start: Vector, End: Vector, Radius: number, HalfHeight: number, TraceChannel: ETraceTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHit: HitResult  --
CapsuleTraceSingleByProfile(Start: Vector, End: Vector, Radius: number, HalfHeight: number, ProfileName: name, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHit: HitResult
CapsuleTraceSingleForObjects(Start: Vector, End: Vector, Radius: number, HalfHeight: number, ObjectTypes: list of EObjectTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHit: HitResult  --
CollectGarbage()
ComponentOverlapActors(Component: PrimitiveComponent, ComponentTransform: Transform, ObjectTypes: list of EObjectTypeQuery, ActorClassFilter: class of Object, ActorsToIgnore: list of Actor) -> boolean, OutActors: list of Actor
ComponentOverlapComponents(Component: PrimitiveComponent, ComponentTransform: Transform, ObjectTypes: list of EObjectTypeQuery, ComponentClassFilter: class of Object, ActorsToIgnore: list of Actor) -> boolean, OutComponents: list of PrimitiveComponent
ControlScreensaver(bAllowScreenSaver: boolean)
Conv_ClassToSoftClassReference(Class: class of Object) -> class of Object
Conv_InterfaceToObject(Interface: Interface) -> Object  --
Conv_ObjectToSoftObjectReference(Object: Object) -> Object
Conv_PrimaryAssetIdToString(PrimaryAssetId: PrimaryAssetId) -> string
Conv_PrimaryAssetTypeToString(PrimaryAssetType: PrimaryAssetType) -> string
Conv_SoftClassPathToSoftClassRef(SoftClassPath: SoftClassPath) -> class of Object
Conv_SoftClassReferenceToClass(SoftClass: class of Object) -> class of Object  --
Conv_SoftClassReferenceToString(SoftClassReference: class of Object) -> string  --
Conv_SoftObjectReferenceToObject(SoftObject: Object) -> Object  --
Conv_SoftObjectReferenceToString(SoftObjectReference: Object) -> string  --
Conv_SoftObjPathToSoftObjRef(SoftObjectPath: SoftObjectPath) -> Object
ConvertToAbsolutePath(Filename: string) -> string
ConvertToRelativePath(Filename: string) -> string
CreateCopyForUndoBuffer(ObjectToModify: Object)
Delay(Duration: number, LatentInfo: LatentActionInfo)  --
DoesImplementInterface(TestObject: Object, Interface: class of Interface) -> boolean
DrawDebugArrow(LineStart: Vector, LineEnd: Vector, ArrowSize: number, LineColor: LinearColor, Duration: number, Thickness: number)
DrawDebugBox(Center: Vector, Extent: Vector, LineColor: LinearColor, Rotation: Rotator, Duration: number, Thickness: number)  --
DrawDebugCamera(CameraActor: CameraActor, CameraColor: LinearColor, Duration: number)
DrawDebugCapsule(Center: Vector, HalfHeight: number, Radius: number, Rotation: Rotator, LineColor: LinearColor, Duration: number, Thickness: number)  --
DrawDebugCircle(Center: Vector, Radius: number, NumSegments: integer, LineColor: LinearColor, Duration: number, Thickness: number, YAxis: Vector, ZAxis: Vector, bDrawAxis: boolean)
DrawDebugCone(Origin: Vector, Direction: Vector, Length: number, AngleWidth: number, AngleHeight: number, NumSides: integer, LineColor: LinearColor, Duration: number, Thickness: number)
DrawDebugConeInDegrees(Origin: Vector, Direction: Vector, Length: number, AngleWidth: number, AngleHeight: number, NumSides: integer, LineColor: LinearColor, Duration: number, Thickness: number)
DrawDebugCoordinateSystem(AxisLoc: Vector, AxisRot: Rotator, Scale: number, Duration: number, Thickness: number)
DrawDebugCylinder(Start: Vector, End: Vector, Radius: number, Segments: integer, LineColor: LinearColor, Duration: number, Thickness: number)  --
DrawDebugFloatHistoryLocation(FloatHistory: DebugFloatHistory, DrawLocation: Vector, DrawSize: Vector2D, DrawColor: LinearColor, Duration: number)
DrawDebugFloatHistoryTransform(FloatHistory: DebugFloatHistory, DrawTransform: Transform, DrawSize: Vector2D, DrawColor: LinearColor, Duration: number)
DrawDebugFrustum(FrustumTransform: Transform, FrustumColor: LinearColor, Duration: number, Thickness: number)
DrawDebugLine(LineStart: Vector, LineEnd: Vector, LineColor: LinearColor, Duration: number, Thickness: number)  --
DrawDebugPlane(PlaneCoordinates: Plane, Location: Vector, Size: number, PlaneColor: LinearColor, Duration: number)
DrawDebugPoint(Position: Vector, Size: number, PointColor: LinearColor, Duration: number)
DrawDebugSphere(Center: Vector, Radius: number, Segments: integer, LineColor: LinearColor, Duration: number, Thickness: number)  --
DrawDebugString(TextLocation: Vector, Text: string, TestBaseActor: Actor, TextColor: LinearColor, Duration: number)  --
EndTransaction() -> integer  --
EqualEqual_PrimaryAssetId(A: PrimaryAssetId, B: PrimaryAssetId) -> boolean
EqualEqual_PrimaryAssetType(A: PrimaryAssetType, B: PrimaryAssetType) -> boolean
EqualEqual_SoftClassReference(A: class of Object, B: class of Object) -> boolean  --
EqualEqual_SoftObjectReference(A: Object, B: Object) -> boolean
ExecuteConsoleCommand(Command: string, SpecificPlayer: PlayerController)  --
FlushDebugStrings()
FlushPersistentDebugLines()
ForceCloseAdBanner()
GetActorBounds(Actor: Actor) -> Origin: Vector, BoxExtent: Vector
GetActorListFromComponentList(ComponentList: list of PrimitiveComponent, ActorClassFilter: class of Object) -> OutActorList: list of Actor
GetAdIDCount() -> integer
GetClassDisplayName(Class: class of Object) -> string  --
GetClassFromPrimaryAssetId(PrimaryAssetId: PrimaryAssetId) -> class of Object
GetCommandLine() -> string
GetComponentBounds(Component: SceneComponent) -> Origin: Vector, BoxExtent: Vector, SphereRadius: number
GetConsoleVariableBoolValue(VariableName: string) -> boolean
GetConsoleVariableFloatValue(VariableName: string) -> number  --
GetConsoleVariableIntValue(VariableName: string) -> integer  --
GetConvenientWindowedResolutions() -> boolean, Resolutions: list of IntPoint
GetCurrentBundleState(PrimaryAssetId: PrimaryAssetId, bForceCurrentState: boolean) -> boolean, OutBundles: list of name
GetDefaultLanguage() -> string
GetDefaultLocale() -> string
GetDeviceId() -> string
GetDisplayName(Object: Object) -> string  --
GetEngineVersion() -> string
GetFrameCount() -> integer  --
GetGameBundleId() -> string
GetGameName() -> string
GetGamepadButtonGlyph(ButtonKey: string, ControllerIndex: integer) -> Texture2D
GetGamepadControllerName(ControllerId: integer) -> string
GetGameTimeInSeconds() -> number  --
GetLocalCurrencyCode() -> string
GetLocalCurrencySymbol() -> string
GetMinYResolutionFor3DView() -> integer
GetMinYResolutionForUI() -> integer
GetObjectFromPrimaryAssetId(PrimaryAssetId: PrimaryAssetId) -> Object
GetObjectName(Object: Object) -> string  --
GetOuterObject(Object: Object) -> Object
GetPathName(Object: Object) -> string
GetPlatformUserDir() -> string
GetPlatformUserName() -> string
GetPreferredLanguages() -> list of string
GetPrimaryAssetIdFromClass(Class: class of Object) -> PrimaryAssetId
GetPrimaryAssetIdFromObject(Object: Object) -> PrimaryAssetId
GetPrimaryAssetIdFromSoftClassReference(SoftClassReference: class of Object) -> PrimaryAssetId
GetPrimaryAssetIdFromSoftObjectReference(SoftObjectReference: Object) -> PrimaryAssetId
GetPrimaryAssetIdList(PrimaryAssetType: PrimaryAssetType) -> OutPrimaryAssetIdList: list of PrimaryAssetId
GetPrimaryAssetsWithBundleState(RequiredBundles: list of name, ExcludedBundles: list of name, ValidTypes: list of PrimaryAssetType, bForceCurrentState: boolean) -> OutPrimaryAssetIdList: list of PrimaryAssetId
GetProjectContentDirectory() -> string
GetProjectDirectory() -> string
GetProjectSavedDirectory() -> string  --
GetRenderingDetailMode() -> integer
GetRenderingMaterialQualityLevel() -> integer
GetSoftClassReferenceFromPrimaryAssetId(PrimaryAssetId: PrimaryAssetId) -> class of Object
GetSoftObjectReferenceFromPrimaryAssetId(PrimaryAssetId: PrimaryAssetId) -> Object
GetSupportedFullscreenResolutions() -> boolean, Resolutions: list of IntPoint
GetSystemPath(Object: Object) -> string
GetUniqueDeviceId() -> string
GetVolumeButtonsHandledBySystem() -> boolean
HideAdBanner()
IsControllerAssignedToGamepad(ControllerId: integer) -> boolean
IsDedicatedServer() -> boolean
IsInterstitialAdAvailable() -> boolean
IsInterstitialAdRequested() -> boolean
IsLoggedIn(SpecificPlayer: PlayerController) -> boolean
IsPackagedForDistribution() -> boolean
IsScreensaverEnabled() -> boolean
IsServer() -> boolean
IsSplitScreen() -> boolean
IsStandalone() -> boolean
IsUnattended() -> boolean
IsValid(Object: Object) -> boolean  --
IsValidClass(Class: class of Object) -> boolean  --
IsValidPrimaryAssetId(PrimaryAssetId: PrimaryAssetId) -> boolean  --
IsValidPrimaryAssetType(PrimaryAssetType: PrimaryAssetType) -> boolean
IsValidSoftClassReference(SoftClassReference: class of Object) -> boolean  --
IsValidSoftObjectReference(SoftObjectReference: Object) -> boolean  --
K2_ClearAndInvalidateTimerHandle(Handle: TimerHandle) -> Handle: TimerHandle
K2_ClearTimer(Object: Object, FunctionName: string)
K2_ClearTimerDelegate(Delegate: function)
K2_ClearTimerHandle(Handle: TimerHandle)
K2_GetTimerElapsedTime(Object: Object, FunctionName: string) -> number
K2_GetTimerElapsedTimeDelegate(Delegate: function) -> number
K2_GetTimerElapsedTimeHandle(Handle: TimerHandle) -> number
K2_GetTimerRemainingTime(Object: Object, FunctionName: string) -> number
K2_GetTimerRemainingTimeDelegate(Delegate: function) -> number
K2_GetTimerRemainingTimeHandle(Handle: TimerHandle) -> number
K2_InvalidateTimerHandle(Handle: TimerHandle) -> TimerHandle, Handle: TimerHandle
K2_IsTimerActive(Object: Object, FunctionName: string) -> boolean
K2_IsTimerActiveDelegate(Delegate: function) -> boolean
K2_IsTimerActiveHandle(Handle: TimerHandle) -> boolean
K2_IsTimerPaused(Object: Object, FunctionName: string) -> boolean
K2_IsTimerPausedDelegate(Delegate: function) -> boolean
K2_IsTimerPausedHandle(Handle: TimerHandle) -> boolean
K2_IsValidTimerHandle(Handle: TimerHandle) -> boolean
K2_PauseTimer(Object: Object, FunctionName: string)
K2_PauseTimerDelegate(Delegate: function)
K2_PauseTimerHandle(Handle: TimerHandle)
K2_SetTimer(Object: Object, FunctionName: string, Time: number, bLooping: boolean, InitialStartDelay: number, InitialStartDelayVariance: number) -> TimerHandle
K2_SetTimerDelegate(Delegate: function, Time: number, bLooping: boolean, InitialStartDelay: number, InitialStartDelayVariance: number) -> TimerHandle  --
K2_TimerExists(Object: Object, FunctionName: string) -> boolean
K2_TimerExistsDelegate(Delegate: function) -> boolean
K2_TimerExistsHandle(Handle: TimerHandle) -> boolean
K2_UnPauseTimer(Object: Object, FunctionName: string)
K2_UnPauseTimerDelegate(Delegate: function)
K2_UnPauseTimerHandle(Handle: TimerHandle)
LaunchURL(URL: string)
LineTraceMulti(Start: Vector, End: Vector, TraceChannel: ETraceTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHits: list of HitResult  --
LineTraceMultiByProfile(Start: Vector, End: Vector, ProfileName: name, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHits: list of HitResult
LineTraceMultiForObjects(Start: Vector, End: Vector, ObjectTypes: list of EObjectTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHits: list of HitResult  --
LineTraceSingle(Start: Vector, End: Vector, TraceChannel: ETraceTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHit: HitResult  --
LineTraceSingleByProfile(Start: Vector, End: Vector, ProfileName: name, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHit: HitResult  --
LineTraceSingleForObjects(Start: Vector, End: Vector, ObjectTypes: list of EObjectTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHit: HitResult  --
LoadAsset(Asset: Object, OnLoaded: function, LatentInfo: LatentActionInfo)  --
LoadAsset_Blocking(Asset: Object) -> Object  --
LoadAssetClass(AssetClass: class of Object, OnLoaded: function, LatentInfo: LatentActionInfo)  --
LoadClassAsset_Blocking(AssetClass: class of Object) -> class of Object  --
LoadInterstitialAd(AdIdIndex: integer)
MakeLiteralBool(Value: boolean) -> boolean  --
MakeLiteralByte(Value: integer) -> integer  --
MakeLiteralFloat(Value: number) -> number  --
MakeLiteralInt(Value: integer) -> integer  --
MakeLiteralName(Value: name) -> name  --
MakeLiteralString(Value: string) -> string  --
MakeLiteralText(Value: text) -> text  --
MakeSoftClassPath(PathString: string) -> SoftClassPath
MakeSoftObjectPath(PathString: string) -> SoftObjectPath
MoveComponentTo(Component: SceneComponent, TargetRelativeLocation: Vector, TargetRelativeRotation: Rotator, bEaseOut: boolean, bEaseIn: boolean, OverTime: number, bForceShortestRotationPath: boolean, MoveAction: EMoveComponentAction, LatentInfo: LatentActionInfo)
NormalizeFilename(InFilename: string) -> string
NotEqual_PrimaryAssetId(A: PrimaryAssetId, B: PrimaryAssetId) -> boolean
NotEqual_PrimaryAssetType(A: PrimaryAssetType, B: PrimaryAssetType) -> boolean
NotEqual_SoftClassReference(A: class of Object, B: class of Object) -> boolean
NotEqual_SoftObjectReference(A: Object, B: Object) -> boolean
OnAssetClassLoaded__DelegateSignature(Loaded: class of Object)
OnAssetLoaded__DelegateSignature(Loaded: Object)
ParseCommandLine(InCmdLine: string) -> OutTokens: list of string, OutSwitches: list of string, OutParams: map of string to string
ParseParam(inString: string, InParam: string) -> boolean
ParseParamValue(inString: string, InParam: string) -> boolean, OutValue: string
PrintString(inString: string, bPrintToScreen: boolean, bPrintToLog: boolean, TextColor: LinearColor, Duration: number)  --
PrintText(InText: text, bPrintToScreen: boolean, bPrintToLog: boolean, TextColor: LinearColor, Duration: number)  --
PrintWarning(inString: string)  --
QuitGame(SpecificPlayer: PlayerController, QuitPreference: EQuitPreference, bIgnorePlatformRestrictions: boolean)  --
RegisterForRemoteNotifications()
ResetGamepadAssignments()
ResetGamepadAssignmentToController(ControllerId: integer)
RetriggerableDelay(Duration: number, LatentInfo: LatentActionInfo)  --
SetBoolPropertyByName(Object: Object, PropertyName: name, Value: boolean)  --
SetBytePropertyByName(Object: Object, PropertyName: name, Value: integer)  --
SetClassPropertyByName(Object: Object, PropertyName: name, Value: class of Object)  --
SetCollisionProfileNameProperty(Object: Object, PropertyName: name, Value: CollisionProfileName)
SetColorPropertyByName(Object: Object, PropertyName: name, Value: Color)
SetFieldPathPropertyByName(Object: Object, PropertyName: name, Value: FieldPath)
SetFloatPropertyByName(Object: Object, PropertyName: name, Value: number)  --
SetGamepadsBlockDeviceFeedback(bBlock: boolean)
SetInt64PropertyByName(Object: Object, PropertyName: name, Value: integer)
SetInterfacePropertyByName(Object: Object, PropertyName: name, Value: Interface)  --
SetIntPropertyByName(Object: Object, PropertyName: name, Value: integer)  --
SetLinearColorPropertyByName(Object: Object, PropertyName: name, Value: LinearColor)
SetNamePropertyByName(Object: Object, PropertyName: name, Value: name)  --
SetObjectPropertyByName(Object: Object, PropertyName: name, Value: Object)  --
SetRotatorPropertyByName(Object: Object, PropertyName: name, Value: Rotator)  --
SetSoftClassPropertyByName(Object: Object, PropertyName: name, Value: class of Object)
SetSoftObjectPropertyByName(Object: Object, PropertyName: name, Value: Object)
SetStringPropertyByName(Object: Object, PropertyName: name, Value: string)  --
SetStructurePropertyByName(Object: Object, PropertyName: name, Value: GenericStruct)  --
SetSuppressViewportTransitionMessage(bState: boolean)
SetTextPropertyByName(Object: Object, PropertyName: name, Value: text)  --
SetTransformPropertyByName(Object: Object, PropertyName: name, Value: Transform)  --
SetUserActivity(UserActivity: UserActivity)
SetVectorPropertyByName(Object: Object, PropertyName: name, Value: Vector)  --
SetVolumeButtonsHandledBySystem(bEnabled: boolean)
SetWindowTitle(Title: text)
ShowAdBanner(AdIdIndex: integer, bShowOnBottomOfScreen: boolean)
ShowInterstitialAd()
ShowPlatformSpecificAchievementsScreen(SpecificPlayer: PlayerController)
ShowPlatformSpecificLeaderboardScreen(CategoryName: string)
SnapshotObject(Object: Object)
SphereOverlapActors(SpherePos: Vector, SphereRadius: number, ObjectTypes: list of EObjectTypeQuery, ActorClassFilter: class of Object, ActorsToIgnore: list of Actor) -> boolean, OutActors: list of Actor
SphereOverlapComponents(SpherePos: Vector, SphereRadius: number, ObjectTypes: list of EObjectTypeQuery, ComponentClassFilter: class of Object, ActorsToIgnore: list of Actor) -> boolean, OutComponents: list of PrimitiveComponent
SphereTraceMulti(Start: Vector, End: Vector, Radius: number, TraceChannel: ETraceTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHits: list of HitResult  --
SphereTraceMultiByProfile(Start: Vector, End: Vector, Radius: number, ProfileName: name, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHits: list of HitResult
SphereTraceMultiForObjects(Start: Vector, End: Vector, Radius: number, ObjectTypes: list of EObjectTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHits: list of HitResult  --
SphereTraceSingle(Start: Vector, End: Vector, Radius: number, TraceChannel: ETraceTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHit: HitResult  --
SphereTraceSingleByProfile(Start: Vector, End: Vector, Radius: number, ProfileName: name, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHit: HitResult
SphereTraceSingleForObjects(Start: Vector, End: Vector, Radius: number, ObjectTypes: list of EObjectTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHit: HitResult  --
StackTrace()
TransactObject(Object: Object)  --
UnloadPrimaryAsset(PrimaryAssetId: PrimaryAssetId)  --
UnloadPrimaryAssetList(PrimaryAssetIdList: list of PrimaryAssetId)  --
UnregisterForRemoteNotifications()
```

Values: [`CollisionProfileName`](../values.md#collisionprofilename), [`Color`](../values.md#color), [`DebugFloatHistory`](../values.md#debugfloathistory), [`EDrawDebugTrace`](../values.md#edrawdebugtrace), [`EMoveComponentAction`](../values.md#emovecomponentaction), [`EObjectTypeQuery`](../values.md#eobjecttypequery), [`EQuitPreference`](../values.md#equitpreference), [`ETraceTypeQuery`](../values.md#etracetypequery), [`GenericStruct`](../values.md#genericstruct), [`HitResult`](../values.md#hitresult), [`IntPoint`](../values.md#intpoint), [`LatentActionInfo`](../values.md#latentactioninfo), [`LinearColor`](../values.md#linearcolor), [`Plane`](../values.md#plane), [`PrimaryAssetId`](../values.md#primaryassetid), [`PrimaryAssetType`](../values.md#primaryassettype), [`Rotator`](../values.md#rotator), [`SoftClassPath`](../values.md#softclasspath), [`SoftObjectPath`](../values.md#softobjectpath), [`TimerHandle`](../values.md#timerhandle), [`Transform`](../values.md#transform), [`UserActivity`](../values.md#useractivity), [`Vector`](../values.md#vector), [`Vector2D`](../values.md#vector2d).

## KismetTextLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.text`. [Explained](../text.md#kismettextlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetTextLibrary?application_version=4.27).

```lua
AsCurrency_Float(Value: number, RoundingMode: ERoundingMode, bAlwaysSign: boolean, bUseGrouping: boolean, MinimumIntegralDigits: integer, MaximumIntegralDigits: integer, MinimumFractionalDigits: integer, MaximumFractionalDigits: integer, CurrencyCode: string) -> text
AsCurrency_Integer(Value: integer, RoundingMode: ERoundingMode, bAlwaysSign: boolean, bUseGrouping: boolean, MinimumIntegralDigits: integer, MaximumIntegralDigits: integer, MinimumFractionalDigits: integer, MaximumFractionalDigits: integer, CurrencyCode: string) -> text
AsCurrencyBase(BaseValue: integer, CurrencyCode: string) -> text
AsDate_DateTime(InDateTime: DateTime) -> text
AsDateTime_DateTime(In: DateTime) -> text
AsPercent_Float(Value: number, RoundingMode: ERoundingMode, bAlwaysSign: boolean, bUseGrouping: boolean, MinimumIntegralDigits: integer, MaximumIntegralDigits: integer, MinimumFractionalDigits: integer, MaximumFractionalDigits: integer) -> text
AsTime_DateTime(In: DateTime) -> text
AsTimespan_Timespan(InTimespan: Timespan) -> text
AsTimeZoneDate_DateTime(InDateTime: DateTime, InTimeZone: string) -> text
AsTimeZoneDateTime_DateTime(InDateTime: DateTime, InTimeZone: string) -> text
AsTimeZoneTime_DateTime(InDateTime: DateTime, InTimeZone: string) -> text
Conv_BoolToText(InBool: boolean) -> text
Conv_ByteToText(Value: integer) -> text  --
Conv_ColorToText(InColor: LinearColor) -> text
Conv_FloatToText(Value: number, RoundingMode: ERoundingMode, bAlwaysSign: boolean, bUseGrouping: boolean, MinimumIntegralDigits: integer, MaximumIntegralDigits: integer, MinimumFractionalDigits: integer, MaximumFractionalDigits: integer) -> text  --
Conv_Int64ToText(Value: integer, bAlwaysSign: boolean, bUseGrouping: boolean, MinimumIntegralDigits: integer, MaximumIntegralDigits: integer) -> text  --
Conv_IntToText(Value: integer, bAlwaysSign: boolean, bUseGrouping: boolean, MinimumIntegralDigits: integer, MaximumIntegralDigits: integer) -> text  --
Conv_NameToText(InName: name) -> text  --
Conv_ObjectToText(InObj: Object) -> text
Conv_RotatorToText(InRot: Rotator) -> text
Conv_StringToText(inString: string) -> text  --
Conv_TextToString(InText: text) -> string  --
Conv_TransformToText(InTrans: Transform) -> text
Conv_Vector2dToText(InVec: Vector2D) -> text
Conv_VectorToText(InVec: Vector) -> text
EqualEqual_IgnoreCase_TextText(A: text, B: text) -> boolean
EqualEqual_TextText(A: text, B: text) -> boolean  --
FindTextInLocalizationTable(Namespace: string, Key: string) -> boolean, OutText: text
Format(InPattern: text, InArgs: list of FormatArgumentData) -> text
GetEmptyText() -> text
IsPolyglotDataValid(PolyglotData: PolyglotTextData) -> IsValid: boolean, ErrorMessage: text
NotEqual_IgnoreCase_TextText(A: text, B: text) -> boolean
NotEqual_TextText(A: text, B: text) -> boolean  --
PolyglotDataToText(PolyglotData: PolyglotTextData) -> text
StringTableIdAndKeyFromText(Text: text) -> boolean, OutTableId: name, OutKey: string
TextFromStringTable(tableID: name, Key: string) -> text
TextIsCultureInvariant(InText: text) -> boolean
TextIsEmpty(InText: text) -> boolean  --
TextIsFromStringTable(Text: text) -> boolean
TextIsTransient(InText: text) -> boolean
TextToLower(InText: text) -> text
TextToUpper(InText: text) -> text
TextTrimPreceding(InText: text) -> text
TextTrimPrecedingAndTrailing(InText: text) -> text
TextTrimTrailing(InText: text) -> text
```

Values: [`DateTime`](../values.md#datetime), [`ERoundingMode`](../values.md#eroundingmode), [`FormatArgumentData`](../values.md#formatargumentdata), [`LinearColor`](../values.md#linearcolor), [`PolyglotTextData`](../values.md#polyglottextdata), [`Rotator`](../values.md#rotator), [`Timespan`](../values.md#timespan), [`Transform`](../values.md#transform), [`Vector`](../values.md#vector), [`Vector2D`](../values.md#vector2d).

## LevelScriptActor

A kind of [`Actor`](Engine.md#actor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/ALevelScriptActor?application_version=4.27).

```lua
LevelReset()
RemoteEvent(EventName: name) -> boolean
SetCinematicMode(bCinematicMode: boolean, bHidePlayer: boolean, bAffectsHUD: boolean, bAffectsMovement: boolean, bAffectsTurning: boolean)
WorldOriginLocationChanged(OldOriginLocation: IntVector, NewOriginLocation: IntVector)
```

Values: [`IntVector`](../values.md#intvector).

## LevelStreaming

A kind of [`Object`](CoreUObject.md#object). [Explained](../world.md#levelstreaming). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/ULevelStreaming?application_version=4.27).

```lua
CreateInstance(UniqueInstanceName: string) -> LevelStreaming
GetIsRequestingUnloadAndRemoval() -> boolean
GetLevelScriptActor() -> LevelScriptActor  --
GetLoadedLevel() -> Level
GetWorldAssetPackageFName() -> name
IsLevelLoaded() -> boolean  --
IsLevelVisible() -> boolean  --
IsStreamingStatePending() -> boolean
SetIsRequestingUnloadAndRemoval(bInIsRequestingUnloadAndRemoval: boolean)
SetLevelLODIndex(LODIndex: integer)
SetPriority(NewPriority: integer)
SetShouldBeLoaded(bInShouldBeLoaded: boolean)  --
SetShouldBeVisible(bInShouldBeVisible: boolean)  --
ShouldBeLoaded() -> boolean
```

## LevelStreamingDynamic

A kind of [`LevelStreaming`](Engine.md#levelstreaming). [Explained](../world.md#levelstreamingdynamic). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/ULevelStreamingDynamic?application_version=4.27).

```lua
LoadLevelInstance(LevelName: string, Location: Vector, Rotation: Rotator, OptionalLevelNameOverride: string) -> LevelStreamingDynamic, bOutSuccess: boolean  --
LoadLevelInstanceBySoftObjectPtr(Level: World, Location: Vector, Rotation: Rotator, OptionalLevelNameOverride: string) -> LevelStreamingDynamic, bOutSuccess: boolean  --
```

Values: [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## Light

A kind of [`Actor`](Engine.md#actor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/ALight?application_version=4.27).

```lua
GetBrightness() -> number
GetLightColor() -> LinearColor
IsEnabled() -> boolean
OnRep_bEnabled()
SetAffectTranslucentLighting(bNewValue: boolean)
SetBrightness(NewBrightness: number)
SetCastShadows(bNewValue: boolean)
SetEnabled(bSetEnabled: boolean)
SetLightColor(NewLightColor: LinearColor)
SetLightFunctionFadeDistance(NewLightFunctionFadeDistance: number)
SetLightFunctionMaterial(NewLightFunctionMaterial: MaterialInterface)
SetLightFunctionScale(NewLightFunctionScale: Vector)
ToggleEnabled()
```

Values: [`LinearColor`](../values.md#linearcolor), [`Vector`](../values.md#vector).

## LightComponent

A kind of [`LightComponentBase`](Engine.md#lightcomponentbase). [Explained](../look.md#lightcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/ULightComponent?application_version=4.27).

```lua
SetAffectDynamicIndirectLighting(bNewValue: boolean)
SetAffectTranslucentLighting(bNewValue: boolean)
SetBloomMaxBrightness(NewValue: number)  --
SetBloomScale(NewValue: number)  --
SetBloomThreshold(NewValue: number)  --
SetBloomTint(NewValue: Color)  --
SetEnableLightShaftBloom(bNewValue: boolean)
SetForceCachedShadowsForMovablePrimitives(bNewValue: boolean)
SetIESBrightnessScale(NewValue: number)
SetIESTexture(NewValue: TextureLightProfile)
SetIndirectLightingIntensity(NewIntensity: number)
SetIntensity(NewIntensity: number)  --
SetLightColor(NewLightColor: LinearColor, bSRGB: boolean)  --
SetLightFunctionDisabledBrightness(NewValue: number)
SetLightFunctionFadeDistance(NewLightFunctionFadeDistance: number)
SetLightFunctionMaterial(NewLightFunctionMaterial: MaterialInterface)  --
SetLightFunctionScale(NewLightFunctionScale: Vector)  --
SetLightingChannels(bChannel0: boolean, bChannel1: boolean, bChannel2: boolean)
SetShadowBias(NewValue: number)
SetShadowSlopeBias(NewValue: number)
SetSpecularScale(NewValue: number)
SetTemperature(NewTemperature: number)
SetTransmission(bNewValue: boolean)
SetUseIESBrightness(bNewValue: boolean)
SetUseTemperature(bNewValue: boolean)
SetVolumetricScatteringIntensity(NewIntensity: number)  --
```

Values: [`Color`](../values.md#color), [`LinearColor`](../values.md#linearcolor), [`Vector`](../values.md#vector).

## LightComponentBase

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Explained](../look.md#lightcomponentbase). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/ULightComponentBase?application_version=4.27).

```lua
GetLightColor() -> LinearColor
SetAffectGlobalIllumination(bNewValue: boolean)
SetAffectReflection(bNewValue: boolean)
SetCastDeepShadow(bNewValue: boolean)
SetCastRaytracedShadow(bNewValue: boolean)
SetCastShadows(bNewValue: boolean)  --
SetCastVolumetricShadow(bNewValue: boolean)
SetSamplesPerPixel(NewValue: integer)
```

Values: [`LinearColor`](../values.md#linearcolor).

## LocalLightComponent

A kind of [`LightComponent`](Engine.md#lightcomponent). [Explained](../look.md#locallightcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/ULocalLightComponent?application_version=4.27).

```lua
GetUnitsConversionFactor(SrcUnits: ELightUnits, TargetUnits: ELightUnits, CosHalfConeAngle: number) -> number
SetAttenuationRadius(NewRadius: number)  --
SetIntensityUnits(NewIntensityUnits: ELightUnits)
```

Values: [`ELightUnits`](../values.md#elightunits).

## LODSyncComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/ULODSyncComponent?application_version=4.27).

```lua
GetLODSyncDebugText() -> string
```

## MaterialBillboardComponent

A kind of [`PrimitiveComponent`](Engine.md#primitivecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UMaterialBillboardComponent?application_version=4.27).

```lua
AddElement(Material: MaterialInterface, DistanceToOpacityCurve: CurveFloat, bSizeIsInScreenSpace: boolean, BaseSizeX: number, BaseSizeY: number, DistanceToSizeCurve: CurveFloat)
SetElements(NewElements: list of MaterialSpriteElement)
```

Values: [`MaterialSpriteElement`](../values.md#materialspriteelement).

## MaterialInstanceConstant

A kind of `MaterialInstance`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Materials/UMaterialInstanceConstant?application_version=4.27).

```lua
K2_GetScalarParameterValue(ParameterName: name) -> number
K2_GetTextureParameterValue(ParameterName: name) -> Texture
K2_GetVectorParameterValue(ParameterName: name) -> LinearColor
```

Values: [`LinearColor`](../values.md#linearcolor).

## MaterialInstanceDynamic

A kind of `MaterialInstance`. [Explained](../look.md#materialinstancedynamic). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Materials/UMaterialInstanceDynamic?application_version=4.27).

```lua
CopyInterpParameters(Source: MaterialInstance)
CopyParameterOverrides(MaterialInstance: MaterialInstance)
K2_CopyMaterialInstanceParameters(Source: MaterialInterface, bQuickParametersOnly: boolean)  --
K2_GetScalarParameterValue(ParameterName: name) -> number  --
K2_GetScalarParameterValueByInfo(ParameterInfo: MaterialParameterInfo) -> number
K2_GetTextureParameterValue(ParameterName: name) -> Texture  --
K2_GetTextureParameterValueByInfo(ParameterInfo: MaterialParameterInfo) -> Texture
K2_GetVectorParameterValue(ParameterName: name) -> LinearColor  --
K2_GetVectorParameterValueByInfo(ParameterInfo: MaterialParameterInfo) -> LinearColor
K2_InterpolateMaterialInstanceParams(SourceA: MaterialInstance, SourceB: MaterialInstance, Alpha: number)
SetScalarParameterValue(ParameterName: name, Value: number)  --
SetScalarParameterValueByInfo(ParameterInfo: MaterialParameterInfo, Value: number)
SetTextureParameterValue(ParameterName: name, Value: Texture)  --
SetTextureParameterValueByInfo(ParameterInfo: MaterialParameterInfo, Value: Texture)
SetVectorParameterValue(ParameterName: name, Value: LinearColor)  --
SetVectorParameterValueByInfo(ParameterInfo: MaterialParameterInfo, Value: LinearColor)
```

Values: [`LinearColor`](../values.md#linearcolor), [`MaterialParameterInfo`](../values.md#materialparameterinfo).

## MaterialInterface

A kind of [`Object`](CoreUObject.md#object). [Explained](../look.md#materialinterface). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Materials/UMaterialInterface?application_version=4.27).

```lua
GetBaseMaterial() -> Material  --
GetParameterInfo(Association: EMaterialParameterAssociation, ParameterName: name, LayerFunction: MaterialFunctionInterface) -> MaterialParameterInfo
GetPhysicalMaterial() -> PhysicalMaterial
GetPhysicalMaterialFromMap(Index: integer) -> PhysicalMaterial
GetPhysicalMaterialMask() -> PhysicalMaterialMask
SetForceMipLevelsToBeResident(OverrideForceMiplevelsToBeResident: boolean, bForceMiplevelsToBeResidentValue: boolean, ForceDuration: number, CinematicTextureGroups: integer, bFastResponse: boolean)
```

Values: [`EMaterialParameterAssociation`](../values.md#ematerialparameterassociation), [`MaterialParameterInfo`](../values.md#materialparameterinfo).

## MatineeActor

A kind of [`Actor`](Engine.md#actor).

```lua
ChangePlaybackDirection()
EnableGroupByName(GroupName: string, bEnable: boolean)
Pause()
Play()
reverse()
SetLoopingState(bNewLooping: boolean)
SetPosition(NewPosition: number, bJump: boolean)
Stop()
```

## MeshComponent

A kind of [`PrimitiveComponent`](Engine.md#primitivecomponent). [Explained](../meshes.md#meshcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UMeshComponent?application_version=4.27).

```lua
EmptyOverrideMaterials()
GetMaterialIndex(MaterialSlotName: name) -> integer
GetMaterials() -> list of MaterialInterface  --
GetMaterialSlotNames() -> list of name  --
IsMaterialSlotNameValid(MaterialSlotName: name) -> boolean
PrestreamTextures(Seconds: number, bPrioritizeCharacterTextures: boolean, CinematicTextureGroups: integer)
SetScalarParameterValueOnMaterials(ParameterName: name, ParameterValue: number)
SetVectorParameterValueOnMaterials(ParameterName: name, ParameterValue: Vector)
```

Values: [`Vector`](../values.md#vector).

## MeshVertexPainterKismetLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.mesh_vertex_painter`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/MeshVertexPainter/UMeshVertexPainterKismetLibrary?application_version=4.27).

```lua
PaintVerticesLerpAlongAxis(StaticMeshComponent: StaticMeshComponent, StartColor: LinearColor, EndColor: LinearColor, Axis: EVertexPaintAxis, bConvertToSRGB: boolean)
PaintVerticesSingleColor(StaticMeshComponent: StaticMeshComponent, FillColor: LinearColor, bConvertToSRGB: boolean)
RemovePaintedVertices(StaticMeshComponent: StaticMeshComponent)
```

Values: [`EVertexPaintAxis`](../values.md#evertexpaintaxis), [`LinearColor`](../values.md#linearcolor).

## MovementComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent). [Explained](../actors.md#movementcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/UMovementComponent?application_version=4.27).

```lua
ConstrainDirectionToPlane(Direction: Vector) -> Vector
ConstrainLocationToPlane(Location: Vector) -> Vector
ConstrainNormalToPlane(Normal: Vector) -> Vector
GetGravityZ() -> number
GetMaxSpeed() -> number
GetPhysicsVolume() -> PhysicsVolume
GetPlaneConstraintAxisSetting() -> EPlaneConstraintAxisSetting
GetPlaneConstraintNormal() -> Vector
GetPlaneConstraintOrigin() -> Vector
IsExceedingMaxSpeed(MaxSpeed: number) -> boolean
K2_GetMaxSpeedModifier() -> number
K2_GetModifiedMaxSpeed() -> number
K2_MoveUpdatedComponent(Delta: Vector, NewRotation: Rotator, bSweep: boolean, bTeleport: boolean) -> boolean, OutHit: HitResult
PhysicsVolumeChanged(NewVolume: PhysicsVolume)
SetPlaneConstraintAxisSetting(NewAxisSetting: EPlaneConstraintAxisSetting)
SetPlaneConstraintEnabled(bEnabled: boolean)
SetPlaneConstraintFromVectors(Forward: Vector, Up: Vector)
SetPlaneConstraintNormal(PlaneNormal: Vector)
SetPlaneConstraintOrigin(PlaneOrigin: Vector)
SetUpdatedComponent(NewUpdatedComponent: SceneComponent)
SnapUpdatedComponentToPlane()
StopMovementImmediately()  --
```

Values: [`EPlaneConstraintAxisSetting`](../values.md#eplaneconstraintaxissetting), [`HitResult`](../values.md#hitresult), [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## NavMovementComponent

A kind of [`MovementComponent`](Engine.md#movementcomponent). [Explained](../actors.md#navmovementcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/UNavMovementComponent?application_version=4.27).

```lua
IsCrouching() -> boolean
IsFalling() -> boolean
IsFlying() -> boolean
IsMovingOnGround() -> boolean  --
IsSwimming() -> boolean
StopActiveMovement()
StopMovementKeepPathing()
```

## NetPushModelHelpers

A kind of `BlueprintFunctionLibrary`. `unreal.net_push_model_helpers`. [Explained](../system.md#netpushmodelhelpers). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Net/UNetPushModelHelpers?application_version=4.27).

```lua
MarkPropertyDirty(Object: Object, PropertyName: name)
MarkPropertyDirtyFromRepIndex(Object: Object, RepIndex: integer, PropertyName: name)  --
```

## ParticleSystem

A kind of `FXSystemAsset`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Particles/UParticleSystem?application_version=4.27).

```lua
ContainsEmitterType(TypeData: class of Object) -> boolean
```

## ParticleSystemComponent

A kind of [`FXSystemComponent`](Engine.md#fxsystemcomponent). [Explained](../look.md#particlesystemcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Particles/UParticleSystemComponent?application_version=4.27).

```lua
BeginTrails(InFirstSocketName: name, InSecondSocketName: name, InWidthMode: ETrailWidthMode, InWidth: number)
CreateNamedDynamicMaterialInstance(InName: name, SourceMaterial: MaterialInterface) -> MaterialInstanceDynamic
EndTrails()
GenerateParticleEvent(InEventName: name, InEmitterTime: number, InLocation: Vector, InDirection: Vector, InVelocity: Vector)
GetBeamEndPoint(EmitterIndex: integer) -> boolean, OutEndPoint: Vector
GetBeamSourcePoint(EmitterIndex: integer, SourceIndex: integer) -> boolean, OutSourcePoint: Vector
GetBeamSourceStrength(EmitterIndex: integer, SourceIndex: integer) -> boolean, OutSourceStrength: number
GetBeamSourceTangent(EmitterIndex: integer, SourceIndex: integer) -> boolean, OutTangentPoint: Vector
GetBeamTargetPoint(EmitterIndex: integer, targetIndex: integer) -> boolean, OutTargetPoint: Vector
GetBeamTargetStrength(EmitterIndex: integer, targetIndex: integer) -> boolean, OutTargetStrength: number
GetBeamTargetTangent(EmitterIndex: integer, targetIndex: integer) -> boolean, OutTangentPoint: Vector
GetNamedMaterial(InName: name) -> MaterialInterface
GetNumActiveParticles() -> integer  --
SetAutoAttachParams(Parent: SceneComponent, SocketName: name, LocationType: EAttachLocation)
SetBeamEndPoint(EmitterIndex: integer, NewEndPoint: Vector)
SetBeamSourcePoint(EmitterIndex: integer, NewSourcePoint: Vector, SourceIndex: integer)
SetBeamSourceStrength(EmitterIndex: integer, NewSourceStrength: number, SourceIndex: integer)
SetBeamSourceTangent(EmitterIndex: integer, NewTangentPoint: Vector, SourceIndex: integer)
SetBeamTargetPoint(EmitterIndex: integer, NewTargetPoint: Vector, targetIndex: integer)
SetBeamTargetStrength(EmitterIndex: integer, NewTargetStrength: number, targetIndex: integer)
SetBeamTargetTangent(EmitterIndex: integer, NewTangentPoint: Vector, targetIndex: integer)
SetMaterialParameter(ParameterName: name, Param: MaterialInterface)
SetTemplate(NewTemplate: ParticleSystem)  --
SetTrailSourceData(InFirstSocketName: name, InSecondSocketName: name, InWidthMode: ETrailWidthMode, InWidth: number)
```

Values: [`EAttachLocation`](../values.md#eattachlocation), [`ETrailWidthMode`](../values.md#etrailwidthmode), [`Vector`](../values.md#vector).

## Pawn

A kind of [`Actor`](Engine.md#actor). [Explained](../actors.md#pawn). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/APawn?application_version=4.27).

```lua
AddControllerPitchInput(Val: number)  --
AddControllerRollInput(Val: number)
AddControllerYawInput(Val: number)  --
AddMovementInput(WorldDirection: Vector, ScaleValue: number, bForce: boolean)  --
ConsumeMovementInputVector() -> Vector
DetachFromControllerPendingDestroy()
GetBaseAimRotation() -> Rotator
GetController() -> Controller  --
GetControlRotation() -> Rotator
GetLastMovementInputVector() -> Vector  --
GetMovementBaseActor(Pawn: Pawn) -> Actor
GetMovementComponent() -> PawnMovementComponent  --
GetNavAgentLocation() -> Vector
GetPendingMovementInputVector() -> Vector
IsBotControlled() -> boolean
IsControlled() -> boolean
IsLocallyControlled() -> boolean
IsMoveInputIgnored() -> boolean
IsPawnControlled() -> boolean
IsPlayerControlled() -> boolean  --
K2_GetMovementInputVector() -> Vector
LaunchPawn(LaunchVelocity: Vector, bXYOverride: boolean, bZOverride: boolean)
OnRep_Controller()
OnRep_PlayerState()
PawnMakeNoise(Loudness: number, NoiseLocation: Vector, bUseNoiseMakerLocation: boolean, NoiseMaker: Actor)
ReceivePossessed(NewController: Controller)  --
ReceiveUnpossessed(OldController: Controller)  --
SetCanAffectNavigationGeneration(bNewValue: boolean, bForceUpdate: boolean)
SpawnDefaultController()
```

Values: [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## PawnMovementComponent

A kind of [`NavMovementComponent`](Engine.md#navmovementcomponent). [Explained](../actors.md#pawnmovementcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/UPawnMovementComponent?application_version=4.27).

```lua
AddInputVector(WorldVector: Vector, bForce: boolean)  --
ConsumeInputVector() -> Vector
GetLastInputVector() -> Vector  --
GetPawnOwner() -> Pawn
GetPendingInputVector() -> Vector
IsMoveInputIgnored() -> boolean
K2_GetInputVector() -> Vector
```

Values: [`Vector`](../values.md#vector).

## PawnNoiseEmitterComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UPawnNoiseEmitterComponent?application_version=4.27).

```lua
MakeNoise(NoiseMaker: Actor, Loudness: number, NoiseLocation: Vector)
```

Values: [`Vector`](../values.md#vector).

## PhysicalAnimationComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/PhysicsEngine/UPhysicalAnimationComponent?application_version=4.27).

```lua
ApplyPhysicalAnimationProfileBelow(BodyName: name, ProfileName: name, bIncludeSelf: boolean, bClearNotFound: boolean)
ApplyPhysicalAnimationSettings(BodyName: name, PhysicalAnimationData: PhysicalAnimationData)
ApplyPhysicalAnimationSettingsBelow(BodyName: name, PhysicalAnimationData: PhysicalAnimationData, bIncludeSelf: boolean)
GetBodyTargetTransform(BodyName: name) -> Transform
SetSkeletalMeshComponent(InSkeletalMeshComponent: SkeletalMeshComponent)
SetStrengthMultiplyer(InStrengthMultiplyer: number)
```

Values: [`PhysicalAnimationData`](../values.md#physicalanimationdata), [`Transform`](../values.md#transform).

## PhysicsConstraintComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/PhysicsEngine/UPhysicsConstraintComponent?application_version=4.27).

```lua
BreakConstraint()
GetConstraintForce() -> OutLinearForce: Vector, OutAngularForce: Vector
GetCurrentSwing1() -> number
GetCurrentSwing2() -> number
GetCurrentTwist() -> number
IsBroken() -> boolean
SetAngularBreakable(bAngularBreakable: boolean, AngularBreakThreshold: number)
SetAngularDriveMode(DriveMode: EAngularDriveMode)
SetAngularDriveParams(PositionStrength: number, VelocityStrength: number, InForceLimit: number)
SetAngularOrientationDrive(bEnableSwingDrive: boolean, bEnableTwistDrive: boolean)
SetAngularOrientationTarget(InPosTarget: Rotator)
SetAngularPlasticity(bAngularPlasticity: boolean, AngularPlasticityThreshold: number)
SetAngularSwing1Limit(MotionType: EAngularConstraintMotion, Swing1LimitAngle: number)
SetAngularSwing2Limit(MotionType: EAngularConstraintMotion, Swing2LimitAngle: number)
SetAngularTwistLimit(ConstraintType: EAngularConstraintMotion, TwistLimitAngle: number)
SetAngularVelocityDrive(bEnableSwingDrive: boolean, bEnableTwistDrive: boolean)
SetAngularVelocityDriveSLERP(bEnableSLERP: boolean)
SetAngularVelocityDriveTwistAndSwing(bEnableTwistDrive: boolean, bEnableSwingDrive: boolean)
SetAngularVelocityTarget(InVelTarget: Vector)
SetConstrainedComponents(Component1: PrimitiveComponent, BoneName1: name, Component2: PrimitiveComponent, BoneName2: name)
SetConstraintReferenceFrame(Frame: EConstraintFrame, RefFrame: Transform)
SetConstraintReferenceOrientation(Frame: EConstraintFrame, PriAxis: Vector, SecAxis: Vector)
SetConstraintReferencePosition(Frame: EConstraintFrame, RefPosition: Vector)
SetDisableCollision(bDisableCollision: boolean)
SetLinearBreakable(bLinearBreakable: boolean, LinearBreakThreshold: number)
SetLinearDriveParams(PositionStrength: number, VelocityStrength: number, InForceLimit: number)
SetLinearPlasticity(bLinearPlasticity: boolean, LinearPlasticityThreshold: number)
SetLinearPositionDrive(bEnableDriveX: boolean, bEnableDriveY: boolean, bEnableDriveZ: boolean)
SetLinearPositionTarget(InPosTarget: Vector)
SetLinearVelocityDrive(bEnableDriveX: boolean, bEnableDriveY: boolean, bEnableDriveZ: boolean)
SetLinearVelocityTarget(InVelTarget: Vector)
SetLinearXLimit(ConstraintType: ELinearConstraintMotion, LimitSize: number)
SetLinearYLimit(ConstraintType: ELinearConstraintMotion, LimitSize: number)
SetLinearZLimit(ConstraintType: ELinearConstraintMotion, LimitSize: number)
SetOrientationDriveSLERP(bEnableSLERP: boolean)
SetOrientationDriveTwistAndSwing(bEnableTwistDrive: boolean, bEnableSwingDrive: boolean)
```

Values: [`EAngularConstraintMotion`](../values.md#eangularconstraintmotion), [`EAngularDriveMode`](../values.md#eangulardrivemode), [`EConstraintFrame`](../values.md#econstraintframe), [`ELinearConstraintMotion`](../values.md#elinearconstraintmotion), [`Rotator`](../values.md#rotator), [`Transform`](../values.md#transform), [`Vector`](../values.md#vector).

## PhysicsHandleComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/PhysicsEngine/UPhysicsHandleComponent?application_version=4.27).

```lua
GetGrabbedComponent() -> PrimitiveComponent
GetTargetLocationAndRotation() -> TargetLocation: Vector, TargetRotation: Rotator
GrabComponent(Component: PrimitiveComponent, InBoneName: name, GrabLocation: Vector, bConstrainRotation: boolean)
GrabComponentAtLocation(Component: PrimitiveComponent, InBoneName: name, GrabLocation: Vector)
GrabComponentAtLocationWithRotation(Component: PrimitiveComponent, InBoneName: name, Location: Vector, Rotation: Rotator)
ReleaseComponent()
SetAngularDamping(NewAngularDamping: number)
SetAngularStiffness(NewAngularStiffness: number)
SetInterpolationSpeed(NewInterpolationSpeed: number)
SetLinearDamping(NewLinearDamping: number)
SetLinearStiffness(NewLinearStiffness: number)
SetTargetLocation(NewLocation: Vector)
SetTargetLocationAndRotation(NewLocation: Vector, NewRotation: Rotator)
SetTargetRotation(NewRotation: Rotator)
```

Values: [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## PhysicsSpringComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/PhysicsEngine/UPhysicsSpringComponent?application_version=4.27).

```lua
GetNormalizedCompressionScalar() -> number
GetSpringCurrentEndPoint() -> Vector
GetSpringDirection() -> Vector
GetSpringRestingPoint() -> Vector
```

Values: [`Vector`](../values.md#vector).

## PlanarReflection

A kind of `SceneCapture`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/APlanarReflection?application_version=4.27).

```lua
OnInterpToggle(bEnable: boolean)
```

## PlatformEventsComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UPlatformEventsComponent?application_version=4.27).

```lua
IsInLaptopMode() -> boolean
IsInTabletMode() -> boolean
PlatformEventDelegate__DelegateSignature()
SupportsConvertibleLaptops() -> boolean
```

## PlatformInterfaceWebResponse

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/UPlatformInterfaceWebResponse?application_version=4.27).

```lua
GetHeader(HeaderIndex: integer) -> Header: string, Value: string
GetHeaderValue(HeaderName: string) -> string
GetNumHeaders() -> integer
```

## PlayerCameraManager

A kind of [`Actor`](Engine.md#actor). [Explained](../camera.md#playercameramanager). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Camera/APlayerCameraManager?application_version=4.27).

```lua
AddCameraLensEffect(LensEffectEmitterClass: class of EmitterCameraLensEffectBase) -> EmitterCameraLensEffectBase
AddNewCameraModifier(ModifierClass: class of CameraModifier) -> CameraModifier
BlueprintUpdateCamera(CameraTarget: Actor) -> boolean, NewCameraLocation: Vector, NewCameraRotation: Rotator, NewCameraFOV: number
ClearCameraLensEffects()
FindCameraModifierByClass(ModifierClass: class of CameraModifier) -> CameraModifier
GetCameraLocation() -> Vector  --
GetCameraRotation() -> Rotator  --
GetFOVAngle() -> number  --
GetOwningPlayerController() -> PlayerController
OnPhotographyMultiPartCaptureEnd()
OnPhotographyMultiPartCaptureStart()
OnPhotographySessionEnd()
OnPhotographySessionStart()
PhotographyCameraModify(NewCameraLocation: Vector, PreviousCameraLocation: Vector, OriginalCameraLocation: Vector) -> ResultCameraLocation: Vector
PlayCameraAnim(Anim: CameraAnim, rate: number, Scale: number, BlendInTime: number, BlendOutTime: number, bLoop: boolean, bRandomStartTime: boolean, Duration: number, PlaySpace: ECameraShakePlaySpace, UserPlaySpaceRot: Rotator) -> CameraAnimInst
RemoveCameraLensEffect(Emitter: EmitterCameraLensEffectBase)
RemoveCameraModifier(ModifierToRemove: CameraModifier) -> boolean
SetGameCameraCutThisFrame()
SetManualCameraFade(InFadeAmount: number, Color: LinearColor, bInFadeAudio: boolean)
StartCameraFade(FromAlpha: number, ToAlpha: number, Duration: number, Color: LinearColor, bShouldFadeAudio: boolean, bHoldWhenFinished: boolean)
StartCameraShake(ShakeClass: class of CameraShakeBase, Scale: number, PlaySpace: ECameraShakePlaySpace, UserPlaySpaceRot: Rotator) -> CameraShakeBase  --
StartCameraShakeFromSource(ShakeClass: class of CameraShakeBase, SourceComponent: CameraShakeSourceComponent, Scale: number, PlaySpace: ECameraShakePlaySpace, UserPlaySpaceRot: Rotator) -> CameraShakeBase
StopAllCameraAnims(bImmediate: boolean)
StopAllCameraShakes(bImmediately: boolean)  --
StopAllCameraShakesFromSource(SourceComponent: CameraShakeSourceComponent, bImmediately: boolean)
StopAllInstancesOfCameraAnim(Anim: CameraAnim, bImmediate: boolean)
StopAllInstancesOfCameraShake(Shake: class of CameraShakeBase, bImmediately: boolean)
StopAllInstancesOfCameraShakeFromSource(Shake: class of CameraShakeBase, SourceComponent: CameraShakeSourceComponent, bImmediately: boolean)
StopCameraAnimInst(AnimInst: CameraAnimInst, bImmediate: boolean)
StopCameraFade()
StopCameraShake(ShakeInstance: CameraShakeBase, bImmediately: boolean)  --
SwapPendingViewTargetWhenUsingClientSideCameraUpdates()
```

Values: [`ECameraShakePlaySpace`](../values.md#ecamerashakeplayspace), [`LinearColor`](../values.md#linearcolor), [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## PlayerController

A kind of [`Controller`](Engine.md#controller). [Explained](../camera.md#playercontroller). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/APlayerController?application_version=4.27).

```lua
ActivateTouchInterface(NewTouchInterface: TouchInterface)
AddPitchInput(Val: number)  --
AddRollInput(Val: number)
AddYawInput(Val: number)  --
Camera(NewMode: name)
CanRestartPlayer() -> boolean
ClearAudioListenerAttenuationOverride()
ClearAudioListenerOverride()
ClientAddTextureStreamingLoc(InLoc: Vector, Duration: number, bOverrideLocation: boolean)
ClientCancelPendingMapChange()
ClientCapBandwidth(Cap: integer)
ClientClearCameraLensEffects()
ClientCommitMapChange()
ClientEnableNetworkVoice(bEnable: boolean)
ClientEndOnlineSession()
ClientFlushLevelStreaming()
ClientForceGarbageCollection()
ClientGameEnded(EndGameFocus: Actor, bIsWinner: boolean)
ClientGotoState(NewState: name)
ClientIgnoreLookInput(bIgnore: boolean)
ClientIgnoreMoveInput(bIgnore: boolean)
ClientMessage(S: string, Type: name, MsgLifeTime: number)
ClientMutePlayer(PlayerId: UniqueNetIdRepl)
ClientPlayCameraAnim(AnimToPlay: CameraAnim, Scale: number, rate: number, BlendInTime: number, BlendOutTime: number, bLoop: boolean, bRandomStartTime: boolean, Space: ECameraShakePlaySpace, CustomPlaySpace: Rotator)
ClientPlayForceFeedback_Internal(ForceFeedbackEffect: ForceFeedbackEffect, Params: ForceFeedbackParameters)
ClientPlaySound(Sound: SoundBase, VolumeMultiplier: number, PitchMultiplier: number)
ClientPlaySoundAtLocation(Sound: SoundBase, Location: Vector, VolumeMultiplier: number, PitchMultiplier: number)
ClientPrepareMapChange(LevelName: name, bFirst: boolean, bLast: boolean)
ClientPrestreamTextures(ForcedActor: Actor, ForceDuration: number, bEnableStreaming: boolean, CinematicTextureGroups: integer)
ClientReceiveLocalizedMessage(Message: class of LocalMessage, Switch: integer, RelatedPlayerState_1: PlayerState, RelatedPlayerState_2: PlayerState, OptionalObject: Object)
ClientRepObjRef(Object: Object)
ClientReset()
ClientRestart(NewPawn: Pawn)
ClientRetryClientRestart(NewPawn: Pawn)
ClientReturnToMainMenu(ReturnReason: string)
ClientReturnToMainMenuWithTextReason(ReturnReason: text)
ClientSetBlockOnAsyncLoading()
ClientSetCameraFade(bEnableFading: boolean, FadeColor: Color, FadeAlpha: Vector2D, FadeTime: number, bFadeAudio: boolean, bHoldWhenFinished: boolean)
ClientSetCameraMode(NewCamMode: name)
ClientSetCinematicMode(bInCinematicMode: boolean, bAffectsMovement: boolean, bAffectsTurning: boolean, bAffectsHUD: boolean)
ClientSetForceMipLevelsToBeResident(Material: MaterialInterface, ForceDuration: number, CinematicTextureGroups: integer)
ClientSetHUD(NewHUDClass: class of HUD)
ClientSetSpectatorWaiting(bWaiting: boolean)
ClientSetViewTarget(A: Actor, TransitionParams: ViewTargetTransitionParams)
ClientSpawnCameraLensEffect(LensEffectEmitterClass: class of EmitterCameraLensEffectBase)
ClientStartCameraShake(Shake: class of CameraShakeBase, Scale: number, PlaySpace: ECameraShakePlaySpace, UserPlaySpaceRot: Rotator)  --
ClientStartCameraShakeFromSource(Shake: class of CameraShakeBase, SourceComponent: CameraShakeSourceComponent)
ClientStartOnlineSession()
ClientStopCameraAnim(AnimToStop: CameraAnim)
ClientStopCameraShake(Shake: class of CameraShakeBase, bImmediately: boolean)
ClientStopCameraShakesFromSource(SourceComponent: CameraShakeSourceComponent, bImmediately: boolean)
ClientStopForceFeedback(ForceFeedbackEffect: ForceFeedbackEffect, Tag: name)
ClientTeamMessage(SenderPlayerState: PlayerState, S: string, Type: name, MsgLifeTime: number)
ClientTravel(URL: string, TravelType: ETravelType, bSeamless: boolean, MapPackageGuid: Guid)
ClientTravelInternal(URL: string, TravelType: ETravelType, bSeamless: boolean, MapPackageGuid: Guid)
ClientUnmutePlayer(PlayerId: UniqueNetIdRepl)
ClientUpdateLevelStreamingStatus(PackageName: name, bNewShouldBeLoaded: boolean, bNewShouldBeVisible: boolean, bNewShouldBlockOnLoad: boolean, LODIndex: integer)
ClientUpdateMultipleLevelsStreamingStatus(LevelStatuses: list of UpdateLevelStreamingLevelStatus)
ClientVoiceHandshakeComplete()
ClientWasKicked(KickReason: text)
ConsoleKey(Key: Key)
DeprojectMousePositionToWorld() -> boolean, WorldLocation: Vector, WorldDirection: Vector
DeprojectScreenPositionToWorld(ScreenX: number, ScreenY: number) -> boolean, WorldLocation: Vector, WorldDirection: Vector  --
EnableCheats()
FOV(NewFOV: number)
GetFocalLocation() -> Vector
GetHitResultUnderCursor(TraceChannel: ECollisionChannel, bTraceComplex: boolean) -> boolean, HitResult: HitResult
GetHitResultUnderCursorByChannel(TraceChannel: ETraceTypeQuery, bTraceComplex: boolean) -> boolean, HitResult: HitResult
GetHitResultUnderCursorForObjects(ObjectTypes: list of EObjectTypeQuery, bTraceComplex: boolean) -> boolean, HitResult: HitResult
GetHitResultUnderFinger(FingerIndex: ETouchIndex, TraceChannel: ECollisionChannel, bTraceComplex: boolean) -> boolean, HitResult: HitResult
GetHitResultUnderFingerByChannel(FingerIndex: ETouchIndex, TraceChannel: ETraceTypeQuery, bTraceComplex: boolean) -> boolean, HitResult: HitResult
GetHitResultUnderFingerForObjects(FingerIndex: ETouchIndex, ObjectTypes: list of EObjectTypeQuery, bTraceComplex: boolean) -> boolean, HitResult: HitResult
GetHUD() -> HUD
GetInputAnalogKeyState(Key: Key) -> number
GetInputAnalogStickState(WhichStick: EControllerAnalogStick) -> StickX: number, StickY: number  --
GetInputKeyTimeDown(Key: Key) -> number
GetInputMotionState() -> Tilt: Vector, RotationRate: Vector, Gravity: Vector, Acceleration: Vector
GetInputMouseDelta() -> DeltaX: number, DeltaY: number
GetInputTouchState(FingerIndex: ETouchIndex) -> LocationX: number, LocationY: number, bIsCurrentlyPressed: boolean
GetInputVectorKeyState(Key: Key) -> Vector
GetMousePosition() -> boolean, LocationX: number, LocationY: number
GetSpectatorPawn() -> SpectatorPawn  --
GetViewportSize() -> SizeX: integer, SizeY: integer  --
IsInputKeyDown(Key: Key) -> boolean
K2_ClientPlayForceFeedback(ForceFeedbackEffect: ForceFeedbackEffect, Tag: name, bLooping: boolean, bIgnoreTimeDilation: boolean, bPlayWhilePaused: boolean)
LocalTravel(URL: string)
OnServerStartedVisualLogger(bIsLogging: boolean)
Pause()
PlayDynamicForceFeedback(Intensity: number, Duration: number, bAffectsLeftLarge: boolean, bAffectsLeftSmall: boolean, bAffectsRightLarge: boolean, bAffectsRightSmall: boolean, Action: EDynamicForceFeedbackAction, LatentInfo: LatentActionInfo)
PlayHapticEffect(HapticEffect: HapticFeedbackEffect_Base, Hand: EControllerHand, Scale: number, bLoop: boolean)
ProjectWorldLocationToScreen(WorldLocation: Vector, bPlayerViewportRelative: boolean) -> boolean, ScreenLocation: Vector2D  --
ResetControllerLightColor()
RestartLevel()
SendToConsole(Command: string)
ServerAcknowledgePossession(P: Pawn)
ServerCamera(NewMode: name)
ServerChangeName(S: string)
ServerCheckClientPossession()
ServerCheckClientPossessionReliable()
ServerExec(Msg: string)
ServerExecRPC(Msg: string)
ServerMutePlayer(PlayerId: UniqueNetIdRepl)
ServerNotifyLoadedWorld(WorldPackageName: name)
ServerPause()
ServerRestartPlayer()
ServerSetSpectatorLocation(NewLoc: Vector, NewRot: Rotator)
ServerSetSpectatorWaiting(bWaiting: boolean)
ServerShortTimeout()
ServerToggleAILogging()
ServerUnmutePlayer(PlayerId: UniqueNetIdRepl)
ServerUpdateCamera(CamLoc: Vector_NetQuantize, CamPitchAndYaw: integer)
ServerUpdateLevelVisibility(LevelVisibility: UpdateLevelVisibilityLevelInfo)
ServerUpdateMultipleLevelsVisibility(LevelVisibilities: list of UpdateLevelVisibilityLevelInfo)
ServerVerifyViewTarget()
ServerViewNextPlayer()
ServerViewPrevPlayer()
ServerViewSelf(TransitionParams: ViewTargetTransitionParams)
SetAudioListenerAttenuationOverride(AttachToComponent: SceneComponent, AttenuationLocationOVerride: Vector)
SetAudioListenerOverride(AttachToComponent: SceneComponent, Location: Vector, Rotation: Rotator)
SetCinematicMode(bInCinematicMode: boolean, bHidePlayer: boolean, bAffectsHUD: boolean, bAffectsMovement: boolean, bAffectsTurning: boolean)
SetControllerLightColor(Color: Color)
SetDisableHaptics(bNewDisabled: boolean)
SetHapticsByValue(Frequency: number, Amplitude: number, Hand: EControllerHand)
SetMouseCursorWidget(Cursor: EMouseCursor, CursorWidget: UserWidget)
SetMouseLocation(X: integer, Y: integer)
SetName(S: string)
SetViewTargetWithBlend(NewViewTarget: Actor, BlendTime: number, BlendFunc: EViewTargetBlendFunction, BlendExp: number, bLockOutgoing: boolean)  --
SetVirtualJoystickVisibility(bVisible: boolean)
StartFire(FireModeNum: integer)
StopHapticEffect(Hand: EControllerHand)
SwitchLevel(URL: string)
TestServerLevelVisibilityChange(PackageName: name, Filename: name)
ToggleSpeaking(bInSpeaking: boolean)
WasInputKeyJustPressed(Key: Key) -> boolean  --
WasInputKeyJustReleased(Key: Key) -> boolean  --
```

Values: [`Color`](../values.md#color), [`ECameraShakePlaySpace`](../values.md#ecamerashakeplayspace), [`ECollisionChannel`](../values.md#ecollisionchannel), [`EControllerAnalogStick`](../values.md#econtrolleranalogstick), [`EControllerHand`](../values.md#econtrollerhand), [`EDynamicForceFeedbackAction`](../values.md#edynamicforcefeedbackaction), [`EMouseCursor`](../values.md#emousecursor), [`EObjectTypeQuery`](../values.md#eobjecttypequery), [`ETouchIndex`](../values.md#etouchindex), [`ETraceTypeQuery`](../values.md#etracetypequery), [`ETravelType`](../values.md#etraveltype), [`EViewTargetBlendFunction`](../values.md#eviewtargetblendfunction), [`ForceFeedbackParameters`](../values.md#forcefeedbackparameters), [`Guid`](../values.md#guid), [`HitResult`](../values.md#hitresult), [`Key`](../values.md#key), [`LatentActionInfo`](../values.md#latentactioninfo), [`Rotator`](../values.md#rotator), [`UniqueNetIdRepl`](../values.md#uniquenetidrepl), [`UpdateLevelStreamingLevelStatus`](../values.md#updatelevelstreaminglevelstatus), [`UpdateLevelVisibilityLevelInfo`](../values.md#updatelevelvisibilitylevelinfo), [`Vector`](../values.md#vector), [`Vector2D`](../values.md#vector2d), [`Vector_NetQuantize`](../values.md#vector_netquantize), [`ViewTargetTransitionParams`](../values.md#viewtargettransitionparams).

## PlayerInput

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/UPlayerInput?application_version=4.27).

```lua
ClearSmoothing()
InvertAxis(AxisName: name)
InvertAxisKey(AxisKey: Key)
SetBind(BindName: name, Command: string)
SetMouseSensitivity(Sensitivity: number)
```

Values: [`Key`](../values.md#key).

## PlayerState

A kind of `Info`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/APlayerState?application_version=4.27).

```lua
GetPlayerName() -> string
IsOnlyASpectator() -> boolean
OnRep_bIsInactive()
OnRep_PlayerId()
OnRep_PlayerName()
OnRep_Score()
OnRep_UniqueId()
ReceiveCopyProperties(NewPlayerState: PlayerState)
ReceiveOverrideWith(OldPlayerState: PlayerState)
```

## PointLight

A kind of [`Light`](Engine.md#light). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/APointLight?application_version=4.27).

```lua
SetLightFalloffExponent(NewLightFalloffExponent: number)
SetRadius(NewRadius: number)
```

## PointLightComponent

A kind of [`LocalLightComponent`](Engine.md#locallightcomponent). [Explained](../look.md#pointlightcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UPointLightComponent?application_version=4.27).

```lua
SetLightFalloffExponent(NewLightFalloffExponent: number)  --
SetSoftSourceRadius(bNewValue: number)
SetSourceLength(NewValue: number)
SetSourceRadius(bNewValue: number)
```

## PoseableMeshComponent

A kind of [`SkinnedMeshComponent`](Engine.md#skinnedmeshcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UPoseableMeshComponent?application_version=4.27).

```lua
CopyPoseFromSkeletalComponent(InComponentToCopy: SkeletalMeshComponent)
GetBoneLocationByName(BoneName: name, BoneSpace: EBoneSpaces) -> Vector
GetBoneRotationByName(BoneName: name, BoneSpace: EBoneSpaces) -> Rotator
GetBoneScaleByName(BoneName: name, BoneSpace: EBoneSpaces) -> Vector
GetBoneTransformByName(BoneName: name, BoneSpace: EBoneSpaces) -> Transform
ResetBoneTransformByName(BoneName: name)
SetBoneLocationByName(BoneName: name, InLocation: Vector, BoneSpace: EBoneSpaces)
SetBoneRotationByName(BoneName: name, InRotation: Rotator, BoneSpace: EBoneSpaces)
SetBoneScaleByName(BoneName: name, InScale3D: Vector, BoneSpace: EBoneSpaces)
SetBoneTransformByName(BoneName: name, InTransform: Transform, BoneSpace: EBoneSpaces)
```

Values: [`EBoneSpaces`](../values.md#ebonespaces), [`Rotator`](../values.md#rotator), [`Transform`](../values.md#transform), [`Vector`](../values.md#vector).

## PostProcessComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Explained](../look.md#postprocesscomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UPostProcessComponent?application_version=4.27).

```lua
AddOrUpdateBlendable(InBlendableObject: Interface, InWeight: number)  --
```

## PostProcessVolume

A kind of `Volume`. [Explained](../look.md#postprocessvolume). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/APostProcessVolume?application_version=4.27).

```lua
AddOrUpdateBlendable(InBlendableObject: Interface, InWeight: number)  --
```

## PrimitiveComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Explained](../collision.md#primitivecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UPrimitiveComponent?application_version=4.27).

```lua
AddAngularImpulse(Impulse: Vector, BoneName: name, bVelChange: boolean)
AddAngularImpulseInDegrees(Impulse: Vector, BoneName: name, bVelChange: boolean)
AddAngularImpulseInRadians(Impulse: Vector, BoneName: name, bVelChange: boolean)
AddForce(Force: Vector, BoneName: name, bAccelChange: boolean)
AddForceAtLocation(Force: Vector, Location: Vector, BoneName: name)
AddForceAtLocationLocal(Force: Vector, Location: Vector, BoneName: name)
AddImpulse(Impulse: Vector, BoneName: name, bVelChange: boolean)  --
AddImpulseAtLocation(Impulse: Vector, Location: Vector, BoneName: name)
AddRadialForce(Origin: Vector, Radius: number, Strength: number, Falloff: ERadialImpulseFalloff, bAccelChange: boolean)
AddRadialImpulse(Origin: Vector, Radius: number, Strength: number, Falloff: ERadialImpulseFalloff, bVelChange: boolean)
AddTorque(Torque: Vector, BoneName: name, bAccelChange: boolean)
AddTorqueInDegrees(Torque: Vector, BoneName: name, bAccelChange: boolean)
AddTorqueInRadians(Torque: Vector, BoneName: name, bAccelChange: boolean)
CanCharacterStepUp(Pawn: Pawn) -> boolean
ClearMoveIgnoreActors()
ClearMoveIgnoreComponents()
CopyArrayOfMoveIgnoreActors() -> list of Actor
CopyArrayOfMoveIgnoreComponents() -> list of PrimitiveComponent
CreateAndSetMaterialInstanceDynamic(ElementIndex: integer) -> MaterialInstanceDynamic
CreateAndSetMaterialInstanceDynamicFromMaterial(ElementIndex: integer, Parent: MaterialInterface) -> MaterialInstanceDynamic
CreateDynamicMaterialInstance(ElementIndex: integer, SourceMaterial: MaterialInterface, OptionalName: name) -> MaterialInstanceDynamic  --
GetAngularDamping() -> number
GetCenterOfMass(BoneName: name) -> Vector
GetClosestPointOnCollision(Point: Vector, BoneName: name) -> number, OutPointOnBody: Vector
GetCollisionEnabled() -> ECollisionEnabled
GetCollisionObjectType() -> ECollisionChannel  --
GetCollisionProfileName() -> name  --
GetCollisionResponseToChannel(Channel: ECollisionChannel) -> ECollisionResponse  --
GetGenerateOverlapEvents() -> boolean
GetInertiaTensor(BoneName: name) -> Vector
GetLinearDamping() -> number
GetMass() -> number
GetMassScale(BoneName: name) -> number
GetMaterial(ElementIndex: integer) -> MaterialInterface  --
GetMaterialFromCollisionFaceIndex(FaceIndex: integer) -> MaterialInterface, SectionIndex: integer
GetNumMaterials() -> integer  --
GetOverlappingActors(ClassFilter: class of Actor) -> OverlappingActors: list of Actor  --
GetOverlappingComponents() -> OutOverlappingComponents: list of PrimitiveComponent  --
GetPhysicsAngularVelocity(BoneName: name) -> Vector
GetPhysicsAngularVelocityInDegrees(BoneName: name) -> Vector
GetPhysicsAngularVelocityInRadians(BoneName: name) -> Vector
GetPhysicsLinearVelocity(BoneName: name) -> Vector
GetPhysicsLinearVelocityAtPoint(Point: Vector, BoneName: name) -> Vector
GetWalkableSlopeOverride() -> WalkableSlopeOverride
IgnoreActorWhenMoving(Actor: Actor, bShouldIgnore: boolean)
IgnoreComponentWhenMoving(Component: PrimitiveComponent, bShouldIgnore: boolean)
IsAnyRigidBodyAwake() -> boolean
IsGravityEnabled() -> boolean  --
IsOverlappingActor(Other: Actor) -> boolean
IsOverlappingComponent(OtherComp: PrimitiveComponent) -> boolean
K2_BoxOverlapComponent(InBoxCentre: Vector, InBox: Box, bTraceComplex: boolean, bShowTrace: boolean, bPersistentShowTrace: boolean) -> boolean, HitLocation: Vector, HitNormal: Vector, BoneName: name, OutHit: HitResult
K2_IsCollisionEnabled() -> boolean  --
K2_IsPhysicsCollisionEnabled() -> boolean
K2_IsQueryCollisionEnabled() -> boolean
K2_LineTraceComponent(TraceStart: Vector, TraceEnd: Vector, bTraceComplex: boolean, bShowTrace: boolean, bPersistentShowTrace: boolean) -> boolean, HitLocation: Vector, HitNormal: Vector, BoneName: name, OutHit: HitResult  --
K2_SphereOverlapComponent(InSphereCentre: Vector, InSphereRadius: number, bTraceComplex: boolean, bShowTrace: boolean, bPersistentShowTrace: boolean) -> boolean, HitLocation: Vector, HitNormal: Vector, BoneName: name, OutHit: HitResult
K2_SphereTraceComponent(TraceStart: Vector, TraceEnd: Vector, SphereRadius: number, bTraceComplex: boolean, bShowTrace: boolean, bPersistentShowTrace: boolean) -> boolean, HitLocation: Vector, HitNormal: Vector, BoneName: name, OutHit: HitResult  --
PutRigidBodyToSleep(BoneName: name)
ScaleByMomentOfInertia(InputVector: Vector, BoneName: name) -> Vector
SetAllMassScale(InMassScale: number)
SetAllPhysicsAngularVelocityInDegrees(NewAngVel: Vector, bAddToCurrent: boolean)
SetAllPhysicsAngularVelocityInRadians(NewAngVel: Vector, bAddToCurrent: boolean)
SetAllPhysicsLinearVelocity(NewVel: Vector, bAddToCurrent: boolean)
SetAllUseCCD(InUseCCD: boolean)
SetAngularDamping(InDamping: number)
SetBoundsScale(NewBoundsScale: number)  --
SetCastHiddenShadow(NewCastHiddenShadow: boolean)
SetCastInsetShadow(bInCastInsetShadow: boolean)
SetCastShadow(NewCastShadow: boolean)  --
SetCenterOfMass(CenterOfMassOffset: Vector, BoneName: name)
SetCollisionEnabled(NewType: ECollisionEnabled)  --
SetCollisionObjectType(Channel: ECollisionChannel)  --
SetCollisionProfileName(InCollisionProfileName: name, bUpdateOverlaps: boolean)  --
SetCollisionResponseToAllChannels(NewResponse: ECollisionResponse)  --
SetCollisionResponseToChannel(Channel: ECollisionChannel, NewResponse: ECollisionResponse)  --
SetConstraintMode(ConstraintMode: EDOFMode)
SetCullDistance(NewCullDistance: number)  --
SetCustomDepthStencilValue(Value: integer)
SetCustomDepthStencilWriteMask(WriteMaskBit: ERendererStencilMask)
SetCustomPrimitiveDataFloat(DataIndex: integer, Value: number)
SetCustomPrimitiveDataVector2(DataIndex: integer, Value: Vector2D)
SetCustomPrimitiveDataVector3(DataIndex: integer, Value: Vector)
SetCustomPrimitiveDataVector4(DataIndex: integer, Value: Vector4)
SetDefaultCustomPrimitiveDataFloat(DataIndex: integer, Value: number)
SetDefaultCustomPrimitiveDataVector2(DataIndex: integer, Value: Vector2D)
SetDefaultCustomPrimitiveDataVector3(DataIndex: integer, Value: Vector)
SetDefaultCustomPrimitiveDataVector4(DataIndex: integer, Value: Vector4)
SetEnableGravity(bGravityEnabled: boolean)  --
SetExcludeFromLightAttachmentGroup(bInExcludeFromLightAttachmentGroup: boolean)
SetGenerateOverlapEvents(bInGenerateOverlapEvents: boolean)  --
SetHiddenInSceneCapture(bValue: boolean)
SetLightAttachmentsAsGroup(bInLightAttachmentsAsGroup: boolean)
SetLightingChannels(bChannel0: boolean, bChannel1: boolean, bChannel2: boolean)  --
SetLinearDamping(InDamping: number)
SetMassOverrideInKg(BoneName: name, MassInKg: number, bOverrideMass: boolean)
SetMassScale(BoneName: name, InMassScale: number)
SetMaterial(ElementIndex: integer, Material: MaterialInterface)  --
SetMaterialByName(MaterialSlotName: name, Material: MaterialInterface)
SetNotifyRigidBodyCollision(bNewNotifyRigidBodyCollision: boolean)
SetOnlyOwnerSee(bNewOnlyOwnerSee: boolean)
SetOwnerNoSee(bNewOwnerNoSee: boolean)
SetPhysicsAngularVelocity(NewAngVel: Vector, bAddToCurrent: boolean, BoneName: name)
SetPhysicsAngularVelocityInDegrees(NewAngVel: Vector, bAddToCurrent: boolean, BoneName: name)
SetPhysicsAngularVelocityInRadians(NewAngVel: Vector, bAddToCurrent: boolean, BoneName: name)
SetPhysicsLinearVelocity(NewVel: Vector, bAddToCurrent: boolean, BoneName: name)
SetPhysicsMaxAngularVelocity(NewMaxAngVel: number, bAddToCurrent: boolean, BoneName: name)
SetPhysicsMaxAngularVelocityInDegrees(NewMaxAngVel: number, bAddToCurrent: boolean, BoneName: name)
SetPhysicsMaxAngularVelocityInRadians(NewMaxAngVel: number, bAddToCurrent: boolean, BoneName: name)
SetPhysMaterialOverride(NewPhysMaterial: PhysicalMaterial)
SetReceivesDecals(bNewReceivesDecals: boolean)
SetReceivesStaticMeshDecals(bNewReceivesStaticMeshDecals: boolean)
SetRenderCustomDepth(bValue: boolean)
SetRenderInMainPass(bValue: boolean)
SetSimulatePhysics(bSimulate: boolean)  --
SetSingleSampleShadowFromStationaryLights(bNewSingleSampleShadowFromStationaryLights: boolean)
SetTranslucencySortDistanceOffset(NewTranslucencySortDistanceOffset: number)
SetTranslucentSortPriority(NewTranslucentSortPriority: integer)  --
SetUseCCD(InUseCCD: boolean, BoneName: name)
SetVisibleInSceneCaptureOnly(bValue: boolean)
SetWalkableSlopeOverride(NewOverride: WalkableSlopeOverride)
WakeAllRigidBodies()
WakeRigidBody(BoneName: name)
WasRecentlyRendered(Tolerance: number) -> boolean  --
```

Values: [`Box`](../values.md#box), [`ECollisionChannel`](../values.md#ecollisionchannel), [`ECollisionEnabled`](../values.md#ecollisionenabled), [`ECollisionResponse`](../values.md#ecollisionresponse), [`EDOFMode`](../values.md#edofmode), [`ERadialImpulseFalloff`](../values.md#eradialimpulsefalloff), [`ERendererStencilMask`](../values.md#erendererstencilmask), [`HitResult`](../values.md#hitresult), [`Vector`](../values.md#vector), [`Vector2D`](../values.md#vector2d), [`Vector4`](../values.md#vector4), [`WalkableSlopeOverride`](../values.md#walkableslopeoverride).

## ProjectileMovementComponent

A kind of [`MovementComponent`](Engine.md#movementcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/UProjectileMovementComponent?application_version=4.27).

```lua
IsInterpolationComplete() -> boolean
IsVelocityUnderSimulationThreshold() -> boolean
LimitVelocity(NewVelocity: Vector) -> Vector
MoveInterpolationTarget(NewLocation: Vector, NewRotation: Rotator)
OnProjectileBounceDelegate__DelegateSignature(ImpactResult: HitResult, ImpactVelocity: Vector)
OnProjectileStopDelegate__DelegateSignature(ImpactResult: HitResult)
ResetInterpolation()
SetInterpolatedComponent(Component: SceneComponent)
SetVelocityInLocalSpace(NewVelocity: Vector)
StopSimulating(HitResult: HitResult)
```

Values: [`HitResult`](../values.md#hitresult), [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## RadialForceActor

A kind of `RigidBodyBase`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/PhysicsEngine/ARadialForceActor?application_version=4.27).

```lua
DisableForce()
EnableForce()
FireImpulse()
ToggleForce()
```

## RadialForceComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/PhysicsEngine/URadialForceComponent?application_version=4.27).

```lua
AddObjectTypeToAffect(ObjectType: EObjectTypeQuery)
FireImpulse()
RemoveObjectTypeToAffect(ObjectType: EObjectTypeQuery)
```

Values: [`EObjectTypeQuery`](../values.md#eobjecttypequery).

## RectLightComponent

A kind of [`LocalLightComponent`](Engine.md#locallightcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/URectLightComponent?application_version=4.27).

```lua
SetBarnDoorAngle(NewValue: number)
SetBarnDoorLength(NewValue: number)
SetSourceHeight(NewValue: number)
SetSourceTexture(bNewValue: Texture)
SetSourceWidth(bNewValue: number)
```

## RuntimeVirtualTexture

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/VT/URuntimeVirtualTexture?application_version=4.27).

```lua
GetPageTableSize() -> integer
GetSize() -> integer
GetTileBorderSize() -> integer
GetTileCount() -> integer
GetTileSize() -> integer
```

## RuntimeVirtualTextureComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/URuntimeVirtualTextureComponent?application_version=4.27).

```lua
Invalidate(WorldBounds: BoxSphereBounds)
```

Values: [`BoxSphereBounds`](../values.md#boxspherebounds).

## SceneCapture2D

A kind of `SceneCapture`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/ASceneCapture2D?application_version=4.27).

```lua
OnInterpToggle(bEnable: boolean)
```

## SceneCaptureComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USceneCaptureComponent?application_version=4.27).

```lua
ClearHiddenComponents()
ClearShowOnlyComponents()
HideActorComponents(InActor: Actor, bIncludeFromChildActors: boolean)
HideComponent(inComponent: PrimitiveComponent)
RemoveShowOnlyActorComponents(InActor: Actor, bIncludeFromChildActors: boolean)
RemoveShowOnlyComponent(inComponent: PrimitiveComponent)
SetCaptureSortPriority(NewCaptureSortPriority: integer)
ShowOnlyActorComponents(InActor: Actor, bIncludeFromChildActors: boolean)
ShowOnlyComponent(inComponent: PrimitiveComponent)
```

## SceneCaptureComponent2D

A kind of [`SceneCaptureComponent`](Engine.md#scenecapturecomponent). [Explained](../scenes.md#scenecapturecomponent2d). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USceneCaptureComponent2D?application_version=4.27).

```lua
AddOrUpdateBlendable(InBlendableObject: Interface, InWeight: number)
CaptureScene()  --
RemoveBlendable(InBlendableObject: Interface)
```

## SceneCaptureComponentCube

A kind of [`SceneCaptureComponent`](Engine.md#scenecapturecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USceneCaptureComponentCube?application_version=4.27).

```lua
CaptureScene()
```

## SceneCaptureCube

A kind of `SceneCapture`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/ASceneCaptureCube?application_version=4.27).

```lua
OnInterpToggle(bEnable: boolean)
```

## SceneComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent). [Explained](../actors.md#scenecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USceneComponent?application_version=4.27).

```lua
DetachFromParent(bMaintainWorldPosition: boolean, bCallModify: boolean)
DoesSocketExist(InSocketName: name) -> boolean  --
GetAllSocketNames() -> list of name  --
GetAttachParent() -> SceneComponent  --
GetAttachSocketName() -> name
GetChildComponent(ChildIndex: integer) -> SceneComponent  --
GetChildrenComponents(bIncludeAllDescendants: boolean) -> Children: list of SceneComponent  --
GetComponentVelocity() -> Vector
GetForwardVector() -> Vector  --
GetNumChildrenComponents() -> integer
GetParentComponents() -> Parents: list of SceneComponent  --
GetPhysicsVolume() -> PhysicsVolume
GetRelativeTransform() -> Transform  --
GetRightVector() -> Vector
GetShouldUpdatePhysicsVolume() -> boolean
GetSocketLocation(InSocketName: name) -> Vector  --
GetSocketQuaternion(InSocketName: name) -> Quat
GetSocketRotation(InSocketName: name) -> Rotator  --
GetSocketTransform(InSocketName: name, TransformSpace: ERelativeTransformSpace) -> Transform  --
GetUpVector() -> Vector  --
IsAnySimulatingPhysics() -> boolean
IsSimulatingPhysics(BoneName: name) -> boolean  --
IsVisible() -> boolean  --
K2_AddLocalOffset(DeltaLocation: Vector, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult
K2_AddLocalRotation(DeltaRotation: Rotator, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_AddLocalTransform(DeltaTransform: Transform, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_AddRelativeLocation(DeltaLocation: Vector, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_AddRelativeRotation(DeltaRotation: Rotator, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_AddWorldOffset(DeltaLocation: Vector, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult
K2_AddWorldRotation(DeltaRotation: Rotator, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_AddWorldTransform(DeltaTransform: Transform, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult
K2_AddWorldTransformKeepScale(DeltaTransform: Transform, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult
K2_AttachTo(InParent: SceneComponent, InSocketName: name, AttachType: EAttachLocation, bWeldSimulatedBodies: boolean) -> boolean
K2_AttachToComponent(Parent: SceneComponent, SocketName: name, LocationRule: EAttachmentRule, RotationRule: EAttachmentRule, ScaleRule: EAttachmentRule, bWeldSimulatedBodies: boolean) -> boolean  --
K2_DetachFromComponent(LocationRule: EDetachmentRule, RotationRule: EDetachmentRule, ScaleRule: EDetachmentRule, bCallModify: boolean)  --
K2_GetComponentLocation() -> Vector  --
K2_GetComponentRotation() -> Rotator  --
K2_GetComponentScale() -> Vector  --
K2_GetComponentToWorld() -> Transform  --
K2_SetRelativeLocation(NewLocation: Vector, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_SetRelativeLocationAndRotation(NewLocation: Vector, NewRotation: Rotator, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_SetRelativeRotation(NewRotation: Rotator, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_SetRelativeTransform(NewTransform: Transform, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_SetWorldLocation(NewLocation: Vector, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_SetWorldLocationAndRotation(NewLocation: Vector, NewRotation: Rotator, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_SetWorldRotation(NewRotation: Rotator, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
K2_SetWorldTransform(NewTransform: Transform, bSweep: boolean, bTeleport: boolean) -> SweepHitResult: HitResult  --
OnRep_AttachChildren()
OnRep_AttachParent()
OnRep_AttachSocketName()
OnRep_Transform()
OnRep_Visibility(OldValue: boolean)
ResetRelativeTransform()  --
SetAbsolute(bNewAbsoluteLocation: boolean, bNewAbsoluteRotation: boolean, bNewAbsoluteScale: boolean)
SetHiddenInGame(NewHidden: boolean, bPropagateToChildren: boolean)  --
SetMobility(NewMobility: EComponentMobility)  --
SetRelativeScale3D(NewScale3D: Vector)  --
SetShouldUpdatePhysicsVolume(bInShouldUpdatePhysicsVolume: boolean)
SetVisibility(bNewVisibility: boolean, bPropagateToChildren: boolean)  --
SetWorldScale3D(NewScale: Vector)  --
SnapTo(InParent: SceneComponent, InSocketName: name) -> boolean
ToggleVisibility(bPropagateToChildren: boolean)
```

Values: [`EAttachLocation`](../values.md#eattachlocation), [`EAttachmentRule`](../values.md#eattachmentrule), [`EComponentMobility`](../values.md#ecomponentmobility), [`EDetachmentRule`](../values.md#edetachmentrule), [`ERelativeTransformSpace`](../values.md#erelativetransformspace), [`HitResult`](../values.md#hitresult), [`Quat`](../values.md#quat), [`Rotator`](../values.md#rotator), [`Transform`](../values.md#transform), [`Vector`](../values.md#vector).

## SkeletalMesh

A kind of `StreamableRenderAsset`. [Explained](../system.md#skeletalmesh). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/USkeletalMesh?application_version=4.27).

```lua
FindSocket(InSocketName: name) -> SkeletalMeshSocket
FindSocketAndIndex(InSocketName: name) -> SkeletalMeshSocket, OutIndex: integer
FindSocketInfo(InSocketName: name) -> SkeletalMeshSocket, OutTransform: Transform, OutBoneIndex: integer, OutIndex: integer
GetBounds() -> BoxSphereBounds
GetDefaultAnimatingRig() -> Object
GetImportedBounds() -> BoxSphereBounds
GetLODSettings() -> SkeletalMeshLODSettings
GetMaterials() -> list of SkeletalMaterial  --
GetMeshClothingAssets() -> list of ClothingAssetBase
GetMorphTargets() -> list of MorphTarget
GetNodeMappingContainer(SourceAsset: Blueprint) -> NodeMappingContainer
GetNodeMappingData() -> list of NodeMappingContainer
GetPhysicsAsset() -> PhysicsAsset  --
GetShadowPhysicsAsset() -> PhysicsAsset
GetSkeleton() -> Skeleton
GetSocketByIndex(Index: integer) -> SkeletalMeshSocket
IsSectionUsingCloth(InSectionIndex: integer, bCheckCorrespondingSections: boolean) -> boolean
K2_GetAllMorphTargetNames() -> list of string
NumSockets() -> integer
SetDefaultAnimatingRig(InAnimatingRig: Object)
SetLODSettings(InLODSettings: SkeletalMeshLODSettings)
SetMaterials(InMaterials: list of SkeletalMaterial)
SetMeshClothingAssets(InMeshClothingAssets: list of ClothingAssetBase)
SetMorphTargets(InMorphTargets: list of MorphTarget)
```

Values: [`BoxSphereBounds`](../values.md#boxspherebounds), [`SkeletalMaterial`](../values.md#skeletalmaterial), [`Transform`](../values.md#transform).

## SkeletalMeshActor

A kind of [`Actor`](Engine.md#actor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Animation/ASkeletalMeshActor?application_version=4.27).

```lua
OnRep_ReplicatedMaterial0()
OnRep_ReplicatedMaterial1()
OnRep_ReplicatedMesh()
OnRep_ReplicatedPhysAsset()
```

## SkeletalMeshComponent

A kind of [`SkinnedMeshComponent`](Engine.md#skinnedmeshcomponent). [Explained](../meshes.md#skeletalmeshcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USkeletalMeshComponent?application_version=4.27).

```lua
AccumulateAllBodiesBelowPhysicsBlendWeight(InBoneName: name, AddPhysicsBlendWeight: number, bSkipCustomPhysicsType: boolean)
AddForceToAllBodiesBelow(Force: Vector, BoneName: name, bAccelChange: boolean, bIncludeSelf: boolean)
AddImpulseToAllBodiesBelow(Impulse: Vector, BoneName: name, bVelChange: boolean, bIncludeSelf: boolean)
AllowAnimCurveEvaluation(NameOfCurve: name, bAllow: boolean)
BindClothToMasterPoseComponent()
BreakConstraint(Impulse: Vector, HitLocation: Vector, InBoneName: name)
ClearMorphTargets()
FindConstraintBoneName(ConstraintIndex: integer) -> name
ForceClothNextUpdateTeleport()
ForceClothNextUpdateTeleportAndReset()
GetAllowedAnimCurveEvaluate() -> boolean
GetAllowRigidBodyAnimNode() -> boolean
GetAnimationMode() -> EAnimationMode  --
GetAnimClass() -> class of Object
GetAnimInstance() -> AnimInstance  --
GetBoneMass(BoneName: name, bScaleMass: boolean) -> number
GetClothingSimulationInteractor() -> ClothingSimulationInteractor
GetClothMaxDistanceScale() -> number
GetCurrentJointAngles(InBoneName: name) -> Swing1Angle: number, TwistAngle: number, Swing2Angle: number
GetDisableAnimCurves() -> boolean
GetDisablePostProcessBlueprint() -> boolean
GetFloatAttribute(BoneName: name, AttributeName: name, DefaultValue: number, LookupType: ECustomBoneAttributeLookup) -> boolean, OutValue: number
GetFloatAttribute_Ref(BoneName: name, AttributeName: name, OutValue: number, LookupType: ECustomBoneAttributeLookup) -> boolean, OutValue: number
GetIntegerAttribute(BoneName: name, AttributeName: name, DefaultValue: integer, LookupType: ECustomBoneAttributeLookup) -> boolean, OutValue: integer
GetIntegerAttribute_Ref(BoneName: name, AttributeName: name, OutValue: integer, LookupType: ECustomBoneAttributeLookup) -> boolean, OutValue: integer
GetLinkedAnimGraphInstanceByTag(InTag: name) -> AnimInstance
GetLinkedAnimGraphInstancesByTag(InTag: name) -> OutLinkedInstances: list of AnimInstance
GetLinkedAnimLayerInstanceByClass(InClass: class of AnimInstance) -> AnimInstance
GetLinkedAnimLayerInstanceByGroup(InGroup: name) -> AnimInstance
GetMorphTarget(MorphTargetName: name) -> number
GetPlayRate() -> number  --
GetPosition() -> number
GetPostProcessInstance() -> AnimInstance  --
GetSkeletalCenterOfMass() -> Vector
GetStringAttribute(BoneName: name, AttributeName: name, DefaultValue: string, LookupType: ECustomBoneAttributeLookup) -> boolean, OutValue: string
GetStringAttribute_Ref(BoneName: name, AttributeName: name, OutValue: string, LookupType: ECustomBoneAttributeLookup) -> boolean, OutValue: string
GetTeleportDistanceThreshold() -> number
GetTeleportRotationThreshold() -> number
HasValidAnimationInstance() -> boolean
IsBodyGravityEnabled(BoneName: name) -> boolean
IsClothingSimulationSuspended() -> boolean
IsPlaying() -> boolean  --
K2_GetClosestPointOnPhysicsAsset(WorldPosition: Vector) -> boolean, ClosestWorldPosition: Vector, Normal: Vector, BoneName: name, Distance: number
LinkAnimClassLayers(InClass: class of AnimInstance)
LinkAnimGraphByTag(InTag: name, InClass: class of AnimInstance)
OverrideAnimationData(InAnimToPlay: AnimationAsset, bIsLooping: boolean, bIsPlaying: boolean, Position: number, PlayRate: number)  --
Play(bLooping: boolean)  --
PlayAnimation(NewAnimToPlay: AnimationAsset, bLooping: boolean)  --
ResetAllBodiesSimulatePhysics()
ResetAllowedAnimCurveEvaluation()
ResetAnimInstanceDynamics(InTeleportType: ETeleportType)
ResetClothTeleportMode()
ResumeClothingSimulation()
SetAllBodiesBelowPhysicsBlendWeight(InBoneName: name, PhysicsBlendWeight: number, bSkipCustomPhysicsType: boolean, bIncludeSelf: boolean)
SetAllBodiesBelowSimulatePhysics(InBoneName: name, bNewSimulate: boolean, bIncludeSelf: boolean)
SetAllBodiesPhysicsBlendWeight(PhysicsBlendWeight: number, bSkipCustomPhysicsType: boolean)
SetAllBodiesSimulatePhysics(bNewSimulate: boolean)
SetAllMotorsAngularDriveParams(InSpring: number, InDamping: number, InForceLimit: number, bSkipCustomPhysicsType: boolean)
SetAllMotorsAngularPositionDrive(bEnableSwingDrive: boolean, bEnableTwistDrive: boolean, bSkipCustomPhysicsType: boolean)
SetAllMotorsAngularVelocityDrive(bEnableSwingDrive: boolean, bEnableTwistDrive: boolean, bSkipCustomPhysicsType: boolean)
SetAllowAnimCurveEvaluation(bInAllow: boolean)
SetAllowedAnimCurvesEvaluation(list: list of name, bAllow: boolean)
SetAllowRigidBodyAnimNode(bInAllow: boolean, bReinitAnim: boolean)
SetAngularLimits(InBoneName: name, Swing1LimitAngle: number, TwistLimitAngle: number, Swing2LimitAngle: number)
SetAnimation(NewAnimToPlay: AnimationAsset)  --
SetAnimationMode(InAnimationMode: EAnimationMode)  --
SetAnimClass(NewClass: class of Object)  --
SetBodyNotifyRigidBodyCollision(bNewNotifyRigidBodyCollision: boolean, BoneName: name)
SetClothMaxDistanceScale(Scale: number)
SetConstraintProfile(JointName: name, ProfileName: name, bDefaultIfNotFound: boolean)
SetConstraintProfileForAll(ProfileName: name, bDefaultIfNotFound: boolean)
SetDisableAnimCurves(bInDisableAnimCurves: boolean)
SetDisablePostProcessBlueprint(bInDisablePostProcess: boolean)
SetEnableBodyGravity(bEnableGravity: boolean, BoneName: name)
SetEnableGravityOnAllBodiesBelow(bEnableGravity: boolean, BoneName: name, bIncludeSelf: boolean)
SetEnablePhysicsBlending(bNewBlendPhysics: boolean)
SetMorphTarget(MorphTargetName: name, Value: number, bRemoveZeroWeight: boolean)
SetNotifyRigidBodyCollisionBelow(bNewNotifyRigidBodyCollision: boolean, BoneName: name, bIncludeSelf: boolean)
SetPhysicsBlendWeight(PhysicsBlendWeight: number)
SetPlayRate(rate: number)  --
SetPosition(InPos: number, bFireNotifies: boolean)  --
SetTeleportDistanceThreshold(Threshold: number)
SetTeleportRotationThreshold(Threshold: number)
SetUpdateAnimationInEditor(NewUpdateState: boolean)
SetUpdateClothInEditor(NewUpdateState: boolean)
SnapshotPose(Snapshot: PoseSnapshot) -> Snapshot: PoseSnapshot
Stop()  --
SuspendClothingSimulation()
TermBodiesBelow(ParentBoneName: name)
ToggleDisablePostProcessBlueprint()
UnbindClothFromMasterPoseComponent(bRestoreSimulationSpace: boolean)
UnlinkAnimClassLayers(InClass: class of AnimInstance)
```

Values: [`EAnimationMode`](../values.md#eanimationmode), [`ECustomBoneAttributeLookup`](../values.md#ecustomboneattributelookup), [`ETeleportType`](../values.md#eteleporttype), [`PoseSnapshot`](../values.md#posesnapshot), [`Vector`](../values.md#vector).

## SkeletalMeshSocket

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/USkeletalMeshSocket?application_version=4.27).

```lua
GetSocketLocation(SkelComp: SkeletalMeshComponent) -> Vector
InitializeSocketFromLocation(SkelComp: SkeletalMeshComponent, WorldLocation: Vector, WorldNormal: Vector)
```

Values: [`Vector`](../values.md#vector).

## SkinnedMeshComponent

A kind of [`MeshComponent`](Engine.md#meshcomponent). [Explained](../meshes.md#skinnedmeshcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USkinnedMeshComponent?application_version=4.27).

```lua
BoneIsChildOf(BoneName: name, ParentBoneName: name) -> boolean
ClearSkinWeightOverride(LODIndex: integer)
ClearSkinWeightProfile()
ClearVertexColorOverride(LODIndex: integer)
FindClosestBone_K2(TestLocation: Vector, IgnoreScale: number, bRequirePhysicsAsset: boolean) -> name, BoneLocation: Vector
GetBoneIndex(BoneName: name) -> integer
GetBoneName(BoneIndex: integer) -> name
GetCurrentSkinWeightProfileName() -> name
GetDeltaTransformFromRefPose(BoneName: name, BaseName: name) -> Transform
GetForcedLOD() -> integer
GetNumBones() -> integer
GetNumLODs() -> integer  --
GetParentBone(BoneName: name) -> name  --
GetRefPosePosition(BoneIndex: integer) -> Vector
GetSocketBoneName(InSocketName: name) -> name
GetTwistAndSwingAngleOfDeltaRotationFromRefPose(BoneName: name) -> boolean, OutTwistAngle: number, OutSwingAngle: number
GetVertexOffsetUsage(LODIndex: integer) -> integer
HideBoneByName(BoneName: name, PhysBodyOption: EPhysBodyOp)  --
IsBoneHiddenByName(BoneName: name) -> boolean
IsMaterialSectionShown(MaterialID: integer, LODIndex: integer) -> boolean
IsUsingSkinWeightProfile() -> boolean
SetCapsuleIndirectShadowMinVisibility(NewValue: number)
SetCastCapsuleDirectShadow(bNewValue: boolean)
SetCastCapsuleIndirectShadow(bNewValue: boolean)
SetForcedLOD(InNewForcedLOD: integer)  --
SetMasterPoseComponent(NewMasterBoneComponent: SkinnedMeshComponent, bForceUpdate: boolean)  --
SetMinLOD(InNewMinLOD: integer)
SetPhysicsAsset(NewPhysicsAsset: PhysicsAsset, bForceReInit: boolean)
SetPostSkinningOffsets(LODIndex: integer, Offsets: list of Vector)
SetPreSkinningOffsets(LODIndex: integer, Offsets: list of Vector)
SetRenderStatic(bNewValue: boolean)
SetSkeletalMesh(NewMesh: SkeletalMesh, bReinitPose: boolean)  --
SetSkinWeightOverride(LODIndex: integer, SkinWeights: list of SkelMeshSkinWeightInfo)
SetSkinWeightProfile(InProfileName: name) -> boolean
SetVertexColorOverride_LinearColor(LODIndex: integer, VertexColors: list of LinearColor)
SetVertexOffsetUsage(LODIndex: integer, Usage: integer)
ShowAllMaterialSections(LODIndex: integer)
ShowMaterialSection(MaterialID: integer, SectionIndex: integer, bShow: boolean, LODIndex: integer)  --
TransformFromBoneSpace(BoneName: name, InPosition: Vector, InRotation: Rotator) -> OutPosition: Vector, OutRotation: Rotator
TransformToBoneSpace(BoneName: name, InPosition: Vector, InRotation: Rotator) -> OutPosition: Vector, OutRotation: Rotator
UnHideBoneByName(BoneName: name)  --
UnloadSkinWeightProfile(InProfileName: name)
```

Values: [`EPhysBodyOp`](../values.md#ephysbodyop), [`LinearColor`](../values.md#linearcolor), [`Rotator`](../values.md#rotator), [`SkelMeshSkinWeightInfo`](../values.md#skelmeshskinweightinfo), [`Transform`](../values.md#transform), [`Vector`](../values.md#vector).

## SkyAtmosphereComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USkyAtmosphereComponent?application_version=4.27).

```lua
GetAtmosphereTransmitanceOnGroundAtPlanetTop(DirectionalLight: DirectionalLightComponent) -> LinearColor
OverrideAtmosphereLightDirection(AtmosphereLightIndex: integer, LightDirection: Vector)
SetAerialPespectiveViewDistanceScale(NewValue: number)
SetAtmosphereHeight(NewValue: number)
SetHeightFogContribution(NewValue: number)
SetMieAbsorption(NewValue: LinearColor)
SetMieAbsorptionScale(NewValue: number)
SetMieAnisotropy(NewValue: number)
SetMieExponentialDistribution(NewValue: number)
SetMieScattering(NewValue: LinearColor)
SetMieScatteringScale(NewValue: number)
SetMultiScatteringFactor(NewValue: number)
SetOtherAbsorption(NewValue: LinearColor)
SetOtherAbsorptionScale(NewValue: number)
SetRayleighExponentialDistribution(NewValue: number)
SetRayleighScattering(NewValue: LinearColor)
SetRayleighScatteringScale(NewValue: number)
SetSkyLuminanceFactor(NewValue: LinearColor)
```

Values: [`LinearColor`](../values.md#linearcolor), [`Vector`](../values.md#vector).

## SkyLight

A kind of `Info`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/ASkyLight?application_version=4.27).

```lua
OnRep_bEnabled()
```

## SkyLightComponent

A kind of [`LightComponentBase`](Engine.md#lightcomponentbase). [Explained](../look.md#skylightcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USkyLightComponent?application_version=4.27).

```lua
RecaptureSky()  --
SetCubemap(NewCubemap: TextureCube)  --
SetCubemapBlend(SourceCubemap: TextureCube, DestinationCubemap: TextureCube, InBlendFraction: number)
SetIndirectLightingIntensity(NewIntensity: number)
SetIntensity(NewIntensity: number)  --
SetLightColor(NewLightColor: LinearColor)  --
SetLowerHemisphereColor(InLowerHemisphereColor: LinearColor)
SetMinOcclusion(InMinOcclusion: number)
SetOcclusionContrast(InOcclusionContrast: number)
SetOcclusionExponent(InOcclusionExponent: number)
SetOcclusionTint(InTint: Color)
SetVolumetricScatteringIntensity(NewIntensity: number)
```

Values: [`Color`](../values.md#color), [`LinearColor`](../values.md#linearcolor).

## SoundSubmix

A kind of `SoundSubmixWithParentBase`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Sound/USoundSubmix?application_version=4.27).

```lua
AddEnvelopeFollowerDelegate(OnSubmixEnvelopeBP: function)
AddSpectralAnalysisDelegate(InBandSettings: list of SoundSubmixSpectralAnalysisBandSettings, OnSubmixSpectralAnalysisBP: function, UpdateRate: number, DecibelNoiseFloor: number, bDoNormalize: boolean, bDoAutoRange: boolean, AutoRangeAttackTime: number, AutoRangeReleaseTime: number)
RemoveSpectralAnalysisDelegate(OnSubmixSpectralAnalysisBP: function)
SetSubmixOutputVolume(InOutputVolume: number)
StartEnvelopeFollowing()
StartRecordingOutput(ExpectedDuration: number)
StartSpectralAnalysis(FFTSize: EFFTSize, InterpolationMethod: EFFTPeakInterpolationMethod, WindowType: EFFTWindowType, HopSize: number, SpectrumType: EAudioSpectrumType)
StopEnvelopeFollowing()
StopRecordingOutput(ExportType: EAudioRecordingExportType, Name: string, Path: string, ExistingSoundWaveToOverwrite: SoundWave)
StopSpectralAnalysis()
```

Values: [`EAudioRecordingExportType`](../values.md#eaudiorecordingexporttype), [`EAudioSpectrumType`](../values.md#eaudiospectrumtype), [`EFFTPeakInterpolationMethod`](../values.md#efftpeakinterpolationmethod), [`EFFTSize`](../values.md#efftsize), [`EFFTWindowType`](../values.md#efftwindowtype), [`SoundSubmixSpectralAnalysisBandSettings`](../values.md#soundsubmixspectralanalysisbandsettings).

## SphereComponent

A kind of `ShapeComponent`. [Explained](../collision.md#spherecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USphereComponent?application_version=4.27).

```lua
GetScaledSphereRadius() -> number
GetShapeScale() -> number  --
GetUnscaledSphereRadius() -> number
SetSphereRadius(InSphereRadius: number, bUpdateOverlaps: boolean)  --
```

## SplineComponent

A kind of [`PrimitiveComponent`](Engine.md#primitivecomponent). [Explained](../splines.md#splinecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USplineComponent?application_version=4.27).

```lua
AddPoint(Point: SplinePoint, bUpdateSpline: boolean)
AddPoints(Points: list of SplinePoint, bUpdateSpline: boolean)  --
AddSplineLocalPoint(Position: Vector)
AddSplinePoint(Position: Vector, CoordinateSpace: ESplineCoordinateSpace, bUpdateSpline: boolean)  --
AddSplinePointAtIndex(Position: Vector, Index: integer, CoordinateSpace: ESplineCoordinateSpace, bUpdateSpline: boolean)  --
AddSplineWorldPoint(Position: Vector)
ClearSplinePoints(bUpdateSpline: boolean)  --
FindDirectionClosestToWorldLocation(WorldLocation: Vector, CoordinateSpace: ESplineCoordinateSpace) -> Vector  --
FindInputKeyClosestToWorldLocation(WorldLocation: Vector) -> number  --
FindLocationClosestToWorldLocation(WorldLocation: Vector, CoordinateSpace: ESplineCoordinateSpace) -> Vector  --
FindRightVectorClosestToWorldLocation(WorldLocation: Vector, CoordinateSpace: ESplineCoordinateSpace) -> Vector
FindRollClosestToWorldLocation(WorldLocation: Vector, CoordinateSpace: ESplineCoordinateSpace) -> number
FindRotationClosestToWorldLocation(WorldLocation: Vector, CoordinateSpace: ESplineCoordinateSpace) -> Rotator
FindScaleClosestToWorldLocation(WorldLocation: Vector) -> Vector
FindTangentClosestToWorldLocation(WorldLocation: Vector, CoordinateSpace: ESplineCoordinateSpace) -> Vector
FindTransformClosestToWorldLocation(WorldLocation: Vector, CoordinateSpace: ESplineCoordinateSpace, bUseScale: boolean) -> Transform
FindUpVectorClosestToWorldLocation(WorldLocation: Vector, CoordinateSpace: ESplineCoordinateSpace) -> Vector
GetArriveTangentAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Vector  --
GetDefaultUpVector(CoordinateSpace: ESplineCoordinateSpace) -> Vector
GetDirectionAtDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace) -> Vector  --
GetDirectionAtSplineInputKey(InKey: number, CoordinateSpace: ESplineCoordinateSpace) -> Vector
GetDirectionAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Vector  --
GetDirectionAtTime(Time: number, CoordinateSpace: ESplineCoordinateSpace, bUseConstantVelocity: boolean) -> Vector
GetDistanceAlongSplineAtSplineInputKey(InKey: number) -> number  --
GetDistanceAlongSplineAtSplinePoint(PointIndex: integer) -> number  --
GetFloatPropertyAtSplineInputKey(InKey: number, PropertyName: name) -> number
GetFloatPropertyAtSplinePoint(Index: integer, PropertyName: name) -> number
GetInputKeyAtDistanceAlongSpline(Distance: number) -> number
GetLeaveTangentAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Vector  --
GetLocalLocationAndTangentAtSplinePoint(PointIndex: integer) -> LocalLocation: Vector, LocalTangent: Vector
GetLocationAndTangentAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Location: Vector, Tangent: Vector
GetLocationAtDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace) -> Vector  --
GetLocationAtSplineInputKey(InKey: number, CoordinateSpace: ESplineCoordinateSpace) -> Vector  --
GetLocationAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Vector  --
GetLocationAtTime(Time: number, CoordinateSpace: ESplineCoordinateSpace, bUseConstantVelocity: boolean) -> Vector
GetNumberOfSplinePoints() -> integer  --
GetNumberOfSplineSegments() -> integer
GetRightVectorAtDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace) -> Vector
GetRightVectorAtSplineInputKey(InKey: number, CoordinateSpace: ESplineCoordinateSpace) -> Vector
GetRightVectorAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Vector
GetRightVectorAtTime(Time: number, CoordinateSpace: ESplineCoordinateSpace, bUseConstantVelocity: boolean) -> Vector
GetRollAtDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace) -> number
GetRollAtSplineInputKey(InKey: number, CoordinateSpace: ESplineCoordinateSpace) -> number
GetRollAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> number
GetRollAtTime(Time: number, CoordinateSpace: ESplineCoordinateSpace, bUseConstantVelocity: boolean) -> number
GetRotationAtDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace) -> Rotator  --
GetRotationAtSplineInputKey(InKey: number, CoordinateSpace: ESplineCoordinateSpace) -> Rotator
GetRotationAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Rotator  --
GetRotationAtTime(Time: number, CoordinateSpace: ESplineCoordinateSpace, bUseConstantVelocity: boolean) -> Rotator
GetScaleAtDistanceAlongSpline(Distance: number) -> Vector
GetScaleAtSplineInputKey(InKey: number) -> Vector
GetScaleAtSplinePoint(PointIndex: integer) -> Vector  --
GetScaleAtTime(Time: number, bUseConstantVelocity: boolean) -> Vector
GetSplineLength() -> number  --
GetSplinePointType(PointIndex: integer) -> ESplinePointType  --
GetTangentAtDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace) -> Vector  --
GetTangentAtSplineInputKey(InKey: number, CoordinateSpace: ESplineCoordinateSpace) -> Vector
GetTangentAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Vector
GetTangentAtTime(Time: number, CoordinateSpace: ESplineCoordinateSpace, bUseConstantVelocity: boolean) -> Vector
GetTransformAtDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace, bUseScale: boolean) -> Transform  --
GetTransformAtSplineInputKey(InKey: number, CoordinateSpace: ESplineCoordinateSpace, bUseScale: boolean) -> Transform
GetTransformAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace, bUseScale: boolean) -> Transform  --
GetTransformAtTime(Time: number, CoordinateSpace: ESplineCoordinateSpace, bUseConstantVelocity: boolean, bUseScale: boolean) -> Transform  --
GetUpVectorAtDistanceAlongSpline(Distance: number, CoordinateSpace: ESplineCoordinateSpace) -> Vector  --
GetUpVectorAtSplineInputKey(InKey: number, CoordinateSpace: ESplineCoordinateSpace) -> Vector
GetUpVectorAtSplinePoint(PointIndex: integer, CoordinateSpace: ESplineCoordinateSpace) -> Vector  --
GetUpVectorAtTime(Time: number, CoordinateSpace: ESplineCoordinateSpace, bUseConstantVelocity: boolean) -> Vector
GetVectorPropertyAtSplineInputKey(InKey: number, PropertyName: name) -> Vector
GetVectorPropertyAtSplinePoint(Index: integer, PropertyName: name) -> Vector
GetWorldDirectionAtDistanceAlongSpline(Distance: number) -> Vector
GetWorldDirectionAtTime(Time: number, bUseConstantVelocity: boolean) -> Vector
GetWorldLocationAtDistanceAlongSpline(Distance: number) -> Vector
GetWorldLocationAtSplinePoint(PointIndex: integer) -> Vector
GetWorldLocationAtTime(Time: number, bUseConstantVelocity: boolean) -> Vector
GetWorldRotationAtDistanceAlongSpline(Distance: number) -> Rotator
GetWorldRotationAtTime(Time: number, bUseConstantVelocity: boolean) -> Rotator
GetWorldTangentAtDistanceAlongSpline(Distance: number) -> Vector
IsClosedLoop() -> boolean  --
RemoveSplinePoint(Index: integer, bUpdateSpline: boolean)  --
SetClosedLoop(bInClosedLoop: boolean, bUpdateSpline: boolean)  --
SetClosedLoopAtPosition(bInClosedLoop: boolean, Key: number, bUpdateSpline: boolean)
SetDefaultUpVector(UpVector: Vector, CoordinateSpace: ESplineCoordinateSpace)
SetDrawDebug(bShow: boolean)
SetLocationAtSplinePoint(PointIndex: integer, InLocation: Vector, CoordinateSpace: ESplineCoordinateSpace, bUpdateSpline: boolean)  --
SetRotationAtSplinePoint(PointIndex: integer, InRotation: Rotator, CoordinateSpace: ESplineCoordinateSpace, bUpdateSpline: boolean)  --
SetScaleAtSplinePoint(PointIndex: integer, InScaleVector: Vector, bUpdateSpline: boolean)  --
SetSelectedSplineSegmentColor(SegmentColor: LinearColor)
SetSplineLocalPoints(Points: list of Vector)
SetSplinePoints(Points: list of Vector, CoordinateSpace: ESplineCoordinateSpace, bUpdateSpline: boolean)
SetSplinePointType(PointIndex: integer, Type: ESplinePointType, bUpdateSpline: boolean)  --
SetSplineWorldPoints(Points: list of Vector)
SetTangentAtSplinePoint(PointIndex: integer, InTangent: Vector, CoordinateSpace: ESplineCoordinateSpace, bUpdateSpline: boolean)  --
SetTangentColor(TangentColor: LinearColor)
SetTangentsAtSplinePoint(PointIndex: integer, InArriveTangent: Vector, InLeaveTangent: Vector, CoordinateSpace: ESplineCoordinateSpace, bUpdateSpline: boolean)  --
SetUnselectedSplineSegmentColor(SegmentColor: LinearColor)
SetUpVectorAtSplinePoint(PointIndex: integer, InUpVector: Vector, CoordinateSpace: ESplineCoordinateSpace, bUpdateSpline: boolean)  --
SetWorldLocationAtSplinePoint(PointIndex: integer, InLocation: Vector)
UpdateSpline()  --
```

Values: [`ESplineCoordinateSpace`](../values.md#esplinecoordinatespace), [`ESplinePointType`](../values.md#esplinepointtype), [`LinearColor`](../values.md#linearcolor), [`Rotator`](../values.md#rotator), [`SplinePoint`](../values.md#splinepoint), [`Transform`](../values.md#transform), [`Vector`](../values.md#vector).

## SplineMeshComponent

A kind of [`StaticMeshComponent`](Engine.md#staticmeshcomponent). [Explained](../splines.md#splinemeshcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USplineMeshComponent?application_version=4.27).

```lua
GetBoundaryMax() -> number
GetBoundaryMin() -> number
GetEndOffset() -> Vector2D
GetEndPosition() -> Vector  --
GetEndRoll() -> number
GetEndScale() -> Vector2D
GetEndTangent() -> Vector  --
GetForwardAxis() -> ESplineMeshAxis
GetSplineUpDir() -> Vector
GetStartOffset() -> Vector2D
GetStartPosition() -> Vector  --
GetStartRoll() -> number
GetStartScale() -> Vector2D
GetStartTangent() -> Vector  --
SetBoundaryMax(InBoundaryMax: number, bUpdateMesh: boolean)
SetBoundaryMin(InBoundaryMin: number, bUpdateMesh: boolean)
SetEndOffset(endOffset: Vector2D, bUpdateMesh: boolean)
SetEndPosition(EndPos: Vector, bUpdateMesh: boolean)
SetEndRoll(EndRoll: number, bUpdateMesh: boolean)  --
SetEndScale(EndScale: Vector2D, bUpdateMesh: boolean)
SetEndTangent(EndTangent: Vector, bUpdateMesh: boolean)
SetForwardAxis(InForwardAxis: ESplineMeshAxis, bUpdateMesh: boolean)  --
SetSplineUpDir(InSplineUpDir: Vector, bUpdateMesh: boolean)  --
SetStartAndEnd(StartPos: Vector, StartTangent: Vector, EndPos: Vector, EndTangent: Vector, bUpdateMesh: boolean)  --
SetStartOffset(startOffset: Vector2D, bUpdateMesh: boolean)
SetStartPosition(StartPos: Vector, bUpdateMesh: boolean)
SetStartRoll(StartRoll: number, bUpdateMesh: boolean)  --
SetStartScale(StartScale: Vector2D, bUpdateMesh: boolean)
SetStartTangent(StartTangent: Vector, bUpdateMesh: boolean)
UpdateMesh()  --
```

Values: [`ESplineMeshAxis`](../values.md#esplinemeshaxis), [`Vector`](../values.md#vector), [`Vector2D`](../values.md#vector2d).

## SpotLight

A kind of [`Light`](Engine.md#light). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/ASpotLight?application_version=4.27).

```lua
SetInnerConeAngle(NewInnerConeAngle: number)
SetOuterConeAngle(NewOuterConeAngle: number)
```

## SpotLightComponent

A kind of [`PointLightComponent`](Engine.md#pointlightcomponent). [Explained](../look.md#spotlightcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USpotLightComponent?application_version=4.27).

```lua
SetInnerConeAngle(NewInnerConeAngle: number)  --
SetOuterConeAngle(NewOuterConeAngle: number)  --
```

## SpringArmComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Explained](../camera.md#springarmcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/USpringArmComponent?application_version=4.27).

```lua
GetTargetRotation() -> Rotator
GetUnfixedCameraPosition() -> Vector  --
IsCollisionFixApplied() -> boolean
```

Values: [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## StaticMesh

A kind of `StreamableRenderAsset`. [Explained](../meshes.md#staticmesh). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/UStaticMesh?application_version=4.27).

```lua
AddMaterial(Material: MaterialInterface) -> name
AddSocket(Socket: StaticMeshSocket)
BuildFromStaticMeshDescriptions(StaticMeshDescriptions: list of StaticMeshDescription, bBuildSimpleCollision: boolean)
CreateStaticMeshDescription(Outer: Object) -> StaticMeshDescription
FindSocket(InSocketName: name) -> StaticMeshSocket
GetBoundingBox() -> Box
GetBounds() -> BoxSphereBounds
GetMaterial(MaterialIndex: integer) -> MaterialInterface
GetMaterialIndex(MaterialSlotName: name) -> integer
GetMinimumLODForPlatform(PlatformName: name) -> integer
GetMinimumLODForPlatforms() -> PlatformMinimumLODs: map of name to integer
GetNumLODs() -> integer
GetNumSections(InLOD: integer) -> integer
GetStaticMaterials() -> list of StaticMaterial  --
RemoveSocket(Socket: StaticMeshSocket)
SetStaticMaterials(InStaticMaterials: list of StaticMaterial)
```

Values: [`Box`](../values.md#box), [`BoxSphereBounds`](../values.md#boxspherebounds), [`StaticMaterial`](../values.md#staticmaterial).

## StaticMeshActor

A kind of [`Actor`](Engine.md#actor). [Explained](../actors.md#staticmeshactor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/AStaticMeshActor?application_version=4.27).

```lua
SetMobility(InMobility: EComponentMobility)  --
```

Values: [`EComponentMobility`](../values.md#ecomponentmobility).

## StaticMeshComponent

A kind of [`MeshComponent`](Engine.md#meshcomponent). [Explained](../meshes.md#staticmeshcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UStaticMeshComponent?application_version=4.27).

```lua
GetLocalBounds() -> Min: Vector, Max: Vector
OnRep_StaticMesh(OldStaticMesh: StaticMesh)
SetDistanceFieldSelfShadowBias(NewValue: number)
SetEvaluateWorldPositionOffsetInRayTracing(NewValue: boolean)
SetForcedLodModel(NewForcedLodModel: integer)
SetLODDistanceScale(NewLODDistanceScale: number)  --
SetReverseCulling(ReverseCulling: boolean)
SetStaticMesh(NewMesh: StaticMesh) -> boolean  --
```

Values: [`Vector`](../values.md#vector).

## StereoLayerComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UStereoLayerComponent?application_version=4.27).

```lua
GetLeftTexture() -> Texture
GetPriority() -> integer
GetQuadSize() -> Vector2D
GetTexture() -> Texture
GetUVRect() -> Box2D
MarkTextureForUpdate()
SetEquirectProps(InScaleBiases: EquirectProps)
SetLeftTexture(InTexture: Texture)
SetPriority(InPriority: integer)
SetQuadSize(InQuadSize: Vector2D)
SetTexture(InTexture: Texture)
SetUVRect(InUVRect: Box2D)
```

Values: [`Box2D`](../values.md#box2d), [`EquirectProps`](../values.md#equirectprops), [`Vector2D`](../values.md#vector2d).

## StereoLayerFunctionLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.stereo_layer`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UStereoLayerFunctionLibrary?application_version=4.27).

```lua
EnableAutoLoadingSplashScreen(InAutoShowEnabled: boolean)
HideSplashScreen()
SetSplashScreen(Texture: Texture, Scale: Vector2D, Offset: Vector, bShowLoadingMovie: boolean, bShowOnSet: boolean)
ShowSplashScreen()
```

Values: [`Vector`](../values.md#vector), [`Vector2D`](../values.md#vector2d).

## StereoLayerShapeCylinder

A kind of `StereoLayerShape`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UStereoLayerShapeCylinder?application_version=4.27).

```lua
SetHeight(InHeight: integer)
SetOverlayArc(InOverlayArc: number)
SetRadius(InRadius: number)
```

## StereoLayerShapeEquirect

A kind of `StereoLayerShape`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UStereoLayerShapeEquirect?application_version=4.27).

```lua
SetEquirectProps(InScaleBiases: EquirectProps)
```

Values: [`EquirectProps`](../values.md#equirectprops).

## SubsystemBlueprintLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.subsystem`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Subsystems/USubsystemBlueprintLibrary?application_version=4.27).

```lua
GetEngineSubsystem(Class: class of EngineSubsystem) -> EngineSubsystem
GetGameInstanceSubsystem(ContextObject: Object, Class: class of GameInstanceSubsystem) -> GameInstanceSubsystem
GetLocalPlayerSubsystem(ContextObject: Object, Class: class of LocalPlayerSubsystem) -> LocalPlayerSubsystem
GetLocalPlayerSubSystemFromPlayerController(PlayerController: PlayerController, Class: class of LocalPlayerSubsystem) -> LocalPlayerSubsystem
GetWorldSubsystem(ContextObject: Object, Class: class of WorldSubsystem) -> WorldSubsystem
```

## TextRenderComponent

A kind of [`PrimitiveComponent`](Engine.md#primitivecomponent). [Explained](../look.md#textrendercomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UTextRenderComponent?application_version=4.27).

```lua
GetTextLocalSize() -> Vector
GetTextWorldSize() -> Vector
K2_SetText(Value: text)  --
SetFont(Value: Font)
SetHorizontalAlignment(Value: EHorizTextAligment)
SetHorizSpacingAdjust(Value: number)
SetText(Value: string)
SetTextMaterial(Material: MaterialInterface)
SetTextRenderColor(Value: Color)  --
SetVerticalAlignment(Value: EVerticalTextAligment)
SetVertSpacingAdjust(Value: number)
SetWorldSize(Value: number)
SetXScale(Value: number)
SetYScale(Value: number)
```

Values: [`Color`](../values.md#color), [`EHorizTextAligment`](../values.md#ehoriztextaligment), [`EVerticalTextAligment`](../values.md#everticaltextaligment), [`Vector`](../values.md#vector).

## Texture2D

A kind of `Texture`. [Explained](../look.md#texture2d). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/UTexture2D?application_version=4.27).

```lua
Blueprint_GetSizeX() -> integer  --
Blueprint_GetSizeY() -> integer  --
```

## TimecodeProvider

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/UTimecodeProvider?application_version=4.27).

```lua
FetchAndUpdate()
FetchTimecode() -> boolean, OutFrameTime: QualifiedFrameTime
GetDelayedQualifiedFrameTime() -> QualifiedFrameTime
GetDelayedTimecode() -> Timecode
GetFrameRate() -> FrameRate
GetQualifiedFrameTime() -> QualifiedFrameTime
GetSynchronizationState() -> ETimecodeProviderSynchronizationState
GetTimecode() -> Timecode
```

Values: [`ETimecodeProviderSynchronizationState`](../values.md#etimecodeprovidersynchronizationstate), [`FrameRate`](../values.md#framerate), [`QualifiedFrameTime`](../values.md#qualifiedframetime), [`Timecode`](../values.md#timecode).

## TimelineComponent

A kind of [`ActorComponent`](Engine.md#actorcomponent). [Explained](../scenes.md#timelinecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UTimelineComponent?application_version=4.27).

```lua
GetIgnoreTimeDilation() -> boolean
GetPlaybackPosition() -> number  --
GetPlayRate() -> number
GetTimelineLength() -> number  --
IsLooping() -> boolean
IsPlaying() -> boolean  --
IsReversing() -> boolean  --
OnRep_Timeline()
Play()  --
PlayFromStart()  --
reverse()  --
ReverseFromEnd()  --
SetFloatCurve(NewFloatCurve: CurveFloat, FloatTrackName: name)  --
SetIgnoreTimeDilation(bNewIgnoreTimeDilation: boolean)
SetLinearColorCurve(NewLinearColorCurve: CurveLinearColor, LinearColorTrackName: name)  --
SetLooping(bNewLooping: boolean)
SetNewTime(NewTime: number)  --
SetPlaybackPosition(NewPosition: number, bFireEvents: boolean, bFireUpdate: boolean)  --
SetPlayRate(NewRate: number)  --
SetTimelineLength(NewLength: number)  --
SetTimelineLengthMode(NewLengthMode: ETimelineLengthMode)
SetVectorCurve(NewVectorCurve: CurveVector, VectorTrackName: name)  --
Stop()  --
```

Values: [`ETimelineLengthMode`](../values.md#etimelinelengthmode).

## TwitterIntegrationBase

A kind of `PlatformInterfaceBase`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/UTwitterIntegrationBase?application_version=4.27).

```lua
AuthorizeAccounts() -> boolean
CanShowTweetUI() -> boolean
GetAccountName(AccountIndex: integer) -> string
GetNumAccounts() -> integer
Init()
ShowTweetUI(InitialMessage: string, URL: string, Picture: string) -> boolean
TwitterRequest(URL: string, ParamKeysAndValues: list of string, RequestMethod: ETwitterRequestMethod, AccountIndex: integer) -> boolean
```

Values: [`ETwitterRequestMethod`](../values.md#etwitterrequestmethod).

## VectorFieldComponent

A kind of [`PrimitiveComponent`](Engine.md#primitivecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UVectorFieldComponent?application_version=4.27).

```lua
SetIntensity(NewIntensity: number)
```

## ViewportStatsSubsystem

A kind of `WorldSubsystem`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/UViewportStatsSubsystem?application_version=4.27).

```lua
AddDisplayDelegate(Delegate: function) -> integer
AddTimedDisplay(Text: text, Color: LinearColor, Duration: number)
RemoveDisplayDelegate(IndexToRemove: integer)
```

Values: [`LinearColor`](../values.md#linearcolor).

## VisualLoggerKismetLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.visual_logger`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/VisualLogger/UVisualLoggerKismetLibrary?application_version=4.27).

```lua
EnableRecording(bEnabled: boolean)
LogBox(BoxShape: Box, Text: string, ObjectColor: LinearColor, LogCategory: name, bAddToMessageLog: boolean)
LogLocation(Location: Vector, Text: string, ObjectColor: LinearColor, Radius: number, LogCategory: name, bAddToMessageLog: boolean)
LogSegment(SegmentStart: Vector, SegmentEnd: Vector, Text: string, ObjectColor: LinearColor, Thickness: number, CategoryName: name, bAddToMessageLog: boolean)
LogText(Text: string, LogCategory: name, bAddToMessageLog: boolean)
RedirectVislog(SourceOwner: Object, DestinationOwner: Object)
```

Values: [`Box`](../values.md#box), [`LinearColor`](../values.md#linearcolor), [`Vector`](../values.md#vector).

## VOIPStatics

A kind of `BlueprintFunctionLibrary`. `unreal.voip_statics`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Net/UVOIPStatics?application_version=4.27).

```lua
SetMicThreshold(InThreshold: number)
```

## VOIPTalker

A kind of [`ActorComponent`](Engine.md#actorcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Net/UVOIPTalker?application_version=4.27).

```lua
BPOnTalkingBegin(AudioComponent: AudioComponent)
BPOnTalkingEnd()
CreateTalkerForPlayer(OwningState: PlayerState) -> VOIPTalker
GetVoiceLevel() -> number
RegisterWithPlayerState(OwningState: PlayerState)
```

## VolumetricCloudComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UVolumetricCloudComponent?application_version=4.27).

```lua
SetbUsePerSampleAtmosphericLightTransmittance(NewValue: boolean)
SetGroundAlbedo(NewValue: Color)
SetLayerBottomAltitude(NewValue: number)
SetLayerHeight(NewValue: number)
SetMaterial(NewValue: MaterialInterface)
SetPlanetRadius(NewValue: number)
SetReflectionSampleCountScale(NewValue: number)
SetShadowReflectionSampleCountScale(NewValue: number)
SetShadowTracingDistance(NewValue: number)
SetShadowViewSampleCountScale(NewValue: number)
SetSkyLightCloudBottomOcclusion(NewValue: number)
SetStopTracingTransmittanceThreshold(NewValue: number)
SetTracingMaxDistance(NewValue: number)
SetTracingStartMaxDistance(NewValue: number)
SetViewSampleCountScale(NewValue: number)
```

Values: [`Color`](../values.md#color).

## WindDirectionalSourceComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UWindDirectionalSourceComponent?application_version=4.27).

```lua
SetMaximumGustAmount(InNewMaxGust: number)
SetMinimumGustAmount(InNewMinGust: number)
SetRadius(InNewRadius: number)
SetSpeed(InNewSpeed: number)
SetStrength(InNewStrength: number)
SetWindType(InNewType: EWindSourceType)
```

Values: [`EWindSourceType`](../values.md#ewindsourcetype).

## World

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/UWorld?application_version=4.27).

```lua
HandleTimelineScrubbed()
K2_GetWorldSettings() -> WorldSettings
```

## WorldSettings

A kind of `Info`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/AWorldSettings?application_version=4.27).

```lua
OnRep_WorldGravityZ()
```
