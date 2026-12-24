---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `ARBlueprintLibrary`
---@class unreal.ar
---@field AddManualEnvironmentCaptureProbe GameFunction
---@field AddRuntimeCandidateImage GameFunction
---@field AddTrackedPointWithName GameFunction
---@field CalculateAlignmentTransform GameFunction
---@field CalculateClosestIntersection GameFunction
---@field DebugDrawPin GameFunction
---@field DebugDrawTrackedGeometry GameFunction
---@field FindTrackedPointsByName GameFunction
---@field GetAlignmentTransform GameFunction
---@field GetAllGeometries GameFunction
---@field GetAllGeometriesByClass GameFunction
---@field GetAllPins GameFunction
---@field GetAllTracked2DPoses GameFunction
---@field GetAllTrackedEnvironmentCaptureProbes GameFunction
---@field GetAllTrackedImages GameFunction
---@field GetAllTrackedPlanes GameFunction
---@field GetAllTrackedPoints GameFunction
---@field GetAllTrackedPoses GameFunction
---@field GetARSessionStatus GameFunction
---@field GetARTexture GameFunction
---@field GetARWorldScale GameFunction
---@field GetCameraDepth GameFunction
---@field GetCameraImage GameFunction
---@field GetCameraIntrinsics GameFunction
---@field GetCurrentLightEstimate GameFunction
---@field GetNumberOfTrackedFacesSupported GameFunction
---@field GetObjectClassificationAtLocation GameFunction
---@field GetPersonSegmentationDepthImage GameFunction
---@field GetPersonSegmentationImage GameFunction
---@field GetPointCloud GameFunction
---@field GetSessionConfig GameFunction
---@field GetSupportedVideoFormats GameFunction
---@field GetTrackingQuality GameFunction
---@field GetTrackingQualityReason GameFunction
---@field GetWorldMappingStatus GameFunction
---@field IsARPinLocalStoreReady GameFunction
---@field IsARPinLocalStoreSupported GameFunction
---@field IsARSupported GameFunction
---@field IsSceneReconstructionSupported GameFunction
---@field IsSessionTrackingFeatureSupported GameFunction
---@field IsSessionTypeSupported GameFunction
---@field LineTraceTrackedObjects GameFunction
---@field LineTraceTrackedObjects3D GameFunction
---@field LoadARPinsFromLocalStore GameFunction
---@field PauseARSession GameFunction
---@field PinComponent GameFunction
---@field PinComponentToARPin GameFunction
---@field PinComponentToTraceResult GameFunction
---@field RemoveAllARPinsFromLocalStore GameFunction
---@field RemoveARPinFromLocalStore GameFunction
---@field RemovePin GameFunction
---@field ResizeXRCamera GameFunction
---@field SaveARPinToLocalStore GameFunction
---@field SetAlignmentTransform GameFunction
---@field SetARWorldOriginLocationAndRotation GameFunction
---@field SetARWorldScale GameFunction
---@field SetEnabledXRCamera GameFunction
---@field StartARSession GameFunction
---@field StopARSession GameFunction
---@field ToggleARCapture GameFunction
---@field UnpinComponent GameFunction
unreal.ar = {}

---@param Location table
---@param Extent table
---@return boolean
function unreal.ar.AddManualEnvironmentCaptureProbe(Location, Extent) end

---@param SessionConfig string
---@param CandidateTexture string
---@param FriendlyName string
---@param PhysicalWidth number
---@return string
function unreal.ar.AddRuntimeCandidateImage(SessionConfig, CandidateTexture, FriendlyName, PhysicalWidth) end

---@param WorldTransform table
---@param PointName string
---@param bDeletePointsWithSameName boolean
---@return boolean
function unreal.ar.AddTrackedPointWithName(WorldTransform, PointName, bDeletePointsWithSameName) end

---@param TransformInFirstCoordinateSystem table
---@param TransformInSecondCoordinateSystem table
---@return table AlignmentTransform
function unreal.ar.CalculateAlignmentTransform(TransformInFirstCoordinateSystem, TransformInSecondCoordinateSystem) end

---@param StartPoints table[]
---@param EndPoints table[]
---@return table ClosestIntersection
function unreal.ar.CalculateClosestIntersection(StartPoints, EndPoints) end

---@param ARPin string
---@param Color table
---@param Scale number
---@param PersistForSeconds number
function unreal.ar.DebugDrawPin(ARPin, Color, Scale, PersistForSeconds) end

---@param TrackedGeometry string
---@param Color table
---@param OutlineThickness number
---@param PersistForSeconds number
function unreal.ar.DebugDrawTrackedGeometry(TrackedGeometry, Color, OutlineThickness, PersistForSeconds) end

---@param PointName string
---@return string[]
function unreal.ar.FindTrackedPointsByName(PointName) end

---@return table
function unreal.ar.GetAlignmentTransform() end

---@return string[]
function unreal.ar.GetAllGeometries() end

---@param GeometryClass string
---@return string[]
function unreal.ar.GetAllGeometriesByClass(GeometryClass) end

---@return string[]
function unreal.ar.GetAllPins() end

---@return table[]
function unreal.ar.GetAllTracked2DPoses() end

---@return string[]
function unreal.ar.GetAllTrackedEnvironmentCaptureProbes() end

---@return string[]
function unreal.ar.GetAllTrackedImages() end

---@return string[]
function unreal.ar.GetAllTrackedPlanes() end

---@return string[]
function unreal.ar.GetAllTrackedPoints() end

