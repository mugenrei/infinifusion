---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `KismetSystemLibrary`
---@class unreal.system
---@field AddFloatHistorySample GameFunction
---@field BeginTransaction GameFunction
---@field BoxOverlapActors GameFunction
---@field BoxOverlapComponents GameFunction
---@field BoxTraceMulti GameFunction
---@field BoxTraceMultiByProfile GameFunction
---@field BoxTraceMultiForObjects GameFunction
---@field BoxTraceSingle GameFunction
---@field BoxTraceSingleByProfile GameFunction
---@field BoxTraceSingleForObjects GameFunction
---@field BreakSoftClassPath GameFunction
---@field BreakSoftObjectPath GameFunction
---@field CancelTransaction GameFunction
---@field CanLaunchURL GameFunction
---@field CapsuleOverlapActors GameFunction
---@field CapsuleOverlapComponents GameFunction
---@field CapsuleTraceMulti GameFunction
---@field CapsuleTraceMultiByProfile GameFunction
---@field CapsuleTraceMultiForObjects GameFunction
---@field CapsuleTraceSingle GameFunction
---@field CapsuleTraceSingleByProfile GameFunction
---@field CapsuleTraceSingleForObjects GameFunction
---@field CollectGarbage GameFunction
---@field ComponentOverlapActors GameFunction
---@field ComponentOverlapComponents GameFunction
---@field ControlScreensaver GameFunction
---@field Conv_ClassToSoftClassReference GameFunction
---@field Conv_InterfaceToObject GameFunction
---@field Conv_ObjectToSoftObjectReference GameFunction
---@field Conv_PrimaryAssetIdToString GameFunction
---@field Conv_PrimaryAssetTypeToString GameFunction
---@field Conv_SoftClassPathToSoftClassRef GameFunction
---@field Conv_SoftClassReferenceToClass GameFunction
---@field Conv_SoftClassReferenceToString GameFunction
---@field Conv_SoftObjectReferenceToObject GameFunction
---@field Conv_SoftObjectReferenceToString GameFunction
---@field Conv_SoftObjPathToSoftObjRef GameFunction
---@field ConvertToAbsolutePath GameFunction
---@field ConvertToRelativePath GameFunction
---@field CreateCopyForUndoBuffer GameFunction
---@field Delay GameFunction
---@field DoesImplementInterface GameFunction
---@field DrawDebugArrow GameFunction
---@field DrawDebugBox GameFunction
---@field DrawDebugCamera GameFunction
---@field DrawDebugCapsule GameFunction
---@field DrawDebugCircle GameFunction
---@field DrawDebugCone GameFunction
---@field DrawDebugConeInDegrees GameFunction
---@field DrawDebugCoordinateSystem GameFunction
---@field DrawDebugCylinder GameFunction
---@field DrawDebugFloatHistoryLocation GameFunction
---@field DrawDebugFloatHistoryTransform GameFunction
---@field DrawDebugFrustum GameFunction
---@field DrawDebugLine GameFunction
---@field DrawDebugPlane GameFunction
---@field DrawDebugPoint GameFunction
---@field DrawDebugSphere GameFunction
---@field DrawDebugString GameFunction
---@field EndTransaction GameFunction
---@field EqualEqual_PrimaryAssetId GameFunction
---@field EqualEqual_PrimaryAssetType GameFunction
---@field EqualEqual_SoftClassReference GameFunction
---@field EqualEqual_SoftObjectReference GameFunction
---@field ExecuteConsoleCommand GameFunction
---@field FlushDebugStrings GameFunction
---@field FlushPersistentDebugLines GameFunction
---@field ForceCloseAdBanner GameFunction
---@field GetActorBounds GameFunction
---@field GetActorListFromComponentList GameFunction
---@field GetAdIDCount GameFunction
---@field GetClassDisplayName GameFunction
---@field GetClassFromPrimaryAssetId GameFunction
---@field GetCommandLine GameFunction
---@field GetComponentBounds GameFunction
---@field GetConsoleVariableBoolValue GameFunction
---@field GetConsoleVariableFloatValue GameFunction
---@field GetConsoleVariableIntValue GameFunction
---@field GetConvenientWindowedResolutions GameFunction
---@field GetCurrentBundleState GameFunction
---@field GetDefaultLanguage GameFunction
---@field GetDefaultLocale GameFunction
---@field GetDeviceId GameFunction
---@field GetDisplayName GameFunction
---@field GetEngineVersion GameFunction
---@field GetFrameCount GameFunction
---@field GetGameBundleId GameFunction
---@field GetGameName GameFunction
---@field GetGamepadButtonGlyph GameFunction
---@field GetGamepadControllerName GameFunction
---@field GetGameTimeInSeconds GameFunction
---@field GetLocalCurrencyCode GameFunction
---@field GetLocalCurrencySymbol GameFunction
---@field GetMinYResolutionFor3DView GameFunction
---@field GetMinYResolutionForUI GameFunction
---@field GetObjectFromPrimaryAssetId GameFunction
---@field GetObjectName GameFunction
---@field GetOuterObject GameFunction
---@field GetPathName GameFunction
---@field GetPlatformUserDir GameFunction
---@field GetPlatformUserName GameFunction
---@field GetPreferredLanguages GameFunction
---@field GetPrimaryAssetIdFromClass GameFunction
---@field GetPrimaryAssetIdFromObject GameFunction
---@field GetPrimaryAssetIdFromSoftClassReference GameFunction
---@field GetPrimaryAssetIdFromSoftObjectReference GameFunction
---@field GetPrimaryAssetIdList GameFunction
---@field GetPrimaryAssetsWithBundleState GameFunction
---@field GetProjectContentDirectory GameFunction
---@field GetProjectDirectory GameFunction
---@field GetProjectSavedDirectory GameFunction
---@field GetRenderingDetailMode GameFunction
---@field GetRenderingMaterialQualityLevel GameFunction
---@field GetSoftClassReferenceFromPrimaryAssetId GameFunction
---@field GetSoftObjectReferenceFromPrimaryAssetId GameFunction
---@field GetSupportedFullscreenResolutions GameFunction
---@field GetSystemPath GameFunction
---@field GetUniqueDeviceId GameFunction
---@field GetVolumeButtonsHandledBySystem GameFunction
---@field HideAdBanner GameFunction
---@field IsControllerAssignedToGamepad GameFunction
---@field IsDedicatedServer GameFunction
---@field IsInterstitialAdAvailable GameFunction
---@field IsInterstitialAdRequested GameFunction
---@field IsLoggedIn GameFunction
---@field IsPackagedForDistribution GameFunction
---@field IsScreensaverEnabled GameFunction
---@field IsServer GameFunction
---@field IsSplitScreen GameFunction
---@field IsStandalone GameFunction
---@field IsUnattended GameFunction
---@field IsValid GameFunction
---@field IsValidClass GameFunction
---@field IsValidPrimaryAssetId GameFunction
---@field IsValidPrimaryAssetType GameFunction
---@field IsValidSoftClassReference GameFunction
---@field IsValidSoftObjectReference GameFunction
---@field K2_ClearAndInvalidateTimerHandle GameFunction
---@field K2_ClearTimer GameFunction
---@field K2_ClearTimerDelegate GameFunction
---@field K2_ClearTimerHandle GameFunction
---@field K2_GetTimerElapsedTime GameFunction
---@field K2_GetTimerElapsedTimeDelegate GameFunction
---@field K2_GetTimerElapsedTimeHandle GameFunction
---@field K2_GetTimerRemainingTime GameFunction
---@field K2_GetTimerRemainingTimeDelegate GameFunction
---@field K2_GetTimerRemainingTimeHandle GameFunction
---@field K2_InvalidateTimerHandle GameFunction
---@field K2_IsTimerActive GameFunction
---@field K2_IsTimerActiveDelegate GameFunction
---@field K2_IsTimerActiveHandle GameFunction
---@field K2_IsTimerPaused GameFunction
---@field K2_IsTimerPausedDelegate GameFunction
---@field K2_IsTimerPausedHandle GameFunction
---@field K2_IsValidTimerHandle GameFunction
---@field K2_PauseTimer GameFunction
---@field K2_PauseTimerDelegate GameFunction
---@field K2_PauseTimerHandle GameFunction
---@field K2_SetTimer GameFunction
---@field K2_SetTimerDelegate GameFunction
---@field K2_TimerExists GameFunction
---@field K2_TimerExistsDelegate GameFunction
---@field K2_TimerExistsHandle GameFunction
---@field K2_UnPauseTimer GameFunction
---@field K2_UnPauseTimerDelegate GameFunction
---@field K2_UnPauseTimerHandle GameFunction
---@field LaunchURL GameFunction
---@field LineTraceMulti GameFunction
---@field LineTraceMultiByProfile GameFunction
---@field LineTraceMultiForObjects GameFunction
---@field LineTraceSingle GameFunction
---@field LineTraceSingleByProfile GameFunction
---@field LineTraceSingleForObjects GameFunction
---@field LoadAsset GameFunction
---@field LoadAsset_Blocking GameFunction
---@field LoadAssetClass GameFunction
---@field LoadClassAsset_Blocking GameFunction
---@field LoadInterstitialAd GameFunction
---@field MakeLiteralBool GameFunction
---@field MakeLiteralByte GameFunction
---@field MakeLiteralFloat GameFunction
---@field MakeLiteralInt GameFunction
---@field MakeLiteralName GameFunction
---@field MakeLiteralString GameFunction
---@field MakeLiteralText GameFunction
---@field MakeSoftClassPath GameFunction
---@field MakeSoftObjectPath GameFunction
---@field MoveComponentTo GameFunction
---@field NormalizeFilename GameFunction
---@field NotEqual_PrimaryAssetId GameFunction
---@field NotEqual_PrimaryAssetType GameFunction
---@field NotEqual_SoftClassReference GameFunction
---@field NotEqual_SoftObjectReference GameFunction
---@field OnAssetClassLoaded__DelegateSignature GameFunction
---@field OnAssetLoaded__DelegateSignature GameFunction
---@field ParseCommandLine GameFunction
---@field ParseParam GameFunction
---@field ParseParamValue GameFunction
---@field PrintString GameFunction
---@field PrintText GameFunction
---@field PrintWarning GameFunction
---@field QuitGame GameFunction
---@field RegisterForRemoteNotifications GameFunction
---@field ResetGamepadAssignments GameFunction
---@field ResetGamepadAssignmentToController GameFunction
---@field RetriggerableDelay GameFunction
---@field SetBoolPropertyByName GameFunction
---@field SetBytePropertyByName GameFunction
---@field SetClassPropertyByName GameFunction
---@field SetCollisionProfileNameProperty GameFunction
---@field SetColorPropertyByName GameFunction
---@field SetFieldPathPropertyByName GameFunction
---@field SetFloatPropertyByName GameFunction
---@field SetGamepadsBlockDeviceFeedback GameFunction
---@field SetInt64PropertyByName GameFunction
---@field SetInterfacePropertyByName GameFunction
---@field SetIntPropertyByName GameFunction
---@field SetLinearColorPropertyByName GameFunction
---@field SetNamePropertyByName GameFunction
---@field SetObjectPropertyByName GameFunction
---@field SetRotatorPropertyByName GameFunction
---@field SetSoftClassPropertyByName GameFunction
---@field SetSoftObjectPropertyByName GameFunction
---@field SetStringPropertyByName GameFunction
---@field SetStructurePropertyByName GameFunction
---@field SetSuppressViewportTransitionMessage GameFunction
---@field SetTextPropertyByName GameFunction
---@field SetTransformPropertyByName GameFunction
---@field SetUserActivity GameFunction
---@field SetVectorPropertyByName GameFunction
---@field SetVolumeButtonsHandledBySystem GameFunction
---@field SetWindowTitle GameFunction
---@field ShowAdBanner GameFunction
---@field ShowInterstitialAd GameFunction
---@field ShowPlatformSpecificAchievementsScreen GameFunction
---@field ShowPlatformSpecificLeaderboardScreen GameFunction
---@field SnapshotObject GameFunction
---@field SphereOverlapActors GameFunction
---@field SphereOverlapComponents GameFunction
---@field SphereTraceMulti GameFunction
---@field SphereTraceMultiByProfile GameFunction
---@field SphereTraceMultiForObjects GameFunction
---@field SphereTraceSingle GameFunction
---@field SphereTraceSingleByProfile GameFunction
---@field SphereTraceSingleForObjects GameFunction
---@field StackTrace GameFunction
---@field TransactObject GameFunction
---@field UnloadPrimaryAsset GameFunction
---@field UnloadPrimaryAssetList GameFunction
---@field UnregisterForRemoteNotifications GameFunction
unreal.system = {}

