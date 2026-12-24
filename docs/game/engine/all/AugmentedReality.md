# AugmentedReality

Every function of Unreal's module `AugmentedReality` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## ARActor

A kind of [`Actor`](Engine.md#actor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/AARActor?application_version=4.27).

```lua
AddARComponent(InComponentClass: class of ARComponent, NativeID: Guid) -> ARComponent
```

Values: [`Guid`](../values.md#guid).

## ARBasicLightEstimate

A kind of `ARLightEstimate`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARBasicLightEstimate?application_version=4.27).

```lua
GetAmbientColor() -> LinearColor
GetAmbientColorTemperatureKelvin() -> number
GetAmbientIntensityLumens() -> number
```

Values: [`LinearColor`](../values.md#linearcolor).

## ARBlueprintLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.ar`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARBlueprintLibrary?application_version=4.27).

```lua
AddManualEnvironmentCaptureProbe(Location: Vector, Extent: Vector) -> boolean
AddRuntimeCandidateImage(SessionConfig: ARSessionConfig, CandidateTexture: Texture2D, FriendlyName: string, PhysicalWidth: number) -> ARCandidateImage
AddTrackedPointWithName(WorldTransform: Transform, PointName: string, bDeletePointsWithSameName: boolean) -> boolean
CalculateAlignmentTransform(TransformInFirstCoordinateSystem: Transform, TransformInSecondCoordinateSystem: Transform) -> AlignmentTransform: Transform
CalculateClosestIntersection(StartPoints: list of Vector, EndPoints: list of Vector) -> ClosestIntersection: Vector
DebugDrawPin(ARPin: ARPin, Color: LinearColor, Scale: number, PersistForSeconds: number)
DebugDrawTrackedGeometry(TrackedGeometry: ARTrackedGeometry, Color: LinearColor, OutlineThickness: number, PersistForSeconds: number)
FindTrackedPointsByName(PointName: string) -> list of ARTrackedPoint
GetAlignmentTransform() -> Transform
GetAllGeometries() -> list of ARTrackedGeometry
GetAllGeometriesByClass(GeometryClass: class of ARTrackedGeometry) -> list of ARTrackedGeometry
GetAllPins() -> list of ARPin
GetAllTracked2DPoses() -> list of ARPose2D
GetAllTrackedEnvironmentCaptureProbes() -> list of AREnvironmentCaptureProbe
GetAllTrackedImages() -> list of ARTrackedImage
GetAllTrackedPlanes() -> list of ARPlaneGeometry
GetAllTrackedPoints() -> list of ARTrackedPoint
GetAllTrackedPoses() -> list of ARTrackedPose
GetARSessionStatus() -> ARSessionStatus
GetARTexture(TextureType: EARTextureType) -> ARTexture
GetARWorldScale() -> number
GetCameraDepth() -> ARTextureCameraDepth
GetCameraImage() -> ARTextureCameraImage
GetCameraIntrinsics() -> boolean, OutCameraIntrinsics: ARCameraIntrinsics
GetCurrentLightEstimate() -> ARLightEstimate
GetNumberOfTrackedFacesSupported() -> integer
GetObjectClassificationAtLocation(InWorldLocation: Vector, MaxLocationDiff: number) -> boolean, OutClassification: EARObjectClassification, OutClassificationLocation: Vector
GetPersonSegmentationDepthImage() -> ARTexture
GetPersonSegmentationImage() -> ARTexture
GetPointCloud() -> list of Vector
GetSessionConfig() -> ARSessionConfig
GetSupportedVideoFormats(SessionType: EARSessionType) -> list of ARVideoFormat
GetTrackingQuality() -> EARTrackingQuality
GetTrackingQualityReason() -> EARTrackingQualityReason
GetWorldMappingStatus() -> EARWorldMappingState
IsARPinLocalStoreReady() -> boolean
IsARPinLocalStoreSupported() -> boolean
IsARSupported() -> boolean
IsSceneReconstructionSupported(SessionType: EARSessionType, SceneReconstructionMethod: EARSceneReconstruction) -> boolean
IsSessionTrackingFeatureSupported(SessionType: EARSessionType, SessionTrackingFeature: EARSessionTrackingFeature) -> boolean
IsSessionTypeSupported(SessionType: EARSessionType) -> boolean
LineTraceTrackedObjects(ScreenCoord: Vector2D, bTestFeaturePoints: boolean, bTestGroundPlane: boolean, bTestPlaneExtents: boolean, bTestPlaneBoundaryPolygon: boolean) -> list of ARTraceResult
LineTraceTrackedObjects3D(Start: Vector, End: Vector, bTestFeaturePoints: boolean, bTestGroundPlane: boolean, bTestPlaneExtents: boolean, bTestPlaneBoundaryPolygon: boolean) -> list of ARTraceResult
LoadARPinsFromLocalStore() -> map of name to ARPin
PauseARSession()
PinComponent(ComponentToPin: SceneComponent, PinToWorldTransform: Transform, TrackedGeometry: ARTrackedGeometry, DebugName: name) -> ARPin
PinComponentToARPin(ComponentToPin: SceneComponent, Pin: ARPin) -> boolean
PinComponentToTraceResult(ComponentToPin: SceneComponent, TraceResult: ARTraceResult, DebugName: name) -> ARPin
RemoveAllARPinsFromLocalStore()
RemoveARPinFromLocalStore(InSaveName: name)
RemovePin(PinToRemove: ARPin)
ResizeXRCamera(InSize: IntPoint) -> IntPoint
SaveARPinToLocalStore(InSaveName: name, InPin: ARPin) -> boolean
SetAlignmentTransform(InAlignmentTransform: Transform)
SetARWorldOriginLocationAndRotation(OriginLocation: Vector, OriginRotation: Rotator, bIsTransformInWorldSpace: boolean, bMaintainUpDirection: boolean)
SetARWorldScale(InWorldScale: number)
SetEnabledXRCamera(bOnOff: boolean)
StartARSession(SessionConfig: ARSessionConfig)
StopARSession()
ToggleARCapture(bOnOff: boolean, CaptureType: EARCaptureType) -> boolean
UnpinComponent(ComponentToUnpin: SceneComponent)
```

Values: [`ARCameraIntrinsics`](../values.md#arcameraintrinsics), [`ARPose2D`](../values.md#arpose2d), [`ARSessionStatus`](../values.md#arsessionstatus), [`ARTraceResult`](../values.md#artraceresult), [`ARVideoFormat`](../values.md#arvideoformat), [`EARCaptureType`](../values.md#earcapturetype), [`EARObjectClassification`](../values.md#earobjectclassification), [`EARSceneReconstruction`](../values.md#earscenereconstruction), [`EARSessionTrackingFeature`](../values.md#earsessiontrackingfeature), [`EARSessionType`](../values.md#earsessiontype), [`EARTextureType`](../values.md#eartexturetype), [`EARTrackingQuality`](../values.md#eartrackingquality), [`EARTrackingQualityReason`](../values.md#eartrackingqualityreason), [`EARWorldMappingState`](../values.md#earworldmappingstate), [`IntPoint`](../values.md#intpoint), [`LinearColor`](../values.md#linearcolor), [`Rotator`](../values.md#rotator), [`Transform`](../values.md#transform), [`Vector`](../values.md#vector), [`Vector2D`](../values.md#vector2d).

## ARCandidateImage

A kind of `DataAsset`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARCandidateImage?application_version=4.27).

```lua
GetCandidateTexture() -> Texture2D
GetFriendlyName() -> string
GetOrientation() -> EARCandidateImageOrientation
GetPhysicalHeight() -> number
GetPhysicalWidth() -> number
```

Values: [`EARCandidateImageOrientation`](../values.md#earcandidateimageorientation).

## ARCandidateObject

A kind of `DataAsset`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARCandidateObject?application_version=4.27).

```lua
GetBoundingBox() -> Box
GetCandidateObjectData() -> list of integer
GetFriendlyName() -> string
SetBoundingBox(InBoundingBox: Box)
SetCandidateObjectData(InCandidateObject: list of integer)
SetFriendlyName(NewName: string)
```

Values: [`Box`](../values.md#box).

## ARComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARComponent?application_version=4.27).

```lua
GetMRMesh() -> MRMeshComponent
OnRep_Payload()
ReceiveRemove()
SetNativeID(NativeID: Guid)
UpdateVisualization()
```

Values: [`Guid`](../values.md#guid).

## ARDependencyHandler

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARDependencyHandler?application_version=4.27).

```lua
CheckARServiceAvailability(LatentInfo: LatentActionInfo) -> OutAvailability: EARServiceAvailability
GetARDependencyHandler() -> ARDependencyHandler
InstallARService(LatentInfo: LatentActionInfo) -> OutInstallResult: EARServiceInstallRequestResult
RequestARSessionPermission(SessionConfig: ARSessionConfig, LatentInfo: LatentActionInfo) -> OutPermissionResult: EARServicePermissionRequestResult
StartARSessionLatent(SessionConfig: ARSessionConfig, LatentInfo: LatentActionInfo)
```

Values: [`EARServiceAvailability`](../values.md#earserviceavailability), [`EARServiceInstallRequestResult`](../values.md#earserviceinstallrequestresult), [`EARServicePermissionRequestResult`](../values.md#earservicepermissionrequestresult), [`LatentActionInfo`](../values.md#latentactioninfo).

## AREnvironmentCaptureProbe

A kind of [`ARTrackedGeometry`](AugmentedReality.md#artrackedgeometry). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UAREnvironmentCaptureProbe?application_version=4.27).

```lua
GetEnvironmentCaptureTexture() -> AREnvironmentCaptureProbeTexture
GetExtent() -> Vector
```

Values: [`Vector`](../values.md#vector).

## AREnvironmentProbeComponent

A kind of [`ARComponent`](AugmentedReality.md#arcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UAREnvironmentProbeComponent?application_version=4.27).

```lua
ReceiveAdd(Payload: AREnvironmentProbeUpdatePayload)
ReceiveUpdate(Payload: AREnvironmentProbeUpdatePayload)
ServerUpdatePayload(NewPayload: AREnvironmentProbeUpdatePayload)
```

Values: [`AREnvironmentProbeUpdatePayload`](../values.md#arenvironmentprobeupdatepayload).

## ARFaceComponent

A kind of [`ARComponent`](AugmentedReality.md#arcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARFaceComponent?application_version=4.27).

```lua
ReceiveAdd(Payload: ARFaceUpdatePayload)
ReceiveUpdate(Payload: ARFaceUpdatePayload)
ServerUpdatePayload(NewPayload: ARFaceUpdatePayload)
SetFaceComponentDebugMode(NewDebugMode: EFaceComponentDebugMode)
```

Values: [`ARFaceUpdatePayload`](../values.md#arfaceupdatepayload), [`EFaceComponentDebugMode`](../values.md#efacecomponentdebugmode).

## ARFaceGeometry

A kind of [`ARTrackedGeometry`](AugmentedReality.md#artrackedgeometry). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARFaceGeometry?application_version=4.27).

```lua
GetBlendShapes() -> map of EARFaceBlendShape to number
GetBlendShapeValue(BlendShape: EARFaceBlendShape) -> number
GetLocalSpaceEyeTransform(Eye: EAREye) -> Transform
GetWorldSpaceEyeTransform(Eye: EAREye) -> Transform
```

Values: [`EAREye`](../values.md#eareye), [`EARFaceBlendShape`](../values.md#earfaceblendshape), [`Transform`](../values.md#transform).

## ARGeoAnchor

A kind of [`ARTrackedGeometry`](AugmentedReality.md#artrackedgeometry). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARGeoAnchor?application_version=4.27).

```lua
GetAltitudeMeters() -> number
GetAltitudeSource() -> EARAltitudeSource
GetLatitude() -> number
GetLongitude() -> number
```

Values: [`EARAltitudeSource`](../values.md#earaltitudesource).

## ARGeoAnchorComponent

A kind of [`ARComponent`](AugmentedReality.md#arcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARGeoAnchorComponent?application_version=4.27).

```lua
ReceiveAdd(Payload: ARGeoAnchorUpdatePayload)
ReceiveUpdate(Payload: ARGeoAnchorUpdatePayload)
ServerUpdatePayload(NewPayload: ARGeoAnchorUpdatePayload)
SetGeoAnchorComponentDebugMode(NewDebugMode: EGeoAnchorComponentDebugMode)
```

Values: [`ARGeoAnchorUpdatePayload`](../values.md#argeoanchorupdatepayload), [`EGeoAnchorComponentDebugMode`](../values.md#egeoanchorcomponentdebugmode).

## ARGeoTrackingSupport

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARGeoTrackingSupport?application_version=4.27).

```lua
AddGeoAnchorAtLocation(Longitude: number, Latitude: number, OptionalAnchorName: string) -> boolean
AddGeoAnchorAtLocationWithAltitude(Longitude: number, Latitude: number, AltitudeMeters: number, OptionalAnchorName: string) -> boolean
GetGeoTrackingAccuracy() -> EARGeoTrackingAccuracy
GetGeoTrackingState() -> EARGeoTrackingState
GetGeoTrackingStateReason() -> EARGeoTrackingStateReason
GetGeoTrackingSupport() -> ARGeoTrackingSupport
```

Values: [`EARGeoTrackingAccuracy`](../values.md#eargeotrackingaccuracy), [`EARGeoTrackingState`](../values.md#eargeotrackingstate), [`EARGeoTrackingStateReason`](../values.md#eargeotrackingstatereason).

## ARGetCandidateObjectAsyncTaskBlueprintProxy

A kind of `ARBaseAsyncTaskBlueprintProxy`.

```lua
ARGetCandidateObject(Location: Vector, Extent: Vector) -> ARGetCandidateObjectAsyncTaskBlueprintProxy
```

Values: [`Vector`](../values.md#vector).

## ARImageComponent

A kind of [`ARComponent`](AugmentedReality.md#arcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARImageComponent?application_version=4.27).

```lua
ReceiveAdd(Payload: ARImageUpdatePayload)
ReceiveUpdate(Payload: ARImageUpdatePayload)
ServerUpdatePayload(NewPayload: ARImageUpdatePayload)
SetImageComponentDebugMode(NewDebugMode: EImageComponentDebugMode)
```

Values: [`ARImageUpdatePayload`](../values.md#arimageupdatepayload), [`EImageComponentDebugMode`](../values.md#eimagecomponentdebugmode).

## ARLifeCycleComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARLifeCycleComponent?application_version=4.27).

```lua
InstanceARActorSpawnedDelegate__DelegateSignature(ComponentClass: class of Object, NativeID: Guid, SpawnedActor: ARActor)
InstanceARActorToBeDestroyedDelegate__DelegateSignature(Actor: ARActor)
ServerDestroyARActor(Actor: ARActor)
ServerSpawnARActor(ComponentClass: class of Object, NativeID: Guid)
```

Values: [`Guid`](../values.md#guid).

## ARMeshComponent

A kind of [`ARComponent`](AugmentedReality.md#arcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARMeshComponent?application_version=4.27).

```lua
ReceiveAdd(Payload: ARMeshUpdatePayload)
ReceiveUpdate(Payload: ARMeshUpdatePayload)
ServerUpdatePayload(NewPayload: ARMeshUpdatePayload)
```

Values: [`ARMeshUpdatePayload`](../values.md#armeshupdatepayload).

## ARMeshGeometry

A kind of [`ARTrackedGeometry`](AugmentedReality.md#artrackedgeometry). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARMeshGeometry?application_version=4.27).

```lua
GetObjectClassificationAtLocation(InWorldLocation: Vector, MaxLocationDiff: number) -> boolean, OutClassification: EARObjectClassification, OutClassificationLocation: Vector
```

Values: [`EARObjectClassification`](../values.md#earobjectclassification), [`Vector`](../values.md#vector).

## ARObjectComponent

A kind of [`ARComponent`](AugmentedReality.md#arcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARObjectComponent?application_version=4.27).

```lua
ReceiveAdd(Payload: ARObjectUpdatePayload)
ReceiveUpdate(Payload: ARObjectUpdatePayload)
ServerUpdatePayload(NewPayload: ARObjectUpdatePayload)
```

Values: [`ARObjectUpdatePayload`](../values.md#arobjectupdatepayload).

## ARPin

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARPin?application_version=4.27).

```lua
DebugDraw(World: World, Color: LinearColor, Scale: number, PersistForSeconds: number)
GetDebugName() -> name
GetLocalToTrackingTransform() -> Transform
GetLocalToWorldTransform() -> Transform
GetPinnedComponent() -> SceneComponent
GetTrackedGeometry() -> ARTrackedGeometry
GetTrackingState() -> EARTrackingState
```

Values: [`EARTrackingState`](../values.md#eartrackingstate), [`LinearColor`](../values.md#linearcolor), [`Transform`](../values.md#transform).

## ARPlaneComponent

A kind of [`ARComponent`](AugmentedReality.md#arcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARPlaneComponent?application_version=4.27).

```lua
GetObjectClassificationDebugColors() -> map of EARObjectClassification to LinearColor
ReceiveAdd(Payload: ARPlaneUpdatePayload)
ReceiveUpdate(Payload: ARPlaneUpdatePayload)
ServerUpdatePayload(NewPayload: ARPlaneUpdatePayload)
SetObjectClassificationDebugColors(InColors: map of EARObjectClassification to LinearColor)
SetPlaneComponentDebugMode(NewDebugMode: EPlaneComponentDebugMode)
```

Values: [`ARPlaneUpdatePayload`](../values.md#arplaneupdatepayload), [`EARObjectClassification`](../values.md#earobjectclassification), [`EPlaneComponentDebugMode`](../values.md#eplanecomponentdebugmode), [`LinearColor`](../values.md#linearcolor).

## ARPlaneGeometry

A kind of [`ARTrackedGeometry`](AugmentedReality.md#artrackedgeometry). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARPlaneGeometry?application_version=4.27).

```lua
GetBoundaryPolygonInLocalSpace() -> list of Vector
GetCenter() -> Vector
GetExtent() -> Vector
GetOrientation() -> EARPlaneOrientation
GetSubsumedBy() -> ARPlaneGeometry
```

Values: [`EARPlaneOrientation`](../values.md#earplaneorientation), [`Vector`](../values.md#vector).

## ARPointComponent

A kind of [`ARComponent`](AugmentedReality.md#arcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARPointComponent?application_version=4.27).

```lua
ReceiveAdd(Payload: ARPointUpdatePayload)
ReceiveUpdate(Payload: ARPointUpdatePayload)
ServerUpdatePayload(NewPayload: ARPointUpdatePayload)
```

Values: [`ARPointUpdatePayload`](../values.md#arpointupdatepayload).

## ARPoseComponent

A kind of [`ARComponent`](AugmentedReality.md#arcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARPoseComponent?application_version=4.27).

```lua
ReceiveAdd(Payload: ARPoseUpdatePayload)
ReceiveUpdate(Payload: ARPoseUpdatePayload)
ServerUpdatePayload(NewPayload: ARPoseUpdatePayload)
SetPoseComponentDebugMode(NewDebugMode: EPoseComponentDebugMode)
```

Values: [`ARPoseUpdatePayload`](../values.md#arposeupdatepayload), [`EPoseComponentDebugMode`](../values.md#eposecomponentdebugmode).

## ARQRCodeComponent

A kind of [`ARComponent`](AugmentedReality.md#arcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARQRCodeComponent?application_version=4.27).

```lua
ReceiveAdd(Payload: ARQRCodeUpdatePayload)
ReceiveUpdate(Payload: ARQRCodeUpdatePayload)
ServerUpdatePayload(NewPayload: ARQRCodeUpdatePayload)
SetQRCodeComponentDebugMode(NewDebugMode: EQRCodeComponentDebugMode)
```

Values: [`ARQRCodeUpdatePayload`](../values.md#arqrcodeupdatepayload), [`EQRCodeComponentDebugMode`](../values.md#eqrcodecomponentdebugmode).

## ARSaveWorldAsyncTaskBlueprintProxy

A kind of `ARBaseAsyncTaskBlueprintProxy`.

```lua
ARSaveWorld() -> ARSaveWorldAsyncTaskBlueprintProxy
```

## ARSessionConfig

A kind of `DataAsset`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARSessionConfig?application_version=4.27).

```lua
AddCandidateImage(NewCandidateImage: ARCandidateImage)
AddCandidateObject(CandidateObject: ARCandidateObject)
GetCandidateImageList() -> list of ARCandidateImage
GetCandidateObjectList() -> list of ARCandidateObject
GetDesiredVideoFormat() -> ARVideoFormat
GetEnabledSessionTrackingFeature() -> EARSessionTrackingFeature
GetEnvironmentCaptureProbeType() -> EAREnvironmentCaptureProbeType
GetFaceTrackingDirection() -> EARFaceTrackingDirection
GetFaceTrackingUpdate() -> EARFaceTrackingUpdate
GetFrameSyncMode() -> EARFrameSyncMode
GetLightEstimationMode() -> EARLightEstimationMode
GetMaxNumSimultaneousImagesTracked() -> integer
GetPlaneDetectionMode() -> EARPlaneDetectionMode
GetSceneReconstructionMethod() -> EARSceneReconstruction
GetSessionType() -> EARSessionType
GetWorldAlignment() -> EARWorldAlignment
GetWorldMapData() -> list of integer
SetCandidateObjectList(InCandidateObjects: list of ARCandidateObject)
SetDesiredVideoFormat(NewFormat: ARVideoFormat)
SetEnableAutoFocus(bNewValue: boolean)
SetFaceTrackingDirection(InDirection: EARFaceTrackingDirection)
SetFaceTrackingUpdate(InUpdate: EARFaceTrackingUpdate)
SetResetCameraTracking(bNewValue: boolean)
SetResetTrackedObjects(bNewValue: boolean)
SetSceneReconstructionMethod(InSceneReconstructionMethod: EARSceneReconstruction)
SetSessionTrackingFeatureToEnable(InSessionTrackingFeature: EARSessionTrackingFeature)
SetWorldMapData(WorldMapData: list of integer)
ShouldEnableAutoFocus() -> boolean
ShouldEnableCameraTracking() -> boolean
ShouldRenderCameraOverlay() -> boolean
ShouldResetCameraTracking() -> boolean
ShouldResetTrackedObjects() -> boolean
```

Values: [`ARVideoFormat`](../values.md#arvideoformat), [`EAREnvironmentCaptureProbeType`](../values.md#earenvironmentcaptureprobetype), [`EARFaceTrackingDirection`](../values.md#earfacetrackingdirection), [`EARFaceTrackingUpdate`](../values.md#earfacetrackingupdate), [`EARFrameSyncMode`](../values.md#earframesyncmode), [`EARLightEstimationMode`](../values.md#earlightestimationmode), [`EARPlaneDetectionMode`](../values.md#earplanedetectionmode), [`EARSceneReconstruction`](../values.md#earscenereconstruction), [`EARSessionTrackingFeature`](../values.md#earsessiontrackingfeature), [`EARSessionType`](../values.md#earsessiontype), [`EARWorldAlignment`](../values.md#earworldalignment).

## ARSharedWorldGameMode

A kind of [`GameMode`](Engine.md#gamemode). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/AARSharedWorldGameMode?application_version=4.27).

```lua
GetARSharedWorldGameState() -> ARSharedWorldGameState
SetARSharedWorldData(ARWorldData: list of integer)
SetARWorldSharingIsReady()
SetPreviewImageData(ImageData: list of integer)
```

## ARSharedWorldGameState

A kind of [`GameState`](Engine.md#gamestate). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/AARSharedWorldGameState?application_version=4.27).

```lua
K2_OnARWorldMapIsReady()
```

## ARSharedWorldPlayerController

A kind of [`PlayerController`](Engine.md#playercontroller). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/AARSharedWorldPlayerController?application_version=4.27).

```lua
ClientInitSharedWorld(PreviewImageSize: integer, ARWorldDataSize: integer)
ClientUpdateARWorldData(Offset: integer, Buffer: list of integer)
ClientUpdatePreviewImageData(Offset: integer, Buffer: list of integer)
ServerMarkReadyForReceiving()
```

## ARSkyLight

A kind of [`SkyLight`](Engine.md#skylight). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/AARSkyLight?application_version=4.27).

```lua
SetEnvironmentCaptureProbe(InCaptureProbe: AREnvironmentCaptureProbe)
```

## ARTraceResultLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.ar_trace_result`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARTraceResultLibrary?application_version=4.27).

```lua
GetDistanceFromCamera(TraceResult: ARTraceResult) -> number
GetLocalToTrackingTransform(TraceResult: ARTraceResult) -> Transform
GetLocalToWorldTransform(TraceResult: ARTraceResult) -> Transform
GetLocalTransform(TraceResult: ARTraceResult) -> Transform
GetTraceChannel(TraceResult: ARTraceResult) -> EARLineTraceChannels
GetTrackedGeometry(TraceResult: ARTraceResult) -> ARTrackedGeometry
```

Values: [`ARTraceResult`](../values.md#artraceresult), [`EARLineTraceChannels`](../values.md#earlinetracechannels), [`Transform`](../values.md#transform).

## ARTrackedGeometry

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARTrackedGeometry?application_version=4.27).

```lua
GetDebugName() -> name
GetLastUpdateFrameNumber() -> integer
GetLastUpdateTimestamp() -> number
GetLocalToTrackingTransform() -> Transform
GetLocalToWorldTransform() -> Transform
GetName() -> string
GetObjectClassification() -> EARObjectClassification
GetTrackingState() -> EARTrackingState
GetUnderlyingMesh() -> MRMeshComponent
HasSpatialMeshUsageFlag(inFlag: EARSpatialMeshUsageFlags) -> boolean
IsTracked() -> boolean
```

Values: [`EARObjectClassification`](../values.md#earobjectclassification), [`EARSpatialMeshUsageFlags`](../values.md#earspatialmeshusageflags), [`EARTrackingState`](../values.md#eartrackingstate), [`Transform`](../values.md#transform).

## ARTrackedImage

A kind of [`ARTrackedGeometry`](AugmentedReality.md#artrackedgeometry). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARTrackedImage?application_version=4.27).

```lua
GetDetectedImage() -> ARCandidateImage
GetEstimateSize() -> Vector2D
```

Values: [`Vector2D`](../values.md#vector2d).

## ARTrackedObject

A kind of [`ARTrackedGeometry`](AugmentedReality.md#artrackedgeometry). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARTrackedObject?application_version=4.27).

```lua
GetDetectedObject() -> ARCandidateObject
```

## ARTrackedPose

A kind of [`ARTrackedGeometry`](AugmentedReality.md#artrackedgeometry). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AugmentedReality/UARTrackedPose?application_version=4.27).

```lua
GetTrackedPoseData() -> ARPose3D
```

Values: [`ARPose3D`](../values.md#arpose3d).

## CheckGeoTrackingAvailabilityAsyncTaskBlueprintProxy

A kind of `ARBaseAsyncTaskBlueprintProxy`.

```lua
CheckGeoTrackingAvailability() -> CheckGeoTrackingAvailabilityAsyncTaskBlueprintProxy
CheckGeoTrackingAvailabilityAtLocation(Longitude: number, Latitude: number) -> CheckGeoTrackingAvailabilityAsyncTaskBlueprintProxy
GeoTrackingAvailabilityDelegate__DelegateSignature(bIsAvailable: boolean, Error: string)
```

## GetGeoLocationAsyncTaskBlueprintProxy

A kind of `ARBaseAsyncTaskBlueprintProxy`.

```lua
GetGeoLocationAtWorldPosition(WorldPosition: Vector) -> GetGeoLocationAsyncTaskBlueprintProxy
GetGeoLocationDelegate__DelegateSignature(Longitude: number, Latitude: number, Altitude: number, Error: string)
```

Values: [`Vector`](../values.md#vector).