---@return string[]
function unreal.ar.GetAllTrackedPoses() end

---@return table
function unreal.ar.GetARSessionStatus() end

---@param TextureType EARTextureType
---@return string
function unreal.ar.GetARTexture(TextureType) end

---@return number
function unreal.ar.GetARWorldScale() end

---@return string
function unreal.ar.GetCameraDepth() end

---@return string
function unreal.ar.GetCameraImage() end

---@return boolean
---@return table OutCameraIntrinsics
function unreal.ar.GetCameraIntrinsics() end

---@return string
function unreal.ar.GetCurrentLightEstimate() end

---@return integer
function unreal.ar.GetNumberOfTrackedFacesSupported() end

---@param InWorldLocation table
---@param MaxLocationDiff number
---@return boolean
---@return EARObjectClassification OutClassification
---@return table OutClassificationLocation
function unreal.ar.GetObjectClassificationAtLocation(InWorldLocation, MaxLocationDiff) end

---@return string
function unreal.ar.GetPersonSegmentationDepthImage() end

---@return string
function unreal.ar.GetPersonSegmentationImage() end

---@return table[]
function unreal.ar.GetPointCloud() end

---@return string
function unreal.ar.GetSessionConfig() end

---@param SessionType EARSessionType
---@return table[]
function unreal.ar.GetSupportedVideoFormats(SessionType) end

---@return EARTrackingQuality
function unreal.ar.GetTrackingQuality() end

---@return EARTrackingQualityReason
function unreal.ar.GetTrackingQualityReason() end

---@return EARWorldMappingState
function unreal.ar.GetWorldMappingStatus() end

---@return boolean
function unreal.ar.IsARPinLocalStoreReady() end

---@return boolean
function unreal.ar.IsARPinLocalStoreSupported() end

---@return boolean
function unreal.ar.IsARSupported() end

---@param SessionType EARSessionType
---@param SceneReconstructionMethod EARSceneReconstruction
---@return boolean
function unreal.ar.IsSceneReconstructionSupported(SessionType, SceneReconstructionMethod) end

---@param SessionType EARSessionType
---@param SessionTrackingFeature EARSessionTrackingFeature
---@return boolean
function unreal.ar.IsSessionTrackingFeatureSupported(SessionType, SessionTrackingFeature) end

---@param SessionType EARSessionType
---@return boolean
function unreal.ar.IsSessionTypeSupported(SessionType) end

---@param ScreenCoord table
---@param bTestFeaturePoints boolean
---@param bTestGroundPlane boolean
---@param bTestPlaneExtents boolean
---@param bTestPlaneBoundaryPolygon boolean
---@return table[]
function unreal.ar.LineTraceTrackedObjects(ScreenCoord, bTestFeaturePoints, bTestGroundPlane, bTestPlaneExtents, bTestPlaneBoundaryPolygon) end

---@param Start table
---@param End table
---@param bTestFeaturePoints boolean
---@param bTestGroundPlane boolean
---@param bTestPlaneExtents boolean
---@param bTestPlaneBoundaryPolygon boolean
---@return table[]
function unreal.ar.LineTraceTrackedObjects3D(Start, End, bTestFeaturePoints, bTestGroundPlane, bTestPlaneExtents, bTestPlaneBoundaryPolygon) end

---@return table
function unreal.ar.LoadARPinsFromLocalStore() end

function unreal.ar.PauseARSession() end

---@param ComponentToPin string
---@param PinToWorldTransform table
---@param TrackedGeometry string
---@param DebugName string
---@return string
function unreal.ar.PinComponent(ComponentToPin, PinToWorldTransform, TrackedGeometry, DebugName) end

---@param ComponentToPin string
---@param Pin string
---@return boolean
function unreal.ar.PinComponentToARPin(ComponentToPin, Pin) end

---@param ComponentToPin string
---@param TraceResult table
---@param DebugName string
---@return string
function unreal.ar.PinComponentToTraceResult(ComponentToPin, TraceResult, DebugName) end

function unreal.ar.RemoveAllARPinsFromLocalStore() end

---@param InSaveName string
function unreal.ar.RemoveARPinFromLocalStore(InSaveName) end

---@param PinToRemove string
function unreal.ar.RemovePin(PinToRemove) end

---@param InSize table
---@return table
function unreal.ar.ResizeXRCamera(InSize) end

---@param InSaveName string
---@param InPin string
---@return boolean
function unreal.ar.SaveARPinToLocalStore(InSaveName, InPin) end

---@param InAlignmentTransform table
function unreal.ar.SetAlignmentTransform(InAlignmentTransform) end

---@param OriginLocation table
---@param OriginRotation table
---@param bIsTransformInWorldSpace boolean
---@param bMaintainUpDirection boolean
function unreal.ar.SetARWorldOriginLocationAndRotation(OriginLocation, OriginRotation, bIsTransformInWorldSpace, bMaintainUpDirection) end

---@param InWorldScale number
function unreal.ar.SetARWorldScale(InWorldScale) end

---@param bOnOff boolean
function unreal.ar.SetEnabledXRCamera(bOnOff) end

---@param SessionConfig string
function unreal.ar.StartARSession(SessionConfig) end

function unreal.ar.StopARSession() end

---@param bOnOff boolean
---@param CaptureType EARCaptureType
---@return boolean
function unreal.ar.ToggleARCapture(bOnOff, CaptureType) end

---@param ComponentToUnpin string
function unreal.ar.UnpinComponent(ComponentToUnpin) end