---@param Value number
---@param FloatHistory table
---@return table
function unreal.system.AddFloatHistorySample(Value, FloatHistory) end

---The editor's undo. The finished game does nothing.
---@param Context string
---@param Description string
---@param PrimaryObject string
---@return integer
function unreal.system.BeginTransaction(Context, Description, PrimaryObject) end

---@param BoxPos table
---@param BoxExtent table
---@param ObjectTypes EObjectTypeQuery[]
---@param ActorClassFilter string
---@param ActorsToIgnore string[]
---@return boolean
---@return string[] OutActors
function unreal.system.BoxOverlapActors(BoxPos, BoxExtent, ObjectTypes, ActorClassFilter, ActorsToIgnore) end

---@param BoxPos table
---@param Extent table
---@param ObjectTypes EObjectTypeQuery[]
---@param ComponentClassFilter string
---@param ActorsToIgnore string[]
---@return boolean
---@return string[] OutComponents
function unreal.system.BoxOverlapComponents(BoxPos, Extent, ObjectTypes, ComponentClassFilter, ActorsToIgnore) end

---The same with a box. `HalfSize` is half its size, `Orientation` its turn.
---@param Start table
---@param End table
---@param HalfSize table
---@param Orientation table
---@param TraceChannel ETraceTypeQuery
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table[] OutHits
function unreal.system.BoxTraceMulti(Start, End, HalfSize, Orientation, TraceChannel, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---@param Start table
---@param End table
---@param HalfSize table
---@param Orientation table
---@param ProfileName string
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table[] OutHits
function unreal.system.BoxTraceMultiByProfile(Start, End, HalfSize, Orientation, ProfileName, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---The same with a box. `HalfSize` is half its size, `Orientation` its turn.
---@param Start table
---@param End table
---@param HalfSize table
---@param Orientation table
---@param ObjectTypes EObjectTypeQuery[]
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table[] OutHits
function unreal.system.BoxTraceMultiForObjects(Start, End, HalfSize, Orientation, ObjectTypes, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---The same with a box. `HalfSize` is half its size, `Orientation` its turn.
---@param Start table
---@param End table
---@param HalfSize table
---@param Orientation table
---@param TraceChannel ETraceTypeQuery
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table OutHit
function unreal.system.BoxTraceSingle(Start, End, HalfSize, Orientation, TraceChannel, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---The same with a box. `HalfSize` is half its size, `Orientation` its turn.
---@param Start table
---@param End table
---@param HalfSize table
---@param Orientation table
---@param ProfileName string
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table OutHit
function unreal.system.BoxTraceSingleByProfile(Start, End, HalfSize, Orientation, ProfileName, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---The same with a box. `HalfSize` is half its size, `Orientation` its turn.
---@param Start table
---@param End table
---@param HalfSize table
---@param Orientation table
---@param ObjectTypes EObjectTypeQuery[]
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table OutHit
function unreal.system.BoxTraceSingleForObjects(Start, End, HalfSize, Orientation, ObjectTypes, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---@param InSoftClassPath table
---@return string PathString
function unreal.system.BreakSoftClassPath(InSoftClassPath) end

---@param InSoftObjectPath table
---@return string PathString
function unreal.system.BreakSoftObjectPath(InSoftObjectPath) end

---@param Index integer
function unreal.system.CancelTransaction(Index) end

---@param URL string
---@return boolean
function unreal.system.CanLaunchURL(URL) end

---@param CapsulePos table
---@param Radius number
---@param HalfHeight number
---@param ObjectTypes EObjectTypeQuery[]
---@param ActorClassFilter string
---@param ActorsToIgnore string[]
---@return boolean
---@return string[] OutActors
function unreal.system.CapsuleOverlapActors(CapsulePos, Radius, HalfHeight, ObjectTypes, ActorClassFilter, ActorsToIgnore) end

---@param CapsulePos table
---@param Radius number
---@param HalfHeight number
---@param ObjectTypes EObjectTypeQuery[]
---@param ComponentClassFilter string
---@param ActorsToIgnore string[]
---@return boolean
---@return string[] OutComponents
function unreal.system.CapsuleOverlapComponents(CapsulePos, Radius, HalfHeight, ObjectTypes, ComponentClassFilter, ActorsToIgnore) end

---@param Start table
---@param End table
---@param Radius number
---@param HalfHeight number
---@param TraceChannel ETraceTypeQuery
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table[] OutHits
function unreal.system.CapsuleTraceMulti(Start, End, Radius, HalfHeight, TraceChannel, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---@param Start table
---@param End table
---@param Radius number
---@param HalfHeight number
---@param ProfileName string
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table[] OutHits
function unreal.system.CapsuleTraceMultiByProfile(Start, End, Radius, HalfHeight, ProfileName, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---The same with the upright shape of a figure. `HalfHeight` counts from its middle to its top.
---@param Start table
---@param End table
---@param Radius number
---@param HalfHeight number
---@param ObjectTypes EObjectTypeQuery[]
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table[] OutHits
function unreal.system.CapsuleTraceMultiForObjects(Start, End, Radius, HalfHeight, ObjectTypes, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---The same with the upright shape of a figure. `HalfHeight` counts from its middle to its top.
---@param Start table
---@param End table
---@param Radius number
---@param HalfHeight number
---@param TraceChannel ETraceTypeQuery
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table OutHit
function unreal.system.CapsuleTraceSingle(Start, End, Radius, HalfHeight, TraceChannel, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---@param Start table
---@param End table
---@param Radius number
---@param HalfHeight number
---@param ProfileName string
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table OutHit
function unreal.system.CapsuleTraceSingleByProfile(Start, End, Radius, HalfHeight, ProfileName, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---The same with the upright shape of a figure. `HalfHeight` counts from its middle to its top.
---@param Start table
---@param End table
---@param Radius number
---@param HalfHeight number
---@param ObjectTypes EObjectTypeQuery[]
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table OutHit
function unreal.system.CapsuleTraceSingleForObjects(Start, End, Radius, HalfHeight, ObjectTypes, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

function unreal.system.CollectGarbage() end

---@param Component string
---@param ComponentTransform table
---@param ObjectTypes EObjectTypeQuery[]
---@param ActorClassFilter string
---@param ActorsToIgnore string[]
---@return boolean
---@return string[] OutActors
function unreal.system.ComponentOverlapActors(Component, ComponentTransform, ObjectTypes, ActorClassFilter, ActorsToIgnore) end

---@param Component string
---@param ComponentTransform table
---@param ObjectTypes EObjectTypeQuery[]
---@param ComponentClassFilter string
---@param ActorsToIgnore string[]
---@return boolean
---@return string[] OutComponents
function unreal.system.ComponentOverlapComponents(Component, ComponentTransform, ObjectTypes, ComponentClassFilter, ActorsToIgnore) end

---@param bAllowScreenSaver boolean
function unreal.system.ControlScreensaver(bAllowScreenSaver) end

---@param Class string
---@return string
function unreal.system.Conv_ClassToSoftClassReference(Class) end

---The object behind an interface. A script has only the object.
---@param Interface string
---@return string
function unreal.system.Conv_InterfaceToObject(Interface) end

---@param Object string
---@return string
function unreal.system.Conv_ObjectToSoftObjectReference(Object) end

---@param PrimaryAssetId table
---@return string
function unreal.system.Conv_PrimaryAssetIdToString(PrimaryAssetId) end

---@param PrimaryAssetType table
---@return string
function unreal.system.Conv_PrimaryAssetTypeToString(PrimaryAssetType) end

---@param SoftClassPath table
---@return string
function unreal.system.Conv_SoftClassPathToSoftClassRef(SoftClassPath) end

---What it names, if that is loaded.
---@param SoftClass string
---@return string
function unreal.system.Conv_SoftClassReferenceToClass(SoftClass) end

---The path in a reference. In a script a reference is its path already.
---@param SoftClassReference string
---@return string
function unreal.system.Conv_SoftClassReferenceToString(SoftClassReference) end

---What it names, if that is loaded.
---@param SoftObject string
---@return string
function unreal.system.Conv_SoftObjectReferenceToObject(SoftObject) end

---The path in a reference. In a script a reference is its path already.
---@param SoftObjectReference string
---@return string
function unreal.system.Conv_SoftObjectReferenceToString(SoftObjectReference) end

---@param SoftObjectPath table
---@return string
function unreal.system.Conv_SoftObjPathToSoftObjRef(SoftObjectPath) end

---@param Filename string
---@return string
function unreal.system.ConvertToAbsolutePath(Filename) end

---@param Filename string
---@return string
function unreal.system.ConvertToRelativePath(Filename) end

---@param ObjectToModify string
function unreal.system.CreateCopyForUndoBuffer(ObjectToModify) end

---Waits, in a Blueprint. The second begins again when it is asked once more.
---@param Duration number
---@param LatentInfo table
function unreal.system.Delay(Duration, LatentInfo) end

---@param TestObject string
---@param Interface string
---@return boolean
function unreal.system.DoesImplementInterface(TestObject, Interface) end

---@param LineStart table
---@param LineEnd table
---@param ArrowSize number
---@param LineColor table
---@param Duration number
---@param Thickness number
function unreal.system.DrawDebugArrow(LineStart, LineEnd, ArrowSize, LineColor, Duration, Thickness) end

---Draw lines and texts into the map while the game is being made. The finished game does nothing.
---@param Center table
---@param Extent table
---@param LineColor table
---@param Rotation table
---@param Duration number
---@param Thickness number
function unreal.system.DrawDebugBox(Center, Extent, LineColor, Rotation, Duration, Thickness) end

---@param CameraActor string
---@param CameraColor table
---@param Duration number
function unreal.system.DrawDebugCamera(CameraActor, CameraColor, Duration) end

---Draw lines and texts into the map while the game is being made. The finished game does nothing.
---@param Center table
---@param HalfHeight number
---@param Radius number
---@param Rotation table
---@param LineColor table
---@param Duration number
---@param Thickness number
function unreal.system.DrawDebugCapsule(Center, HalfHeight, Radius, Rotation, LineColor, Duration, Thickness) end

---@param Center table
---@param Radius number
---@param NumSegments integer
---@param LineColor table
---@param Duration number
---@param Thickness number
---@param YAxis table
---@param ZAxis table
---@param bDrawAxis boolean
function unreal.system.DrawDebugCircle(Center, Radius, NumSegments, LineColor, Duration, Thickness, YAxis, ZAxis, bDrawAxis) end

---@param Origin table
---@param Direction table
---@param Length number
---@param AngleWidth number
---@param AngleHeight number
---@param NumSides integer
---@param LineColor table
---@param Duration number
---@param Thickness number
function unreal.system.DrawDebugCone(Origin, Direction, Length, AngleWidth, AngleHeight, NumSides, LineColor, Duration, Thickness) end

---@param Origin table
---@param Direction table
---@param Length number
---@param AngleWidth number
---@param AngleHeight number
---@param NumSides integer
---@param LineColor table
---@param Duration number
---@param Thickness number
function unreal.system.DrawDebugConeInDegrees(Origin, Direction, Length, AngleWidth, AngleHeight, NumSides, LineColor, Duration, Thickness) end

---@param AxisLoc table
---@param AxisRot table
---@param Scale number
---@param Duration number
---@param Thickness number
function unreal.system.DrawDebugCoordinateSystem(AxisLoc, AxisRot, Scale, Duration, Thickness) end

---Draw lines and texts into the map while the game is being made. The finished game does nothing.
---@param Start table
---@param End table
---@param Radius number
---@param Segments integer
---@param LineColor table
---@param Duration number
---@param Thickness number
function unreal.system.DrawDebugCylinder(Start, End, Radius, Segments, LineColor, Duration, Thickness) end

---@param FloatHistory table
---@param DrawLocation table
---@param DrawSize table
---@param DrawColor table
---@param Duration number
function unreal.system.DrawDebugFloatHistoryLocation(FloatHistory, DrawLocation, DrawSize, DrawColor, Duration) end

---@param FloatHistory table
---@param DrawTransform table
---@param DrawSize table
---@param DrawColor table
---@param Duration number
function unreal.system.DrawDebugFloatHistoryTransform(FloatHistory, DrawTransform, DrawSize, DrawColor, Duration) end

---@param FrustumTransform table
---@param FrustumColor table
---@param Duration number
---@param Thickness number
function unreal.system.DrawDebugFrustum(FrustumTransform, FrustumColor, Duration, Thickness) end

---Draw lines and texts into the map while the game is being made. The finished game does nothing.
---@param LineStart table
---@param LineEnd table
---@param LineColor table
---@param Duration number
---@param Thickness number
function unreal.system.DrawDebugLine(LineStart, LineEnd, LineColor, Duration, Thickness) end

---@param PlaneCoordinates table
---@param Location table
---@param Size number
---@param PlaneColor table
---@param Duration number
function unreal.system.DrawDebugPlane(PlaneCoordinates, Location, Size, PlaneColor, Duration) end

---@param Position table
---@param Size number
---@param PointColor table
---@param Duration number
function unreal.system.DrawDebugPoint(Position, Size, PointColor, Duration) end

---Draw lines and texts into the map while the game is being made. The finished game does nothing.
---@param Center table
---@param Radius number
---@param Segments integer
---@param LineColor table
---@param Duration number
---@param Thickness number
function unreal.system.DrawDebugSphere(Center, Radius, Segments, LineColor, Duration, Thickness) end

---Draw lines and texts into the map while the game is being made. The finished game does nothing.
---@param TextLocation table
---@param Text string
---@param TestBaseActor string
---@param TextColor table
---@param Duration number
function unreal.system.DrawDebugString(TextLocation, Text, TestBaseActor, TextColor, Duration) end

---The editor's undo. The finished game does nothing.
---@return integer
function unreal.system.EndTransaction() end

---@param A table
---@param B table
---@return boolean
function unreal.system.EqualEqual_PrimaryAssetId(A, B) end

---@param A table
---@param B table
---@return boolean
function unreal.system.EqualEqual_PrimaryAssetType(A, B) end

---Whether two name the same class: `a == b`.
---@param A string
---@param B string
---@return boolean
function unreal.system.EqualEqual_SoftClassReference(A, B) end

---@param A string
---@param B string
---@return boolean
function unreal.system.EqualEqual_SoftObjectReference(A, B) end

---Runs a command, such as `"Shot showui"`, which saves a picture of the screen into the game's `Saved/Screenshots`. The finished game does not have all of Unreal's commands. For a setting such as `r.ScreenPercentage` take [`unreal.console_variable`](https://mugenrei.com/infinifusion/#/../api/REFERENCE?id=unrealconsole_variable), which puts it back.
---@param Command string
---@param SpecificPlayer string
function unreal.system.ExecuteConsoleCommand(Command, SpecificPlayer) end

function unreal.system.FlushDebugStrings() end

function unreal.system.FlushPersistentDebugLines() end

function unreal.system.ForceCloseAdBanner() end

---@param Actor string
---@return table Origin
---@return table BoxExtent
function unreal.system.GetActorBounds(Actor) end

---@param ComponentList string[]
---@param ActorClassFilter string
---@return string[] OutActorList
function unreal.system.GetActorListFromComponentList(ComponentList, ActorClassFilter) end

---@return integer
function unreal.system.GetAdIDCount() end

---The name of a class without its path.
---@param Class string
---@return string
function unreal.system.GetClassDisplayName(Class) end

---@param PrimaryAssetId table
---@return string
function unreal.system.GetClassFromPrimaryAssetId(PrimaryAssetId) end

---@return string
function unreal.system.GetCommandLine() end

---@param Component string
---@return table Origin
---@return table BoxExtent
---@return number SphereRadius
function unreal.system.GetComponentBounds(Component) end

---@param VariableName string
---@return boolean
function unreal.system.GetConsoleVariableBoolValue(VariableName) end

---What such a setting is. 0 when there is none with this name.
---@param VariableName string
---@return number
function unreal.system.GetConsoleVariableFloatValue(VariableName) end

---What such a setting is. 0 when there is none with this name.
---@param VariableName string
---@return integer
function unreal.system.GetConsoleVariableIntValue(VariableName) end

---@return boolean
---@return table[] Resolutions
function unreal.system.GetConvenientWindowedResolutions() end

---@param PrimaryAssetId table
---@param bForceCurrentState boolean
---@return boolean
---@return string[] OutBundles
function unreal.system.GetCurrentBundleState(PrimaryAssetId, bForceCurrentState) end

---@return string
function unreal.system.GetDefaultLanguage() end

---@return string
function unreal.system.GetDefaultLocale() end

---@return string
function unreal.system.GetDeviceId() end

---Its name without its path.
---@param Object string
---@return string
function unreal.system.GetDisplayName(Object) end

---@return string
function unreal.system.GetEngineVersion() end

---How many frames the game has painted.
---@return integer
function unreal.system.GetFrameCount() end

---@return string
function unreal.system.GetGameBundleId() end

---@return string
function unreal.system.GetGameName() end

---@param ButtonKey string
---@param ControllerIndex integer
---@return string
function unreal.system.GetGamepadButtonGlyph(ButtonKey, ControllerIndex) end

---@param ControllerId integer
---@return string
function unreal.system.GetGamepadControllerName(ControllerId) end

---Seconds since the map began, without pauses.
---@return number
function unreal.system.GetGameTimeInSeconds() end

---@return string
function unreal.system.GetLocalCurrencyCode() end

---@return string
function unreal.system.GetLocalCurrencySymbol() end

---@return integer
function unreal.system.GetMinYResolutionFor3DView() end

---@return integer
function unreal.system.GetMinYResolutionForUI() end

---@param PrimaryAssetId table
---@return string
function unreal.system.GetObjectFromPrimaryAssetId(PrimaryAssetId) end

---Its name without its path.
---@param Object string
---@return string
function unreal.system.GetObjectName(Object) end

---@param Object string
---@return string
function unreal.system.GetOuterObject(Object) end

---@param Object string
---@return string
function unreal.system.GetPathName(Object) end

---@return string
function unreal.system.GetPlatformUserDir() end

---@return string
function unreal.system.GetPlatformUserName() end

---@return string[]
function unreal.system.GetPreferredLanguages() end

---@param Class string
---@return table
function unreal.system.GetPrimaryAssetIdFromClass(Class) end

---@param Object string
---@return table
function unreal.system.GetPrimaryAssetIdFromObject(Object) end

---@param SoftClassReference string
---@return table
function unreal.system.GetPrimaryAssetIdFromSoftClassReference(SoftClassReference) end

---@param SoftObjectReference string
---@return table
function unreal.system.GetPrimaryAssetIdFromSoftObjectReference(SoftObjectReference) end

---@param PrimaryAssetType table
---@return table[] OutPrimaryAssetIdList
function unreal.system.GetPrimaryAssetIdList(PrimaryAssetType) end

---@param RequiredBundles string[]
---@param ExcludedBundles string[]
---@param ValidTypes table[]
---@param bForceCurrentState boolean
---@return table[] OutPrimaryAssetIdList
function unreal.system.GetPrimaryAssetsWithBundleState(RequiredBundles, ExcludedBundles, ValidTypes, bForceCurrentState) end

---@return string
function unreal.system.GetProjectContentDirectory() end

---@return string
function unreal.system.GetProjectDirectory() end

---The folder of the game's settings and pictures.
---@return string
function unreal.system.GetProjectSavedDirectory() end

---@return integer
function unreal.system.GetRenderingDetailMode() end

---@return integer
function unreal.system.GetRenderingMaterialQualityLevel() end

---@param PrimaryAssetId table
---@return string
function unreal.system.GetSoftClassReferenceFromPrimaryAssetId(PrimaryAssetId) end

---@param PrimaryAssetId table
---@return string
function unreal.system.GetSoftObjectReferenceFromPrimaryAssetId(PrimaryAssetId) end

---@return boolean
---@return table[] Resolutions
function unreal.system.GetSupportedFullscreenResolutions() end

---@param Object string
---@return string
function unreal.system.GetSystemPath(Object) end

---@return string
function unreal.system.GetUniqueDeviceId() end

---@return boolean
function unreal.system.GetVolumeButtonsHandledBySystem() end

function unreal.system.HideAdBanner() end

---@param ControllerId integer
---@return boolean
function unreal.system.IsControllerAssignedToGamepad(ControllerId) end

---@return boolean
function unreal.system.IsDedicatedServer() end

---@return boolean
function unreal.system.IsInterstitialAdAvailable() end

---@return boolean
function unreal.system.IsInterstitialAdRequested() end

---@param SpecificPlayer string
---@return boolean
function unreal.system.IsLoggedIn(SpecificPlayer) end

---@return boolean
function unreal.system.IsPackagedForDistribution() end

---@return boolean
function unreal.system.IsScreensaverEnabled() end

---@return boolean
function unreal.system.IsServer() end

---@return boolean
function unreal.system.IsSplitScreen() end

---@return boolean
function unreal.system.IsStandalone() end

---@return boolean
function unreal.system.IsUnattended() end

---Whether there is an object, or a class. A script gets `nil` when there is none.
---@param Object string
---@return boolean
function unreal.system.IsValid(Object) end

---Whether there is an object, or a class. A script gets `nil` when there is none.
---@param Class string
---@return boolean
function unreal.system.IsValidClass(Class) end

---Whether such a name is one.
---@param PrimaryAssetId table
---@return boolean
function unreal.system.IsValidPrimaryAssetId(PrimaryAssetId) end

---@param PrimaryAssetType table
---@return boolean
function unreal.system.IsValidPrimaryAssetType(PrimaryAssetType) end

---Whether a reference names something at all. It does not have to be loaded.
---@param SoftClassReference string
---@return boolean
function unreal.system.IsValidSoftClassReference(SoftClassReference) end

---Whether a reference names something at all. It does not have to be loaded.
---@param SoftObjectReference string
---@return boolean
function unreal.system.IsValidSoftObjectReference(SoftObjectReference) end

---@param Handle table
---@return table Handle
function unreal.system.K2_ClearAndInvalidateTimerHandle(Handle) end

---@param Object string
---@param FunctionName string
function unreal.system.K2_ClearTimer(Object, FunctionName) end

---@param Delegate function
function unreal.system.K2_ClearTimerDelegate(Delegate) end

---@param Handle table
function unreal.system.K2_ClearTimerHandle(Handle) end

---@param Object string
---@param FunctionName string
---@return number
function unreal.system.K2_GetTimerElapsedTime(Object, FunctionName) end

---@param Delegate function
---@return number
function unreal.system.K2_GetTimerElapsedTimeDelegate(Delegate) end

---@param Handle table
---@return number
function unreal.system.K2_GetTimerElapsedTimeHandle(Handle) end

---@param Object string
---@param FunctionName string
---@return number
function unreal.system.K2_GetTimerRemainingTime(Object, FunctionName) end

---@param Delegate function
---@return number
function unreal.system.K2_GetTimerRemainingTimeDelegate(Delegate) end

---@param Handle table
---@return number
function unreal.system.K2_GetTimerRemainingTimeHandle(Handle) end

---@param Handle table
---@return table
---@return table Handle
function unreal.system.K2_InvalidateTimerHandle(Handle) end

---@param Object string
---@param FunctionName string
---@return boolean
function unreal.system.K2_IsTimerActive(Object, FunctionName) end

---@param Delegate function
---@return boolean
function unreal.system.K2_IsTimerActiveDelegate(Delegate) end

---@param Handle table
---@return boolean
function unreal.system.K2_IsTimerActiveHandle(Handle) end

---@param Object string
---@param FunctionName string
---@return boolean
function unreal.system.K2_IsTimerPaused(Object, FunctionName) end

---@param Delegate function
---@return boolean
function unreal.system.K2_IsTimerPausedDelegate(Delegate) end

---@param Handle table
---@return boolean
function unreal.system.K2_IsTimerPausedHandle(Handle) end

---@param Handle table
---@return boolean
function unreal.system.K2_IsValidTimerHandle(Handle) end

---@param Object string
---@param FunctionName string
function unreal.system.K2_PauseTimer(Object, FunctionName) end

---@param Delegate function
function unreal.system.K2_PauseTimerDelegate(Delegate) end

---@param Handle table
function unreal.system.K2_PauseTimerHandle(Handle) end

---@param Object string
---@param FunctionName string
---@param Time number
---@param bLooping boolean
---@param InitialStartDelay number
---@param InitialStartDelayVariance number
---@return table
function unreal.system.K2_SetTimer(Object, FunctionName, Time, bLooping, InitialStartDelay, InitialStartDelayVariance) end

---Calls a Blueprint's function after a time, or again and again.
---@param Delegate function
---@param Time number
---@param bLooping boolean
---@param InitialStartDelay number
---@param InitialStartDelayVariance number
---@return table
function unreal.system.K2_SetTimerDelegate(Delegate, Time, bLooping, InitialStartDelay, InitialStartDelayVariance) end

---@param Object string
---@param FunctionName string
---@return boolean
function unreal.system.K2_TimerExists(Object, FunctionName) end

---@param Delegate function
---@return boolean
function unreal.system.K2_TimerExistsDelegate(Delegate) end

---@param Handle table
---@return boolean
function unreal.system.K2_TimerExistsHandle(Handle) end

---@param Object string
---@param FunctionName string
function unreal.system.K2_UnPauseTimer(Object, FunctionName) end

---@param Delegate function
function unreal.system.K2_UnPauseTimerDelegate(Delegate) end

---@param Handle table
function unreal.system.K2_UnPauseTimerHandle(Handle) end

---@param URL string
function unreal.system.LaunchURL(URL) end

---Along a line, by a trace: the first thing that blocks it; or all it goes through, and the first that blocks it.
---@param Start table
---@param End table
---@param TraceChannel ETraceTypeQuery
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table[] OutHits
function unreal.system.LineTraceMulti(Start, End, TraceChannel, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---@param Start table
---@param End table
---@param ProfileName string
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table[] OutHits
function unreal.system.LineTraceMultiByProfile(Start, End, ProfileName, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---Along a line, for the kinds in a list, whether they block or not.
---@param Start table
---@param End table
---@param ObjectTypes EObjectTypeQuery[]
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table[] OutHits
function unreal.system.LineTraceMultiForObjects(Start, End, ObjectTypes, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---Along a line, by a trace: the first thing that blocks it; or all it goes through, and the first that blocks it.
---@param Start table
---@param End table
---@param TraceChannel ETraceTypeQuery
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table OutHit
function unreal.system.LineTraceSingle(Start, End, TraceChannel, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---Along a line, as something with this profile would meet things.
---@param Start table
---@param End table
---@param ProfileName string
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table OutHit
function unreal.system.LineTraceSingleByProfile(Start, End, ProfileName, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---Along a line, for the kinds in a list, whether they block or not.
---@param Start table
---@param End table
---@param ObjectTypes EObjectTypeQuery[]
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table OutHit
function unreal.system.LineTraceSingleForObjects(Start, End, ObjectTypes, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---The same without standing still. They tell a Blueprint when it is done, which a script cannot be told.
---@param Asset string
---@param OnLoaded function
---@param LatentInfo table
function unreal.system.LoadAsset(Asset, OnLoaded, LatentInfo) end

---Loads an asset or a class now and gives its path, or `nil` when there is none. The game stands still for so long, so load large things while the screen is dark. Unreal lets it go again when nothing uses it.
---@param Asset string
---@return string
function unreal.system.LoadAsset_Blocking(Asset) end

---The same without standing still. They tell a Blueprint when it is done, which a script cannot be told.
---@param AssetClass string
---@param OnLoaded function
---@param LatentInfo table
function unreal.system.LoadAssetClass(AssetClass, OnLoaded, LatentInfo) end

---Loads an asset or a class now and gives its path, or `nil` when there is none. The game stands still for so long, so load large things while the screen is dark. Unreal lets it go again when nothing uses it.
---@param AssetClass string
---@return string
function unreal.system.LoadClassAsset_Blocking(AssetClass) end

---@param AdIdIndex integer
function unreal.system.LoadInterstitialAd(AdIdIndex) end

---Give back what they get.
---@param Value boolean
---@return boolean
function unreal.system.MakeLiteralBool(Value) end

---Give back what they get.
---@param Value integer
---@return integer
function unreal.system.MakeLiteralByte(Value) end

---Give back what they get.
---@param Value number
---@return number
function unreal.system.MakeLiteralFloat(Value) end

---Give back what they get.
---@param Value integer
---@return integer
function unreal.system.MakeLiteralInt(Value) end

---Give back what they get.
---@param Value string
---@return string
function unreal.system.MakeLiteralName(Value) end

---Give back what they get.
---@param Value string
---@return string
function unreal.system.MakeLiteralString(Value) end

---Give back what they get.
---@param Value string
---@return string
function unreal.system.MakeLiteralText(Value) end

---@param PathString string
---@return table
function unreal.system.MakeSoftClassPath(PathString) end

---@param PathString string
---@return table
function unreal.system.MakeSoftObjectPath(PathString) end

---@param Component string
---@param TargetRelativeLocation table
---@param TargetRelativeRotation table
---@param bEaseOut boolean
---@param bEaseIn boolean
---@param OverTime number
---@param bForceShortestRotationPath boolean
---@param MoveAction EMoveComponentAction
---@param LatentInfo table
function unreal.system.MoveComponentTo(Component, TargetRelativeLocation, TargetRelativeRotation, bEaseOut, bEaseIn, OverTime, bForceShortestRotationPath, MoveAction, LatentInfo) end

---@param InFilename string
---@return string
function unreal.system.NormalizeFilename(InFilename) end

---@param A table
---@param B table
---@return boolean
function unreal.system.NotEqual_PrimaryAssetId(A, B) end

---@param A table
---@param B table
---@return boolean
function unreal.system.NotEqual_PrimaryAssetType(A, B) end

---@param A string
---@param B string
---@return boolean
function unreal.system.NotEqual_SoftClassReference(A, B) end

---@param A string
---@param B string
---@return boolean
function unreal.system.NotEqual_SoftObjectReference(A, B) end

---@param Loaded string
function unreal.system.OnAssetClassLoaded__DelegateSignature(Loaded) end

---@param Loaded string
function unreal.system.OnAssetLoaded__DelegateSignature(Loaded) end

---@param InCmdLine string
---@return string[] OutTokens
---@return string[] OutSwitches
---@return table OutParams
function unreal.system.ParseCommandLine(InCmdLine) end

---@param inString string
---@param InParam string
---@return boolean
function unreal.system.ParseParam(inString, InParam) end

---@param inString string
---@param InParam string
---@return boolean
---@return string OutValue
function unreal.system.ParseParamValue(inString, InParam) end

---Write onto the screen while the game is being made. The finished game does nothing. A script writes with `infinifusion.log`.
---@param inString string
---@param bPrintToScreen boolean
---@param bPrintToLog boolean
---@param TextColor table
---@param Duration number
function unreal.system.PrintString(inString, bPrintToScreen, bPrintToLog, TextColor, Duration) end

---Write onto the screen while the game is being made. The finished game does nothing. A script writes with `infinifusion.log`.
---@param InText string
---@param bPrintToScreen boolean
---@param bPrintToLog boolean
---@param TextColor table
---@param Duration number
function unreal.system.PrintText(InText, bPrintToScreen, bPrintToLog, TextColor, Duration) end

---Write onto the screen while the game is being made. The finished game does nothing. A script writes with `infinifusion.log`.
---@param inString string
function unreal.system.PrintWarning(inString) end

---Ends the game. Nothing is saved.
---@param SpecificPlayer string
---@param QuitPreference EQuitPreference
---@param bIgnorePlatformRestrictions boolean
function unreal.system.QuitGame(SpecificPlayer, QuitPreference, bIgnorePlatformRestrictions) end

function unreal.system.RegisterForRemoteNotifications() end

function unreal.system.ResetGamepadAssignments() end

---@param ControllerId integer
function unreal.system.ResetGamepadAssignmentToController(ControllerId) end

---Waits, in a Blueprint. The second begins again when it is asked once more.
---@param Duration number
---@param LatentInfo table
function unreal.system.RetriggerableDelay(Duration, LatentInfo) end

---Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](https://mugenrei.com/infinifusion/#/../api/REFERENCE?id=unrealobject), which puts it back.
---@param Object string
---@param PropertyName string
---@param Value boolean
function unreal.system.SetBoolPropertyByName(Object, PropertyName, Value) end

---Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](https://mugenrei.com/infinifusion/#/../api/REFERENCE?id=unrealobject), which puts it back.
---@param Object string
---@param PropertyName string
---@param Value integer
function unreal.system.SetBytePropertyByName(Object, PropertyName, Value) end

---Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](https://mugenrei.com/infinifusion/#/../api/REFERENCE?id=unrealobject), which puts it back.
---@param Object string
---@param PropertyName string
---@param Value string
function unreal.system.SetClassPropertyByName(Object, PropertyName, Value) end

---@param Object string
---@param PropertyName string
---@param Value table
function unreal.system.SetCollisionProfileNameProperty(Object, PropertyName, Value) end

---@param Object string
---@param PropertyName string
---@param Value table
function unreal.system.SetColorPropertyByName(Object, PropertyName, Value) end

---@param Object string
---@param PropertyName string
---@param Value table
function unreal.system.SetFieldPathPropertyByName(Object, PropertyName, Value) end

---Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](https://mugenrei.com/infinifusion/#/../api/REFERENCE?id=unrealobject), which puts it back.
---@param Object string
---@param PropertyName string
---@param Value number
function unreal.system.SetFloatPropertyByName(Object, PropertyName, Value) end

---@param bBlock boolean
function unreal.system.SetGamepadsBlockDeviceFeedback(bBlock) end

---@param Object string
---@param PropertyName string
---@param Value integer
function unreal.system.SetInt64PropertyByName(Object, PropertyName, Value) end

---Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](https://mugenrei.com/infinifusion/#/../api/REFERENCE?id=unrealobject), which puts it back.
---@param Object string
---@param PropertyName string
---@param Value string
function unreal.system.SetInterfacePropertyByName(Object, PropertyName, Value) end

---Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](https://mugenrei.com/infinifusion/#/../api/REFERENCE?id=unrealobject), which puts it back.
---@param Object string
---@param PropertyName string
---@param Value integer
function unreal.system.SetIntPropertyByName(Object, PropertyName, Value) end

---@param Object string
---@param PropertyName string
---@param Value table
function unreal.system.SetLinearColorPropertyByName(Object, PropertyName, Value) end

---Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](https://mugenrei.com/infinifusion/#/../api/REFERENCE?id=unrealobject), which puts it back.
---@param Object string
---@param PropertyName string
---@param Value string
function unreal.system.SetNamePropertyByName(Object, PropertyName, Value) end

---Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](https://mugenrei.com/infinifusion/#/../api/REFERENCE?id=unrealobject), which puts it back.
---@param Object string
---@param PropertyName string
---@param Value string
function unreal.system.SetObjectPropertyByName(Object, PropertyName, Value) end

---Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](https://mugenrei.com/infinifusion/#/../api/REFERENCE?id=unrealobject), which puts it back.
---@param Object string
---@param PropertyName string
---@param Value table
function unreal.system.SetRotatorPropertyByName(Object, PropertyName, Value) end

---@param Object string
---@param PropertyName string
---@param Value string
function unreal.system.SetSoftClassPropertyByName(Object, PropertyName, Value) end

---@param Object string
---@param PropertyName string
---@param Value string
function unreal.system.SetSoftObjectPropertyByName(Object, PropertyName, Value) end

---Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](https://mugenrei.com/infinifusion/#/../api/REFERENCE?id=unrealobject), which puts it back.
---@param Object string
---@param PropertyName string
---@param Value string
function unreal.system.SetStringPropertyByName(Object, PropertyName, Value) end

---The same for a value with several parts. Not for a script: it takes a value of any type.
---@param Object string
---@param PropertyName string
---@param Value table
function unreal.system.SetStructurePropertyByName(Object, PropertyName, Value) end

---@param bState boolean
function unreal.system.SetSuppressViewportTransitionMessage(bState) end

---Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](https://mugenrei.com/infinifusion/#/../api/REFERENCE?id=unrealobject), which puts it back.
---@param Object string
---@param PropertyName string
---@param Value string
function unreal.system.SetTextPropertyByName(Object, PropertyName, Value) end

---Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](https://mugenrei.com/infinifusion/#/../api/REFERENCE?id=unrealobject), which puts it back.
---@param Object string
---@param PropertyName string
---@param Value table
function unreal.system.SetTransformPropertyByName(Object, PropertyName, Value) end

---@param UserActivity table
function unreal.system.SetUserActivity(UserActivity) end

---Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](https://mugenrei.com/infinifusion/#/../api/REFERENCE?id=unrealobject), which puts it back.
---@param Object string
---@param PropertyName string
---@param Value table
function unreal.system.SetVectorPropertyByName(Object, PropertyName, Value) end

---@param bEnabled boolean
function unreal.system.SetVolumeButtonsHandledBySystem(bEnabled) end

---@param Title string
function unreal.system.SetWindowTitle(Title) end

---@param AdIdIndex integer
---@param bShowOnBottomOfScreen boolean
function unreal.system.ShowAdBanner(AdIdIndex, bShowOnBottomOfScreen) end

function unreal.system.ShowInterstitialAd() end

---@param SpecificPlayer string
function unreal.system.ShowPlatformSpecificAchievementsScreen(SpecificPlayer) end

---@param CategoryName string
function unreal.system.ShowPlatformSpecificLeaderboardScreen(CategoryName) end

---@param Object string
function unreal.system.SnapshotObject(Object) end

---@param SpherePos table
---@param SphereRadius number
---@param ObjectTypes EObjectTypeQuery[]
---@param ActorClassFilter string
---@param ActorsToIgnore string[]
---@return boolean
---@return string[] OutActors
function unreal.system.SphereOverlapActors(SpherePos, SphereRadius, ObjectTypes, ActorClassFilter, ActorsToIgnore) end

---@param SpherePos table
---@param SphereRadius number
---@param ObjectTypes EObjectTypeQuery[]
---@param ComponentClassFilter string
---@param ActorsToIgnore string[]
---@return boolean
---@return string[] OutComponents
function unreal.system.SphereOverlapComponents(SpherePos, SphereRadius, ObjectTypes, ComponentClassFilter, ActorsToIgnore) end

---The same with a ball of `Radius` that moves from start to end. Start and end may be nearly the same place: then it tells what is near.
---@param Start table
---@param End table
---@param Radius number
---@param TraceChannel ETraceTypeQuery
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table[] OutHits
function unreal.system.SphereTraceMulti(Start, End, Radius, TraceChannel, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---@param Start table
---@param End table
---@param Radius number
---@param ProfileName string
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table[] OutHits
function unreal.system.SphereTraceMultiByProfile(Start, End, Radius, ProfileName, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---The same with a ball of `Radius` that moves from start to end. Start and end may be nearly the same place: then it tells what is near.
---@param Start table
---@param End table
---@param Radius number
---@param ObjectTypes EObjectTypeQuery[]
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table[] OutHits
function unreal.system.SphereTraceMultiForObjects(Start, End, Radius, ObjectTypes, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---The same with a ball of `Radius` that moves from start to end. Start and end may be nearly the same place: then it tells what is near.
---@param Start table
---@param End table
---@param Radius number
---@param TraceChannel ETraceTypeQuery
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table OutHit
function unreal.system.SphereTraceSingle(Start, End, Radius, TraceChannel, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---@param Start table
---@param End table
---@param Radius number
---@param ProfileName string
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table OutHit
function unreal.system.SphereTraceSingleByProfile(Start, End, Radius, ProfileName, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

---The same with a ball of `Radius` that moves from start to end. Start and end may be nearly the same place: then it tells what is near.
---@param Start table
---@param End table
---@param Radius number
---@param ObjectTypes EObjectTypeQuery[]
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param bIgnoreSelf boolean
---@param TraceColor table
---@param TraceHitColor table
---@param DrawTime number
---@return boolean
---@return table OutHit
function unreal.system.SphereTraceSingleForObjects(Start, End, Radius, ObjectTypes, bTraceComplex, ActorsToIgnore, DrawDebugType, bIgnoreSelf, TraceColor, TraceHitColor, DrawTime) end

function unreal.system.StackTrace() end

---The editor's undo. The finished game does nothing.
---@param Object string
function unreal.system.TransactObject(Object) end

---Lets go of assets the game loaded by name in groups.
---@param PrimaryAssetId table
function unreal.system.UnloadPrimaryAsset(PrimaryAssetId) end

---Lets go of assets the game loaded by name in groups.
---@param PrimaryAssetIdList table[]
function unreal.system.UnloadPrimaryAssetList(PrimaryAssetIdList) end

function unreal.system.UnregisterForRemoteNotifications() end
