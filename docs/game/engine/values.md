# Values

The names of the choices Unreal's functions take, and the fields of the tables they take and give. A mod writes a name as text, `"KeepWorld"`, and leaves out the fields it does not need.

### ACLVisualFidelity

| Name | Number |
| --- | ---: |
| `Highest` | 0 |
| `Medium` | 1 |
| `Lowest` | 2 |

### ACLVisualFidelityChangeResult

| Name | Number |
| --- | ---: |
| `Dispatched` | 0 |
| `Completed` | 1 |
| `Failed` | 2 |

### ActorLayer

| Field | Type | |
| --- | --- | --- |
| `Name` | name |  |

### ActorPerceptionBlueprintInfo

| Field | Type | |
| --- | --- | --- |
| `target` | Actor |  |
| `LastSensedStimuli` | list of [AIStimulus](values.md#aistimulus) |  |
| `bIsHostile` | boolean |  |

### AIRequestID

| Field | Type | |
| --- | --- | --- |
| `RequestID` | integer |  |

### AIStimulus

| Field | Type | |
| --- | --- | --- |
| `Age` | number |  |
| `ExpirationAge` | number |  |
| `Strength` | number |  |
| `StimulusLocation` | [Vector](values.md#vector) |  |
| `ReceiverLocation` | [Vector](values.md#vector) |  |
| `Tag` | name |  |
| `bSuccessfullySensed` | boolean |  |

### AnalogInputEvent

A script cannot read what is in it.

### AnchorData

| Field | Type | |
| --- | --- | --- |
| `Offsets` | [Margin](values.md#margin) |  |
| `Anchors` | [Anchors](values.md#anchors) |  |
| `Alignment` | [Vector2D](values.md#vector2d) |  |

### Anchors

| Field | Type | |
| --- | --- | --- |
| `Minimum` | [Vector2D](values.md#vector2d) |  |
| `Maximum` | [Vector2D](values.md#vector2d) |  |

### ARCameraIntrinsics

| Field | Type | |
| --- | --- | --- |
| `ImageResolution` | [IntPoint](values.md#intpoint) |  |
| `FocalLength` | [Vector2D](values.md#vector2d) |  |
| `PrincipalPoint` | [Vector2D](values.md#vector2d) |  |

### AREnvironmentProbeUpdatePayload

| Field | Type | |
| --- | --- | --- |
| `WorldTransform` | [Transform](values.md#transform) |  |

### ARFaceUpdatePayload

| Field | Type | |
| --- | --- | --- |
| `SessionPayload` | [ARSessionPayload](values.md#arsessionpayload) |  |
| `LeftEyePosition` | [Vector](values.md#vector) |  |
| `RightEyePosition` | [Vector](values.md#vector) |  |
| `LookAtTarget` | [Vector](values.md#vector) |  |

### ARFilter

| Field | Type | |
| --- | --- | --- |
| `PackageNames` | list of name |  |
| `PackagePaths` | list of name |  |
| `ObjectPaths` | list of name |  |
| `ClassNames` | list of name |  |
| `RecursiveClassesExclusionSet` | set of name |  |
| `bRecursivePaths` | boolean |  |
| `bRecursiveClasses` | boolean |  |
| `bIncludeOnlyOnDiskAssets` | boolean |  |

### ARGeoAnchorUpdatePayload

| Field | Type | |
| --- | --- | --- |
| `SessionPayload` | [ARSessionPayload](values.md#arsessionpayload) |  |
| `WorldTransform` | [Transform](values.md#transform) |  |
| `Longitude` | number |  |
| `Latitude` | number |  |
| `AltitudeMeters` | number |  |
| `AltitudeSource` | [EARAltitudeSource](values.md#earaltitudesource) |  |
| `AnchorName` | string |  |

### ARImageUpdatePayload

| Field | Type | |
| --- | --- | --- |
| `SessionPayload` | [ARSessionPayload](values.md#arsessionpayload) |  |
| `WorldTransform` | [Transform](values.md#transform) |  |
| `DetectedImage` | ARCandidateImage |  |
| `EstimatedSize` | [Vector2D](values.md#vector2d) |  |

### ARMeshUpdatePayload

| Field | Type | |
| --- | --- | --- |
| `SessionPayload` | [ARSessionPayload](values.md#arsessionpayload) |  |
| `WorldTransform` | [Transform](values.md#transform) |  |
| `ObjectClassification` | [EARObjectClassification](values.md#earobjectclassification) |  |

### ARObjectUpdatePayload

| Field | Type | |
| --- | --- | --- |
| `WorldTransform` | [Transform](values.md#transform) |  |

### ARPlaneUpdatePayload

| Field | Type | |
| --- | --- | --- |
| `SessionPayload` | [ARSessionPayload](values.md#arsessionpayload) |  |
| `WorldTransform` | [Transform](values.md#transform) |  |
| `Center` | [Vector](values.md#vector) |  |
| `Extents` | [Vector](values.md#vector) |  |
| `BoundaryVertices` | list of [Vector](values.md#vector) |  |
| `ObjectClassification` | [EARObjectClassification](values.md#earobjectclassification) |  |

### ARPointUpdatePayload

A script cannot read what is in it.

### ARPose2D

| Field | Type | |
| --- | --- | --- |
| `SkeletonDefinition` | [ARSkeletonDefinition](values.md#arskeletondefinition) |  |
| `JointLocations` | list of [Vector2D](values.md#vector2d) |  |
| `IsJointTracked` | list of boolean |  |

### ARPose3D

| Field | Type | |
| --- | --- | --- |
| `SkeletonDefinition` | [ARSkeletonDefinition](values.md#arskeletondefinition) |  |
| `JointTransforms` | list of [Transform](values.md#transform) |  |
| `IsJointTracked` | list of boolean |  |
| `JointTransformSpace` | [EARJointTransformSpace](values.md#earjointtransformspace) |  |

### ARPoseUpdatePayload

| Field | Type | |
| --- | --- | --- |
| `WorldTransform` | [Transform](values.md#transform) |  |
| `JointTransforms` | list of [Transform](values.md#transform) |  |

### ARQRCodeUpdatePayload

| Field | Type | |
| --- | --- | --- |
| `SessionPayload` | [ARSessionPayload](values.md#arsessionpayload) |  |
| `WorldTransform` | [Transform](values.md#transform) |  |
| `Extents` | [Vector](values.md#vector) |  |
| `QRCode` | string |  |

### ARSessionPayload

| Field | Type | |
| --- | --- | --- |
| `ConfigFlags` | integer |  |
| `DefaultMeshMaterial` | MaterialInterface |  |
| `DefaultWireframeMeshMaterial` | MaterialInterface |  |

### ARSessionStatus

| Field | Type | |
| --- | --- | --- |
| `AdditionalInfo` | string |  |
| `status` | [EARSessionStatus](values.md#earsessionstatus) |  |

### ARSkeletonDefinition

| Field | Type | |
| --- | --- | --- |
| `NumJoints` | integer |  |
| `JointNames` | list of name |  |
| `ParentIndices` | list of integer |  |

### ARTraceResult

| Field | Type | |
| --- | --- | --- |
| `DistanceFromCamera` | number |  |
| `TraceChannel` | [EARLineTraceChannels](values.md#earlinetracechannels) |  |
| `LocalTransform` | [Transform](values.md#transform) |  |
| `TrackedGeometry` | ARTrackedGeometry |  |

### ARVideoFormat

| Field | Type | |
| --- | --- | --- |
| `Fps` | integer |  |
| `Width` | integer |  |
| `Height` | integer |  |

### AssetData

| Field | Type | |
| --- | --- | --- |
| `ObjectPath` | name |  |
| `PackageName` | name |  |
| `PackagePath` | name |  |
| `AssetName` | name |  |
| `AssetClass` | name |  |

### AssetRegistryDependencyOptions

| Field | Type | |
| --- | --- | --- |
| `bIncludeSoftPackageReferences` | boolean |  |
| `bIncludeHardPackageReferences` | boolean |  |
| `bIncludeSearchableNames` | boolean |  |
| `bIncludeSoftManagementReferences` | boolean |  |
| `bIncludeHardManagementReferences` | boolean |  |

### AtomAisacInfo

| Field | Type | |
| --- | --- | --- |
| `Name` | string |  |
| `DefaultControlFlag` | boolean |  |
| `DefaultControlValue` | number |  |
| `ControlId` | integer |  |
| `ControlName` | string |  |

### AtomCategoryInfoParam

| Field | Type | |
| --- | --- | --- |
| `Name` | string |  |
| `category_id` | integer |  |
| `group_no` | integer |  |
| `Volume` | number |  |
| `IsPaused` | boolean |  |

### AtomProfileItem

| Field | Type | |
| --- | --- | --- |
| `AtomComponentID` | integer |  |
| `AtomCueName` | string |  |
| `AtomComponentLocation` | [Vector](values.md#vector) |  |
| `DistanceFromListener` | number |  |
| `PlayingTime` | number |  |
| `PlayerState` | string |  |
| `NumSounds` | integer |  |
| `ConcurrencyName` | string |  |

### AtomTriggerRow

| Field | Type | |
| --- | --- | --- |
| `Time` | number |  |
| `Bone` | name |  |
| `Cue` | SoundAtomCue |  |

### AttenuationSubmixSendSettings

| Field | Type | |
| --- | --- | --- |
| `Submix` | SoundSubmixBase |  |
| `SubmixSendMethod` | [ESubmixSendMethod](values.md#esubmixsendmethod) |  |
| `SubmixSendLevelMin` | number |  |
| `SubmixSendLevelMax` | number |  |
| `SubmixSendDistanceMin` | number |  |
| `SubmixSendDistanceMax` | number |  |
| `ManualSubmixSendLevel` | number |  |
| `CustomSubmixSendCurve` | [RuntimeFloatCurve](values.md#runtimefloatcurve) |  |

### AudioVolumeSubmixOverrideSettings

| Field | Type | |
| --- | --- | --- |
| `Submix` | SoundSubmix |  |
| `SubmixEffectChain` | list of SoundEffectSubmixPreset |  |
| `CrossfadeTime` | number |  |

### AudioVolumeSubmixSendSettings

| Field | Type | |
| --- | --- | --- |
| `ListenerLocationState` | [EAudioVolumeLocationState](values.md#eaudiovolumelocationstate) |  |
| `SourceLocationState` | [EAudioVolumeLocationState](values.md#eaudiovolumelocationstate) |  |
| `SubmixSends` | list of [SoundSubmixSendInfo](values.md#soundsubmixsendinfo) |  |

### BlackboardKeySelector

| Field | Type | |
| --- | --- | --- |
| `AllowedTypes` | list of BlackboardKeyType |  |
| `SelectedKeyName` | name |  |
| `SelectedKeyType` | class of BlackboardKeyType |  |
| `SelectedKeyID` | integer |  |
| `bNoneIsAllowedValue` | boolean |  |

### BlueprintSessionResult

A script cannot read what is in it.

### Box

| Field | Type | |
| --- | --- | --- |
| `Min` | [Vector](values.md#vector) |  |
| `Max` | [Vector](values.md#vector) |  |
| `IsValid` | integer |  |

### Box2D

| Field | Type | |
| --- | --- | --- |
| `Min` | [Vector2D](values.md#vector2d) |  |
| `Max` | [Vector2D](values.md#vector2d) |  |
| `bIsValid` | integer |  |

### BoxSphereBounds

| Field | Type | |
| --- | --- | --- |
| `Origin` | [Vector](values.md#vector) |  |
| `BoxExtent` | [Vector](values.md#vector) |  |
| `SphereRadius` | number |  |

### BranchingPointNotifyPayload

A script cannot read what is in it.

### ButtonStyle

| Field | Type | |
| --- | --- | --- |
| `Normal` | [SlateBrush](values.md#slatebrush) |  |
| `Hovered` | [SlateBrush](values.md#slatebrush) |  |
| `Pressed` | [SlateBrush](values.md#slatebrush) |  |
| `Disabled` | [SlateBrush](values.md#slatebrush) |  |
| `NormalPadding` | [Margin](values.md#margin) |  |
| `PressedPadding` | [Margin](values.md#margin) |  |
| `PressedSlateSound` | [SlateSound](values.md#slatesound) |  |
| `HoveredSlateSound` | [SlateSound](values.md#slatesound) |  |

### CameraFilmbackSettings

| Field | Type | |
| --- | --- | --- |
| `SensorWidth` | number |  |
| `SensorHeight` | number |  |
| `SensorAspectRatio` | number |  |

### CameraLensSettings

| Field | Type | |
| --- | --- | --- |
| `MinFocalLength` | number |  |
| `MaxFocalLength` | number |  |
| `MinFStop` | number |  |
| `MaxFStop` | number |  |
| `MinimumFocusDistance` | number |  |
| `DiaphragmBladeCount` | integer |  |

### CanvasUVTri

| Field | Type | |
| --- | --- | --- |
| `V0_Pos` | [Vector2D](values.md#vector2d) |  |
| `V0_UV` | [Vector2D](values.md#vector2d) |  |
| `V0_Color` | [LinearColor](values.md#linearcolor) |  |
| `V1_Pos` | [Vector2D](values.md#vector2d) |  |
| `V1_UV` | [Vector2D](values.md#vector2d) |  |
| `V1_Color` | [LinearColor](values.md#linearcolor) |  |
| `V2_Pos` | [Vector2D](values.md#vector2d) |  |
| `V2_UV` | [Vector2D](values.md#vector2d) |  |
| `V2_Color` | [LinearColor](values.md#linearcolor) |  |

### CapturedPixels

A script cannot read what is in it.

### CapturedPixelsID

| Field | Type | |
| --- | --- | --- |
| `Identifiers` | map of name to name |  |

### CharacterEvent

A script cannot read what is in it.

### CharacterMoveResponsePackedBits

A script cannot read what is in it.

### CharacterServerMovePackedBits

A script cannot read what is in it.

### CollisionProfileName

| Field | Type | |
| --- | --- | --- |
| `Name` | name |  |

### Color

| Field | Type | |
| --- | --- | --- |
| `B` | integer |  |
| `G` | integer |  |
| `R` | integer |  |
| `A` | integer |  |

### DateTime

A script cannot read what is in it.

### DebugFloatHistory

| Field | Type | |
| --- | --- | --- |
| `Samples` | list of number |  |
| `MaxSamples` | number |  |
| `MinValue` | number |  |
| `MaxValue` | number |  |
| `bAutoAdjustMinMax` | boolean |  |

### DialogueContext

| Field | Type | |
| --- | --- | --- |
| `Speaker` | DialogueVoice |  |
| `Targets` | list of DialogueVoice |  |

### DrawToRenderTargetContext

| Field | Type | |
| --- | --- | --- |
| `RenderTarget` | TextureRenderTarget2D |  |

### EAIOptionFlag

| Name | Number |
| --- | ---: |
| `Default` | 0 |
| `Enable` | 1 |
| `Disable` | 2 |
| `MAX` | 3 |

### EAirAbsorptionMethod

| Name | Number |
| --- | ---: |
| `Linear` | 0 |
| `CustomCurve` | 1 |

### EAIRequestPriority

| Name | Number |
| --- | ---: |
| `SoftScript` | 0 |
| `Logic` | 1 |
| `HardScript` | 2 |
| `Reaction` | 3 |
| `Ultimate` | 4 |
| `MAX` | 5 |

### EAlphaBlendType

| Name | Number |
| --- | ---: |
| `Mix` | 0 |
| `Mul` | 1 |
| `Add` | 2 |
| `Sub` | 3 |
| `MulAlpha` | 4 |
| `Screen` | 5 |
| `Exclusion` | 6 |
| `Invert` | 7 |

### EAngularConstraintMotion

| Name | Number |
| --- | ---: |
| `ACM_Free` | 0 |
| `ACM_Limited` | 1 |
| `ACM_Locked` | 2 |

### EAngularDriveMode

| Name | Number |
| --- | ---: |
| `SLERP` | 0 |
| `TwistAndSwing` | 1 |

### EAnimationMode

| Name | Number |
| --- | ---: |
| `AnimationBlueprint` | 0 |
| `AnimationSingleNode` | 1 |
| `AnimationCustomMode` | 2 |

### EAnimCurveType

| Name | Number |
| --- | ---: |
| `AttributeCurve` | 0 |
| `MaterialCurve` | 1 |
| `MorphTargetCurve` | 2 |
| `MaxAnimCurveType` | 3 |

### EARAltitudeSource

| Name | Number |
| --- | ---: |
| `Precise` | 0 |
| `Coarse` | 1 |
| `UserDefined` | 2 |
| `Unknown` | 3 |

### EARCandidateImageOrientation

| Name | Number |
| --- | ---: |
| `Landscape` | 0 |
| `Portrait` | 1 |

### EARCaptureType

| Name | Number |
| --- | ---: |
| `Camera` | 0 |
| `QRCode` | 1 |
| `SpatialMapping` | 2 |
| `SceneUnderstanding` | 3 |
| `HandMesh` | 4 |

### EAREnvironmentCaptureProbeType

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `Manual` | 1 |
| `Automatic` | 2 |

### EAREye

| Name | Number |
| --- | ---: |
| `LeftEye` | 0 |
| `RightEye` | 1 |

### EARFaceBlendShape

| Name | Number |
| --- | ---: |
| `EyeBlinkLeft` | 0 |
| `EyeLookDownLeft` | 1 |
| `EyeLookInLeft` | 2 |
| `EyeLookOutLeft` | 3 |
| `EyeLookUpLeft` | 4 |
| `EyeSquintLeft` | 5 |
| `EyeWideLeft` | 6 |
| `EyeBlinkRight` | 7 |
| `EyeLookDownRight` | 8 |
| `EyeLookInRight` | 9 |
| `EyeLookOutRight` | 10 |
| `EyeLookUpRight` | 11 |
| `EyeSquintRight` | 12 |
| `EyeWideRight` | 13 |
| `JawForward` | 14 |
| `JawLeft` | 15 |
| `JawRight` | 16 |
| `JawOpen` | 17 |
| `MouthClose` | 18 |
| `MouthFunnel` | 19 |
| `MouthPucker` | 20 |
| `MouthLeft` | 21 |
| `MouthRight` | 22 |
| `MouthSmileLeft` | 23 |
| `MouthSmileRight` | 24 |
| `MouthFrownLeft` | 25 |
| `MouthFrownRight` | 26 |
| `MouthDimpleLeft` | 27 |
| `MouthDimpleRight` | 28 |
| `MouthStretchLeft` | 29 |
| `MouthStretchRight` | 30 |
| `MouthRollLower` | 31 |
| `MouthRollUpper` | 32 |
| `MouthShrugLower` | 33 |
| `MouthShrugUpper` | 34 |
| `MouthPressLeft` | 35 |
| `MouthPressRight` | 36 |
| `MouthLowerDownLeft` | 37 |
| `MouthLowerDownRight` | 38 |
| `MouthUpperUpLeft` | 39 |
| `MouthUpperUpRight` | 40 |
| `BrowDownLeft` | 41 |
| `BrowDownRight` | 42 |
| `BrowInnerUp` | 43 |
| `BrowOuterUpLeft` | 44 |
| `BrowOuterUpRight` | 45 |
| `CheekPuff` | 46 |
| `CheekSquintLeft` | 47 |
| `CheekSquintRight` | 48 |
| `NoseSneerLeft` | 49 |
| `NoseSneerRight` | 50 |
| `TongueOut` | 51 |
| `HeadYaw` | 52 |
| `HeadPitch` | 53 |
| `HeadRoll` | 54 |
| `LeftEyeYaw` | 55 |
| `LeftEyePitch` | 56 |
| `LeftEyeRoll` | 57 |
| `RightEyeYaw` | 58 |
| `RightEyePitch` | 59 |
| `RightEyeRoll` | 60 |
| `MAX` | 61 |

### EARFaceTrackingDirection

| Name | Number |
| --- | ---: |
| `FaceRelative` | 0 |
| `FaceMirrored` | 1 |

### EARFaceTrackingUpdate

| Name | Number |
| --- | ---: |
| `CurvesAndGeo` | 0 |
| `CurvesOnly` | 1 |

### EARFrameSyncMode

| Name | Number |
| --- | ---: |
| `SyncTickWithCameraImage` | 0 |
| `SyncTickWithoutCameraImage` | 1 |

### EARGeoTrackingAccuracy

| Name | Number |
| --- | ---: |
| `Undetermined` | 0 |
| `Low` | 1 |
| `Medium` | 2 |
| `High` | 3 |

### EARGeoTrackingState

| Name | Number |
| --- | ---: |
| `Initializing` | 0 |
| `Localized` | 1 |
| `Localizing` | 2 |
| `NotAvailable` | 3 |

### EARGeoTrackingStateReason

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `NotAvailableAtLocation` | 1 |
| `NeedLocationPermissions` | 2 |
| `DevicePointedTooLow` | 3 |
| `WorldTrackingUnstable` | 4 |
| `WaitingForLocation` | 5 |
| `GeoDataNotLoaded` | 6 |
| `VisualLocalizationFailed` | 7 |
| `WaitingForAvailabilityCheck` | 8 |

### EARJointTransformSpace

| Name | Number |
| --- | ---: |
| `Model` | 0 |
| `ParentJoint` | 1 |

### EARLightEstimationMode

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `AmbientLightEstimate` | 1 |
| `DirectionalLightEstimate` | 2 |

### EARLineTraceChannels

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `FeaturePoint` | 1 |
| `GroundPlane` | 2 |
| `PlaneUsingExtent` | 4 |
| `PlaneUsingBoundaryPolygon` | 8 |

### EARObjectClassification

| Name | Number |
| --- | ---: |
| `NotApplicable` | 0 |
| `Unknown` | 1 |
| `Wall` | 2 |
| `Ceiling` | 3 |
| `Floor` | 4 |
| `Table` | 5 |
| `Seat` | 6 |
| `Face` | 7 |
| `Image` | 8 |
| `World` | 9 |
| `SceneObject` | 10 |
| `HandMesh` | 11 |
| `Door` | 12 |
| `Window` | 13 |

### EARPlaneDetectionMode

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `HorizontalPlaneDetection` | 1 |
| `VerticalPlaneDetection` | 2 |

### EARPlaneOrientation

| Name | Number |
| --- | ---: |
| `Horizontal` | 0 |
| `Vertical` | 1 |
| `Diagonal` | 2 |

### EARSceneReconstruction

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `MeshOnly` | 1 |
| `MeshWithClassification` | 2 |

### EARServiceAvailability

| Name | Number |
| --- | ---: |
| `UnknownError` | 0 |
| `UnknownChecking` | 1 |
| `UnknownTimedOut` | 2 |
| `UnsupportedDeviceNotCapable` | 3 |
| `SupportedNotInstalled` | 4 |
| `SupportedVersionTooOld` | 5 |
| `SupportedInstalled` | 6 |

### EARServiceInstallRequestResult

| Name | Number |
| --- | ---: |
| `Installed` | 0 |
| `DeviceNotCompatible` | 1 |
| `UserDeclinedInstallation` | 2 |
| `FatalError` | 3 |

### EARServicePermissionRequestResult

| Name | Number |
| --- | ---: |
| `Granted` | 0 |
| `Denied` | 1 |

### EARSessionStatus

| Name | Number |
| --- | ---: |
| `NotStarted` | 0 |
| `Running` | 1 |
| `NotSupported` | 2 |
| `FatalError` | 3 |
| `PermissionNotGranted` | 4 |
| `UnsupportedConfiguration` | 5 |
| `Other` | 6 |

### EARSessionTrackingFeature

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `PoseDetection2D` | 1 |
| `PersonSegmentation` | 2 |
| `PersonSegmentationWithDepth` | 3 |
| `SceneDepth` | 4 |
| `SmoothedSceneDepth` | 5 |

### EARSessionType

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `Orientation` | 1 |
| `World` | 2 |
| `Face` | 3 |
| `Image` | 4 |
| `ObjectScanning` | 5 |
| `PoseTracking` | 6 |
| `GeoTracking` | 7 |

### EARSpatialMeshUsageFlags

| Name | Number |
| --- | ---: |
| `NotApplicable` | 0 |
| `Visible` | 1 |
| `Collision` | 2 |

### EARTextureType

| Name | Number |
| --- | ---: |
| `Unknown` | 0 |
| `CameraImage` | 1 |
| `CameraDepth` | 2 |
| `EnvironmentCapture` | 3 |
| `PersonSegmentationImage` | 4 |
| `PersonSegmentationDepth` | 5 |
| `SceneDepthMap` | 6 |
| `SceneDepthConfidenceMap` | 7 |

### EARTrackingQuality

| Name | Number |
| --- | ---: |
| `NotTracking` | 0 |
| `OrientationOnly` | 1 |
| `OrientationAndPosition` | 2 |

### EARTrackingQualityReason

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `Initializing` | 1 |
| `Relocalizing` | 2 |
| `ExcessiveMotion` | 3 |
| `InsufficientFeatures` | 4 |
| `InsufficientLight` | 5 |
| `BadState` | 6 |

### EARTrackingState

| Name | Number |
| --- | ---: |
| `Unknown` | 0 |
| `Tracking` | 1 |
| `NotTracking` | 2 |
| `StoppedTracking` | 3 |

### EARWorldAlignment

| Name | Number |
| --- | ---: |
| `Gravity` | 0 |
| `GravityAndHeading` | 1 |
| `Camera` | 2 |

### EARWorldMappingState

| Name | Number |
| --- | ---: |
| `NotAvailable` | 0 |
| `StillMappingNotRelocalizable` | 1 |
| `StillMappingRelocalizable` | 2 |
| `Mapped` | 3 |

### EAtomComponentStatus

| Name | Number |
| --- | ---: |
| `Stop` | 0 |
| `Prep` | 1 |
| `Playing` | 2 |
| `PlayEnd` | 3 |
| `Error` | 4 |

### EAtomCueSheetLoaderComponentStatus

| Name | Number |
| --- | ---: |
| `Stop` | 0 |
| `Loading` | 1 |
| `LoadEnd` | 2 |
| `Serializing` | 3 |
| `SerializeEnd` | 4 |
| `Binding` | 5 |
| `BindEnd` | 6 |
| `Complete` | 7 |
| `Error` | 8 |

### EAtomProfileSortType

| Name | Number |
| --- | ---: |
| `AtomComponentID` | 0 |
| `Distance` | 1 |
| `Name` | 2 |
| `Time` | 3 |

### EAtomSortOrderType

| Name | Number |
| --- | ---: |
| `Ascending` | 0 |
| `Descending` | 1 |

### EAtomSpeakerID

| Name | Number |
| --- | ---: |
| `FrontLeft` | 0 |
| `FrontRight` | 1 |
| `FrontCenter` | 2 |
| `LowFrequency` | 3 |
| `SurroundLeft` | 4 |
| `SurroundRight` | 5 |
| `SurroundBackLeft` | 6 |
| `SurroundBackRight` | 7 |

### EAttachLocation

| Name | Number |
| --- | ---: |
| `KeepRelativeOffset` | 0 |
| `KeepWorldPosition` | 1 |
| `SnapToTarget` | 2 |
| `SnapToTargetIncludingScale` | 3 |

### EAttachmentRule

| Name | Number |
| --- | ---: |
| `KeepRelative` | 0 |
| `KeepWorld` | 1 |
| `SnapToTarget` | 2 |

### EAudioComponentPlayState

| Name | Number |
| --- | ---: |
| `Playing` | 0 |
| `Stopped` | 1 |
| `Paused` | 2 |
| `FadingIn` | 3 |
| `FadingOut` | 4 |
| `Count` | 5 |

### EAudioFaderCurve

| Name | Number |
| --- | ---: |
| `Linear` | 0 |
| `Logarithmic` | 1 |
| `SCurve` | 2 |
| `Sin` | 3 |
| `Count` | 4 |

### EAudioRecordingExportType

| Name | Number |
| --- | ---: |
| `SoundWave` | 0 |
| `WavFile` | 1 |

### EAudioSpectrumBandPresetType

| Name | Number |
| --- | ---: |
| `KickDrum` | 0 |
| `SnareDrum` | 1 |
| `Voice` | 2 |
| `Cymbals` | 3 |

### EAudioSpectrumType

| Name | Number |
| --- | ---: |
| `MagnitudeSpectrum` | 0 |
| `PowerSpectrum` | 1 |
| `Decibel` | 2 |

### EAudioVolumeLocationState

| Name | Number |
| --- | ---: |
| `InsideTheVolume` | 0 |
| `OutsideTheVolume` | 1 |

### EAutoExposureMethod

| Name | Number |
| --- | ---: |
| `AEM_Histogram` | 0 |
| `AEM_Basic` | 1 |
| `AEM_Manual` | 2 |

### EAxis

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `X` | 1 |
| `Y` | 2 |
| `Z` | 3 |

### EBlendMode

| Name | Number |
| --- | ---: |
| `BLEND_Opaque` | 0 |
| `BLEND_Masked` | 1 |
| `BLEND_Translucent` | 2 |
| `BLEND_Additive` | 3 |
| `BLEND_Modulate` | 4 |
| `BLEND_AlphaComposite` | 5 |
| `BLEND_AlphaHoldout` | 6 |

### EBloomMethod

| Name | Number |
| --- | ---: |
| `BM_SOG` | 0 |
| `BM_FFT` | 1 |

### EBoneSpaces

| Name | Number |
| --- | ---: |
| `WorldSpace` | 0 |
| `ComponentSpace` | 1 |

### EBTNodeResult

| Name | Number |
| --- | ---: |
| `Succeeded` | 0 |
| `Failed` | 1 |
| `Aborted` | 2 |
| `InProgress` | 3 |

### EButtonClickMethod

| Name | Number |
| --- | ---: |
| `DownAndUp` | 0 |
| `MouseDown` | 1 |
| `MouseUp` | 2 |
| `PreciseClick` | 3 |

### EButtonPressMethod

| Name | Number |
| --- | ---: |
| `DownAndUp` | 0 |
| `ButtonPress` | 1 |
| `ButtonRelease` | 2 |

### EButtonTouchMethod

| Name | Number |
| --- | ---: |
| `DownAndUp` | 0 |
| `Down` | 1 |
| `PreciseTap` | 2 |

### ECameraProjectionMode

| Name | Number |
| --- | ---: |
| `Perspective` | 0 |
| `Orthographic` | 1 |

### ECameraShakePlaySpace

| Name | Number |
| --- | ---: |
| `CameraLocal` | 0 |
| `World` | 1 |
| `UserDefined` | 2 |

### ECheckBoxState

| Name | Number |
| --- | ---: |
| `Unchecked` | 0 |
| `Checked` | 1 |
| `Undetermined` | 2 |

### ECollisionChannel

| Name | Number |
| --- | ---: |
| `ECC_WorldStatic` | 0 |
| `ECC_WorldDynamic` | 1 |
| `ECC_Pawn` | 2 |
| `ECC_Visibility` | 3 |
| `ECC_Camera` | 4 |
| `ECC_PhysicsBody` | 5 |
| `ECC_Vehicle` | 6 |
| `ECC_Destructible` | 7 |
| `ECC_EngineTraceChannel1` | 8 |
| `ECC_EngineTraceChannel2` | 9 |
| `ECC_EngineTraceChannel3` | 10 |
| `ECC_EngineTraceChannel4` | 11 |
| `ECC_EngineTraceChannel5` | 12 |
| `ECC_EngineTraceChannel6` | 13 |
| `ECC_GameTraceChannel1` | 14 |
| `ECC_GameTraceChannel2` | 15 |
| `ECC_GameTraceChannel3` | 16 |
| `ECC_GameTraceChannel4` | 17 |
| `ECC_GameTraceChannel5` | 18 |
| `ECC_GameTraceChannel6` | 19 |
| `ECC_GameTraceChannel7` | 20 |
| `ECC_GameTraceChannel8` | 21 |
| `ECC_GameTraceChannel9` | 22 |
| `ECC_GameTraceChannel10` | 23 |
| `ECC_GameTraceChannel11` | 24 |
| `ECC_GameTraceChannel12` | 25 |
| `ECC_GameTraceChannel13` | 26 |
| `ECC_GameTraceChannel14` | 27 |
| `ECC_GameTraceChannel15` | 28 |
| `ECC_GameTraceChannel16` | 29 |
| `ECC_GameTraceChannel17` | 30 |
| `ECC_GameTraceChannel18` | 31 |
| `ECC_OverlapAll_Deprecated` | 32 |

### ECollisionEnabled

| Name | Number |
| --- | ---: |
| `NoCollision` | 0 |
| `QueryOnly` | 1 |
| `PhysicsOnly` | 2 |
| `QueryAndPhysics` | 3 |

### ECollisionResponse

| Name | Number |
| --- | ---: |
| `ECR_Ignore` | 0 |
| `ECR_Overlap` | 1 |
| `ECR_Block` | 2 |

### EColorBlendType

| Name | Number |
| --- | ---: |
| `Invalid` | 254 |
| `Mix` | 0 |
| `Mul` | 1 |
| `Add` | 2 |
| `Sub` | 3 |
| `Effect` | 8 |

### EColorVisionDeficiency

| Name | Number |
| --- | ---: |
| `NormalVision` | 0 |
| `Deuteranope` | 1 |
| `Protanope` | 2 |
| `Tritanope` | 3 |

### EComponentMobility

| Name | Number |
| --- | ---: |
| `Static` | 0 |
| `Stationary` | 1 |
| `Movable` | 2 |

### EConstraintFrame

| Name | Number |
| --- | ---: |
| `Frame1` | 0 |
| `Frame2` | 1 |

### EConsumeMouseWheel

| Name | Number |
| --- | ---: |
| `WhenScrollingPossible` | 0 |
| `Always` | 1 |
| `Never` | 2 |

### EControllerAnalogStick

| Name | Number |
| --- | ---: |
| `CAS_LeftStick` | 0 |
| `CAS_RightStick` | 1 |

### EControllerHand

| Name | Number |
| --- | ---: |
| `Left` | 0 |
| `Right` | 1 |
| `AnyHand` | 2 |
| `Pad` | 3 |
| `ExternalCamera` | 4 |
| `Gun` | 5 |
| `Special_1` | 6 |
| `Special_2` | 7 |
| `Special_3` | 8 |
| `Special_4` | 9 |
| `Special_5` | 10 |
| `Special_6` | 11 |
| `Special_7` | 12 |
| `Special_8` | 13 |
| `Special_9` | 14 |
| `Special_10` | 15 |
| `Special_11` | 16 |
| `ControllerHand_Count` | 17 |

### ECriFsBinderStatus

| Name | Number |
| --- | ---: |
| `Stop` | 0 |
| `Binding` | 1 |
| `Complete` | 2 |
| `Error` | 3 |

### ECriFsLoaderStatus

| Name | Number |
| --- | ---: |
| `Stop` | 0 |
| `Loading` | 1 |
| `Complete` | 2 |
| `Error` | 3 |

### ECriWareSpeakerSystem

| Name | Number |
| --- | ---: |
| `Surround5Point1` | 0 |
| `Surround7Point1` | 1 |

### ECustomBoneAttributeLookup

| Name | Number |
| --- | ---: |
| `BoneOnly` | 0 |
| `ImmediateParent` | 1 |
| `ParentHierarchy` | 2 |

### EDescendantScrollDestination

| Name | Number |
| --- | ---: |
| `IntoView` | 0 |
| `TopOrLeft` | 1 |
| `Center` | 2 |
| `BottomOrRight` | 3 |

### EDesiredImageFormat

| Name | Number |
| --- | ---: |
| `PNG` | 0 |
| `JPG` | 1 |
| `BMP` | 2 |
| `EXR` | 3 |

### EDetachmentRule

| Name | Number |
| --- | ---: |
| `KeepRelative` | 0 |
| `KeepWorld` | 1 |

### EdgeID

A script cannot read what is in it.

### EDOFMode

| Name | Number |
| --- | ---: |
| `Default` | 0 |
| `SixDOF` | 1 |
| `YZPlane` | 2 |
| `XZPlane` | 3 |
| `XYPlane` | 4 |
| `CustomPlane` | 5 |
| `None` | 6 |

### EDrawDebugTrace

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `ForOneFrame` | 1 |
| `ForDuration` | 2 |
| `Persistent` | 3 |

### EDynamicForceFeedbackAction

| Name | Number |
| --- | ---: |
| `Start` | 0 |
| `Update` | 1 |
| `Stop` | 2 |

### EEasingFunc

| Name | Number |
| --- | ---: |
| `Linear` | 0 |
| `Step` | 1 |
| `SinusoidalIn` | 2 |
| `SinusoidalOut` | 3 |
| `SinusoidalInOut` | 4 |
| `EaseIn` | 5 |
| `EaseOut` | 6 |
| `EaseInOut` | 7 |
| `ExpoIn` | 8 |
| `ExpoOut` | 9 |
| `ExpoInOut` | 10 |
| `CircularIn` | 11 |
| `CircularOut` | 12 |
| `CircularInOut` | 13 |

### EEasingFuncType

| Name | Number |
| --- | ---: |
| `Linear` | 0 |
| `Sinusoidal` | 1 |
| `Cubic` | 2 |
| `QuadraticInOut` | 3 |
| `CubicInOut` | 4 |
| `HermiteCubic` | 5 |
| `QuarticInOut` | 6 |
| `QuinticInOut` | 7 |
| `CircularIn` | 8 |
| `CircularOut` | 9 |
| `CircularInOut` | 10 |
| `ExpIn` | 11 |
| `ExpOut` | 12 |
| `ExpInOut` | 13 |
| `CustomCurve` | 14 |

### EEndPlayReason

| Name | Number |
| --- | ---: |
| `Destroyed` | 0 |
| `LevelTransition` | 1 |
| `EndPlayInEditor` | 2 |
| `RemovedFromWorld` | 3 |
| `Quit` | 4 |

### EEnvQueryRunMode

| Name | Number |
| --- | ---: |
| `SingleResult` | 0 |
| `RandomBest5Pct` | 1 |
| `RandomBest25Pct` | 2 |
| `AllMatching` | 3 |

### EEnvQueryStatus

| Name | Number |
| --- | ---: |
| `Processing` | 0 |
| `Success` | 1 |
| `Failed` | 2 |
| `Aborted` | 3 |
| `OwnerLost` | 4 |
| `MissingParam` | 5 |

### EEvaluateCurveTableResult

| Name | Number |
| --- | ---: |
| `RowFound` | 0 |
| `RowNotFound` | 1 |

### EFaceComponentDebugMode

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `ShowEyeVectors` | 1 |
| `ShowFaceMesh` | 2 |

### EFFTPeakInterpolationMethod

| Name | Number |
| --- | ---: |
| `NearestNeighbor` | 0 |
| `Linear` | 1 |
| `Quadratic` | 2 |
| `ConstantQ` | 3 |

### EFFTSize

| Name | Number |
| --- | ---: |
| `DefaultSize` | 0 |
| `Min` | 1 |
| `Small` | 2 |
| `Medium` | 3 |
| `Large` | 4 |
| `VeryLarge` | 5 |
| `Max` | 6 |

### EFFTWindowType

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `Hamming` | 1 |
| `Hann` | 2 |
| `Blackman` | 3 |

### EFormatArgumentType

| Name | Number |
| --- | ---: |
| `Int` | 0 |
| `UInt` | 1 |
| `Float` | 2 |
| `Double` | 3 |
| `Text` | 4 |
| `Gender` | 5 |

### EGameplayTaskRunResult

| Name | Number |
| --- | ---: |
| `Error` | 0 |
| `Failed` | 1 |
| `Success_Paused` | 2 |
| `Success_Active` | 3 |
| `Success_Finished` | 4 |

### EGeoAnchorComponentDebugMode

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `ShowGeoData` | 1 |

### EHandKeypoint

| Name | Number |
| --- | ---: |
| `Palm` | 0 |
| `Wrist` | 1 |
| `ThumbMetacarpal` | 2 |
| `ThumbProximal` | 3 |
| `ThumbDistal` | 4 |
| `ThumbTip` | 5 |
| `IndexMetacarpal` | 6 |
| `IndexProximal` | 7 |
| `IndexIntermediate` | 8 |
| `IndexDistal` | 9 |
| `IndexTip` | 10 |
| `MiddleMetacarpal` | 11 |
| `MiddleProximal` | 12 |
| `MiddleIntermediate` | 13 |
| `MiddleDistal` | 14 |
| `MiddleTip` | 15 |
| `RingMetacarpal` | 16 |
| `RingProximal` | 17 |
| `RingIntermediate` | 18 |
| `RingDistal` | 19 |
| `RingTip` | 20 |
| `LittleMetacarpal` | 21 |
| `LittleProximal` | 22 |
| `LittleIntermediate` | 23 |
| `LittleDistal` | 24 |
| `LittleTip` | 25 |

### EHMDTrackingOrigin

| Name | Number |
| --- | ---: |
| `Floor` | 0 |
| `Eye` | 1 |
| `Stage` | 2 |

### EHMDWornState

| Name | Number |
| --- | ---: |
| `Unknown` | 0 |
| `Worn` | 1 |
| `NotWorn` | 2 |

### EHorizontalAlignment

| Name | Number |
| --- | ---: |
| `HAlign_Fill` | 0 |
| `HAlign_Left` | 1 |
| `HAlign_Center` | 2 |
| `HAlign_Right` | 3 |

### EHorizTextAligment

| Name | Number |
| --- | ---: |
| `EHTA_Left` | 0 |
| `EHTA_Center` | 1 |
| `EHTA_Right` | 2 |

### EImageComponentDebugMode

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `ShowDetectedImage` | 1 |

### EImportanceWeight

| Name | Number |
| --- | ---: |
| `Luminance` | 0 |
| `Red` | 1 |
| `Green` | 2 |
| `Blue` | 3 |
| `Alpha` | 4 |

### EInputEvent

| Name | Number |
| --- | ---: |
| `IE_Pressed` | 0 |
| `IE_Released` | 1 |
| `IE_Repeat` | 2 |
| `IE_DoubleClick` | 3 |
| `IE_Axis` | 4 |

### EInterpCurveMode

| Name | Number |
| --- | ---: |
| `CIM_Linear` | 0 |
| `CIM_CurveAuto` | 1 |
| `CIM_Constant` | 2 |
| `CIM_CurveUser` | 3 |
| `CIM_CurveBreak` | 4 |
| `CIM_CurveAutoClamped` | 5 |

### ELerpInterpolationMode

| Name | Number |
| --- | ---: |
| `QuatInterp` | 0 |
| `EulerInterp` | 1 |
| `DualQuatInterp` | 2 |

### ELevelVisibility

| Name | Number |
| --- | ---: |
| `Visible` | 0 |
| `Hidden` | 1 |

### ELightUnits

| Name | Number |
| --- | ---: |
| `Unitless` | 0 |
| `Candelas` | 1 |
| `Lumens` | 2 |

### ELinearConstraintMotion

| Name | Number |
| --- | ---: |
| `LCM_Free` | 0 |
| `LCM_Limited` | 1 |
| `LCM_Locked` | 2 |

### ELocalizedTextSourceCategory

| Name | Number |
| --- | ---: |
| `Game` | 0 |
| `Engine` | 1 |
| `Editor` | 2 |

### EManaComponentStatus

| Name | Number |
| --- | ---: |
| `Stop` | 0 |
| `DecHdr` | 1 |
| `WaitPrep` | 2 |
| `Prep` | 3 |
| `Ready` | 4 |
| `Playing` | 5 |
| `PlayEnd` | 6 |
| `Error` | 7 |
| `StopProcessing` | 8 |

### EManaFrameAction

| Name | Number |
| --- | ---: |
| `Default` | 0 |
| `Hold` | 1 |
| `Clear` | 2 |

### EManaMaxFrameDrop

| Name | Number |
| --- | ---: |
| `Disabled` | 0 |
| `One` | 1 |
| `Two` | 2 |
| `Three` | 3 |
| `For` | 4 |
| `Five` | 5 |
| `Six` | 6 |
| `Seven` | 7 |
| `Eight` | 8 |
| `Nine` | 9 |
| `Ten` | 10 |
| `Infinite` | 11 |

### EManaPlaybackTimer

| Name | Number |
| --- | ---: |
| `Default` | 0 |
| `RealTime` | 1 |
| `FrameTime` | 2 |
| `Manual` | 3 |

### EManaPlayerOptionBooleanOverride

| Name | Number |
| --- | ---: |
| `UseManaPlayerSetting` | 0 |
| `Enabled` | 1 |
| `Disabled` | 2 |

### EManaPlayerTrack

| Name | Number |
| --- | ---: |
| `Audio` | 0 |
| `SubAudio` | 1 |
| `ExtraAudio` | 2 |
| `Subtitle` | 3 |
| `Video` | 4 |
| `Alpha` | 5 |

### EManaSubtitlesEncoding

| Name | Number |
| --- | ---: |
| `Default` | 0 |
| `ANSI` | 1 |
| `Utf8` | 2 |
| `Utf16` | 3 |

### EMaterialParameterAssociation

| Name | Number |
| --- | ---: |
| `LayerParameter` | 0 |
| `BlendParameter` | 1 |
| `GlobalParameter` | 2 |

### EMatrixColumns

| Name | Number |
| --- | ---: |
| `First` | 0 |
| `Second` | 1 |
| `Third` | 2 |
| `Fourth` | 3 |

### EMediaPlayerOptionBooleanOverride

| Name | Number |
| --- | ---: |
| `UseMediaPlayerSetting` | 0 |
| `Enabled` | 1 |
| `Disabled` | 2 |

### EMediaPlayerTrack

| Name | Number |
| --- | ---: |
| `Audio` | 0 |
| `Caption` | 1 |
| `Metadata` | 2 |
| `Script` | 3 |
| `Subtitle` | 4 |
| `Text` | 5 |
| `Video` | 6 |

### EMediaSoundComponentFFTSize

| Name | Number |
| --- | ---: |
| `Min_64` | 0 |
| `Small_256` | 1 |
| `Medium_512` | 2 |
| `Large_1024` | 3 |

### EMenuPlacement

| Name | Number |
| --- | ---: |
| `MenuPlacement_BelowAnchor` | 0 |
| `MenuPlacement_CenteredBelowAnchor` | 1 |
| `MenuPlacement_BelowRightAnchor` | 2 |
| `MenuPlacement_ComboBox` | 3 |
| `MenuPlacement_ComboBoxRight` | 4 |
| `MenuPlacement_MenuRight` | 5 |
| `MenuPlacement_AboveAnchor` | 6 |
| `MenuPlacement_CenteredAboveAnchor` | 7 |
| `MenuPlacement_AboveRightAnchor` | 8 |
| `MenuPlacement_MenuLeft` | 9 |
| `MenuPlacement_Center` | 10 |
| `MenuPlacement_RightLeftCenter` | 11 |
| `MenuPlacement_MatchBottomLeft` | 12 |

### EMIDCreationFlags

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `Transient` | 1 |

### EMontagePlayReturnType

| Name | Number |
| --- | ---: |
| `MontageLength` | 0 |
| `Duration` | 1 |

### EMouseCaptureMode

| Name | Number |
| --- | ---: |
| `NoCapture` | 0 |
| `CapturePermanently` | 1 |
| `CapturePermanently_IncludingInitialMouseDown` | 2 |
| `CaptureDuringMouseDown` | 3 |
| `CaptureDuringRightMouseDown` | 4 |

### EMouseCursor

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `Default` | 1 |
| `TextEditBeam` | 2 |
| `ResizeLeftRight` | 3 |
| `ResizeUpDown` | 4 |
| `ResizeSouthEast` | 5 |
| `ResizeSouthWest` | 6 |
| `CardinalCross` | 7 |
| `Crosshairs` | 8 |
| `Hand` | 9 |
| `GrabHand` | 10 |
| `GrabHandClosed` | 11 |
| `SlashedCircle` | 12 |
| `EyeDropper` | 13 |

### EMouseLockMode

| Name | Number |
| --- | ---: |
| `DoNotLock` | 0 |
| `LockOnCapture` | 1 |
| `LockAlways` | 2 |
| `LockInFullscreen` | 3 |

### EMoveComponentAction

| Name | Number |
| --- | ---: |
| `Move` | 0 |
| `Stop` | 1 |
| `Return` | 2 |

### EMovementMode

| Name | Number |
| --- | ---: |
| `MOVE_None` | 0 |
| `MOVE_Walking` | 1 |
| `MOVE_NavWalking` | 2 |
| `MOVE_Falling` | 3 |
| `MOVE_Swimming` | 4 |
| `MOVE_Flying` | 5 |
| `MOVE_Custom` | 6 |

### EMovieSceneBlendType

| Name | Number |
| --- | ---: |
| `Invalid` | 0 |
| `Absolute` | 1 |
| `Additive` | 2 |
| `Relative` | 4 |
| `AdditiveFromBase` | 8 |

### EMovieSceneCaptureProtocolState

| Name | Number |
| --- | ---: |
| `Idle` | 0 |
| `Initialized` | 1 |
| `Capturing` | 2 |
| `Finalizing` | 3 |

### EMovieSceneCompletionMode

| Name | Number |
| --- | ---: |
| `KeepState` | 0 |
| `RestoreState` | 1 |
| `ProjectDefault` | 2 |

### EMovieScenePositionType

| Name | Number |
| --- | ---: |
| `Frame` | 0 |
| `Time` | 1 |
| `MarkedFrame` | 2 |

### EMPMatchOutcome

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `Quit` | 1 |
| `Won` | 2 |
| `Lost` | 3 |
| `Tied` | 4 |
| `TimeExpired` | 5 |
| `First` | 6 |
| `Second` | 7 |
| `Third` | 8 |
| `Fourth` | 9 |

### EMusicalNoteName

| Name | Number |
| --- | ---: |
| `C` | 0 |
| `Db` | 1 |
| `D` | 2 |
| `Eb` | 3 |
| `E` | 4 |
| `F` | 5 |
| `Gb` | 6 |
| `G` | 7 |
| `Ab` | 8 |
| `A` | 9 |
| `Bb` | 10 |
| `B` | 11 |

### ENavDataGatheringModeConfig

| Name | Number |
| --- | ---: |
| `Invalid` | 0 |
| `Instant` | 1 |
| `Lazy` | 2 |

### ENavigationOptionFlag

| Name | Number |
| --- | ---: |
| `Default` | 0 |
| `Enable` | 1 |
| `Disable` | 2 |
| `MAX` | 3 |

### ENavigationQueryResult

| Name | Number |
| --- | ---: |
| `Invalid` | 0 |
| `Error` | 1 |
| `Fail` | 2 |
| `Success` | 3 |

### ENetDormancy

| Name | Number |
| --- | ---: |
| `DORM_Never` | 0 |
| `DORM_Awake` | 1 |
| `DORM_DormantAll` | 2 |
| `DORM_DormantPartial` | 3 |
| `DORM_Initial` | 4 |

### ENetRole

| Name | Number |
| --- | ---: |
| `ROLE_None` | 0 |
| `ROLE_SimulatedProxy` | 1 |
| `ROLE_AutonomousProxy` | 2 |
| `ROLE_Authority` | 3 |

### ENetworkFailure

| Name | Number |
| --- | ---: |
| `NetDriverAlreadyExists` | 0 |
| `NetDriverCreateFailure` | 1 |
| `NetDriverListenFailure` | 2 |
| `ConnectionLost` | 3 |
| `ConnectionTimeout` | 4 |
| `FailureReceived` | 5 |
| `OutdatedClient` | 6 |
| `OutdatedServer` | 7 |
| `PendingConnectionFailure` | 8 |
| `NetGuidMismatch` | 9 |
| `NetChecksumMismatch` | 10 |

### EObjectTypeQuery

| Name | Number |
| --- | ---: |
| `ObjectTypeQuery1` | 0 |
| `ObjectTypeQuery2` | 1 |
| `ObjectTypeQuery3` | 2 |
| `ObjectTypeQuery4` | 3 |
| `ObjectTypeQuery5` | 4 |
| `ObjectTypeQuery6` | 5 |
| `ObjectTypeQuery7` | 6 |
| `ObjectTypeQuery8` | 7 |
| `ObjectTypeQuery9` | 8 |
| `ObjectTypeQuery10` | 9 |
| `ObjectTypeQuery11` | 10 |
| `ObjectTypeQuery12` | 11 |
| `ObjectTypeQuery13` | 12 |
| `ObjectTypeQuery14` | 13 |
| `ObjectTypeQuery15` | 14 |
| `ObjectTypeQuery16` | 15 |
| `ObjectTypeQuery17` | 16 |
| `ObjectTypeQuery18` | 17 |
| `ObjectTypeQuery19` | 18 |
| `ObjectTypeQuery20` | 19 |
| `ObjectTypeQuery21` | 20 |
| `ObjectTypeQuery22` | 21 |
| `ObjectTypeQuery23` | 22 |
| `ObjectTypeQuery24` | 23 |
| `ObjectTypeQuery25` | 24 |
| `ObjectTypeQuery26` | 25 |
| `ObjectTypeQuery27` | 26 |
| `ObjectTypeQuery28` | 27 |
| `ObjectTypeQuery29` | 28 |
| `ObjectTypeQuery30` | 29 |
| `ObjectTypeQuery31` | 30 |
| `ObjectTypeQuery32` | 31 |

### EOrientation

| Name | Number |
| --- | ---: |
| `Orient_Horizontal` | 0 |
| `Orient_Vertical` | 1 |

### EOrientPositionSelector

| Name | Number |
| --- | ---: |
| `Orientation` | 0 |
| `Position` | 1 |
| `OrientationAndPosition` | 2 |

### EParticleCollisionComplete

| Name | Number |
| --- | ---: |
| `EPCC_Kill` | 0 |
| `EPCC_Freeze` | 1 |
| `EPCC_HaltCollisions` | 2 |
| `EPCC_FreezeTranslation` | 3 |
| `EPCC_FreezeRotation` | 4 |
| `EPCC_FreezeMovement` | 5 |

### EPartyReservationResult

| Name | Number |
| --- | ---: |
| `NoResult` | 0 |
| `RequestPending` | 1 |
| `GeneralError` | 2 |
| `PartyLimitReached` | 3 |
| `IncorrectPlayerCount` | 4 |
| `RequestTimedOut` | 5 |
| `ReservationDuplicate` | 6 |
| `ReservationNotFound` | 7 |
| `ReservationAccepted` | 8 |
| `ReservationDenied` | 9 |
| `ReservationDenied_CrossPlayRestriction` | 10 |
| `ReservationDenied_Banned` | 11 |
| `ReservationRequestCanceled` | 12 |
| `ReservationInvalid` | 13 |
| `BadSessionId` | 14 |
| `ReservationDenied_ContainsExistingPlayers` | 15 |

### EPathFollowingAction

| Name | Number |
| --- | ---: |
| `Error` | 0 |
| `NoMove` | 1 |
| `DirectMove` | 2 |
| `PartialPath` | 3 |
| `PathToGoal` | 4 |

### EPathFollowingRequestResult

| Name | Number |
| --- | ---: |
| `Failed` | 0 |
| `AlreadyAtGoal` | 1 |
| `RequestSuccessful` | 2 |

### EPathFollowingResult

| Name | Number |
| --- | ---: |
| `Success` | 0 |
| `Blocked` | 1 |
| `OffPath` | 2 |
| `Aborted` | 3 |
| `Skipped_DEPRECATED` | 4 |
| `Invalid` | 5 |

### EPathFollowingStatus

| Name | Number |
| --- | ---: |
| `Idle` | 0 |
| `Waiting` | 1 |
| `Paused` | 2 |
| `Moving` | 3 |

### EPawnActionAbortState

| Name | Number |
| --- | ---: |
| `NeverStarted` | 0 |
| `NotBeingAborted` | 1 |
| `MarkPendingAbort` | 2 |
| `LatentAbortInProgress` | 3 |
| `AbortDone` | 4 |
| `MAX` | 5 |

### EPawnActionResult

| Name | Number |
| --- | ---: |
| `NotStarted` | 0 |
| `InProgress` | 1 |
| `Success` | 2 |
| `Failed` | 3 |
| `Aborted` | 4 |

### EPhysBodyOp

| Name | Number |
| --- | ---: |
| `PBO_None` | 0 |
| `PBO_Term` | 1 |

### EPhysicalSurface

| Name | Number |
| --- | ---: |
| `SurfaceType_Default` | 0 |
| `SurfaceType1` | 1 |
| `SurfaceType2` | 2 |
| `SurfaceType3` | 3 |
| `SurfaceType4` | 4 |
| `SurfaceType5` | 5 |
| `SurfaceType6` | 6 |
| `SurfaceType7` | 7 |
| `SurfaceType8` | 8 |
| `SurfaceType9` | 9 |
| `SurfaceType10` | 10 |
| `SurfaceType11` | 11 |
| `SurfaceType12` | 12 |
| `SurfaceType13` | 13 |
| `SurfaceType14` | 14 |
| `SurfaceType15` | 15 |
| `SurfaceType16` | 16 |
| `SurfaceType17` | 17 |
| `SurfaceType18` | 18 |
| `SurfaceType19` | 19 |
| `SurfaceType20` | 20 |
| `SurfaceType21` | 21 |
| `SurfaceType22` | 22 |
| `SurfaceType23` | 23 |
| `SurfaceType24` | 24 |
| `SurfaceType25` | 25 |
| `SurfaceType26` | 26 |
| `SurfaceType27` | 27 |
| `SurfaceType28` | 28 |
| `SurfaceType29` | 29 |
| `SurfaceType30` | 30 |
| `SurfaceType31` | 31 |
| `SurfaceType32` | 32 |
| `SurfaceType33` | 33 |
| `SurfaceType34` | 34 |
| `SurfaceType35` | 35 |
| `SurfaceType36` | 36 |
| `SurfaceType37` | 37 |
| `SurfaceType38` | 38 |
| `SurfaceType39` | 39 |
| `SurfaceType40` | 40 |
| `SurfaceType41` | 41 |
| `SurfaceType42` | 42 |
| `SurfaceType43` | 43 |
| `SurfaceType44` | 44 |
| `SurfaceType45` | 45 |
| `SurfaceType46` | 46 |
| `SurfaceType47` | 47 |
| `SurfaceType48` | 48 |
| `SurfaceType49` | 49 |
| `SurfaceType50` | 50 |
| `SurfaceType51` | 51 |
| `SurfaceType52` | 52 |
| `SurfaceType53` | 53 |
| `SurfaceType54` | 54 |
| `SurfaceType55` | 55 |
| `SurfaceType56` | 56 |
| `SurfaceType57` | 57 |
| `SurfaceType58` | 58 |
| `SurfaceType59` | 59 |
| `SurfaceType60` | 60 |
| `SurfaceType61` | 61 |
| `SurfaceType62` | 62 |
| `SurfaceType_Max` | 63 |

### EPlaneComponentDebugMode

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `ShowNetworkRole` | 1 |
| `ShowClassification` | 2 |

### EPlaneConstraintAxisSetting

| Name | Number |
| --- | ---: |
| `Custom` | 0 |
| `X` | 1 |
| `Y` | 2 |
| `Z` | 3 |
| `UseGlobalPhysicsSetting` | 4 |

### EPoseComponentDebugMode

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `ShowSkeleton` | 1 |

### EPriorityAttenuationMethod

| Name | Number |
| --- | ---: |
| `Linear` | 0 |
| `CustomCurve` | 1 |
| `Manual` | 2 |

### EPSCPoolMethod

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `AutoRelease` | 1 |
| `ManualRelease` | 2 |
| `ManualRelease_OnComplete` | 3 |
| `FreeInPool` | 4 |

### EQRCodeComponentDebugMode

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `ShowQRCode` | 1 |

### EQuartzCommandQuantization

| Name | Number |
| --- | ---: |
| `Bar` | 0 |
| `Beat` | 1 |
| `ThirtySecondNote` | 2 |
| `SixteenthNote` | 3 |
| `EighthNote` | 4 |
| `QuarterNote` | 5 |
| `HalfNote` | 6 |
| `WholeNote` | 7 |
| `DottedSixteenthNote` | 8 |
| `DottedEighthNote` | 9 |
| `DottedQuarterNote` | 10 |
| `DottedHalfNote` | 11 |
| `DottedWholeNote` | 12 |
| `SixteenthNoteTriplet` | 13 |
| `EighthNoteTriplet` | 14 |
| `QuarterNoteTriplet` | 15 |
| `HalfNoteTriplet` | 16 |
| `Tick` | 17 |
| `Count` | 18 |
| `None` | 19 |

### EQuartzTimeSignatureQuantization

| Name | Number |
| --- | ---: |
| `HalfNote` | 0 |
| `QuarterNote` | 1 |
| `EighthNote` | 2 |
| `SixteenthNote` | 3 |
| `ThirtySecondNote` | 4 |
| `Count` | 5 |

### EQuarztQuantizationReference

| Name | Number |
| --- | ---: |
| `BarRelative` | 0 |
| `TransportRelative` | 1 |
| `CurrentTimeRelative` | 2 |
| `Count` | 3 |

### EquirectProps

| Field | Type | |
| --- | --- | --- |
| `LeftUVRect` | [Box2D](values.md#box2d) |  |
| `RightUVRect` | [Box2D](values.md#box2d) |  |
| `LeftScale` | [Vector2D](values.md#vector2d) |  |
| `RightScale` | [Vector2D](values.md#vector2d) |  |
| `LeftBias` | [Vector2D](values.md#vector2d) |  |
| `RightBias` | [Vector2D](values.md#vector2d) |  |

### EQuitPreference

| Name | Number |
| --- | ---: |
| `Quit` | 0 |
| `Background` | 1 |

### ERadialImpulseFalloff

| Name | Number |
| --- | ---: |
| `RIF_Constant` | 0 |
| `RIF_Linear` | 1 |

### ERangeBoundTypes

| Name | Number |
| --- | ---: |
| `Exclusive` | 0 |
| `Inclusive` | 1 |
| `Open` | 2 |

### ERayTracingGlobalIlluminationType

| Name | Number |
| --- | ---: |
| `Disabled` | 0 |
| `BruteForce` | 1 |
| `FinalGather` | 2 |

### EReflectedAndRefractedRayTracedShadows

| Name | Number |
| --- | ---: |
| `Disabled` | 0 |
| `Hard_shadows` | 1 |
| `Area_shadows` | 2 |

### EReflectionsType

| Name | Number |
| --- | ---: |
| `ScreenSpace` | 0 |
| `RayTracing` | 1 |

### ERelativeTransformSpace

| Name | Number |
| --- | ---: |
| `RTS_World` | 0 |
| `RTS_Actor` | 1 |
| `RTS_Component` | 2 |
| `RTS_ParentBoneSpace` | 3 |

### ERendererStencilMask

| Name | Number |
| --- | ---: |
| `ERSM_Default` | 0 |
| `ERSM_255` | 1 |
| `ERSM_1` | 2 |
| `ERSM_2` | 3 |
| `ERSM_4` | 4 |
| `ERSM_8` | 5 |
| `ERSM_16` | 6 |
| `ERSM_32` | 7 |
| `ERSM_64` | 8 |
| `ERSM_128` | 9 |

### EReverbSendMethod

| Name | Number |
| --- | ---: |
| `Linear` | 0 |
| `CustomCurve` | 1 |
| `Manual` | 2 |

### ERichCurveExtrapolation

| Name | Number |
| --- | ---: |
| `RCCE_Cycle` | 0 |
| `RCCE_CycleWithOffset` | 1 |
| `RCCE_Oscillate` | 2 |
| `RCCE_Linear` | 3 |
| `RCCE_Constant` | 4 |
| `RCCE_None` | 5 |

### ERichCurveInterpMode

| Name | Number |
| --- | ---: |
| `RCIM_Linear` | 0 |
| `RCIM_Constant` | 1 |
| `RCIM_Cubic` | 2 |
| `RCIM_None` | 3 |

### ERichCurveTangentMode

| Name | Number |
| --- | ---: |
| `RCTM_Auto` | 0 |
| `RCTM_User` | 1 |
| `RCTM_Break` | 2 |
| `RCTM_None` | 3 |

### ERichCurveTangentWeightMode

| Name | Number |
| --- | ---: |
| `RCTWM_WeightedNone` | 0 |
| `RCTWM_WeightedArrive` | 1 |
| `RCTWM_WeightedLeave` | 2 |
| `RCTWM_WeightedBoth` | 3 |

### ERootMotionMode

| Name | Number |
| --- | ---: |
| `NoRootMotionExtraction` | 0 |
| `IgnoreRootMotion` | 1 |
| `RootMotionFromEverything` | 2 |
| `RootMotionFromMontagesOnly` | 3 |

### ERoundingMode

| Name | Number |
| --- | ---: |
| `HalfToEven` | 0 |
| `HalfFromZero` | 1 |
| `HalfToZero` | 2 |
| `FromZero` | 3 |
| `ToZero` | 4 |
| `ToNegativeInfinity` | 5 |
| `ToPositiveInfinity` | 6 |

### EScreenOrientation

| Name | Number |
| --- | ---: |
| `Unknown` | 0 |
| `Portrait` | 1 |
| `PortraitUpsideDown` | 2 |
| `LandscapeLeft` | 3 |
| `LandscapeRight` | 4 |
| `FaceUp` | 5 |
| `FaceDown` | 6 |

### EScrollWhenFocusChanges

| Name | Number |
| --- | ---: |
| `NoScroll` | 0 |
| `InstantScroll` | 1 |
| `AnimatedScroll` | 2 |

### ESearchCase

| Name | Number |
| --- | ---: |
| `CaseSensitive` | 0 |
| `IgnoreCase` | 1 |

### ESearchDir

| Name | Number |
| --- | ---: |
| `FromStart` | 0 |
| `FromEnd` | 1 |

### ESelectInfo

| Name | Number |
| --- | ---: |
| `OnKeyPress` | 0 |
| `OnNavigation` | 1 |
| `OnMouseClick` | 2 |
| `Direct` | 3 |

### ESelectionMode

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `Single` | 1 |
| `SingleToggle` | 2 |
| `Multi` | 3 |

### ESendLevelControlMethod

| Name | Number |
| --- | ---: |
| `Linear` | 0 |
| `CustomCurve` | 1 |
| `Manual` | 2 |

### ESlateBrushDrawType

| Name | Number |
| --- | ---: |
| `NoDrawType` | 0 |
| `Box` | 1 |
| `Border` | 2 |
| `Image` | 3 |

### ESlateBrushImageType

| Name | Number |
| --- | ---: |
| `NoImage` | 0 |
| `FullColor` | 1 |
| `Linear` | 2 |

### ESlateBrushMirrorType

| Name | Number |
| --- | ---: |
| `NoMirror` | 0 |
| `Horizontal` | 1 |
| `Vertical` | 2 |
| `Both` | 3 |

### ESlateBrushTileType

| Name | Number |
| --- | ---: |
| `NoTile` | 0 |
| `Horizontal` | 1 |
| `Vertical` | 2 |
| `Both` | 3 |

### ESlateColorStylingMode

| Name | Number |
| --- | ---: |
| `UseColor_Specified` | 0 |
| `UseColor_Specified_Link` | 1 |
| `UseColor_Foreground` | 2 |
| `UseColor_Foreground_Subdued` | 3 |

### ESlateGesture

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `Scroll` | 1 |
| `Magnify` | 2 |
| `Swipe` | 3 |
| `Rotate` | 4 |
| `LongPress` | 5 |

### ESlateSizeRule

| Name | Number |
| --- | ---: |
| `Automatic` | 0 |
| `Fill` | 1 |

### ESlateVisibility

| Name | Number |
| --- | ---: |
| `Visible` | 0 |
| `Collapsed` | 1 |
| `Hidden` | 2 |
| `HitTestInvisible` | 3 |
| `SelfHitTestInvisible` | 4 |

### ESoundSpatializationAlgorithm

| Name | Number |
| --- | ---: |
| `SPATIALIZATION_Default` | 0 |
| `SPATIALIZATION_HRTF` | 1 |

### ESpatialInputGestureAxis

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `Manipulation` | 1 |
| `Navigation` | 2 |
| `NavigationRails` | 3 |

### ESpawnActorCollisionHandlingMethod

| Name | Number |
| --- | ---: |
| `Undefined` | 0 |
| `AlwaysSpawn` | 1 |
| `AdjustIfPossibleButAlwaysSpawn` | 2 |
| `AdjustIfPossibleButDontSpawnIfColliding` | 3 |
| `DontSpawnIfColliding` | 4 |

### ESpectatorReservationResult

| Name | Number |
| --- | ---: |
| `NoResult` | 0 |
| `RequestPending` | 1 |
| `GeneralError` | 2 |
| `SpectatorLimitReached` | 3 |
| `IncorrectPlayerCount` | 4 |
| `RequestTimedOut` | 5 |
| `ReservationDuplicate` | 6 |
| `ReservationNotFound` | 7 |
| `ReservationAccepted` | 8 |
| `ReservationDenied` | 9 |
| `ReservationDenied_CrossPlayRestriction` | 10 |
| `ReservationDenied_Banned` | 11 |
| `ReservationRequestCanceled` | 12 |
| `ReservationInvalid` | 13 |
| `BadSessionId` | 14 |
| `ReservationDenied_ContainsExistingPlayers` | 15 |

### ESpectatorScreenMode

| Name | Number |
| --- | ---: |
| `Disabled` | 0 |
| `SingleEyeLetterboxed` | 1 |
| `Undistorted` | 2 |
| `Distorted` | 3 |
| `SingleEye` | 4 |
| `SingleEyeCroppedToFill` | 5 |
| `Texture` | 6 |
| `TexturePlusEye` | 7 |

### ESplineCoordinateSpace

| Name | Number |
| --- | ---: |
| `Local` | 0 |
| `World` | 1 |

### ESplineMeshAxis

| Name | Number |
| --- | ---: |
| `X` | 0 |
| `Y` | 1 |
| `Z` | 2 |

### ESplinePointType

| Name | Number |
| --- | ---: |
| `Linear` | 0 |
| `Curve` | 1 |
| `Constant` | 2 |
| `CurveClamped` | 3 |
| `CurveCustomTangent` | 4 |

### EStretch

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `Fill` | 1 |
| `ScaleToFit` | 2 |
| `ScaleToFitX` | 3 |
| `ScaleToFitY` | 4 |
| `ScaleToFill` | 5 |
| `ScaleBySafeZone` | 6 |
| `UserSpecified` | 7 |

### EStretchDirection

| Name | Number |
| --- | ---: |
| `Both` | 0 |
| `DownOnly` | 1 |
| `UpOnly` | 2 |

### ESubmixEffectDynamicsChannelLinkMode

| Name | Number |
| --- | ---: |
| `Disabled` | 0 |
| `Average` | 1 |
| `Peak` | 2 |
| `Count` | 3 |

### ESubmixEffectDynamicsKeySource

| Name | Number |
| --- | ---: |
| `Default` | 0 |
| `AudioBus` | 1 |
| `Submix` | 2 |
| `Count` | 3 |

### ESubmixEffectDynamicsPeakMode

| Name | Number |
| --- | ---: |
| `MeanSquared` | 0 |
| `RootMeanSquared` | 1 |
| `Peak` | 2 |
| `Count` | 3 |

### ESubmixEffectDynamicsProcessorType

| Name | Number |
| --- | ---: |
| `Compressor` | 0 |
| `Limiter` | 1 |
| `Expander` | 2 |
| `Gate` | 3 |
| `Count` | 4 |

### ESubmixSendMethod

| Name | Number |
| --- | ---: |
| `Linear` | 0 |
| `CustomCurve` | 1 |
| `Manual` | 2 |

### ESubmixSendStage

| Name | Number |
| --- | ---: |
| `PostDistanceAttenuation` | 0 |
| `PreDistanceAttenuation` | 1 |

### ESuggestProjVelocityTraceOption

| Name | Number |
| --- | ---: |
| `DoNotTrace` | 0 |
| `TraceFullPath` | 1 |
| `OnlyTraceWhileAscending` | 2 |

### ETeleportType

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `TeleportPhysics` | 1 |
| `ResetPhysics` | 2 |

### ETemperatureMethod

| Name | Number |
| --- | ---: |
| `TEMP_WhiteBalance` | 0 |
| `TEMP_ColorTemperature` | 1 |

### ETextCommit

| Name | Number |
| --- | ---: |
| `Default` | 0 |
| `OnEnter` | 1 |
| `OnUserMovedFocus` | 2 |
| `OnCleared` | 3 |

### ETextGender

| Name | Number |
| --- | ---: |
| `Masculine` | 0 |
| `Feminine` | 1 |
| `Neuter` | 2 |

### ETextJustify

| Name | Number |
| --- | ---: |
| `Left` | 0 |
| `Center` | 1 |
| `Right` | 2 |

### ETextTransformPolicy

| Name | Number |
| --- | ---: |
| `None` | 0 |
| `ToLower` | 1 |
| `ToUpper` | 2 |

### ETextureRenderTargetFormat

| Name | Number |
| --- | ---: |
| `RTF_R8` | 0 |
| `RTF_RG8` | 1 |
| `RTF_RGBA8` | 2 |
| `RTF_RGBA8_SRGB` | 3 |
| `RTF_R16f` | 4 |
| `RTF_RG16f` | 5 |
| `RTF_RGBA16f` | 6 |
| `RTF_R32f` | 7 |
| `RTF_RG32f` | 8 |
| `RTF_RGBA32f` | 9 |
| `RTF_RGB10A2` | 10 |

### ETickingGroup

| Name | Number |
| --- | ---: |
| `TG_PrePhysics` | 0 |
| `TG_StartPhysics` | 1 |
| `TG_DuringPhysics` | 2 |
| `TG_EndPhysics` | 3 |
| `TG_PostPhysics` | 4 |
| `TG_PostUpdateWork` | 5 |
| `TG_LastDemotable` | 6 |
| `TG_NewlySpawned` | 7 |

### ETickMode

| Name | Number |
| --- | ---: |
| `Disabled` | 0 |
| `Enabled` | 1 |
| `Automatic` | 2 |

### ETimecodeProviderSynchronizationState

| Name | Number |
| --- | ---: |
| `Closed` | 0 |
| `Error` | 1 |
| `Synchronized` | 2 |
| `Synchronizing` | 3 |

### ETimelineLengthMode

| Name | Number |
| --- | ---: |
| `TL_TimelineLength` | 0 |
| `TL_LastKeyFrame` | 1 |

### ETouchIndex

| Name | Number |
| --- | ---: |
| `Touch1` | 0 |
| `Touch2` | 1 |
| `Touch3` | 2 |
| `Touch4` | 3 |
| `Touch5` | 4 |
| `Touch6` | 5 |
| `Touch7` | 6 |
| `Touch8` | 7 |
| `Touch9` | 8 |
| `Touch10` | 9 |
| `CursorPointerIndex` | 10 |
| `MAX_TOUCHES` | 11 |

### ETraceTypeQuery

| Name | Number |
| --- | ---: |
| `TraceTypeQuery1` | 0 |
| `TraceTypeQuery2` | 1 |
| `TraceTypeQuery3` | 2 |
| `TraceTypeQuery4` | 3 |
| `TraceTypeQuery5` | 4 |
| `TraceTypeQuery6` | 5 |
| `TraceTypeQuery7` | 6 |
| `TraceTypeQuery8` | 7 |
| `TraceTypeQuery9` | 8 |
| `TraceTypeQuery10` | 9 |
| `TraceTypeQuery11` | 10 |
| `TraceTypeQuery12` | 11 |
| `TraceTypeQuery13` | 12 |
| `TraceTypeQuery14` | 13 |
| `TraceTypeQuery15` | 14 |
| `TraceTypeQuery16` | 15 |
| `TraceTypeQuery17` | 16 |
| `TraceTypeQuery18` | 17 |
| `TraceTypeQuery19` | 18 |
| `TraceTypeQuery20` | 19 |
| `TraceTypeQuery21` | 20 |
| `TraceTypeQuery22` | 21 |
| `TraceTypeQuery23` | 22 |
| `TraceTypeQuery24` | 23 |
| `TraceTypeQuery25` | 24 |
| `TraceTypeQuery26` | 25 |
| `TraceTypeQuery27` | 26 |
| `TraceTypeQuery28` | 27 |
| `TraceTypeQuery29` | 28 |
| `TraceTypeQuery30` | 29 |
| `TraceTypeQuery31` | 30 |
| `TraceTypeQuery32` | 31 |

### ETrackingStatus

| Name | Number |
| --- | ---: |
| `NotTracked` | 0 |
| `InertialOnly` | 1 |
| `Tracked` | 2 |

### ETrailWidthMode

| Name | Number |
| --- | ---: |
| `ETrailWidthMode_FromCentre` | 0 |
| `ETrailWidthMode_FromFirst` | 1 |
| `ETrailWidthMode_FromSecond` | 2 |

### ETranslucencyType

| Name | Number |
| --- | ---: |
| `Raster` | 0 |
| `RayTracing` | 1 |

### ETravelFailure

| Name | Number |
| --- | ---: |
| `NoLevel` | 0 |
| `LoadMapFailure` | 1 |
| `InvalidURL` | 2 |
| `PackageMissing` | 3 |
| `PackageVersion` | 4 |
| `NoDownload` | 5 |
| `TravelFailure` | 6 |
| `CheatCommands` | 7 |
| `PendingNetGameCreateFailure` | 8 |
| `CloudSaveFailure` | 9 |
| `ServerTravelFailure` | 10 |
| `ClientTravelFailure` | 11 |

### ETravelType

| Name | Number |
| --- | ---: |
| `TRAVEL_Absolute` | 0 |
| `TRAVEL_Partial` | 1 |
| `TRAVEL_Relative` | 2 |

### ETwitterRequestMethod

| Name | Number |
| --- | ---: |
| `TRM_Get` | 0 |
| `TRM_Post` | 1 |
| `TRM_Delete` | 2 |

### EUINavigation

| Name | Number |
| --- | ---: |
| `Left` | 0 |
| `Right` | 1 |
| `Up` | 2 |
| `Down` | 3 |
| `Next` | 4 |
| `Previous` | 5 |
| `Num` | 6 |
| `Invalid` | 7 |

### EUINavigationAction

| Name | Number |
| --- | ---: |
| `Accept` | 0 |
| `Back` | 1 |
| `Num` | 2 |
| `Invalid` | 3 |

### EUINavigationRule

| Name | Number |
| --- | ---: |
| `Escape` | 0 |
| `Explicit` | 1 |
| `Wrap` | 2 |
| `Stop` | 3 |
| `Custom` | 4 |
| `CustomBoundary` | 5 |
| `Invalid` | 6 |

### EUMGSequencePlayMode

| Name | Number |
| --- | ---: |
| `Forward` | 0 |
| `Reverse` | 1 |
| `PingPong` | 2 |

### EUpdatePositionMethod

| Name | Number |
| --- | ---: |
| `Play` | 0 |
| `Jump` | 1 |
| `Scrub` | 2 |

### EventReply

A script cannot read what is in it.

### EVertexPaintAxis

| Name | Number |
| --- | ---: |
| `X` | 0 |
| `Y` | 1 |
| `Z` | 2 |

### EVerticalAlignment

| Name | Number |
| --- | ---: |
| `VAlign_Fill` | 0 |
| `VAlign_Top` | 1 |
| `VAlign_Center` | 2 |
| `VAlign_Bottom` | 3 |

### EVerticalTextAligment

| Name | Number |
| --- | ---: |
| `EVRTA_TextTop` | 0 |
| `EVRTA_TextCenter` | 1 |
| `EVRTA_TextBottom` | 2 |
| `EVRTA_QuadTop` | 3 |

### EViewTargetBlendFunction

| Name | Number |
| --- | ---: |
| `VTBlend_Linear` | 0 |
| `VTBlend_Cubic` | 1 |
| `VTBlend_EaseIn` | 2 |
| `VTBlend_EaseOut` | 3 |
| `VTBlend_EaseInOut` | 4 |
| `VTBlend_PreBlended` | 5 |

### EWalkableSlopeBehavior

| Name | Number |
| --- | ---: |
| `WalkableSlope_Default` | 0 |
| `WalkableSlope_Increase` | 1 |
| `WalkableSlope_Decrease` | 2 |
| `WalkableSlope_Unwalkable` | 3 |
| `WalkableSlope_Max` | 4 |

### EWidgetAnimationEvent

| Name | Number |
| --- | ---: |
| `Started` | 0 |
| `Finished` | 1 |

### EWidgetClipping

| Name | Number |
| --- | ---: |
| `Inherit` | 0 |
| `ClipToBounds` | 1 |
| `ClipToBoundsWithoutIntersecting` | 2 |
| `ClipToBoundsAlways` | 3 |
| `OnDemand` | 4 |

### EWidgetGeometryMode

| Name | Number |
| --- | ---: |
| `Plane` | 0 |
| `Cylinder` | 1 |

### EWidgetSpace

| Name | Number |
| --- | ---: |
| `World` | 0 |
| `Screen` | 1 |

### EWindowMode

| Name | Number |
| --- | ---: |
| `Fullscreen` | 0 |
| `WindowedFullscreen` | 1 |
| `Windowed` | 2 |

### EWindowTitleBarMode

| Name | Number |
| --- | ---: |
| `Overlay` | 0 |
| `VerticalBox` | 1 |

### EWindowVisibility

| Name | Number |
| --- | ---: |
| `Visible` | 0 |
| `SelfHitTestInvisible` | 1 |

### EWindSourceType

| Name | Number |
| --- | ---: |
| `Directional` | 0 |
| `Point` | 1 |

### EXRDeviceConnectionResult

| Name | Number |
| --- | ---: |
| `NoTrackingSystem` | 0 |
| `FeatureNotSupported` | 1 |
| `NoValidViewport` | 2 |
| `MiscFailure` | 3 |
| `Success` | 4 |

### EXRTrackedDeviceType

| Name | Number |
| --- | ---: |
| `HeadMountedDisplay` | 0 |
| `Controller` | 1 |
| `TrackingReference` | 2 |
| `Other` | 3 |
| `Invalid` | 254 |
| `Any` | 255 |

### EXRVisualType

| Name | Number |
| --- | ---: |
| `Controller` | 0 |
| `Hand` | 1 |

### EyeTrackerGazeData

| Field | Type | |
| --- | --- | --- |
| `GazeOrigin` | [Vector](values.md#vector) |  |
| `GazeDirection` | [Vector](values.md#vector) |  |
| `FixationPoint` | [Vector](values.md#vector) |  |
| `ConfidenceValue` | number |  |

### EyeTrackerStereoGazeData

| Field | Type | |
| --- | --- | --- |
| `LeftEyeOrigin` | [Vector](values.md#vector) |  |
| `LeftEyeDirection` | [Vector](values.md#vector) |  |
| `RightEyeOrigin` | [Vector](values.md#vector) |  |
| `RightEyeDirection` | [Vector](values.md#vector) |  |
| `FixationPoint` | [Vector](values.md#vector) |  |
| `ConfidenceValue` | number |  |

### FindFloorResult

| Field | Type | |
| --- | --- | --- |
| `bBlockingHit` | boolean |  |
| `bWalkableFloor` | boolean |  |
| `bLineTrace` | boolean |  |
| `FloorDist` | number |  |
| `LineDist` | number |  |
| `HitResult` | [HitResult](values.md#hitresult) |  |

### FloatRange

| Field | Type | |
| --- | --- | --- |
| `LowerBound` | [FloatRangeBound](values.md#floatrangebound) |  |
| `UpperBound` | [FloatRangeBound](values.md#floatrangebound) |  |

### FloatRangeBound

| Field | Type | |
| --- | --- | --- |
| `Type` | [ERangeBoundTypes](values.md#erangeboundtypes) |  |
| `Value` | number |  |

### FloatSpringState

A script cannot read what is in it.

### FocusEvent

A script cannot read what is in it.

### FontOutlineSettings

| Field | Type | |
| --- | --- | --- |
| `OutlineSize` | integer |  |
| `bSeparateFillAlpha` | boolean |  |
| `bApplyOutlineToDropShadows` | boolean |  |
| `OutlineMaterial` | Object |  |
| `OutlineColor` | [LinearColor](values.md#linearcolor) |  |

### ForceFeedbackAttenuationSettings

A script cannot read what is in it.

### ForceFeedbackParameters

| Field | Type | |
| --- | --- | --- |
| `Tag` | name |  |
| `bLooping` | boolean |  |
| `bIgnoreTimeDilation` | boolean |  |
| `bPlayWhilePaused` | boolean |  |

### FormatArgumentData

| Field | Type | |
| --- | --- | --- |
| `ArgumentName` | string |  |
| `ArgumentValueType` | [EFormatArgumentType](values.md#eformatargumenttype) |  |
| `ArgumentValue` | text |  |
| `ArgumentValueInt` | integer |  |
| `ArgumentValueFloat` | number |  |
| `ArgumentValueGender` | [ETextGender](values.md#etextgender) |  |

### FrameMetrics

| Field | Type | |
| --- | --- | --- |
| `TotalElapsedTime` | number |  |
| `FrameDelta` | number |  |
| `FrameNumber` | integer |  |
| `NumDroppedFrames` | integer |  |

### FrameNumber

| Field | Type | |
| --- | --- | --- |
| `Value` | integer |  |

### FrameRate

| Field | Type | |
| --- | --- | --- |
| `Numerator` | integer |  |
| `Denominator` | integer |  |

### FrameTime

| Field | Type | |
| --- | --- | --- |
| `FrameNumber` | [FrameNumber](values.md#framenumber) |  |
| `SubFrame` | number |  |

### GameplayResourceSet

A script cannot read what is in it.

### GameplayTag

| Field | Type | |
| --- | --- | --- |
| `TagName` | name |  |

### GameplayTagContainer

| Field | Type | |
| --- | --- | --- |
| `GameplayTags` | list of [GameplayTag](values.md#gameplaytag) |  |
| `ParentTags` | list of [GameplayTag](values.md#gameplaytag) |  |

### GameplayTagQuery

| Field | Type | |
| --- | --- | --- |
| `TokenStreamVersion` | integer |  |
| `TagDictionary` | list of [GameplayTag](values.md#gameplaytag) |  |
| `QueryTokenStream` | list of integer |  |
| `UserDescription` | string |  |
| `AutoDescription` | string |  |

### GenericStruct

| Field | Type | |
| --- | --- | --- |
| `Data` | integer |  |

### Geometry

A script cannot read what is in it.

### GeometryCacheMeshData

A script cannot read what is in it.

### Guid

| Field | Type | |
| --- | --- | --- |
| `A` | integer |  |
| `B` | integer |  |
| `C` | integer |  |
| `D` | integer |  |

### HitResult

| Field | Type | |
| --- | --- | --- |
| `FaceIndex` | integer |  |
| `Time` | number |  |
| `Distance` | number |  |
| `Location` | [Vector_NetQuantize](values.md#vector_netquantize) |  |
| `ImpactPoint` | [Vector_NetQuantize](values.md#vector_netquantize) |  |
| `Normal` | [Vector_NetQuantizeNormal](values.md#vector_netquantizenormal) |  |
| `ImpactNormal` | [Vector_NetQuantizeNormal](values.md#vector_netquantizenormal) |  |
| `TraceStart` | [Vector_NetQuantize](values.md#vector_netquantize) |  |
| `TraceEnd` | [Vector_NetQuantize](values.md#vector_netquantize) |  |
| `PenetrationDepth` | number |  |
| `Item` | integer |  |
| `ElementIndex` | integer |  |
| `bBlockingHit` | boolean |  |
| `bStartPenetrating` | boolean |  |
| `PhysMaterial` | PhysicalMaterial |  |
| `Actor` | Actor |  |
| `Component` | PrimitiveComponent |  |
| `BoneName` | name |  |
| `MyBoneName` | name |  |

### ImageWriteOptions

| Field | Type | |
| --- | --- | --- |
| `Format` | [EDesiredImageFormat](values.md#edesiredimageformat) |  |
| `OnComplete` | function |  |
| `CompressionQuality` | integer |  |
| `bOverwriteFile` | boolean |  |
| `bAsync` | boolean |  |

### ImportanceTexture

| Field | Type | |
| --- | --- | --- |
| `Size` | [IntPoint](values.md#intpoint) |  |
| `NumMips` | integer |  |
| `MarginalCDF` | list of number |  |
| `ConditionalCDF` | list of number |  |
| `TextureData` | list of [Color](values.md#color) |  |
| `Texture` | Texture2D |  |
| `Weighting` | [EImportanceWeight](values.md#eimportanceweight) |  |

### InAppPurchaseProductRequest

| Field | Type | |
| --- | --- | --- |
| `ProductIdentifier` | string |  |
| `bIsConsumable` | boolean |  |

### InAppPurchaseProductRequest2

| Field | Type | |
| --- | --- | --- |
| `ProductIdentifier` | string |  |
| `bIsConsumable` | boolean |  |

### InputActionKeyMapping

| Field | Type | |
| --- | --- | --- |
| `ActionName` | name |  |
| `bShift` | boolean |  |
| `bCtrl` | boolean |  |
| `bAlt` | boolean |  |
| `bCmd` | boolean |  |
| `Key` | [Key](values.md#key) |  |

### InputAxisKeyMapping

| Field | Type | |
| --- | --- | --- |
| `AxisName` | name |  |
| `Scale` | number |  |
| `Key` | [Key](values.md#key) |  |

### InputChord

| Field | Type | |
| --- | --- | --- |
| `Key` | [Key](values.md#key) |  |
| `bShift` | boolean |  |
| `bCtrl` | boolean |  |
| `bAlt` | boolean |  |
| `bCmd` | boolean |  |

### InputEvent

A script cannot read what is in it.

### InteriorSettings

| Field | Type | |
| --- | --- | --- |
| `bIsWorldSettings` | boolean |  |
| `ExteriorVolume` | number |  |
| `ExteriorTime` | number |  |
| `ExteriorLPF` | number |  |
| `ExteriorLPFTime` | number |  |
| `InteriorVolume` | number |  |
| `InteriorTime` | number |  |
| `InteriorLPF` | number |  |
| `InteriorLPFTime` | number |  |

### InterpCurveFloat

| Field | Type | |
| --- | --- | --- |
| `Points` | list of [InterpCurvePointFloat](values.md#interpcurvepointfloat) |  |
| `bIsLooped` | boolean |  |
| `LoopKeyOffset` | number |  |

### InterpCurvePointFloat

| Field | Type | |
| --- | --- | --- |
| `InVal` | number |  |
| `OutVal` | number |  |
| `ArriveTangent` | number |  |
| `LeaveTangent` | number |  |
| `InterpMode` | [EInterpCurveMode](values.md#einterpcurvemode) |  |

### InterpCurvePointQuat

| Field | Type | |
| --- | --- | --- |
| `InVal` | number |  |
| `OutVal` | [Quat](values.md#quat) |  |
| `ArriveTangent` | [Quat](values.md#quat) |  |
| `LeaveTangent` | [Quat](values.md#quat) |  |
| `InterpMode` | [EInterpCurveMode](values.md#einterpcurvemode) |  |

### InterpCurvePointVector

| Field | Type | |
| --- | --- | --- |
| `InVal` | number |  |
| `OutVal` | [Vector](values.md#vector) |  |
| `ArriveTangent` | [Vector](values.md#vector) |  |
| `LeaveTangent` | [Vector](values.md#vector) |  |
| `InterpMode` | [EInterpCurveMode](values.md#einterpcurvemode) |  |

### InterpCurveQuat

| Field | Type | |
| --- | --- | --- |
| `Points` | list of [InterpCurvePointQuat](values.md#interpcurvepointquat) |  |
| `bIsLooped` | boolean |  |
| `LoopKeyOffset` | number |  |

### InterpCurveVector

| Field | Type | |
| --- | --- | --- |
| `Points` | list of [InterpCurvePointVector](values.md#interpcurvepointvector) |  |
| `bIsLooped` | boolean |  |
| `LoopKeyOffset` | number |  |

### IntPoint

| Field | Type | |
| --- | --- | --- |
| `X` | integer |  |
| `Y` | integer |  |

### IntVector

| Field | Type | |
| --- | --- | --- |
| `X` | integer |  |
| `Y` | integer |  |
| `Z` | integer |  |

### KawaiiPhysicsSettings

| Field | Type | |
| --- | --- | --- |
| `Damping` | number |  |
| `WorldDampingLocation` | [Vector](values.md#vector) |  |
| `WorldDampingRotation` | number |  |
| `Stiffness` | number |  |
| `Radius` | number |  |
| `LimitAngle` | number |  |

### Key

| Field | Type | |
| --- | --- | --- |
| `KeyName` | name |  |

### KeyEvent

A script cannot read what is in it.

### LatentActionInfo

| Field | Type | |
| --- | --- | --- |
| `Linkage` | integer |  |
| `UUID` | integer |  |
| `ExecutionFunction` | name |  |
| `CallbackTarget` | Object |  |

### LinearColor

| Field | Type | |
| --- | --- | --- |
| `R` | number |  |
| `G` | number |  |
| `B` | number |  |
| `A` | number |  |

### ManaEventPointInfo

| Field | Type | |
| --- | --- | --- |
| `Name` | string |  |
| `Time` | number |  |
| `Type` | integer |  |
| `Parameter` | string |  |

### ManaPlayerOptions

| Field | Type | |
| --- | --- | --- |
| `Tracks` | [ManaPlayerTrackOptions](values.md#manaplayertrackoptions) |  |
| `SeekTime` | [Timespan](values.md#timespan) |  |
| `PlayOnOpen` | [EManaPlayerOptionBooleanOverride](values.md#emanaplayeroptionbooleanoverride) |  |
| `Loop` | [EManaPlayerOptionBooleanOverride](values.md#emanaplayeroptionbooleanoverride) |  |
| `PlaybackTimer` | [EManaPlaybackTimer](values.md#emanaplaybacktimer) |  |
| `MaxFrameDrop` | [EManaMaxFrameDrop](values.md#emanamaxframedrop) |  |
| `EndFrameAction` | [EManaFrameAction](values.md#emanaframeaction) |  |
| `TimeSyncedSource` | AtomComponent |  |

### ManaPlayerTrackOptions

| Field | Type | |
| --- | --- | --- |
| `Audio` | integer |  |
| `SubAudio` | integer |  |
| `ExtraAudio` | integer |  |
| `Subtitle` | integer |  |
| `Video` | integer |  |
| `Alpha` | integer |  |

### Margin

| Field | Type | |
| --- | --- | --- |
| `Left` | number |  |
| `Top` | number |  |
| `Right` | number |  |
| `Bottom` | number |  |

### MarkerSyncAnimPosition

| Field | Type | |
| --- | --- | --- |
| `PreviousMarkerName` | name |  |
| `NextMarkerName` | name |  |
| `PositionBetweenMarkers` | number |  |

### MaterialParameterInfo

| Field | Type | |
| --- | --- | --- |
| `Name` | name |  |
| `Association` | [EMaterialParameterAssociation](values.md#ematerialparameterassociation) |  |
| `Index` | integer |  |

### MaterialSpriteElement

| Field | Type | |
| --- | --- | --- |
| `Material` | MaterialInterface |  |
| `DistanceToOpacityCurve` | CurveFloat |  |
| `bSizeIsInScreenSpace` | boolean |  |
| `BaseSizeX` | number |  |
| `BaseSizeY` | number |  |
| `DistanceToSizeCurve` | CurveFloat |  |

### Matrix

| Field | Type | |
| --- | --- | --- |
| `XPlane` | [Plane](values.md#plane) |  |
| `YPlane` | [Plane](values.md#plane) |  |
| `ZPlane` | [Plane](values.md#plane) |  |
| `WPlane` | [Plane](values.md#plane) |  |

### MediaCaptureDevice

| Field | Type | |
| --- | --- | --- |
| `DisplayName` | text |  |
| `URL` | string |  |

### MediaPlayerOptions

| Field | Type | |
| --- | --- | --- |
| `Tracks` | [MediaPlayerTrackOptions](values.md#mediaplayertrackoptions) |  |
| `SeekTime` | [Timespan](values.md#timespan) |  |
| `PlayOnOpen` | [EMediaPlayerOptionBooleanOverride](values.md#emediaplayeroptionbooleanoverride) |  |
| `Loop` | [EMediaPlayerOptionBooleanOverride](values.md#emediaplayeroptionbooleanoverride) |  |

### MediaPlayerTrackOptions

| Field | Type | |
| --- | --- | --- |
| `Audio` | integer |  |
| `Caption` | integer |  |
| `MetaData` | integer |  |
| `Script` | integer |  |
| `Subtitle` | integer |  |
| `Text` | integer |  |
| `Video` | integer |  |

### MediaSoundComponentSpectralData

| Field | Type | |
| --- | --- | --- |
| `FrequencyHz` | number |  |
| `Magnitude` | number |  |

### MeshUVChannelInfo

| Field | Type | |
| --- | --- | --- |
| `bInitialized` | boolean |  |
| `bOverrideDensities` | boolean |  |
| `LocalUVDensities` | number |  |

### MinimalViewInfo

| Field | Type | |
| --- | --- | --- |
| `Location` | [Vector](values.md#vector) |  |
| `Rotation` | [Rotator](values.md#rotator) |  |
| `FOV` | number |  |
| `DesiredFOV` | number |  |
| `OrthoWidth` | number |  |
| `OrthoNearClipPlane` | number |  |
| `OrthoFarClipPlane` | number |  |
| `AspectRatio` | number |  |
| `bConstrainAspectRatio` | boolean |  |
| `bUseFieldOfViewForLOD` | boolean |  |
| `ProjectionMode` | [ECameraProjectionMode](values.md#ecameraprojectionmode) |  |
| `PostProcessBlendWeight` | number |  |
| `PostProcessSettings` | [PostProcessSettings](values.md#postprocesssettings) |  |
| `OffCenterProjectionOffset` | [Vector2D](values.md#vector2d) |  |

### MotionEvent

A script cannot read what is in it.

### MovieSceneFloatChannel

| Field | Type | |
| --- | --- | --- |
| `PreInfinityExtrap` | [ERichCurveExtrapolation](values.md#erichcurveextrapolation) |  |
| `PostInfinityExtrap` | [ERichCurveExtrapolation](values.md#erichcurveextrapolation) |  |
| `Times` | list of [FrameNumber](values.md#framenumber) |  |
| `Values` | list of [MovieSceneFloatValue](values.md#moviescenefloatvalue) |  |
| `DefaultValue` | number |  |
| `bHasDefaultValue` | boolean |  |
| `KeyHandles` | [MovieSceneKeyHandleMap](values.md#moviescenekeyhandlemap) |  |
| `TickResolution` | [FrameRate](values.md#framerate) |  |

### MovieSceneFloatValue

| Field | Type | |
| --- | --- | --- |
| `Value` | number |  |
| `Tangent` | [MovieSceneTangentData](values.md#moviescenetangentdata) |  |
| `InterpMode` | [ERichCurveInterpMode](values.md#erichcurveinterpmode) |  |
| `TangentMode` | [ERichCurveTangentMode](values.md#erichcurvetangentmode) |  |
| `PaddingByte` | integer |  |

### MovieSceneKeyHandleMap

A script cannot read what is in it.

### MovieSceneObjectBindingID

| Field | Type | |
| --- | --- | --- |
| `Guid` | [Guid](values.md#guid) |  |
| `SequenceID` | integer |  |
| `ResolveParentIndex` | integer |  |

### MovieSceneSequenceLoopCount

| Field | Type | |
| --- | --- | --- |
| `Value` | integer |  |

### MovieSceneSequencePlaybackParams

| Field | Type | |
| --- | --- | --- |
| `Frame` | [FrameTime](values.md#frametime) |  |
| `Time` | number |  |
| `MarkedFrame` | string |  |
| `PositionType` | [EMovieScenePositionType](values.md#emoviescenepositiontype) |  |
| `UpdateMethod` | [EUpdatePositionMethod](values.md#eupdatepositionmethod) |  |

### MovieSceneSequencePlaybackSettings

| Field | Type | |
| --- | --- | --- |
| `bAutoPlay` | boolean |  |
| `LoopCount` | [MovieSceneSequenceLoopCount](values.md#moviescenesequenceloopcount) |  |
| `PlayRate` | number |  |
| `startTime` | number |  |
| `bRandomStartTime` | boolean |  |
| `bRestoreState` | boolean |  |
| `bDisableMovementInput` | boolean |  |
| `bDisableLookAtInput` | boolean |  |
| `bHidePlayer` | boolean |  |
| `bHideHud` | boolean |  |
| `bDisableCameraCuts` | boolean |  |
| `bPauseAtEnd` | boolean |  |

### MovieSceneTangentData

| Field | Type | |
| --- | --- | --- |
| `ArriveTangent` | number |  |
| `LeaveTangent` | number |  |
| `ArriveTangentWeight` | number |  |
| `LeaveTangentWeight` | number |  |
| `TangentWeightMode` | [ERichCurveTangentWeightMode](values.md#erichcurvetangentweightmode) |  |

### NamedCurveValue

| Field | Type | |
| --- | --- | --- |
| `Name` | name |  |
| `Value` | number |  |

### NamedFilmbackPreset

| Field | Type | |
| --- | --- | --- |
| `Name` | string |  |
| `FilmbackSettings` | [CameraFilmbackSettings](values.md#camerafilmbacksettings) |  |

### NamedLensPreset

| Field | Type | |
| --- | --- | --- |
| `Name` | string |  |
| `LensSettings` | [CameraLensSettings](values.md#cameralenssettings) |  |

### NavAvoidanceMask

| Field | Type | |
| --- | --- | --- |
| `bGroup0` | boolean |  |
| `bGroup1` | boolean |  |
| `bGroup2` | boolean |  |
| `bGroup3` | boolean |  |
| `bGroup4` | boolean |  |
| `bGroup5` | boolean |  |
| `bGroup6` | boolean |  |
| `bGroup7` | boolean |  |
| `bGroup8` | boolean |  |
| `bGroup9` | boolean |  |
| `bGroup10` | boolean |  |
| `bGroup11` | boolean |  |
| `bGroup12` | boolean |  |
| `bGroup13` | boolean |  |
| `bGroup14` | boolean |  |
| `bGroup15` | boolean |  |
| `bGroup16` | boolean |  |
| `bGroup17` | boolean |  |
| `bGroup18` | boolean |  |
| `bGroup19` | boolean |  |
| `bGroup20` | boolean |  |
| `bGroup21` | boolean |  |
| `bGroup22` | boolean |  |
| `bGroup23` | boolean |  |
| `bGroup24` | boolean |  |
| `bGroup25` | boolean |  |
| `bGroup26` | boolean |  |
| `bGroup27` | boolean |  |
| `bGroup28` | boolean |  |
| `bGroup29` | boolean |  |
| `bGroup30` | boolean |  |
| `bGroup31` | boolean |  |

### NavigationEvent

A script cannot read what is in it.

### OptionalMovieSceneBlendType

| Field | Type | |
| --- | --- | --- |
| `blendType` | [EMovieSceneBlendType](values.md#emoviesceneblendtype) |  |
| `bIsValid` | boolean |  |

### PaintContext

A script cannot read what is in it.

### PaperTileInfo

| Field | Type | |
| --- | --- | --- |
| `TileSet` | PaperTileSet |  |
| `PackedTileIndex` | integer |  |

### PartyReservation

| Field | Type | |
| --- | --- | --- |
| `TeamNum` | integer |  |
| `PartyLeader` | [UniqueNetIdRepl](values.md#uniquenetidrepl) |  |
| `PartyMembers` | list of [PlayerReservation](values.md#playerreservation) |  |
| `RemovedPartyMembers` | list of [PlayerReservation](values.md#playerreservation) |  |

### PhysicalAnimationData

| Field | Type | |
| --- | --- | --- |
| `BodyName` | name |  |
| `bIsLocalSimulation` | boolean |  |
| `OrientationStrength` | number |  |
| `AngularVelocityStrength` | number |  |
| `PositionStrength` | number |  |
| `VelocityStrength` | number |  |
| `MaxLinearForce` | number |  |
| `MaxAngularForce` | number |  |

### Plane

| Field | Type | |
| --- | --- | --- |
| `W` | number |  |

### PlayerReservation

| Field | Type | |
| --- | --- | --- |
| `UniqueId` | [UniqueNetIdRepl](values.md#uniquenetidrepl) |  |
| `ValidationStr` | string |  |
| `Platform` | string |  |
| `bAllowCrossplay` | boolean |  |
| `ElapsedTime` | number |  |

### PointerEvent

A script cannot read what is in it.

### PolyglotTextData

| Field | Type | |
| --- | --- | --- |
| `category` | [ELocalizedTextSourceCategory](values.md#elocalizedtextsourcecategory) |  |
| `NativeCulture` | string |  |
| `Namespace` | string |  |
| `Key` | string |  |
| `NativeString` | string |  |
| `LocalizedStrings` | map of string to string |  |
| `bIsMinimalPatch` | boolean |  |
| `CachedText` | text |  |

### PolygonGroupID

A script cannot read what is in it.

### PolygonID

A script cannot read what is in it.

### PoseSnapshot

| Field | Type | |
| --- | --- | --- |
| `LocalTransforms` | list of [Transform](values.md#transform) |  |
| `BoneNames` | list of name |  |
| `SkeletalMeshName` | name |  |
| `SnapshotName` | name |  |
| `bIsValid` | boolean |  |

### PositionHistory

| Field | Type | |
| --- | --- | --- |
| `Positions` | list of [Vector](values.md#vector) |  |
| `Range` | number |  |

### PostProcessSettings

| Field | Type | |
| --- | --- | --- |
| `bOverride_TemperatureType` | boolean |  |
| `bOverride_WhiteTemp` | boolean |  |
| `bOverride_WhiteTint` | boolean |  |
| `bOverride_ColorSaturation` | boolean |  |
| `bOverride_ColorContrast` | boolean |  |
| `bOverride_ColorGamma` | boolean |  |
| `bOverride_ColorGain` | boolean |  |
| `bOverride_ColorOffset` | boolean |  |
| `bOverride_ColorSaturationShadows` | boolean |  |
| `bOverride_ColorContrastShadows` | boolean |  |
| `bOverride_ColorGammaShadows` | boolean |  |
| `bOverride_ColorGainShadows` | boolean |  |
| `bOverride_ColorOffsetShadows` | boolean |  |
| `bOverride_ColorSaturationMidtones` | boolean |  |
| `bOverride_ColorContrastMidtones` | boolean |  |
| `bOverride_ColorGammaMidtones` | boolean |  |
| `bOverride_ColorGainMidtones` | boolean |  |
| `bOverride_ColorOffsetMidtones` | boolean |  |
| `bOverride_ColorSaturationHighlights` | boolean |  |
| `bOverride_ColorContrastHighlights` | boolean |  |
| `bOverride_ColorGammaHighlights` | boolean |  |
| `bOverride_ColorGainHighlights` | boolean |  |
| `bOverride_ColorOffsetHighlights` | boolean |  |
| `bOverride_ColorCorrectionShadowsMax` | boolean |  |
| `bOverride_ColorCorrectionHighlightsMin` | boolean |  |
| `bOverride_BlueCorrection` | boolean |  |
| `bOverride_ExpandGamut` | boolean |  |
| `bOverride_ToneCurveAmount` | boolean |  |
| `bOverride_FilmWhitePoint` | boolean |  |
| `bOverride_FilmSaturation` | boolean |  |
| `bOverride_FilmChannelMixerRed` | boolean |  |
| `bOverride_FilmChannelMixerGreen` | boolean |  |
| `bOverride_FilmChannelMixerBlue` | boolean |  |
| `bOverride_FilmContrast` | boolean |  |
| `bOverride_FilmDynamicRange` | boolean |  |
| `bOverride_FilmHealAmount` | boolean |  |
| `bOverride_FilmToeAmount` | boolean |  |
| `bOverride_FilmShadowTint` | boolean |  |
| `bOverride_FilmShadowTintBlend` | boolean |  |
| `bOverride_FilmShadowTintAmount` | boolean |  |
| `bOverride_FilmSlope` | boolean |  |
| `bOverride_FilmToe` | boolean |  |
| `bOverride_FilmShoulder` | boolean |  |
| `bOverride_FilmBlackClip` | boolean |  |
| `bOverride_FilmWhiteClip` | boolean |  |
| `bOverride_SceneColorTint` | boolean |  |
| `bOverride_SceneFringeIntensity` | boolean |  |
| `bOverride_ChromaticAberrationStartOffset` | boolean |  |
| `bOverride_AmbientCubemapTint` | boolean |  |
| `bOverride_AmbientCubemapIntensity` | boolean |  |
| `bOverride_BloomMethod` | boolean |  |
| `bOverride_BloomIntensity` | boolean |  |
| `bOverride_BloomThreshold` | boolean |  |
| `bOverride_Bloom1Tint` | boolean |  |
| `bOverride_Bloom1Size` | boolean |  |
| `bOverride_Bloom2Size` | boolean |  |
| `bOverride_Bloom2Tint` | boolean |  |
| `bOverride_Bloom3Tint` | boolean |  |
| `bOverride_Bloom3Size` | boolean |  |
| `bOverride_Bloom4Tint` | boolean |  |
| `bOverride_Bloom4Size` | boolean |  |
| `bOverride_Bloom5Tint` | boolean |  |
| `bOverride_Bloom5Size` | boolean |  |
| `bOverride_Bloom6Tint` | boolean |  |
| `bOverride_Bloom6Size` | boolean |  |
| `bOverride_BloomSizeScale` | boolean |  |
| `bOverride_BloomConvolutionTexture` | boolean |  |
| `bOverride_BloomConvolutionSize` | boolean |  |
| `bOverride_BloomConvolutionCenterUV` | boolean |  |
| `bOverride_BloomConvolutionPreFilter` | boolean |  |
| `bOverride_BloomConvolutionPreFilterMin` | boolean |  |
| `bOverride_BloomConvolutionPreFilterMax` | boolean |  |
| `bOverride_BloomConvolutionPreFilterMult` | boolean |  |
| `bOverride_BloomConvolutionBufferScale` | boolean |  |
| `bOverride_BloomDirtMaskIntensity` | boolean |  |
| `bOverride_BloomDirtMaskTint` | boolean |  |
| `bOverride_BloomDirtMask` | boolean |  |
| `bOverride_CameraShutterSpeed` | boolean |  |
| `bOverride_CameraISO` | boolean |  |
| `bOverride_AutoExposureMethod` | boolean |  |
| `bOverride_AutoExposureLowPercent` | boolean |  |
| `bOverride_AutoExposureHighPercent` | boolean |  |
| `bOverride_AutoExposureMinBrightness` | boolean |  |
| `bOverride_AutoExposureMaxBrightness` | boolean |  |
| `bOverride_AutoExposureCalibrationConstant` | boolean |  |
| `bOverride_AutoExposureSpeedUp` | boolean |  |
| `bOverride_AutoExposureSpeedDown` | boolean |  |
| `bOverride_AutoExposureBias` | boolean |  |
| `bOverride_AutoExposureBiasCurve` | boolean |  |
| `bOverride_AutoExposureMeterMask` | boolean |  |
| `bOverride_AutoExposureApplyPhysicalCameraExposure` | boolean |  |
| `bOverride_HistogramLogMin` | boolean |  |
| `bOverride_HistogramLogMax` | boolean |  |
| `bOverride_LensFlareIntensity` | boolean |  |
| `bOverride_LensFlareTint` | boolean |  |
| `bOverride_LensFlareTints` | boolean |  |
| `bOverride_LensFlareBokehSize` | boolean |  |
| `bOverride_LensFlareBokehShape` | boolean |  |
| `bOverride_LensFlareThreshold` | boolean |  |
| `bOverride_VignetteIntensity` | boolean |  |
| `bOverride_GrainIntensity` | boolean |  |
| `bOverride_GrainJitter` | boolean |  |
| `bOverride_AmbientOcclusionIntensity` | boolean |  |
| `bOverride_AmbientOcclusionStaticFraction` | boolean |  |
| `bOverride_AmbientOcclusionRadius` | boolean |  |
| `bOverride_AmbientOcclusionFadeDistance` | boolean |  |
| `bOverride_AmbientOcclusionFadeRadius` | boolean |  |
| `bOverride_AmbientOcclusionDistance` | boolean |  |
| `bOverride_AmbientOcclusionRadiusInWS` | boolean |  |
| `bOverride_AmbientOcclusionPower` | boolean |  |
| `bOverride_AmbientOcclusionBias` | boolean |  |
| `bOverride_AmbientOcclusionQuality` | boolean |  |
| `bOverride_AmbientOcclusionMipBlend` | boolean |  |
| `bOverride_AmbientOcclusionMipScale` | boolean |  |
| `bOverride_AmbientOcclusionMipThreshold` | boolean |  |
| `bOverride_AmbientOcclusionTemporalBlendWeight` | boolean |  |
| `bOverride_RayTracingAO` | boolean |  |
| `bOverride_RayTracingAOSamplesPerPixel` | boolean |  |
| `bOverride_RayTracingAOIntensity` | boolean |  |
| `bOverride_RayTracingAORadius` | boolean |  |
| `bOverride_LPVIntensity` | boolean |  |
| `bOverride_LPVDirectionalOcclusionIntensity` | boolean |  |
| `bOverride_LPVDirectionalOcclusionRadius` | boolean |  |
| `bOverride_LPVDiffuseOcclusionExponent` | boolean |  |
| `bOverride_LPVSpecularOcclusionExponent` | boolean |  |
| `bOverride_LPVDiffuseOcclusionIntensity` | boolean |  |
| `bOverride_LPVSpecularOcclusionIntensity` | boolean |  |
| `bOverride_LPVSize` | boolean |  |
| `bOverride_LPVSecondaryOcclusionIntensity` | boolean |  |
| `bOverride_LPVSecondaryBounceIntensity` | boolean |  |
| `bOverride_LPVGeometryVolumeBias` | boolean |  |
| `bOverride_LPVVplInjectionBias` | boolean |  |
| `bOverride_LPVEmissiveInjectionIntensity` | boolean |  |
| `bOverride_LPVFadeRange` | boolean |  |
| `bOverride_LPVDirectionalOcclusionFadeRange` | boolean |  |
| `bOverride_IndirectLightingColor` | boolean |  |
| `bOverride_IndirectLightingIntensity` | boolean |  |
| `bOverride_ColorGradingIntensity` | boolean |  |
| `bOverride_ColorGradingLUT` | boolean |  |
| `bOverride_DepthOfFieldFocalDistance` | boolean |  |
| `bOverride_DepthOfFieldFstop` | boolean |  |
| `bOverride_DepthOfFieldMinFstop` | boolean |  |
| `bOverride_DepthOfFieldBladeCount` | boolean |  |
| `bOverride_DepthOfFieldSensorWidth` | boolean |  |
| `bOverride_DepthOfFieldDepthBlurRadius` | boolean |  |
| `bOverride_DepthOfFieldDepthBlurAmount` | boolean |  |
| `bOverride_DepthOfFieldFocalRegion` | boolean |  |
| `bOverride_DepthOfFieldNearTransitionRegion` | boolean |  |
| `bOverride_DepthOfFieldFarTransitionRegion` | boolean |  |
| `bOverride_DepthOfFieldScale` | boolean |  |
| `bOverride_DepthOfFieldNearBlurSize` | boolean |  |
| `bOverride_DepthOfFieldFarBlurSize` | boolean |  |
| `bOverride_MobileHQGaussian` | boolean |  |
| `bOverride_DepthOfFieldOcclusion` | boolean |  |
| `bOverride_DepthOfFieldSkyFocusDistance` | boolean |  |
| `bOverride_DepthOfFieldVignetteSize` | boolean |  |
| `bOverride_MotionBlurAmount` | boolean |  |
| `bOverride_MotionBlurMax` | boolean |  |
| `bOverride_MotionBlurTargetFPS` | boolean |  |
| `bOverride_MotionBlurPerObjectSize` | boolean |  |
| `bOverride_ScreenPercentage` | boolean |  |
| `bOverride_ScreenSpaceReflectionIntensity` | boolean |  |
| `bOverride_ScreenSpaceReflectionQuality` | boolean |  |
| `bOverride_ScreenSpaceReflectionMaxRoughness` | boolean |  |
| `bOverride_ScreenSpaceReflectionRoughnessScale` | boolean |  |
| `bOverride_ReflectionsType` | boolean |  |
| `bOverride_RayTracingReflectionsMaxRoughness` | boolean |  |
| `bOverride_RayTracingReflectionsMaxBounces` | boolean |  |
| `bOverride_RayTracingReflectionsSamplesPerPixel` | boolean |  |
| `bOverride_RayTracingReflectionsShadows` | boolean |  |
| `bOverride_RayTracingReflectionsTranslucency` | boolean |  |
| `bOverride_TranslucencyType` | boolean |  |
| `bOverride_RayTracingTranslucencyMaxRoughness` | boolean |  |
| `bOverride_RayTracingTranslucencyRefractionRays` | boolean |  |
| `bOverride_RayTracingTranslucencySamplesPerPixel` | boolean |  |
| `bOverride_RayTracingTranslucencyShadows` | boolean |  |
| `bOverride_RayTracingTranslucencyRefraction` | boolean |  |
| `bOverride_RayTracingGI` | boolean |  |
| `bOverride_RayTracingGIMaxBounces` | boolean |  |
| `bOverride_RayTracingGISamplesPerPixel` | boolean |  |
| `bOverride_PathTracingMaxBounces` | boolean |  |
| `bOverride_PathTracingSamplesPerPixel` | boolean |  |
| `bOverride_PathTracingFilterWidth` | boolean |  |
| `bOverride_PathTracingEnableEmissive` | boolean |  |
| `bOverride_PathTracingMaxPathExposure` | boolean |  |
| `bOverride_PathTracingEnableDenoiser` | boolean |  |
| `bMobileHQGaussian` | boolean |  |
| `BloomMethod` | [EBloomMethod](values.md#ebloommethod) |  |
| `AutoExposureMethod` | [EAutoExposureMethod](values.md#eautoexposuremethod) |  |
| `TemperatureType` | [ETemperatureMethod](values.md#etemperaturemethod) |  |
| `WhiteTemp` | number |  |
| `WhiteTint` | number |  |
| `ColorSaturation` | [Vector4](values.md#vector4) |  |
| `ColorContrast` | [Vector4](values.md#vector4) |  |
| `ColorGamma` | [Vector4](values.md#vector4) |  |
| `ColorGain` | [Vector4](values.md#vector4) |  |
| `ColorOffset` | [Vector4](values.md#vector4) |  |
| `ColorSaturationShadows` | [Vector4](values.md#vector4) |  |
| `ColorContrastShadows` | [Vector4](values.md#vector4) |  |
| `ColorGammaShadows` | [Vector4](values.md#vector4) |  |
| `ColorGainShadows` | [Vector4](values.md#vector4) |  |
| `ColorOffsetShadows` | [Vector4](values.md#vector4) |  |
| `ColorSaturationMidtones` | [Vector4](values.md#vector4) |  |
| `ColorContrastMidtones` | [Vector4](values.md#vector4) |  |
| `ColorGammaMidtones` | [Vector4](values.md#vector4) |  |
| `ColorGainMidtones` | [Vector4](values.md#vector4) |  |
| `ColorOffsetMidtones` | [Vector4](values.md#vector4) |  |
| `ColorSaturationHighlights` | [Vector4](values.md#vector4) |  |
| `ColorContrastHighlights` | [Vector4](values.md#vector4) |  |
| `ColorGammaHighlights` | [Vector4](values.md#vector4) |  |
| `ColorGainHighlights` | [Vector4](values.md#vector4) |  |
| `ColorOffsetHighlights` | [Vector4](values.md#vector4) |  |
| `ColorCorrectionHighlightsMin` | number |  |
| `ColorCorrectionShadowsMax` | number |  |
| `BlueCorrection` | number |  |
| `ExpandGamut` | number |  |
| `ToneCurveAmount` | number |  |
| `FilmSlope` | number |  |
| `FilmToe` | number |  |
| `FilmShoulder` | number |  |
| `FilmBlackClip` | number |  |
| `FilmWhiteClip` | number |  |
| `FilmWhitePoint` | [LinearColor](values.md#linearcolor) |  |
| `FilmShadowTint` | [LinearColor](values.md#linearcolor) |  |
| `FilmShadowTintBlend` | number |  |
| `FilmShadowTintAmount` | number |  |
| `FilmSaturation` | number |  |
| `FilmChannelMixerRed` | [LinearColor](values.md#linearcolor) |  |
| `FilmChannelMixerGreen` | [LinearColor](values.md#linearcolor) |  |
| `FilmChannelMixerBlue` | [LinearColor](values.md#linearcolor) |  |
| `FilmContrast` | number |  |
| `FilmToeAmount` | number |  |
| `FilmHealAmount` | number |  |
| `FilmDynamicRange` | number |  |
| `SceneColorTint` | [LinearColor](values.md#linearcolor) |  |
| `SceneFringeIntensity` | number |  |
| `ChromaticAberrationStartOffset` | number |  |
| `BloomIntensity` | number |  |
| `BloomThreshold` | number |  |
| `BloomSizeScale` | number |  |
| `Bloom1Size` | number |  |
| `Bloom2Size` | number |  |
| `Bloom3Size` | number |  |
| `Bloom4Size` | number |  |
| `Bloom5Size` | number |  |
| `Bloom6Size` | number |  |
| `Bloom1Tint` | [LinearColor](values.md#linearcolor) |  |
| `Bloom2Tint` | [LinearColor](values.md#linearcolor) |  |
| `Bloom3Tint` | [LinearColor](values.md#linearcolor) |  |
| `Bloom4Tint` | [LinearColor](values.md#linearcolor) |  |
| `Bloom5Tint` | [LinearColor](values.md#linearcolor) |  |
| `Bloom6Tint` | [LinearColor](values.md#linearcolor) |  |
| `BloomConvolutionSize` | number |  |
| `BloomConvolutionTexture` | Texture2D |  |
| `BloomConvolutionCenterUV` | [Vector2D](values.md#vector2d) |  |
| `BloomConvolutionPreFilterMin` | number |  |
| `BloomConvolutionPreFilterMax` | number |  |
| `BloomConvolutionPreFilterMult` | number |  |
| `BloomConvolutionBufferScale` | number |  |
| `BloomDirtMask` | Texture |  |
| `BloomDirtMaskIntensity` | number |  |
| `BloomDirtMaskTint` | [LinearColor](values.md#linearcolor) |  |
| `AmbientCubemapTint` | [LinearColor](values.md#linearcolor) |  |
| `AmbientCubemapIntensity` | number |  |
| `AmbientCubemap` | TextureCube |  |
| `CameraShutterSpeed` | number |  |
| `CameraISO` | number |  |
| `DepthOfFieldFstop` | number |  |
| `DepthOfFieldMinFstop` | number |  |
| `DepthOfFieldBladeCount` | integer |  |
| `AutoExposureBias` | number |  |
| `AutoExposureBiasBackup` | number |  |
| `bOverride_AutoExposureBiasBackup` | boolean |  |
| `AutoExposureApplyPhysicalCameraExposure` | boolean |  |
| `AutoExposureBiasCurve` | CurveFloat |  |
| `AutoExposureMeterMask` | Texture |  |
| `AutoExposureLowPercent` | number |  |
| `AutoExposureHighPercent` | number |  |
| `AutoExposureMinBrightness` | number |  |
| `AutoExposureMaxBrightness` | number |  |
| `AutoExposureSpeedUp` | number |  |
| `AutoExposureSpeedDown` | number |  |
| `HistogramLogMin` | number |  |
| `HistogramLogMax` | number |  |
| `AutoExposureCalibrationConstant` | number |  |
| `LensFlareIntensity` | number |  |
| `LensFlareTint` | [LinearColor](values.md#linearcolor) |  |
| `LensFlareBokehSize` | number |  |
| `LensFlareThreshold` | number |  |
| `LensFlareBokehShape` | Texture |  |
| `LensFlareTints` | [LinearColor](values.md#linearcolor) |  |
| `VignetteIntensity` | number |  |
| `GrainJitter` | number |  |
| `GrainIntensity` | number |  |
| `AmbientOcclusionIntensity` | number |  |
| `AmbientOcclusionStaticFraction` | number |  |
| `AmbientOcclusionRadius` | number |  |
| `AmbientOcclusionRadiusInWS` | boolean |  |
| `AmbientOcclusionFadeDistance` | number |  |
| `AmbientOcclusionFadeRadius` | number |  |
| `AmbientOcclusionDistance` | number |  |
| `AmbientOcclusionPower` | number |  |
| `AmbientOcclusionBias` | number |  |
| `AmbientOcclusionQuality` | number |  |
| `AmbientOcclusionMipBlend` | number |  |
| `AmbientOcclusionMipScale` | number |  |
| `AmbientOcclusionMipThreshold` | number |  |
| `AmbientOcclusionTemporalBlendWeight` | number |  |
| `RayTracingAO` | boolean |  |
| `RayTracingAOSamplesPerPixel` | integer |  |
| `RayTracingAOIntensity` | number |  |
| `RayTracingAORadius` | number |  |
| `IndirectLightingColor` | [LinearColor](values.md#linearcolor) |  |
| `IndirectLightingIntensity` | number |  |
| `RayTracingGIType` | [ERayTracingGlobalIlluminationType](values.md#eraytracingglobalilluminationtype) |  |
| `RayTracingGIMaxBounces` | integer |  |
| `RayTracingGISamplesPerPixel` | integer |  |
| `ColorGradingIntensity` | number |  |
| `ColorGradingLUT` | Texture |  |
| `DepthOfFieldSensorWidth` | number |  |
| `DepthOfFieldFocalDistance` | number |  |
| `DepthOfFieldDepthBlurAmount` | number |  |
| `DepthOfFieldDepthBlurRadius` | number |  |
| `DepthOfFieldFocalRegion` | number |  |
| `DepthOfFieldNearTransitionRegion` | number |  |
| `DepthOfFieldFarTransitionRegion` | number |  |
| `DepthOfFieldScale` | number |  |
| `DepthOfFieldNearBlurSize` | number |  |
| `DepthOfFieldFarBlurSize` | number |  |
| `DepthOfFieldOcclusion` | number |  |
| `DepthOfFieldSkyFocusDistance` | number |  |
| `DepthOfFieldVignetteSize` | number |  |
| `MotionBlurAmount` | number |  |
| `MotionBlurMax` | number |  |
| `MotionBlurTargetFPS` | integer |  |
| `MotionBlurPerObjectSize` | number |  |
| `LPVIntensity` | number |  |
| `LPVVplInjectionBias` | number |  |
| `LPVSize` | number |  |
| `LPVSecondaryOcclusionIntensity` | number |  |
| `LPVSecondaryBounceIntensity` | number |  |
| `LPVGeometryVolumeBias` | number |  |
| `LPVEmissiveInjectionIntensity` | number |  |
| `LPVDirectionalOcclusionIntensity` | number |  |
| `LPVDirectionalOcclusionRadius` | number |  |
| `LPVDiffuseOcclusionExponent` | number |  |
| `LPVSpecularOcclusionExponent` | number |  |
| `LPVDiffuseOcclusionIntensity` | number |  |
| `LPVSpecularOcclusionIntensity` | number |  |
| `ReflectionsType` | [EReflectionsType](values.md#ereflectionstype) |  |
| `ScreenSpaceReflectionIntensity` | number |  |
| `ScreenSpaceReflectionQuality` | number |  |
| `ScreenSpaceReflectionMaxRoughness` | number |  |
| `RayTracingReflectionsMaxRoughness` | number |  |
| `RayTracingReflectionsMaxBounces` | integer |  |
| `RayTracingReflectionsSamplesPerPixel` | integer |  |
| `RayTracingReflectionsShadows` | [EReflectedAndRefractedRayTracedShadows](values.md#ereflectedandrefractedraytracedshadows) |  |
| `RayTracingReflectionsTranslucency` | boolean |  |
| `TranslucencyType` | [ETranslucencyType](values.md#etranslucencytype) |  |
| `RayTracingTranslucencyMaxRoughness` | number |  |
| `RayTracingTranslucencyRefractionRays` | integer |  |
| `RayTracingTranslucencySamplesPerPixel` | integer |  |
| `RayTracingTranslucencyShadows` | [EReflectedAndRefractedRayTracedShadows](values.md#ereflectedandrefractedraytracedshadows) |  |
| `RayTracingTranslucencyRefraction` | boolean |  |
| `PathTracingMaxBounces` | integer |  |
| `PathTracingSamplesPerPixel` | integer |  |
| `PathTracingFilterWidth` | number |  |
| `PathTracingEnableEmissive` | boolean |  |
| `PathTracingMaxPathExposure` | number |  |
| `PathTracingEnableDenoiser` | boolean |  |
| `LPVFadeRange` | number |  |
| `LPVDirectionalOcclusionFadeRange` | number |  |
| `ScreenPercentage` | number |  |
| `WeightedBlendables` | [WeightedBlendables](values.md#weightedblendables) |  |

### PredictProjectilePathParams

| Field | Type | |
| --- | --- | --- |
| `StartLocation` | [Vector](values.md#vector) |  |
| `LaunchVelocity` | [Vector](values.md#vector) |  |
| `bTraceWithCollision` | boolean |  |
| `ProjectileRadius` | number |  |
| `MaxSimTime` | number |  |
| `bTraceWithChannel` | boolean |  |
| `TraceChannel` | [ECollisionChannel](values.md#ecollisionchannel) |  |
| `ObjectTypes` | list of [EObjectTypeQuery](values.md#eobjecttypequery) |  |
| `ActorsToIgnore` | list of Actor |  |
| `SimFrequency` | number |  |
| `OverrideGravityZ` | number |  |
| `DrawDebugType` | [EDrawDebugTrace](values.md#edrawdebugtrace) |  |
| `DrawDebugTime` | number |  |
| `bTraceComplex` | boolean |  |

### PredictProjectilePathPointData

| Field | Type | |
| --- | --- | --- |
| `Location` | [Vector](values.md#vector) |  |
| `Velocity` | [Vector](values.md#vector) |  |
| `Time` | number |  |

### PredictProjectilePathResult

| Field | Type | |
| --- | --- | --- |
| `PathData` | list of [PredictProjectilePathPointData](values.md#predictprojectilepathpointdata) |  |
| `LastTraceDestination` | [PredictProjectilePathPointData](values.md#predictprojectilepathpointdata) |  |
| `HitResult` | [HitResult](values.md#hitresult) |  |

### PrimaryAssetId

| Field | Type | |
| --- | --- | --- |
| `PrimaryAssetType` | [PrimaryAssetType](values.md#primaryassettype) |  |
| `PrimaryAssetName` | name |  |

### PrimaryAssetType

| Field | Type | |
| --- | --- | --- |
| `Name` | name |  |

### QualifiedFrameTime

| Field | Type | |
| --- | --- | --- |
| `Time` | [FrameTime](values.md#frametime) |  |
| `rate` | [FrameRate](values.md#framerate) |  |

### QuartzClockSettings

| Field | Type | |
| --- | --- | --- |
| `TimeSignature` | [QuartzTimeSignature](values.md#quartztimesignature) |  |
| `bIgnoreLevelChange` | boolean |  |

### QuartzPulseOverrideStep

| Field | Type | |
| --- | --- | --- |
| `NumberOfPulses` | integer |  |
| `PulseDuration` | [EQuartzCommandQuantization](values.md#equartzcommandquantization) |  |

### QuartzQuantizationBoundary

| Field | Type | |
| --- | --- | --- |
| `Quantization` | [EQuartzCommandQuantization](values.md#equartzcommandquantization) |  |
| `Multiplier` | number |  |
| `CountingReferencePoint` | [EQuarztQuantizationReference](values.md#equarztquantizationreference) |  |
| `bFireOnClockStart` | boolean |  |

### QuartzTimeSignature

| Field | Type | |
| --- | --- | --- |
| `NumBeats` | integer |  |
| `BeatType` | [EQuartzTimeSignatureQuantization](values.md#equartztimesignaturequantization) |  |
| `OptionalPulseOverride` | list of [QuartzPulseOverrideStep](values.md#quartzpulseoverridestep) |  |

### QuartzTransportTimeStamp

| Field | Type | |
| --- | --- | --- |
| `Bars` | integer |  |
| `Beat` | integer |  |
| `BeatFraction` | number |  |
| `Seconds` | number |  |

### Quat

| Field | Type | |
| --- | --- | --- |
| `X` | number |  |
| `Y` | number |  |
| `Z` | number |  |
| `W` | number |  |

### RadialBoxSettings

| Field | Type | |
| --- | --- | --- |
| `StartingAngle` | number |  |
| `bDistributeItemsEvenly` | boolean |  |
| `AngleBetweenItems` | number |  |
| `SectorCentralAngle` | number |  |

### RandomStream

| Field | Type | |
| --- | --- | --- |
| `InitialSeed` | integer |  |
| `Seed` | integer |  |

### RawDistributionFloat

| Field | Type | |
| --- | --- | --- |
| `MinValue` | number |  |
| `MaxValue` | number |  |
| `Distribution` | DistributionFloat |  |

### RawDistributionVector

| Field | Type | |
| --- | --- | --- |
| `MinValue` | number |  |
| `MaxValue` | number |  |
| `MinValueVec` | [Vector](values.md#vector) |  |
| `MaxValueVec` | [Vector](values.md#vector) |  |
| `Distribution` | DistributionVector |  |

### ReverbSettings

| Field | Type | |
| --- | --- | --- |
| `bApplyReverb` | boolean |  |
| `ReverbEffect` | ReverbEffect |  |
| `ReverbPluginEffect` | SoundEffectSubmixPreset |  |
| `Volume` | number |  |
| `FadeTime` | number |  |

### RichCurve

| Field | Type | |
| --- | --- | --- |
| `Keys` | list of [RichCurveKey](values.md#richcurvekey) |  |

### RichCurveKey

| Field | Type | |
| --- | --- | --- |
| `InterpMode` | [ERichCurveInterpMode](values.md#erichcurveinterpmode) |  |
| `TangentMode` | [ERichCurveTangentMode](values.md#erichcurvetangentmode) |  |
| `TangentWeightMode` | [ERichCurveTangentWeightMode](values.md#erichcurvetangentweightmode) |  |
| `Time` | number |  |
| `Value` | number |  |
| `ArriveTangent` | number |  |
| `ArriveTangentWeight` | number |  |
| `LeaveTangent` | number |  |
| `LeaveTangentWeight` | number |  |

### RootMotionSourceGroup

| Field | Type | |
| --- | --- | --- |
| `bHasAdditiveSources` | boolean |  |
| `bHasOverrideSources` | boolean |  |
| `bHasOverrideSourcesWithIgnoreZAccumulate` | boolean |  |
| `bIsAdditiveVelocityApplied` | boolean |  |
| `LastAccumulatedSettings` | [RootMotionSourceSettings](values.md#rootmotionsourcesettings) |  |
| `LastPreAdditiveVelocity` | [Vector_NetQuantize10](values.md#vector_netquantize10) |  |

### RootMotionSourceSettings

| Field | Type | |
| --- | --- | --- |
| `Flags` | integer |  |

### Rotator

| Field | Type | |
| --- | --- | --- |
| `Pitch` | number |  |
| `Yaw` | number |  |
| `Roll` | number |  |

### RuntimeFloatCurve

| Field | Type | |
| --- | --- | --- |
| `EditorCurveData` | [RichCurve](values.md#richcurve) |  |
| `ExternalCurve` | CurveFloat |  |

### SkeletalMaterial

| Field | Type | |
| --- | --- | --- |
| `MaterialInterface` | MaterialInterface |  |
| `MaterialSlotName` | name |  |
| `UVChannelData` | [MeshUVChannelInfo](values.md#meshuvchannelinfo) |  |

### SkelMeshSkinWeightInfo

| Field | Type | |
| --- | --- | --- |
| `Bones` | integer |  |
| `Weights` | integer |  |

### SlateBrush

| Field | Type | |
| --- | --- | --- |
| `ImageSize` | [Vector2D](values.md#vector2d) |  |
| `Margin` | [Margin](values.md#margin) |  |
| `TintColor` | [SlateColor](values.md#slatecolor) |  |
| `ResourceObject` | Object |  |
| `ResourceName` | name |  |
| `UVRegion` | [Box2D](values.md#box2d) |  |
| `DrawAs` | [ESlateBrushDrawType](values.md#eslatebrushdrawtype) |  |
| `Tiling` | [ESlateBrushTileType](values.md#eslatebrushtiletype) |  |
| `Mirroring` | [ESlateBrushMirrorType](values.md#eslatebrushmirrortype) |  |
| `ImageType` | [ESlateBrushImageType](values.md#eslatebrushimagetype) |  |
| `bIsDynamicallyLoaded` | boolean |  |
| `bHasUObject` | boolean |  |

### SlateChildSize

| Field | Type | |
| --- | --- | --- |
| `Value` | number |  |
| `SizeRule` | [ESlateSizeRule](values.md#eslatesizerule) |  |

### SlateColor

| Field | Type | |
| --- | --- | --- |
| `SpecifiedColor` | [LinearColor](values.md#linearcolor) |  |
| `ColorUseRule` | [ESlateColorStylingMode](values.md#eslatecolorstylingmode) |  |

### SlateFontInfo

| Field | Type | |
| --- | --- | --- |
| `FontObject` | Object |  |
| `FontMaterial` | Object |  |
| `OutlineSettings` | [FontOutlineSettings](values.md#fontoutlinesettings) |  |
| `TypefaceFontName` | name |  |
| `Size` | integer |  |
| `LetterSpacing` | integer |  |

### SlateSound

| Field | Type | |
| --- | --- | --- |
| `ResourceObject` | Object |  |

### SoftClassPath

A script cannot read what is in it.

### SoftObjectPath

| Field | Type | |
| --- | --- | --- |
| `AssetPathName` | name |  |
| `SubPathString` | string |  |

### SoundAttenuationPluginSettings

| Field | Type | |
| --- | --- | --- |
| `SpatializationPluginSettingsArray` | list of SpatializationPluginSourceSettingsBase |  |
| `OcclusionPluginSettingsArray` | list of OcclusionPluginSourceSettingsBase |  |
| `ReverbPluginSettingsArray` | list of ReverbPluginSourceSettingsBase |  |

### SoundAttenuationSettings

| Field | Type | |
| --- | --- | --- |
| `bAttenuate` | boolean |  |
| `bSpatialize` | boolean |  |
| `bAttenuateWithLPF` | boolean |  |
| `bEnableListenerFocus` | boolean |  |
| `bEnableFocusInterpolation` | boolean |  |
| `bEnableOcclusion` | boolean |  |
| `bUseComplexCollisionForOcclusion` | boolean |  |
| `bEnableReverbSend` | boolean |  |
| `bEnablePriorityAttenuation` | boolean |  |
| `bApplyNormalizationToStereoSounds` | boolean |  |
| `bEnableLogFrequencyScaling` | boolean |  |
| `bEnableSubmixSends` | boolean |  |
| `SpatializationAlgorithm` | [ESoundSpatializationAlgorithm](values.md#esoundspatializationalgorithm) |  |
| `BinauralRadius` | number |  |
| `AbsorptionMethod` | [EAirAbsorptionMethod](values.md#eairabsorptionmethod) |  |
| `OcclusionTraceChannel` | [ECollisionChannel](values.md#ecollisionchannel) |  |
| `ReverbSendMethod` | [EReverbSendMethod](values.md#ereverbsendmethod) |  |
| `PriorityAttenuationMethod` | [EPriorityAttenuationMethod](values.md#epriorityattenuationmethod) |  |
| `OmniRadius` | number |  |
| `StereoSpread` | number |  |
| `LPFRadiusMin` | number |  |
| `LPFRadiusMax` | number |  |
| `CustomLowpassAirAbsorptionCurve` | [RuntimeFloatCurve](values.md#runtimefloatcurve) |  |
| `CustomHighpassAirAbsorptionCurve` | [RuntimeFloatCurve](values.md#runtimefloatcurve) |  |
| `LPFFrequencyAtMin` | number |  |
| `LPFFrequencyAtMax` | number |  |
| `HPFFrequencyAtMin` | number |  |
| `HPFFrequencyAtMax` | number |  |
| `FocusAzimuth` | number |  |
| `NonFocusAzimuth` | number |  |
| `FocusDistanceScale` | number |  |
| `NonFocusDistanceScale` | number |  |
| `FocusPriorityScale` | number |  |
| `NonFocusPriorityScale` | number |  |
| `FocusVolumeAttenuation` | number |  |
| `NonFocusVolumeAttenuation` | number |  |
| `FocusAttackInterpSpeed` | number |  |
| `FocusReleaseInterpSpeed` | number |  |
| `OcclusionLowPassFilterFrequency` | number |  |
| `OcclusionVolumeAttenuation` | number |  |
| `OcclusionInterpolationTime` | number |  |
| `ReverbWetLevelMin` | number |  |
| `ReverbWetLevelMax` | number |  |
| `ReverbDistanceMin` | number |  |
| `ReverbDistanceMax` | number |  |
| `ManualReverbSendLevel` | number |  |
| `CustomReverbSendCurve` | [RuntimeFloatCurve](values.md#runtimefloatcurve) |  |
| `SubmixSendSettings` | list of [AttenuationSubmixSendSettings](values.md#attenuationsubmixsendsettings) |  |
| `PriorityAttenuationMin` | number |  |
| `PriorityAttenuationMax` | number |  |
| `PriorityAttenuationDistanceMin` | number |  |
| `PriorityAttenuationDistanceMax` | number |  |
| `ManualPriorityAttenuation` | number |  |
| `CustomPriorityAttenuationCurve` | [RuntimeFloatCurve](values.md#runtimefloatcurve) |  |
| `PluginSettings` | [SoundAttenuationPluginSettings](values.md#soundattenuationpluginsettings) |  |

### SoundSubmixSendInfo

| Field | Type | |
| --- | --- | --- |
| `SendLevelControlMethod` | [ESendLevelControlMethod](values.md#esendlevelcontrolmethod) |  |
| `SendStage` | [ESubmixSendStage](values.md#esubmixsendstage) |  |
| `SoundSubmix` | SoundSubmixBase |  |
| `SendLevel` | number |  |
| `MinSendLevel` | number |  |
| `MaxSendLevel` | number |  |
| `MinSendDistance` | number |  |
| `MaxSendDistance` | number |  |
| `CustomSendLevelCurve` | [RuntimeFloatCurve](values.md#runtimefloatcurve) |  |

### SoundSubmixSpectralAnalysisBandSettings

| Field | Type | |
| --- | --- | --- |
| `BandFrequency` | number |  |
| `AttackTimeMsec` | integer |  |
| `ReleaseTimeMsec` | integer |  |
| `QFactor` | number |  |

### SoundWaveEnvelopeDataPerSound

| Field | Type | |
| --- | --- | --- |
| `Envelope` | number |  |
| `PlaybackTime` | number |  |
| `SoundWave` | SoundWave |  |

### SoundWaveSpectralData

| Field | Type | |
| --- | --- | --- |
| `FrequencyHz` | number |  |
| `Magnitude` | number |  |
| `NormalizedMagnitude` | number |  |

### SoundWaveSpectralDataPerSound

| Field | Type | |
| --- | --- | --- |
| `SpectralData` | list of [SoundWaveSpectralData](values.md#soundwavespectraldata) |  |
| `PlaybackTime` | number |  |
| `SoundWave` | SoundWave |  |

### SourceEffectChainEntry

| Field | Type | |
| --- | --- | --- |
| `Preset` | SoundEffectSourcePreset |  |
| `bBypass` | boolean |  |

### SpectatorReservation

| Field | Type | |
| --- | --- | --- |
| `SpectatorId` | [UniqueNetIdRepl](values.md#uniquenetidrepl) |  |
| `Spectator` | [PlayerReservation](values.md#playerreservation) |  |

### SplinePoint

| Field | Type | |
| --- | --- | --- |
| `InputKey` | number |  |
| `Position` | [Vector](values.md#vector) |  |
| `ArriveTangent` | [Vector](values.md#vector) |  |
| `LeaveTangent` | [Vector](values.md#vector) |  |
| `Rotation` | [Rotator](values.md#rotator) |  |
| `Scale` | [Vector](values.md#vector) |  |
| `Type` | [ESplinePointType](values.md#esplinepointtype) |  |

### StaticMaterial

| Field | Type | |
| --- | --- | --- |
| `MaterialInterface` | MaterialInterface |  |
| `MaterialSlotName` | name |  |
| `ImportedMaterialSlotName` | name |  |
| `UVChannelData` | [MeshUVChannelInfo](values.md#meshuvchannelinfo) |  |

### SubmixEffectDynamicProcessorFilterSettings

| Field | Type | |
| --- | --- | --- |
| `bEnabled` | boolean |  |
| `Cutoff` | number |  |
| `GainDb` | number |  |

### SubmixEffectDynamicsProcessorSettings

| Field | Type | |
| --- | --- | --- |
| `DynamicsProcessorType` | [ESubmixEffectDynamicsProcessorType](values.md#esubmixeffectdynamicsprocessortype) |  |
| `PeakMode` | [ESubmixEffectDynamicsPeakMode](values.md#esubmixeffectdynamicspeakmode) |  |
| `LinkMode` | [ESubmixEffectDynamicsChannelLinkMode](values.md#esubmixeffectdynamicschannellinkmode) |  |
| `InputGainDb` | number |  |
| `ThresholdDb` | number |  |
| `Ratio` | number |  |
| `KneeBandwidthDb` | number |  |
| `LookAheadMsec` | number |  |
| `AttackTimeMsec` | number |  |
| `ReleaseTimeMsec` | number |  |
| `KeySource` | [ESubmixEffectDynamicsKeySource](values.md#esubmixeffectdynamicskeysource) |  |
| `ExternalAudioBus` | AudioBus |  |
| `ExternalSubmix` | SoundSubmix |  |
| `bChannelLinked` | boolean |  |
| `bAnalogMode` | boolean |  |
| `bBypass` | boolean |  |
| `bKeyAudition` | boolean |  |
| `KeyGainDb` | number |  |
| `OutputGainDb` | number |  |
| `KeyHighshelf` | [SubmixEffectDynamicProcessorFilterSettings](values.md#submixeffectdynamicprocessorfiltersettings) |  |
| `KeyLowshelf` | [SubmixEffectDynamicProcessorFilterSettings](values.md#submixeffectdynamicprocessorfiltersettings) |  |

### SubmixEffectEQBand

| Field | Type | |
| --- | --- | --- |
| `Frequency` | number |  |
| `Bandwidth` | number |  |
| `GainDb` | number |  |
| `bEnabled` | boolean |  |

### SubmixEffectReverbSettings

| Field | Type | |
| --- | --- | --- |
| `bBypassEarlyReflections` | boolean |  |
| `ReflectionsDelay` | number |  |
| `GainHF` | number |  |
| `ReflectionsGain` | number |  |
| `bBypassLateReflections` | boolean |  |
| `LateDelay` | number |  |
| `DecayTime` | number |  |
| `Density` | number |  |
| `Diffusion` | number |  |
| `AirAbsorptionGainHF` | number |  |
| `DecayHFRatio` | number |  |
| `LateGain` | number |  |
| `Gain` | number |  |
| `WetLevel` | number |  |
| `DryLevel` | number |  |
| `bBypass` | boolean |  |

### SubmixEffectSubmixEQSettings

| Field | Type | |
| --- | --- | --- |
| `EQBands` | list of [SubmixEffectEQBand](values.md#submixeffecteqband) |  |

### TableRowBase

A script cannot read what is in it.

### TagAndValue

| Field | Type | |
| --- | --- | --- |
| `Tag` | name |  |
| `Value` | string |  |

### TextBlockStyle

| Field | Type | |
| --- | --- | --- |
| `Font` | [SlateFontInfo](values.md#slatefontinfo) |  |
| `ColorAndOpacity` | [SlateColor](values.md#slatecolor) |  |
| `ShadowOffset` | [Vector2D](values.md#vector2d) |  |
| `ShadowColorAndOpacity` | [LinearColor](values.md#linearcolor) |  |
| `SelectedBackgroundColor` | [SlateColor](values.md#slatecolor) |  |
| `HighlightColor` | [LinearColor](values.md#linearcolor) |  |
| `HighlightShape` | [SlateBrush](values.md#slatebrush) |  |
| `StrikeBrush` | [SlateBrush](values.md#slatebrush) |  |
| `UnderlineBrush` | [SlateBrush](values.md#slatebrush) |  |

### TextureCompressionSettings

| Name | Number |
| --- | ---: |
| `TC_Default` | 0 |
| `TC_Normalmap` | 1 |
| `TC_Masks` | 2 |
| `TC_Grayscale` | 3 |
| `TC_Displacementmap` | 4 |
| `TC_VectorDisplacementmap` | 5 |
| `TC_HDR` | 6 |
| `TC_EditorIcon` | 7 |
| `TC_Alpha` | 8 |
| `TC_DistanceFieldFont` | 9 |
| `TC_HDR_Compressed` | 10 |
| `TC_BC7` | 11 |
| `TC_HalfFloat` | 12 |
| `TC_EncodedReflectionCapture` | 13 |

### TextureFilter

| Name | Number |
| --- | ---: |
| `TF_Nearest` | 0 |
| `TF_Bilinear` | 1 |
| `TF_Trilinear` | 2 |
| `TF_Default` | 3 |

### TextureGroup

| Name | Number |
| --- | ---: |
| `TEXTUREGROUP_World` | 0 |
| `TEXTUREGROUP_WorldNormalMap` | 1 |
| `TEXTUREGROUP_WorldSpecular` | 2 |
| `TEXTUREGROUP_Character` | 3 |
| `TEXTUREGROUP_CharacterNormalMap` | 4 |
| `TEXTUREGROUP_CharacterSpecular` | 5 |
| `TEXTUREGROUP_Weapon` | 6 |
| `TEXTUREGROUP_WeaponNormalMap` | 7 |
| `TEXTUREGROUP_WeaponSpecular` | 8 |
| `TEXTUREGROUP_Vehicle` | 9 |
| `TEXTUREGROUP_VehicleNormalMap` | 10 |
| `TEXTUREGROUP_VehicleSpecular` | 11 |
| `TEXTUREGROUP_Cinematic` | 12 |
| `TEXTUREGROUP_Effects` | 13 |
| `TEXTUREGROUP_EffectsNotFiltered` | 14 |
| `TEXTUREGROUP_Skybox` | 15 |
| `TEXTUREGROUP_UI` | 16 |
| `TEXTUREGROUP_Lightmap` | 17 |
| `TEXTUREGROUP_RenderTarget` | 18 |
| `TEXTUREGROUP_MobileFlattened` | 19 |
| `TEXTUREGROUP_ProcBuilding_Face` | 20 |
| `TEXTUREGROUP_ProcBuilding_LightMap` | 21 |
| `TEXTUREGROUP_Shadowmap` | 22 |
| `TEXTUREGROUP_ColorLookupTable` | 23 |
| `TEXTUREGROUP_Terrain_Heightmap` | 24 |
| `TEXTUREGROUP_Terrain_Weightmap` | 25 |
| `TEXTUREGROUP_Bokeh` | 26 |
| `TEXTUREGROUP_IESLightProfile` | 27 |
| `TEXTUREGROUP_Pixels2D` | 28 |
| `TEXTUREGROUP_HierarchicalLOD` | 29 |
| `TEXTUREGROUP_Impostor` | 30 |
| `TEXTUREGROUP_ImpostorNormalDepth` | 31 |
| `TEXTUREGROUP_8BitData` | 32 |
| `TEXTUREGROUP_16BitData` | 33 |
| `TEXTUREGROUP_Project01` | 34 |
| `TEXTUREGROUP_Project02` | 35 |
| `TEXTUREGROUP_Project03` | 36 |
| `TEXTUREGROUP_Project04` | 37 |
| `TEXTUREGROUP_Project05` | 38 |
| `TEXTUREGROUP_Project06` | 39 |
| `TEXTUREGROUP_Project07` | 40 |
| `TEXTUREGROUP_Project08` | 41 |
| `TEXTUREGROUP_Project09` | 42 |
| `TEXTUREGROUP_Project10` | 43 |
| `TEXTUREGROUP_Project11` | 44 |
| `TEXTUREGROUP_Project12` | 45 |
| `TEXTUREGROUP_Project13` | 46 |
| `TEXTUREGROUP_Project14` | 47 |
| `TEXTUREGROUP_Project15` | 48 |

### TextureMipGenSettings

| Name | Number |
| --- | ---: |
| `TMGS_FromTextureGroup` | 0 |
| `TMGS_SimpleAverage` | 1 |
| `TMGS_Sharpen0` | 2 |
| `TMGS_Sharpen1` | 3 |
| `TMGS_Sharpen2` | 4 |
| `TMGS_Sharpen3` | 5 |
| `TMGS_Sharpen4` | 6 |
| `TMGS_Sharpen5` | 7 |
| `TMGS_Sharpen6` | 8 |
| `TMGS_Sharpen7` | 9 |
| `TMGS_Sharpen8` | 10 |
| `TMGS_Sharpen9` | 11 |
| `TMGS_Sharpen10` | 12 |
| `TMGS_NoMipmaps` | 13 |
| `TMGS_LeaveExistingMips` | 14 |
| `TMGS_Blur1` | 15 |
| `TMGS_Blur2` | 16 |
| `TMGS_Blur3` | 17 |
| `TMGS_Blur4` | 18 |
| `TMGS_Blur5` | 19 |
| `TMGS_Unfiltered` | 20 |
| `TMGS_BuildFromSourceImage` | 21 |

### Timecode

| Field | Type | |
| --- | --- | --- |
| `Hours` | integer |  |
| `Minutes` | integer |  |
| `Seconds` | integer |  |
| `Frames` | integer |  |
| `bDropFrameFormat` | boolean |  |

### TimerHandle

| Field | Type | |
| --- | --- | --- |
| `Handle` | integer |  |

### Timespan

A script cannot read what is in it.

### Transform

| Field | Type | |
| --- | --- | --- |
| `Rotation` | [Quat](values.md#quat) |  |
| `Translation` | [Vector](values.md#vector) |  |
| `Scale3D` | [Vector](values.md#vector) |  |

### TriangleID

A script cannot read what is in it.

### UniqueNetIdRepl

| Field | Type | |
| --- | --- | --- |
| `ReplicationBytes` | list of integer |  |

### UpdateLevelStreamingLevelStatus

| Field | Type | |
| --- | --- | --- |
| `PackageName` | name |  |
| `LODIndex` | integer |  |
| `bNewShouldBeLoaded` | boolean |  |
| `bNewShouldBeVisible` | boolean |  |
| `bNewShouldBlockOnLoad` | boolean |  |

### UpdateLevelVisibilityLevelInfo

| Field | Type | |
| --- | --- | --- |
| `PackageName` | name |  |
| `Filename` | name |  |
| `bIsVisible` | boolean |  |

### UserActivity

| Field | Type | |
| --- | --- | --- |
| `ActionName` | string |  |

### Vector

| Field | Type | |
| --- | --- | --- |
| `X` | number |  |
| `Y` | number |  |
| `Z` | number |  |

### Vector2D

| Field | Type | |
| --- | --- | --- |
| `X` | number |  |
| `Y` | number |  |

### Vector4

| Field | Type | |
| --- | --- | --- |
| `X` | number |  |
| `Y` | number |  |
| `Z` | number |  |
| `W` | number |  |

### Vector_NetQuantize

A script cannot read what is in it.

### Vector_NetQuantize10

A script cannot read what is in it.

### Vector_NetQuantize100

A script cannot read what is in it.

### Vector_NetQuantizeNormal

A script cannot read what is in it.

### VectorSpringState

A script cannot read what is in it.

### VertexID

A script cannot read what is in it.

### VertexInstanceID

A script cannot read what is in it.

### ViewTargetTransitionParams

| Field | Type | |
| --- | --- | --- |
| `BlendTime` | number |  |
| `BlendFunction` | [EViewTargetBlendFunction](values.md#eviewtargetblendfunction) |  |
| `BlendExp` | number |  |
| `bLockOutgoing` | boolean |  |

### WalkableSlopeOverride

| Field | Type | |
| --- | --- | --- |
| `WalkableSlopeBehavior` | [EWalkableSlopeBehavior](values.md#ewalkableslopebehavior) |  |
| `WalkableSlopeAngle` | number |  |

### WeightedBlendable

| Field | Type | |
| --- | --- | --- |
| `Weight` | number |  |
| `Object` | Object |  |

### WeightedBlendables

| Field | Type | |
| --- | --- | --- |
| `Array` | list of [WeightedBlendable](values.md#weightedblendable) |  |

### WidgetTransform

| Field | Type | |
| --- | --- | --- |
| `Translation` | [Vector2D](values.md#vector2d) |  |
| `Scale` | [Vector2D](values.md#vector2d) |  |
| `Shear` | [Vector2D](values.md#vector2d) |  |
| `Angle` | number |  |

### XRDeviceId

| Field | Type | |
| --- | --- | --- |
| `SystemName` | name |  |
| `DeviceID` | integer |  |

### XRGestureConfig

| Field | Type | |
| --- | --- | --- |
| `bTap` | boolean |  |
| `bHold` | boolean |  |
| `AxisGesture` | [ESpatialInputGestureAxis](values.md#espatialinputgestureaxis) |  |
| `bNavigationAxisX` | boolean |  |
| `bNavigationAxisY` | boolean |  |
| `bNavigationAxisZ` | boolean |  |

### XRHMDData

| Field | Type | |
| --- | --- | --- |
| `bValid` | boolean |  |
| `DeviceName` | name |  |
| `ApplicationInstanceID` | [Guid](values.md#guid) |  |
| `TrackingStatus` | [ETrackingStatus](values.md#etrackingstatus) |  |
| `Position` | [Vector](values.md#vector) |  |
| `Rotation` | [Quat](values.md#quat) |  |

### XRMotionControllerData

| Field | Type | |
| --- | --- | --- |
| `bValid` | boolean |  |
| `DeviceName` | name |  |
| `ApplicationInstanceID` | [Guid](values.md#guid) |  |
| `DeviceVisualType` | [EXRVisualType](values.md#exrvisualtype) |  |
| `HandIndex` | [EControllerHand](values.md#econtrollerhand) |  |
| `TrackingStatus` | [ETrackingStatus](values.md#etrackingstatus) |  |
| `GripPosition` | [Vector](values.md#vector) |  |
| `GripRotation` | [Quat](values.md#quat) |  |
| `AimPosition` | [Vector](values.md#vector) |  |
| `AimRotation` | [Quat](values.md#quat) |  |
| `HandKeyPositions` | list of [Vector](values.md#vector) |  |
| `HandKeyRotations` | list of [Quat](values.md#quat) |  |
| `HandKeyRadii` | list of number |  |
| `bIsGrasped` | boolean |  |
