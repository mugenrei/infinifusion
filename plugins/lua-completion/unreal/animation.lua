---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `KismetAnimationLibrary`
---@class unreal.animation
---@field K2_CalculateVelocityFromPositionHistory GameFunction
---@field K2_CalculateVelocityFromSockets GameFunction
---@field K2_DirectionBetweenSockets GameFunction
---@field K2_DistanceBetweenTwoSocketsAndMapRange GameFunction
---@field K2_EndProfilingTimer GameFunction
---@field K2_LookAt GameFunction
---@field K2_MakePerlinNoiseAndRemap GameFunction
---@field K2_MakePerlinNoiseVectorAndRemap GameFunction
---@field K2_StartProfilingTimer GameFunction
---@field K2_TwoBoneIK GameFunction
unreal.animation = {}

---@param DeltaSeconds number
---@param Position table
---@param history table
---@param NumberOfSamples integer
---@param VelocityMin number
---@param VelocityMax number
---@return number
---@return table history
function unreal.animation.K2_CalculateVelocityFromPositionHistory(DeltaSeconds, Position, history, NumberOfSamples, VelocityMin, VelocityMax) end

---@param DeltaSeconds number
---@param Component string
---@param SocketOrBoneName string
---@param ReferenceSocketOrBone string
---@param SocketSpace ERelativeTransformSpace
---@param OffsetInBoneSpace table
---@param history table
---@param NumberOfSamples integer
---@param VelocityMin number
---@param VelocityMax number
---@param EasingType EEasingFuncType
---@param CustomCurve table
---@return number
---@return table history
function unreal.animation.K2_CalculateVelocityFromSockets(DeltaSeconds, Component, SocketOrBoneName, ReferenceSocketOrBone, SocketSpace, OffsetInBoneSpace, history, NumberOfSamples, VelocityMin, VelocityMax, EasingType, CustomCurve) end

---@param Component string
---@param SocketOrBoneNameFrom string
---@param SocketOrBoneNameTo string
---@return table
function unreal.animation.K2_DirectionBetweenSockets(Component, SocketOrBoneNameFrom, SocketOrBoneNameTo) end

---@param Component string
---@param SocketOrBoneNameA string
---@param SocketSpaceA ERelativeTransformSpace
---@param SocketOrBoneNameB string
---@param SocketSpaceB ERelativeTransformSpace
---@param bRemapRange boolean
---@param InRangeMin number
---@param InRangeMax number
---@param OutRangeMin number
---@param OutRangeMax number
---@return number
function unreal.animation.K2_DistanceBetweenTwoSocketsAndMapRange(Component, SocketOrBoneNameA, SocketSpaceA, SocketOrBoneNameB, SocketSpaceB, bRemapRange, InRangeMin, InRangeMax, OutRangeMin, OutRangeMax) end

---@param bLog boolean
---@param LogPrefix string
---@return number
function unreal.animation.K2_EndProfilingTimer(bLog, LogPrefix) end

---@param CurrentTransform table
---@param TargetPosition table
---@param LookAtVector table
---@param bUseUpVector boolean
---@param UpVector table
---@param ClampConeInDegree number
---@return table
function unreal.animation.K2_LookAt(CurrentTransform, TargetPosition, LookAtVector, bUseUpVector, UpVector, ClampConeInDegree) end

---@param Value number
---@param RangeOutMin number
---@param RangeOutMax number
---@return number
function unreal.animation.K2_MakePerlinNoiseAndRemap(Value, RangeOutMin, RangeOutMax) end

---@param X number
---@param Y number
---@param Z number
---@param RangeOutMinX number
---@param RangeOutMaxX number
---@param RangeOutMinY number
---@param RangeOutMaxY number
---@param RangeOutMinZ number
---@param RangeOutMaxZ number
---@return table
function unreal.animation.K2_MakePerlinNoiseVectorAndRemap(X, Y, Z, RangeOutMinX, RangeOutMaxX, RangeOutMinY, RangeOutMaxY, RangeOutMinZ, RangeOutMaxZ) end

function unreal.animation.K2_StartProfilingTimer() end

---@param RootPos table
---@param JointPos table
---@param EndPos table
---@param JointTarget table
---@param Effector table
---@param bAllowStretching boolean
---@param StartStretchRatio number
---@param MaxStretchScale number
---@return table OutJointPos
---@return table OutEndPos
function unreal.animation.K2_TwoBoneIK(RootPos, JointPos, EndPos, JointTarget, Effector, bAllowStretching, StartStretchRatio, MaxStretchScale) end
