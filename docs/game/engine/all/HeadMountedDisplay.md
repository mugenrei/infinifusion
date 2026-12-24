# HeadMountedDisplay

Every function of Unreal's module `HeadMountedDisplay` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## AsyncTask_LoadXRDeviceVisComponent

A kind of [`BlueprintAsyncActionBase`](Engine.md#blueprintasyncactionbase).

```lua
AddDeviceVisualizationComponentAsync(target: Actor, XRDeviceId: XRDeviceId, bManualAttachment: boolean, RelativeTransform: Transform) -> AsyncTask_LoadXRDeviceVisComponent, NewComponent: PrimitiveComponent
AddNamedDeviceVisualizationComponentAsync(target: Actor, SystemName: name, DeviceName: name, bManualAttachment: boolean, RelativeTransform: Transform) -> AsyncTask_LoadXRDeviceVisComponent, XRDeviceId: XRDeviceId, NewComponent: PrimitiveComponent
```

Values: [`Transform`](../values.md#transform), [`XRDeviceId`](../values.md#xrdeviceid).

## HandKeypointConversion

A kind of `BlueprintFunctionLibrary`. `unreal.hand_keypoint_conversion`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/HeadMountedDisplay/UHandKeypointConversion?application_version=4.27).

```lua
Conv_HandKeypointToInt32(Input: EHandKeypoint) -> integer
```

Values: [`EHandKeypoint`](../values.md#ehandkeypoint).

## HeadMountedDisplayFunctionLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.head_mounted_display`. [Explained](../system.md#headmounteddisplayfunctionlibrary).

```lua
BreakKey(InKey: Key) -> InteractionProfile: string, Hand: EControllerHand, MotionSource: name, Indentifier: string, Component: string
CalibrateExternalTrackingToHMD(ExternalTrackingTransform: Transform)
ClearXRTimedInputActionDelegate(ActionPath: name)
ConfigureGestures(GestureConfig: XRGestureConfig) -> boolean
ConnectRemoteXRDevice(IpAddress: string, BitRate: integer) -> EXRDeviceConnectionResult
DisconnectRemoteXRDevice()
EnableHMD(bEnable: boolean) -> boolean
EnableLowPersistenceMode(bEnable: boolean)
EnumerateTrackedDevices(SystemID: name, DeviceType: EXRTrackedDeviceType) -> list of XRDeviceId
GetControllerTransformForTime(ControllerIndex: integer, MotionSource: name, Time: Timespan) -> boolean, bTimeWasUsed: boolean, Orientation: Rotator, Position: Vector, bProvidedLinearVelocity: boolean, LinearVelocity: Vector, bProvidedAngularVelocity: boolean, AngularVelocityRadPerSec: Vector
GetDevicePose(XRDeviceId: XRDeviceId) -> bIsTracked: boolean, Orientation: Rotator, bHasPositionalTracking: boolean, Position: Vector
GetDeviceWorldPose(XRDeviceId: XRDeviceId) -> bIsTracked: boolean, Orientation: Rotator, bHasPositionalTracking: boolean, Position: Vector
GetHMDData() -> HMDData: XRHMDData
GetHMDDeviceName() -> name
GetHMDWornState() -> EHMDWornState
GetMotionControllerData(Hand: EControllerHand) -> MotionControllerData: XRMotionControllerData
GetNumOfTrackingSensors() -> integer
GetOrientationAndPosition() -> DeviceRotation: Rotator, DevicePosition: Vector
GetPixelDensity() -> number  --
GetPlayAreaBounds(Origin: EHMDTrackingOrigin) -> Vector2D
GetPositionalTrackingCameraParameters() -> CameraOrigin: Vector, CameraRotation: Rotator, HFOV: number, VFOV: number, CameraDistance: number, NearPlane: number, FarPlane: number
GetScreenPercentage() -> number
GetTrackingOrigin() -> EHMDTrackingOrigin
GetTrackingSensorParameters(Index: integer) -> Origin: Vector, Rotation: Rotator, LeftFOV: number, RightFOV: number, TopFOV: number, BottomFOV: number, Distance: number, NearPlane: number, FarPlane: number, IsActive: boolean
GetTrackingToWorldTransform() -> Transform
GetVersionString() -> string
GetVRFocusState() -> bUseFocus: boolean, bHasFocus: boolean
GetWorldToMetersScale() -> number
GetXRSystemFlags() -> integer
HasValidTrackingPosition() -> boolean
IsDeviceTracking(XRDeviceId: XRDeviceId) -> boolean
IsHeadMountedDisplayConnected() -> boolean
IsHeadMountedDisplayEnabled() -> boolean
IsInLowPersistenceMode() -> boolean
IsSpectatorScreenModeControllable() -> boolean
ResetOrientationAndPosition(Yaw: number, options: EOrientPositionSelector)
SetClippingPlanes(Near: number, Far: number)
SetSpectatorScreenMode(Mode: ESpectatorScreenMode)
SetSpectatorScreenModeTexturePlusEyeLayout(EyeRectMin: Vector2D, EyeRectMax: Vector2D, TextureRectMin: Vector2D, TextureRectMax: Vector2D, bDrawEyeFirst: boolean, bClearBlack: boolean, bUseAlpha: boolean)
SetSpectatorScreenTexture(InTexture: Texture)
SetTrackingOrigin(Origin: EHMDTrackingOrigin)
SetWorldToMetersScale(NewScale: number)
SetXRDisconnectDelegate(InDisconnectedDelegate: function)
SetXRTimedInputActionDelegate(ActionName: name, InDelegate: function)
UpdateExternalTrackingHMDPosition(ExternalTrackingTransform: Transform)
```

Values: [`EControllerHand`](../values.md#econtrollerhand), [`EHMDTrackingOrigin`](../values.md#ehmdtrackingorigin), [`EHMDWornState`](../values.md#ehmdwornstate), [`EOrientPositionSelector`](../values.md#eorientpositionselector), [`ESpectatorScreenMode`](../values.md#espectatorscreenmode), [`EXRDeviceConnectionResult`](../values.md#exrdeviceconnectionresult), [`EXRTrackedDeviceType`](../values.md#exrtrackeddevicetype), [`Key`](../values.md#key), [`Rotator`](../values.md#rotator), [`Timespan`](../values.md#timespan), [`Transform`](../values.md#transform), [`Vector`](../values.md#vector), [`Vector2D`](../values.md#vector2d), [`XRDeviceId`](../values.md#xrdeviceid), [`XRGestureConfig`](../values.md#xrgestureconfig), [`XRHMDData`](../values.md#xrhmddata), [`XRMotionControllerData`](../values.md#xrmotioncontrollerdata).

## MotionControllerComponent

A kind of [`PrimitiveComponent`](Engine.md#primitivecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/HeadMountedDisplay/UMotionControllerComponent?application_version=4.27).

```lua
GetHandJointPosition(jointIndex: integer) -> Vector, bValueFound: boolean
GetParameterValue(InName: name) -> number, bValueFound: boolean
GetTrackingSource() -> EControllerHand
IsTracked() -> boolean
OnMotionControllerUpdated()
SetAssociatedPlayerIndex(NewPlayer: integer)
SetCustomDisplayMesh(NewDisplayMesh: StaticMesh)
SetDisplayModelSource(NewDisplayModelSource: name)
SetShowDeviceModel(bShowControllerModel: boolean)
SetTrackingMotionSource(NewSource: name)
SetTrackingSource(NewSource: EControllerHand)
```

Values: [`EControllerHand`](../values.md#econtrollerhand), [`Vector`](../values.md#vector).

## MotionTrackedDeviceFunctionLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.motion_tracked_device`.

```lua
DisableMotionTrackingForComponent(MotionControllerComponent: MotionControllerComponent)
DisableMotionTrackingOfAllControllers()
DisableMotionTrackingOfControllersForPlayer(PlayerIndex: integer)
DisableMotionTrackingOfDevice(PlayerIndex: integer, Hand: EControllerHand)
DisableMotionTrackingOfSource(PlayerIndex: integer, SourceName: name)
EnableMotionTrackingForComponent(MotionControllerComponent: MotionControllerComponent) -> boolean
EnableMotionTrackingOfDevice(PlayerIndex: integer, Hand: EControllerHand) -> boolean
EnableMotionTrackingOfSource(PlayerIndex: integer, SourceName: name) -> boolean
EnumerateMotionSources() -> list of name
GetActiveTrackingSystemName() -> name
GetMaximumMotionTrackedControllerCount() -> integer
GetMotionTrackingEnabledControllerCount() -> integer
IsMotionSourceTracking(PlayerIndex: integer, SourceName: name) -> boolean
IsMotionTrackedDeviceCountManagementNecessary() -> boolean
IsMotionTrackingEnabledForComponent(MotionControllerComponent: MotionControllerComponent) -> boolean
IsMotionTrackingEnabledForDevice(PlayerIndex: integer, Hand: EControllerHand) -> boolean
IsMotionTrackingEnabledForSource(PlayerIndex: integer, SourceName: name) -> boolean
SetIsControllerMotionTrackingEnabledByDefault(Enable: boolean)
```

Values: [`EControllerHand`](../values.md#econtrollerhand).

## XRAssetFunctionLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.xr_asset`.

```lua
AddDeviceVisualizationComponentBlocking(target: Actor, XRDeviceId: XRDeviceId, bManualAttachment: boolean, RelativeTransform: Transform) -> PrimitiveComponent
AddNamedDeviceVisualizationComponentBlocking(target: Actor, SystemName: name, DeviceName: name, bManualAttachment: boolean, RelativeTransform: Transform) -> PrimitiveComponent, XRDeviceId: XRDeviceId
```

Values: [`Transform`](../values.md#transform), [`XRDeviceId`](../values.md#xrdeviceid).

## XRLoadingScreenFunctionLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.xr_loading_screen`.

```lua
AddLoadingScreenSplash(Texture: Texture, Translation: Vector, Rotation: Rotator, Size: Vector2D, DeltaRotation: Rotator, bClearBeforeAdd: boolean)
ClearLoadingScreenSplashes()
HideLoadingScreen()
SetLoadingScreen(Texture: Texture, Scale: Vector2D, Offset: Vector, bShowLoadingMovie: boolean, bShowOnSet: boolean)
ShowLoadingScreen()
```

Values: [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector), [`Vector2D`](../values.md#vector2d).
