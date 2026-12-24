# AnimGraphRuntime

Every function of Unreal's module `AnimGraphRuntime` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## KismetAnimationLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.animation`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AnimGraphRuntime/UKismetAnimationLibrary?application_version=4.27).

```lua
K2_CalculateVelocityFromPositionHistory(DeltaSeconds: number, Position: Vector, history: PositionHistory, NumberOfSamples: integer, VelocityMin: number, VelocityMax: number) -> number, history: PositionHistory
K2_CalculateVelocityFromSockets(DeltaSeconds: number, Component: SkeletalMeshComponent, SocketOrBoneName: name, ReferenceSocketOrBone: name, SocketSpace: ERelativeTransformSpace, OffsetInBoneSpace: Vector, history: PositionHistory, NumberOfSamples: integer, VelocityMin: number, VelocityMax: number, EasingType: EEasingFuncType, CustomCurve: RuntimeFloatCurve) -> number, history: PositionHistory
K2_DirectionBetweenSockets(Component: SkeletalMeshComponent, SocketOrBoneNameFrom: name, SocketOrBoneNameTo: name) -> Vector
K2_DistanceBetweenTwoSocketsAndMapRange(Component: SkeletalMeshComponent, SocketOrBoneNameA: name, SocketSpaceA: ERelativeTransformSpace, SocketOrBoneNameB: name, SocketSpaceB: ERelativeTransformSpace, bRemapRange: boolean, InRangeMin: number, InRangeMax: number, OutRangeMin: number, OutRangeMax: number) -> number
K2_EndProfilingTimer(bLog: boolean, LogPrefix: string) -> number
K2_LookAt(CurrentTransform: Transform, TargetPosition: Vector, LookAtVector: Vector, bUseUpVector: boolean, UpVector: Vector, ClampConeInDegree: number) -> Transform
K2_MakePerlinNoiseAndRemap(Value: number, RangeOutMin: number, RangeOutMax: number) -> number
K2_MakePerlinNoiseVectorAndRemap(X: number, Y: number, Z: number, RangeOutMinX: number, RangeOutMaxX: number, RangeOutMinY: number, RangeOutMaxY: number, RangeOutMinZ: number, RangeOutMaxZ: number) -> Vector
K2_StartProfilingTimer()
K2_TwoBoneIK(RootPos: Vector, JointPos: Vector, EndPos: Vector, JointTarget: Vector, Effector: Vector, bAllowStretching: boolean, StartStretchRatio: number, MaxStretchScale: number) -> OutJointPos: Vector, OutEndPos: Vector
```

Values: [`EEasingFuncType`](../values.md#eeasingfunctype), [`ERelativeTransformSpace`](../values.md#erelativetransformspace), [`PositionHistory`](../values.md#positionhistory), [`RuntimeFloatCurve`](../values.md#runtimefloatcurve), [`Transform`](../values.md#transform), [`Vector`](../values.md#vector).

## PlayMontageCallbackProxy

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AnimGraphRuntime/UPlayMontageCallbackProxy?application_version=4.27).

```lua
CreateProxyObjectForPlayMontage(InSkeletalMeshComponent: SkeletalMeshComponent, MontageToPlay: AnimMontage, PlayRate: number, StartingPosition: number, StartingSection: name) -> PlayMontageCallbackProxy
OnMontageBlendingOut(Montage: AnimMontage, bInterrupted: boolean)
OnMontageEnded(Montage: AnimMontage, bInterrupted: boolean)
OnNotifyBeginReceived(NotifyName: name, BranchingPointNotifyPayload: BranchingPointNotifyPayload)
OnNotifyEndReceived(NotifyName: name, BranchingPointNotifyPayload: BranchingPointNotifyPayload)
```

Values: [`BranchingPointNotifyPayload`](../values.md#branchingpointnotifypayload).
