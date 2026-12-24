---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `KismetMathLibrary`
---@class unreal.math
---@field Abs GameFunction
---@field Abs_Int GameFunction
---@field Abs_Int64 GameFunction
---@field Acos GameFunction
---@field Add_ByteByte GameFunction
---@field Add_DateTimeDateTime GameFunction
---@field Add_DateTimeTimespan GameFunction
---@field Add_FloatFloat GameFunction
---@field Add_Int64Int64 GameFunction
---@field Add_IntInt GameFunction
---@field Add_IntPointInt GameFunction
---@field Add_IntPointIntPoint GameFunction
---@field Add_LinearColorLinearColor GameFunction
---@field Add_MatrixMatrix GameFunction
---@field Add_QuatQuat GameFunction
---@field Add_TimespanTimespan GameFunction
---@field Add_Vector2DFloat GameFunction
---@field Add_Vector2DVector2D GameFunction
---@field Add_Vector4Vector4 GameFunction
---@field Add_VectorFloat GameFunction
---@field Add_VectorInt GameFunction
---@field Add_VectorVector GameFunction
---@field And_Int64Int64 GameFunction
---@field And_IntInt GameFunction
---@field Asin GameFunction
---@field Atan GameFunction
---@field Atan2 GameFunction
---@field BMax GameFunction
---@field BMin GameFunction
---@field BooleanAND GameFunction
---@field BooleanNAND GameFunction
---@field BooleanNOR GameFunction
---@field BooleanOR GameFunction
---@field BooleanXOR GameFunction
---@field BreakColor GameFunction
---@field BreakDateTime GameFunction
---@field BreakFrameRate GameFunction
---@field BreakQualifiedFrameTime GameFunction
---@field BreakRandomStream GameFunction
---@field BreakRotator GameFunction
---@field BreakRotIntoAxes GameFunction
---@field BreakTimespan GameFunction
---@field BreakTimespan2 GameFunction
---@field BreakTransform GameFunction
---@field BreakVector GameFunction
---@field BreakVector2D GameFunction
---@field BreakVector4 GameFunction
---@field CInterpTo GameFunction
---@field Clamp GameFunction
---@field ClampAngle GameFunction
---@field ClampAxes2D GameFunction
---@field ClampAxis GameFunction
---@field ClampInt64 GameFunction
---@field ClampVectorSize GameFunction
---@field ClassIsChildOf GameFunction
---@field ComposeRotators GameFunction
---@field ComposeTransforms GameFunction
---@field Conv_BoolToByte GameFunction
---@field Conv_BoolToFloat GameFunction
---@field Conv_BoolToInt GameFunction
---@field Conv_ByteToFloat GameFunction
---@field Conv_ByteToInt GameFunction
---@field Conv_ColorToLinearColor GameFunction
---@field Conv_FloatToLinearColor GameFunction
---@field Conv_FloatToVector GameFunction
---@field Conv_Int64ToByte GameFunction
---@field Conv_Int64ToInt GameFunction
---@field Conv_IntPointToVector2D GameFunction
---@field Conv_IntToBool GameFunction
---@field Conv_IntToByte GameFunction
---@field Conv_IntToFloat GameFunction
---@field Conv_IntToInt64 GameFunction
---@field Conv_IntToIntVector GameFunction
---@field Conv_IntVectorToVector GameFunction
---@field Conv_LinearColorToColor GameFunction
---@field Conv_LinearColorToVector GameFunction
---@field Conv_MatrixToRotator GameFunction
---@field Conv_MatrixToTransform GameFunction
---@field Conv_RotatorToTransform GameFunction
---@field Conv_RotatorToVector GameFunction
---@field Conv_TransformToMatrix GameFunction
---@field Conv_Vector2DToIntPoint GameFunction
---@field Conv_Vector2DToVector GameFunction
---@field Conv_Vector4ToQuaternion GameFunction
---@field Conv_Vector4ToRotator GameFunction
---@field Conv_Vector4ToVector GameFunction
---@field Conv_VectorToLinearColor GameFunction
---@field Conv_VectorToQuaternion GameFunction
---@field Conv_VectorToRotator GameFunction
---@field Conv_VectorToTransform GameFunction
---@field Conv_VectorToVector2D GameFunction
---@field ConvertTransformToRelative GameFunction
---@field Cos GameFunction
---@field CreateVectorFromYawPitch GameFunction
---@field Cross_VectorVector GameFunction
---@field CrossProduct2D GameFunction
---@field DateTimeFromIsoString GameFunction
---@field DateTimeFromString GameFunction
---@field DateTimeMaxValue GameFunction
---@field DateTimeMinValue GameFunction
---@field DaysInMonth GameFunction
---@field DaysInYear GameFunction
---@field DegAcos GameFunction
---@field DegAsin GameFunction
---@field DegAtan GameFunction
---@field DegAtan2 GameFunction
---@field DegCos GameFunction
---@field DegreesToRadians GameFunction
---@field DegSin GameFunction
---@field DegTan GameFunction
---@field Distance2D GameFunction
---@field DistanceSquared2D GameFunction
---@field Divide_ByteByte GameFunction
---@field Divide_FloatFloat GameFunction
---@field Divide_Int64Int64 GameFunction
---@field Divide_IntInt GameFunction
---@field Divide_IntPointInt GameFunction
---@field Divide_IntPointIntPoint GameFunction
---@field Divide_LinearColorLinearColor GameFunction
---@field Divide_TimespanFloat GameFunction
---@field Divide_Vector2DFloat GameFunction
---@field Divide_Vector2DVector2D GameFunction
---@field Divide_Vector4Vector4 GameFunction
---@field Divide_VectorFloat GameFunction
---@field Divide_VectorInt GameFunction
---@field Divide_VectorVector GameFunction
---@field Dot_VectorVector GameFunction
---@field DotProduct2D GameFunction
---@field DynamicWeightedMovingAverage_Float GameFunction
---@field DynamicWeightedMovingAverage_FRotator GameFunction
---@field DynamicWeightedMovingAverage_FVector GameFunction
---@field Ease GameFunction
---@field Equal_IntPointIntPoint GameFunction
---@field EqualEqual_BoolBool GameFunction
---@field EqualEqual_ByteByte GameFunction
---@field EqualEqual_ClassClass GameFunction
---@field EqualEqual_DateTimeDateTime GameFunction
---@field EqualEqual_FloatFloat GameFunction
---@field EqualEqual_Int64Int64 GameFunction
---@field EqualEqual_IntInt GameFunction
---@field EqualEqual_LinearColorLinearColor GameFunction
---@field EqualEqual_MatrixMatrix GameFunction
---@field EqualEqual_NameName GameFunction
---@field EqualEqual_ObjectObject GameFunction
---@field EqualEqual_QuatQuat GameFunction
---@field EqualEqual_RotatorRotator GameFunction
---@field EqualEqual_TimespanTimespan GameFunction
---@field EqualEqual_TransformTransform GameFunction
---@field EqualEqual_Vector2DVector2D GameFunction
---@field EqualEqual_Vector4Vector4 GameFunction
---@field EqualEqual_VectorVector GameFunction
---@field EqualExactly_Vector2DVector2D GameFunction
---@field EqualExactly_Vector4Vector4 GameFunction
---@field EqualExactly_VectorVector GameFunction
---@field Exp GameFunction
---@field FCeil GameFunction
---@field FCeil64 GameFunction
---@field FClamp GameFunction
---@field FFloor GameFunction
---@field FFloor64 GameFunction
---@field FindClosestPointOnLine GameFunction
---@field FindClosestPointOnSegment GameFunction
---@field FindLookAtRotation GameFunction
---@field FindNearestPointsOnLineSegments GameFunction
---@field FInterpEaseInOut GameFunction
---@field FInterpTo GameFunction
---@field FInterpTo_Constant GameFunction
---@field FixedTurn GameFunction
---@field FloatSpringInterp GameFunction
---@field FMax GameFunction
---@field FMin GameFunction
---@field FMod GameFunction
---@field Fraction GameFunction
---@field FromDays GameFunction
---@field FromHours GameFunction
---@field FromMilliseconds GameFunction
---@field FromMinutes GameFunction
---@field FromSeconds GameFunction
---@field FTrunc GameFunction
---@field FTrunc64 GameFunction
---@field FTruncVector GameFunction
---@field FWrap GameFunction
---@field GetAbs2D GameFunction
---@field GetAbsMax2D GameFunction
---@field GetAxes GameFunction
---@field GetAzimuthAndElevation GameFunction
---@field GetDate GameFunction
---@field GetDay GameFunction
---@field GetDayOfYear GameFunction
---@field GetDays GameFunction
---@field GetDirectionUnitVector GameFunction
---@field GetDuration GameFunction
---@field GetForwardVector GameFunction
---@field GetHour GameFunction
---@field GetHour12 GameFunction
---@field GetHours GameFunction
---@field GetMax2D GameFunction
---@field GetMaxElement GameFunction
---@field GetMillisecond GameFunction
---@field GetMilliseconds GameFunction
---@field GetMin2D GameFunction
---@field GetMinElement GameFunction
---@field GetMinute GameFunction
---@field GetMinutes GameFunction
---@field GetMonth GameFunction
---@field GetPI GameFunction
---@field GetPointDistanceToLine GameFunction
---@field GetPointDistanceToSegment GameFunction
---@field GetReflectionVector GameFunction
---@field GetRightVector GameFunction
---@field GetRotated2D GameFunction
---@field GetSecond GameFunction
---@field GetSeconds GameFunction
---@field GetSlopeDegreeAngles GameFunction
---@field GetTAU GameFunction
---@field GetTimeOfDay GameFunction
---@field GetTotalDays GameFunction
---@field GetTotalHours GameFunction
---@field GetTotalMilliseconds GameFunction
---@field GetTotalMinutes GameFunction
---@field GetTotalSeconds GameFunction
---@field GetUpVector GameFunction
---@field GetVectorArrayAverage GameFunction
---@field GetYawPitchFromVector GameFunction
---@field GetYear GameFunction
---@field Greater_ByteByte GameFunction
---@field Greater_DateTimeDateTime GameFunction
---@field Greater_FloatFloat GameFunction
---@field Greater_Int64Int64 GameFunction
---@field Greater_IntInt GameFunction
---@field Greater_TimespanTimespan GameFunction
---@field GreaterEqual_ByteByte GameFunction
---@field GreaterEqual_DateTimeDateTime GameFunction
---@field GreaterEqual_FloatFloat GameFunction
---@field GreaterEqual_Int64Int64 GameFunction
---@field GreaterEqual_IntInt GameFunction
---@field GreaterEqual_TimespanTimespan GameFunction
---@field GreaterGreater_VectorRotator GameFunction
---@field GridSnap_Float GameFunction
---@field HSVToRGB GameFunction
---@field HSVToRGB_Vector GameFunction
---@field HSVToRGBLinear GameFunction
---@field Hypotenuse GameFunction
---@field InRange_FloatFloat GameFunction
---@field InRange_Int64Int64 GameFunction
---@field InRange_IntInt GameFunction
---@field IntPoint_Down GameFunction
---@field IntPoint_Left GameFunction
---@field IntPoint_One GameFunction
---@field IntPoint_Right GameFunction
---@field IntPoint_Up GameFunction
---@field IntPoint_Zero GameFunction
---@field InverseTransformDirection GameFunction
---@field InverseTransformLocation GameFunction
---@field InverseTransformRotation GameFunction
---@field InvertTransform GameFunction
---@field IsAfternoon GameFunction
---@field IsLeapYear GameFunction
---@field IsMorning GameFunction
---@field IsNearlyZero2D GameFunction
---@field IsPointInBox GameFunction
---@field IsPointInBoxWithTransform GameFunction
---@field IsZero2D GameFunction
---@field Lerp GameFunction
---@field Less_ByteByte GameFunction
---@field Less_DateTimeDateTime GameFunction
---@field Less_FloatFloat GameFunction
---@field Less_Int64Int64 GameFunction
---@field Less_IntInt GameFunction
---@field Less_TimespanTimespan GameFunction
---@field LessEqual_ByteByte GameFunction
---@field LessEqual_DateTimeDateTime GameFunction
---@field LessEqual_FloatFloat GameFunction
---@field LessEqual_Int64Int64 GameFunction
---@field LessEqual_IntInt GameFunction
---@field LessEqual_TimespanTimespan GameFunction
---@field LessLess_VectorRotator GameFunction
---@field LinearColor_Black GameFunction
---@field LinearColor_Blue GameFunction
---@field LinearColor_Desaturated GameFunction
---@field LinearColor_Distance GameFunction
---@field LinearColor_GetLuminance GameFunction
---@field LinearColor_GetMax GameFunction
---@field LinearColor_GetMin GameFunction
---@field LinearColor_Gray GameFunction
---@field LinearColor_Green GameFunction
---@field LinearColor_IsNearEqual GameFunction
---@field LinearColor_Quantize GameFunction
---@field LinearColor_QuantizeRound GameFunction
---@field LinearColor_Red GameFunction
---@field LinearColor_Set GameFunction
---@field LinearColor_SetFromHSV GameFunction
---@field LinearColor_SetFromPow22 GameFunction
---@field LinearColor_SetFromSRGB GameFunction
---@field LinearColor_SetRandomHue GameFunction
---@field LinearColor_SetRGBA GameFunction
---@field LinearColor_SetTemperature GameFunction
---@field LinearColor_ToNewOpacity GameFunction
---@field LinearColor_ToRGBE GameFunction
---@field LinearColor_Transparent GameFunction
---@field LinearColor_White GameFunction
---@field LinearColor_Yellow GameFunction
---@field LinearColorLerp GameFunction
---@field LinearColorLerpUsingHSV GameFunction
---@field LinePlaneIntersection GameFunction
---@field LinePlaneIntersection_OriginNormal GameFunction
---@field Log GameFunction
---@field Loge GameFunction
---@field MakeBox GameFunction
---@field MakeBox2D GameFunction
---@field MakeColor GameFunction
---@field MakeDateTime GameFunction
---@field MakeFrameRate GameFunction
---@field MakePlaneFromPointAndNormal GameFunction
---@field MakePulsatingValue GameFunction
---@field MakeQualifiedFrameTime GameFunction
---@field MakeRandomStream GameFunction
---@field MakeRelativeTransform GameFunction
---@field MakeRotationFromAxes GameFunction
---@field MakeRotator GameFunction
---@field MakeRotFromX GameFunction
---@field MakeRotFromXY GameFunction
---@field MakeRotFromXZ GameFunction
---@field MakeRotFromY GameFunction
---@field MakeRotFromYX GameFunction
---@field MakeRotFromYZ GameFunction
---@field MakeRotFromZ GameFunction
---@field MakeRotFromZX GameFunction
---@field MakeRotFromZY GameFunction
---@field MakeTimespan GameFunction
---@field MakeTimespan2 GameFunction
---@field MakeTransform GameFunction
---@field MakeVector GameFunction
---@field MakeVector2D GameFunction
---@field MakeVector4 GameFunction
---@field MapRangeClamped GameFunction
---@field MapRangeUnclamped GameFunction
---@field Matrix_ApplyScale GameFunction
---@field Matrix_ConcatenateTranslation GameFunction
---@field Matrix_ContainsNaN GameFunction
---@field Matrix_GetColumn GameFunction
---@field Matrix_GetDeterminant GameFunction
---@field Matrix_GetFrustumBottomPlane GameFunction
---@field Matrix_GetFrustumFarPlane GameFunction
---@field Matrix_GetFrustumLeftPlane GameFunction
---@field Matrix_GetFrustumNearPlane GameFunction
---@field Matrix_GetFrustumRightPlane GameFunction
---@field Matrix_GetFrustumTopPlane GameFunction
---@field Matrix_GetInverse GameFunction
---@field Matrix_GetMatrixWithoutScale GameFunction
---@field Matrix_GetMaximumAxisScale GameFunction
---@field Matrix_GetOrigin GameFunction
---@field Matrix_GetRotator GameFunction
---@field Matrix_GetRotDeterminant GameFunction
---@field Matrix_GetScaledAxes GameFunction
---@field Matrix_GetScaledAxis GameFunction
---@field Matrix_GetScaleVector GameFunction
---@field Matrix_GetTransposeAdjoint GameFunction
---@field Matrix_GetTransposed GameFunction
---@field Matrix_GetUnitAxes GameFunction
---@field Matrix_GetUnitAxis GameFunction
---@field Matrix_Identity GameFunction
---@field Matrix_InverseTransformPosition GameFunction
---@field Matrix_InverseTransformVector GameFunction
---@field Matrix_Mirror GameFunction
---@field Matrix_RemoveScaling GameFunction
---@field Matrix_RemoveTranslation GameFunction
---@field Matrix_ScaleTranslation GameFunction
---@field Matrix_SetAxis GameFunction
---@field Matrix_SetColumn GameFunction
---@field Matrix_SetOrigin GameFunction
---@field Matrix_ToQuat GameFunction
---@field Matrix_TransformPosition GameFunction
---@field Matrix_TransformVector GameFunction
---@field Matrix_TransformVector4 GameFunction
---@field Max GameFunction
---@field MaxInt64 GameFunction
---@field MaxOfByteArray GameFunction
---@field MaxOfFloatArray GameFunction
---@field MaxOfIntArray GameFunction
---@field Min GameFunction
---@field MinimumAreaRectangle GameFunction
---@field MinInt64 GameFunction
---@field MinOfByteArray GameFunction
---@field MinOfFloatArray GameFunction
---@field MinOfIntArray GameFunction
---@field MirrorVectorByNormal GameFunction
---@field Multiply_ByteByte GameFunction
---@field Multiply_FloatFloat GameFunction
---@field Multiply_Int64Int64 GameFunction
---@field Multiply_IntFloat GameFunction
---@field Multiply_IntInt GameFunction
---@field Multiply_IntPointInt GameFunction
---@field Multiply_IntPointIntPoint GameFunction
---@field Multiply_LinearColorFloat GameFunction
---@field Multiply_LinearColorLinearColor GameFunction
---@field Multiply_MatrixFloat GameFunction
---@field Multiply_MatrixMatrix GameFunction
---@field Multiply_QuatQuat GameFunction
---@field Multiply_RotatorFloat GameFunction
---@field Multiply_RotatorInt GameFunction
---@field Multiply_TimespanFloat GameFunction
---@field Multiply_Vector2DFloat GameFunction
---@field Multiply_Vector2DVector2D GameFunction
---@field Multiply_Vector4Vector4 GameFunction
---@field Multiply_VectorFloat GameFunction
---@field Multiply_VectorInt GameFunction
---@field Multiply_VectorVector GameFunction
---@field MultiplyByPi GameFunction
---@field MultiplyMultiply_FloatFloat GameFunction
---@field NearlyEqual_FloatFloat GameFunction
---@field NearlyEqual_TransformTransform GameFunction
---@field Negated2D GameFunction
---@field NegateRotator GameFunction
---@field NegateVector GameFunction
---@field Normal GameFunction
---@field Normal2D GameFunction
---@field Normalize2D GameFunction
---@field NormalizeAxis GameFunction
---@field NormalizedDeltaRotator GameFunction
---@field NormalizeToRange GameFunction
---@field NormalSafe2D GameFunction
---@field Not_Int GameFunction
---@field Not_Int64 GameFunction
---@field Not_PreBool GameFunction
---@field NotEqual_BoolBool GameFunction
---@field NotEqual_ByteByte GameFunction
---@field NotEqual_ClassClass GameFunction
---@field NotEqual_DateTimeDateTime GameFunction
---@field NotEqual_FloatFloat GameFunction
---@field NotEqual_Int64Int64 GameFunction
---@field NotEqual_IntInt GameFunction
---@field NotEqual_IntPointIntPoint GameFunction
---@field NotEqual_LinearColorLinearColor GameFunction
---@field NotEqual_MatrixMatrix GameFunction
---@field NotEqual_NameName GameFunction
---@field NotEqual_ObjectObject GameFunction
---@field NotEqual_QuatQuat GameFunction
---@field NotEqual_RotatorRotator GameFunction
---@field NotEqual_TimespanTimespan GameFunction
---@field NotEqual_Vector2DVector2D GameFunction
---@field NotEqual_Vector4Vector4 GameFunction
---@field NotEqual_VectorVector GameFunction
---@field NotEqualExactly_Vector2DVector2D GameFunction
---@field NotEqualExactly_Vector4Vector4 GameFunction
---@field NotEqualExactly_VectorVector GameFunction
---@field Now GameFunction
---@field Or_Int64Int64 GameFunction
---@field Or_IntInt GameFunction
---@field Percent_ByteByte GameFunction
---@field Percent_FloatFloat GameFunction
---@field Percent_IntInt GameFunction
---@field PerlinNoise1D GameFunction
---@field PointsAreCoplanar GameFunction
---@field ProjectPointOnToPlane GameFunction
---@field ProjectVectorOnToPlane GameFunction
---@field ProjectVectorOnToVector GameFunction
---@field Quat_AngularDistance GameFunction
---@field Quat_EnforceShortestArcWith GameFunction
---@field Quat_Euler GameFunction
---@field Quat_Exp GameFunction
---@field Quat_GetAngle GameFunction
---@field Quat_GetAxisX GameFunction
---@field Quat_GetAxisY GameFunction
---@field Quat_GetAxisZ GameFunction
---@field Quat_GetRotationAxis GameFunction
---@field Quat_Identity GameFunction
---@field Quat_Inversed GameFunction
---@field Quat_IsFinite GameFunction
---@field Quat_IsIdentity GameFunction
---@field Quat_IsNonFinite GameFunction
---@field Quat_IsNormalized GameFunction
---@field Quat_Log GameFunction
---@field Quat_MakeFromEuler GameFunction
---@field Quat_Normalize GameFunction
---@field Quat_Normalized GameFunction
---@field Quat_RotateVector GameFunction
---@field Quat_Rotator GameFunction
---@field Quat_SetComponents GameFunction
---@field Quat_SetFromEuler GameFunction
---@field Quat_Size GameFunction
---@field Quat_SizeSquared GameFunction
---@field Quat_UnrotateVector GameFunction
---@field Quat_VectorForward GameFunction
---@field Quat_VectorRight GameFunction
---@field Quat_VectorUp GameFunction
---@field RadiansToDegrees GameFunction
---@field RandomBool GameFunction
---@field RandomBoolFromStream GameFunction
---@field RandomBoolWithWeight GameFunction
---@field RandomBoolWithWeightFromStream GameFunction
---@field RandomFloat GameFunction
---@field RandomFloatFromStream GameFunction
---@field RandomFloatInRange GameFunction
---@field RandomFloatInRangeFromStream GameFunction
---@field RandomInteger GameFunction
---@field RandomInteger64 GameFunction
---@field RandomInteger64InRange GameFunction
---@field RandomIntegerFromStream GameFunction
---@field RandomIntegerInRange GameFunction
---@field RandomIntegerInRangeFromStream GameFunction
---@field RandomPointInBoundingBox GameFunction
---@field RandomRotator GameFunction
---@field RandomRotatorFromStream GameFunction
---@field RandomUnitVector GameFunction
---@field RandomUnitVectorFromStream GameFunction
---@field RandomUnitVectorInConeInDegrees GameFunction
---@field RandomUnitVectorInConeInDegreesFromStream GameFunction
---@field RandomUnitVectorInConeInRadians GameFunction
---@field RandomUnitVectorInConeInRadiansFromStream GameFunction
---@field RandomUnitVectorInEllipticalConeInDegrees GameFunction
---@field RandomUnitVectorInEllipticalConeInDegreesFromStream GameFunction
---@field RandomUnitVectorInEllipticalConeInRadians GameFunction
---@field RandomUnitVectorInEllipticalConeInRadiansFromStream GameFunction
---@field REase GameFunction
---@field ResetFloatSpringState GameFunction
---@field ResetRandomStream GameFunction
---@field ResetVectorSpringState GameFunction
---@field RGBLinearToHSV GameFunction
---@field RGBToHSV GameFunction
---@field RGBToHSV_Vector GameFunction
---@field RInterpTo GameFunction
---@field RInterpTo_Constant GameFunction
---@field RLerp GameFunction
---@field RotateAngleAxis GameFunction
---@field RotatorFromAxisAndAngle GameFunction
---@field Round GameFunction
---@field Round64 GameFunction
---@field SafeDivide GameFunction
---@field SeedRandomStream GameFunction
---@field SelectClass GameFunction
---@field SelectColor GameFunction
---@field SelectFloat GameFunction
---@field SelectInt GameFunction
---@field SelectObject GameFunction
---@field SelectRotator GameFunction
---@field SelectString GameFunction
---@field SelectTransform GameFunction
---@field SelectVector GameFunction
---@field Set2D GameFunction
---@field SetRandomStreamSeed GameFunction
---@field SignOfFloat GameFunction
---@field SignOfInteger GameFunction
---@field SignOfInteger64 GameFunction
---@field Sin GameFunction
---@field Spherical2DToUnitCartesian GameFunction
---@field Sqrt GameFunction
---@field Square GameFunction
---@field Subtract_ByteByte GameFunction
---@field Subtract_DateTimeDateTime GameFunction
---@field Subtract_DateTimeTimespan GameFunction
---@field Subtract_FloatFloat GameFunction
---@field Subtract_Int64Int64 GameFunction
---@field Subtract_IntInt GameFunction
---@field Subtract_IntPointInt GameFunction
---@field Subtract_IntPointIntPoint GameFunction
---@field Subtract_LinearColorLinearColor GameFunction
---@field Subtract_QuatQuat GameFunction
---@field Subtract_TimespanTimespan GameFunction
---@field Subtract_Vector2DFloat GameFunction
---@field Subtract_Vector2DVector2D GameFunction
---@field Subtract_Vector4Vector4 GameFunction
---@field Subtract_VectorFloat GameFunction
---@field Subtract_VectorInt GameFunction
---@field Subtract_VectorVector GameFunction
---@field Tan GameFunction
---@field TEase GameFunction
---@field TimespanFromString GameFunction
---@field TimespanMaxValue GameFunction
---@field TimespanMinValue GameFunction
---@field TimespanRatio GameFunction
---@field TimespanZeroValue GameFunction
---@field TInterpTo GameFunction
---@field TLerp GameFunction
---@field Today GameFunction
---@field ToDirectionAndLength2D GameFunction
---@field ToRounded2D GameFunction
---@field ToSign2D GameFunction
---@field Transform_Determinant GameFunction
---@field TransformDirection GameFunction
---@field TransformLocation GameFunction
---@field TransformRotation GameFunction
---@field TransformVector4 GameFunction
---@field UtcNow GameFunction
---@field VEase GameFunction
---@field Vector2D_One GameFunction
---@field Vector2D_Unit45Deg GameFunction
---@field Vector2D_Zero GameFunction
---@field Vector2DInterpTo GameFunction
---@field Vector2DInterpTo_Constant GameFunction
---@field Vector4_Assign GameFunction
---@field Vector4_CrossProduct3 GameFunction
---@field Vector4_DotProduct GameFunction
---@field Vector4_DotProduct3 GameFunction
---@field Vector4_IsNAN GameFunction
---@field Vector4_IsNearlyZero3 GameFunction
---@field Vector4_IsNormal3 GameFunction
---@field Vector4_IsUnit3 GameFunction
---@field Vector4_IsZero GameFunction
---@field Vector4_MirrorByVector3 GameFunction
---@field Vector4_Negated GameFunction
---@field Vector4_Normal3 GameFunction
---@field Vector4_Normalize3 GameFunction
---@field Vector4_NormalUnsafe3 GameFunction
---@field Vector4_Set GameFunction
---@field Vector4_Size GameFunction
---@field Vector4_Size3 GameFunction
---@field Vector4_SizeSquared GameFunction
---@field Vector4_SizeSquared3 GameFunction
---@field Vector4_Zero GameFunction
---@field Vector_AddBounded GameFunction
---@field Vector_Assign GameFunction
---@field Vector_Backward GameFunction
---@field Vector_BoundedToBox GameFunction
---@field Vector_BoundedToCube GameFunction
---@field Vector_ClampSize2D GameFunction
---@field Vector_ClampSizeMax GameFunction
---@field Vector_ClampSizeMax2D GameFunction
---@field Vector_ComponentMax GameFunction
---@field Vector_ComponentMin GameFunction
---@field Vector_CosineAngle2D GameFunction
---@field Vector_Distance GameFunction
---@field Vector_Distance2D GameFunction
---@field Vector_Distance2DSquared GameFunction
---@field Vector_DistanceSquared GameFunction
---@field Vector_Down GameFunction
---@field Vector_Forward GameFunction
---@field Vector_GetAbs GameFunction
---@field Vector_GetAbsMax GameFunction
---@field Vector_GetAbsMin GameFunction
---@field Vector_GetProjection GameFunction
---@field Vector_GetSignVector GameFunction
---@field Vector_HeadingAngle GameFunction
---@field Vector_IsNAN GameFunction
---@field Vector_IsNearlyZero GameFunction
---@field Vector_IsNormal GameFunction
---@field Vector_IsUniform GameFunction
---@field Vector_IsUnit GameFunction
---@field Vector_IsZero GameFunction
---@field Vector_Left GameFunction
---@field Vector_MirrorByPlane GameFunction
---@field Vector_Normal2D GameFunction
---@field Vector_Normalize GameFunction
---@field Vector_NormalUnsafe GameFunction
---@field Vector_One GameFunction
---@field Vector_ProjectOnToNormal GameFunction
---@field Vector_Reciprocal GameFunction
---@field Vector_Right GameFunction
---@field Vector_Set GameFunction
---@field Vector_SnappedToGrid GameFunction
---@field Vector_ToDegrees GameFunction
---@field Vector_ToRadians GameFunction
---@field Vector_UnitCartesianToSpherical GameFunction
---@field Vector_UnwindEuler GameFunction
---@field Vector_Up GameFunction
---@field Vector_Zero GameFunction
---@field VectorSpringInterp GameFunction
---@field VInterpTo GameFunction
---@field VInterpTo_Constant GameFunction
---@field VLerp GameFunction
---@field VSize GameFunction
---@field VSize2D GameFunction
---@field VSize2DSquared GameFunction
---@field VSizeSquared GameFunction
---@field VSizeXY GameFunction
---@field VSizeXYSquared GameFunction
---@field WeightedMovingAverage_Float GameFunction
---@field WeightedMovingAverage_FRotator GameFunction
---@field WeightedMovingAverage_FVector GameFunction
---@field Wrap GameFunction
---@field Xor_Int64Int64 GameFunction
---@field Xor_IntInt GameFunction
unreal.math = {}

---Without its minus sign: Lua's `math.abs`.
---@param A number
---@return number
function unreal.math.Abs(A) end

---Without its minus sign: Lua's `math.abs`.
---@param A integer
---@return integer
function unreal.math.Abs_Int(A) end

---@param A integer
---@return integer
function unreal.math.Abs_Int64(A) end

---With radians, as Lua's `math.sin` and the others.
---@param A number
---@return number
function unreal.math.Acos(A) end

---`a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0.
---@param A integer
---@param B integer
---@return integer
function unreal.math.Add_ByteByte(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Add_DateTimeDateTime(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Add_DateTimeTimespan(A, B) end

---`a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0.
---@param A number
---@param B number
---@return number
function unreal.math.Add_FloatFloat(A, B) end

---@param A integer
---@param B integer
---@return integer
function unreal.math.Add_Int64Int64(A, B) end

---`a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0.
---@param A integer
---@param B integer
---@return integer
function unreal.math.Add_IntInt(A, B) end

---@param A table
---@param B integer
---@return table
function unreal.math.Add_IntPointInt(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Add_IntPointIntPoint(A, B) end

---Each part by itself.
---@param A table
---@param B table
---@return table
function unreal.math.Add_LinearColorLinearColor(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Add_MatrixMatrix(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Add_QuatQuat(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Add_TimespanTimespan(A, B) end

---@param A table
---@param B number
---@return table
function unreal.math.Add_Vector2DFloat(A, B) end

---The same with two numbers.
---@param A table
---@param B table
---@return table
function unreal.math.Add_Vector2DVector2D(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Add_Vector4Vector4(A, B) end

---Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`.
---@param A table
---@param B number
---@return table
function unreal.math.Add_VectorFloat(A, B) end

---@param A table
---@param B integer
---@return table
function unreal.math.Add_VectorInt(A, B) end

---Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`.
---@param A table
---@param B table
---@return table
function unreal.math.Add_VectorVector(A, B) end

---@param A integer
---@param B integer
---@return integer
function unreal.math.And_Int64Int64(A, B) end

---The bits of whole numbers: `a & b`, `a | b`, `a ~ b`, `~a`.
---@param A integer
---@param B integer
---@return integer
function unreal.math.And_IntInt(A, B) end

---@param A number
---@return number
function unreal.math.Asin(A) end

---@param A number
---@return number
function unreal.math.Atan(A) end

---With radians, as Lua's `math.sin` and the others.
---@param Y number
---@param X number
---@return number
function unreal.math.Atan2(Y, X) end

---@param A integer
---@param B integer
---@return integer
function unreal.math.BMax(A, B) end

---@param A integer
---@param B integer
---@return integer
function unreal.math.BMin(A, B) end

---`a and b`, `a or b`, `a ~= b`, `not (a and b)`, `not (a or b)`, `not a`.
---@param A boolean
---@param B boolean
---@return boolean
function unreal.math.BooleanAND(A, B) end

---`a and b`, `a or b`, `a ~= b`, `not (a and b)`, `not (a or b)`, `not a`.
---@param A boolean
---@param B boolean
---@return boolean
function unreal.math.BooleanNAND(A, B) end

---`a and b`, `a or b`, `a ~= b`, `not (a and b)`, `not (a or b)`, `not a`.
---@param A boolean
---@param B boolean
---@return boolean
function unreal.math.BooleanNOR(A, B) end

---`a and b`, `a or b`, `a ~= b`, `not (a and b)`, `not (a or b)`, `not a`.
---@param A boolean
---@param B boolean
---@return boolean
function unreal.math.BooleanOR(A, B) end

---`a and b`, `a or b`, `a ~= b`, `not (a and b)`, `not (a or b)`, `not a`.
---@param A boolean
---@param B boolean
---@return boolean
function unreal.math.BooleanXOR(A, B) end

---A colour from red, green, blue and alpha, and back.
---@param InColor table
---@return number R
---@return number G
---@return number B
---@return number A
function unreal.math.BreakColor(InColor) end

---Year, month, day, hour, minute, second and millisecond of it.
---@param InDateTime table
---@return integer Year
---@return integer Month
---@return integer Day
---@return integer Hour
---@return integer Minute
---@return integer second
---@return integer Millisecond
function unreal.math.BreakDateTime(InDateTime) end

---@param InFrameRate table
---@return integer Numerator
---@return integer Denominator
function unreal.math.BreakFrameRate(InFrameRate) end

---@param InFrameTime table
---@return table Frame
---@return table FrameRate
---@return number SubFrame
function unreal.math.BreakQualifiedFrameTime(InFrameTime) end

---@param InRandomStream table
---@return integer InitialSeed
function unreal.math.BreakRandomStream(InRandomStream) end

---A turn from its three angles, and the angles of a turn. Mind the order: Roll, Pitch, Yaw.
---@param InRot table
---@return number Roll
---@return number Pitch
---@return number Yaw
function unreal.math.BreakRotator(InRot) end

---@param InRot table
---@return table X
---@return table Y
---@return table Z
function unreal.math.BreakRotIntoAxes(InRot) end

---@param InTimespan table
---@return integer Days
---@return integer Hours
---@return integer Minutes
---@return integer Seconds
---@return integer Milliseconds
function unreal.math.BreakTimespan(InTimespan) end

---@param InTimespan table
---@return integer Days
---@return integer Hours
---@return integer Minutes
---@return integer Seconds
---@return integer FractionNano
function unreal.math.BreakTimespan2(InTimespan) end

---One from the three, and the three from one. The second gives a Rotator.
---@param InTransform table
---@return table Location
---@return table Rotation
---@return table Scale
function unreal.math.BreakTransform(InTransform) end

---`v.X, v.Y, v.Z`.
---@param InVec table
---@return number X
---@return number Y
---@return number Z
function unreal.math.BreakVector(InVec) end

---`v.X, v.Y, v.Z`.
---@param InVec table
---@return number X
---@return number Y
function unreal.math.BreakVector2D(InVec) end

---@param InVec table
---@return number X
---@return number Y
---@return number Z
---@return number W
function unreal.math.BreakVector4(InVec) end

---@param Current table
---@param target table
---@param DeltaTime number
---@param InterpSpeed number
---@return table
function unreal.math.CInterpTo(Current, target, DeltaTime, InterpSpeed) end

---Keeps a number between `Min` and `Max`.
---@param Value integer
---@param Min integer
---@param Max integer
---@return integer
function unreal.math.Clamp(Value, Min, Max) end

---Keeps an angle between two others, by the nearer one.
---@param AngleDegrees number
---@param MinAngleDegrees number
---@param MaxAngleDegrees number
---@return number
function unreal.math.ClampAngle(AngleDegrees, MinAngleDegrees, MaxAngleDegrees) end

---@param A table
---@param MinAxisVal number
---@param MaxAxisVal number
---@return table
function unreal.math.ClampAxes2D(A, MinAxisVal, MaxAxisVal) end

---@param Angle number
---@return number
function unreal.math.ClampAxis(Angle) end

---@param Value integer
---@param Min integer
---@param Max integer
---@return integer
function unreal.math.ClampInt64(Value, Min, Max) end

---@param A table
---@param Min number
---@param Max number
---@return table
function unreal.math.ClampVectorSize(A, Min, Max) end

---@param TestClass string
---@param ParentClass string
---@return boolean
function unreal.math.ClassIsChildOf(TestClass, ParentClass) end

---Both turns one after the other, first `A`, then `B`. Adding the angles is not the same.
---@param A table
---@param B table
---@return table
function unreal.math.ComposeRotators(A, B) end

---Both one after the other: what `A` is inside `B`. For a thing held by a hand, `A` is how it lies in the hand and `B` where the hand is.
---@param A table
---@param B table
---@return table
function unreal.math.ComposeTransforms(A, B) end

---Between kinds of numbers. A script needs none of them: a call takes the number and makes it fit.
---@param InBool boolean
---@return integer
function unreal.math.Conv_BoolToByte(InBool) end

---Between kinds of numbers. A script needs none of them: a call takes the number and makes it fit.
---@param InBool boolean
---@return number
function unreal.math.Conv_BoolToFloat(InBool) end

---Between kinds of numbers. A script needs none of them: a call takes the number and makes it fit.
---@param InBool boolean
---@return integer
function unreal.math.Conv_BoolToInt(InBool) end

---Between kinds of numbers. A script needs none of them: a call takes the number and makes it fit.
---@param InByte integer
---@return number
function unreal.math.Conv_ByteToFloat(InByte) end

---Between kinds of numbers. A script needs none of them: a call takes the number and makes it fit.
---@param InByte integer
---@return integer
function unreal.math.Conv_ByteToInt(InByte) end

---Between a LinearColor and the kind with whole numbers from 0 to 255 (`Color`). `InUseSRGB` true is what a screen shows.
---@param InColor table
---@return table
function unreal.math.Conv_ColorToLinearColor(InColor) end

---@param InFloat number
---@return table
function unreal.math.Conv_FloatToLinearColor(InFloat) end

---A table: `{ X = 1, Y = 2, Z = 3 }`.
---@param InFloat number
---@return table
function unreal.math.Conv_FloatToVector(InFloat) end

---@param inInt integer
---@return integer
function unreal.math.Conv_Int64ToByte(inInt) end

---@param inInt integer
---@return integer
function unreal.math.Conv_Int64ToInt(inInt) end

---@param InIntPoint table
---@return table
function unreal.math.Conv_IntPointToVector2D(InIntPoint) end

---Between kinds of numbers. A script needs none of them: a call takes the number and makes it fit.
---@param inInt integer
---@return boolean
function unreal.math.Conv_IntToBool(inInt) end

---Between kinds of numbers. A script needs none of them: a call takes the number and makes it fit.
---@param inInt integer
---@return integer
function unreal.math.Conv_IntToByte(inInt) end

---Between kinds of numbers. A script needs none of them: a call takes the number and makes it fit.
---@param inInt integer
---@return number
function unreal.math.Conv_IntToFloat(inInt) end

---@param inInt integer
---@return integer
function unreal.math.Conv_IntToInt64(inInt) end

---@param inInt integer
---@return table
function unreal.math.Conv_IntToIntVector(inInt) end

---@param InIntVector table
---@return table
function unreal.math.Conv_IntVectorToVector(InIntVector) end

---Between a LinearColor and the kind with whole numbers from 0 to 255 (`Color`). `InUseSRGB` true is what a screen shows.
---@param InLinearColor table
---@param InUseSRGB boolean
---@return table
function unreal.math.Conv_LinearColorToColor(InLinearColor, InUseSRGB) end

---A vector's three numbers as red, green and blue, and back.
---@param InLinearColor table
---@return table
function unreal.math.Conv_LinearColorToVector(InLinearColor) end

---@param InMatrix table
---@return table
function unreal.math.Conv_MatrixToRotator(InMatrix) end

---@param InMatrix table
---@return table
function unreal.math.Conv_MatrixToTransform(InMatrix) end

---@param InRotator table
---@return table
function unreal.math.Conv_RotatorToTransform(InRotator) end

---The direction a turn points to: its front.
---@param InRot table
---@return table
function unreal.math.Conv_RotatorToVector(InRot) end

---@param Transform table
---@return table
function unreal.math.Conv_TransformToMatrix(Transform) end

---@param InVector2D table
---@return table
function unreal.math.Conv_Vector2DToIntPoint(InVector2D) end

---@param InVector2D table
---@param Z number
---@return table
function unreal.math.Conv_Vector2DToVector(InVector2D, Z) end

---@param InVec table
---@return table
function unreal.math.Conv_Vector4ToQuaternion(InVec) end

---@param InVec table
---@return table
function unreal.math.Conv_Vector4ToRotator(InVec) end

---@param InVector4 table
---@return table
function unreal.math.Conv_Vector4ToVector(InVector4) end

---A vector's three numbers as red, green and blue, and back.
---@param InVec table
---@return table
function unreal.math.Conv_VectorToLinearColor(InVec) end

---@param InVec table
---@return table
function unreal.math.Conv_VectorToQuaternion(InVec) end

---The turn that points along a direction. Its Roll is 0.
---@param InVec table
---@return table
function unreal.math.Conv_VectorToRotator(InVec) end

---A transform at this place, not turned, in its normal size.
---@param InLocation table
---@return table
function unreal.math.Conv_VectorToTransform(InLocation) end

---@param InVector table
---@return table
function unreal.math.Conv_VectorToVector2D(InVector) end

---Unreal's inputs are the wrong way round here: it gives `ParentTransform`, seen from `Transform`. Take `MakeRelativeTransform`.
---@param Transform table
---@param ParentTransform table
---@return table
function unreal.math.ConvertTransformToRelative(Transform, ParentTransform) end

---With radians, as Lua's `math.sin` and the others.
---@param A number
---@return number
function unreal.math.Cos(A) end

---@param Yaw number
---@param Pitch number
---@param Length number
---@return table
function unreal.math.CreateVectorFromYawPitch(Yaw, Pitch, Length) end

---The cross product: the direction at a right angle to both. In 2D its sign tells whether `B` lies on one side of `A` or on the other.
---@param A table
---@param B table
---@return table
function unreal.math.Cross_VectorVector(A, B) end

---The cross product: the direction at a right angle to both. In 2D its sign tells whether `B` lies on one side of `A` or on the other.
---@param A table
---@param B table
---@return number
function unreal.math.CrossProduct2D(A, B) end

---@param IsoString string
---@return boolean
---@return table result
function unreal.math.DateTimeFromIsoString(IsoString) end

---@param DateTimeString string
---@return boolean
---@return table result
function unreal.math.DateTimeFromString(DateTimeString) end

---@return table
function unreal.math.DateTimeMaxValue() end

---@return table
function unreal.math.DateTimeMinValue() end

---@param Year integer
---@param Month integer
---@return integer
function unreal.math.DaysInMonth(Year, Month) end

---@param Year integer
---@return integer
function unreal.math.DaysInYear(Year) end

---The same with degrees.
---@param A number
---@return number
function unreal.math.DegAcos(A) end

---The same with degrees.
---@param A number
---@return number
function unreal.math.DegAsin(A) end

---The same with degrees.
---@param A number
---@return number
function unreal.math.DegAtan(A) end

---The same with degrees.
---@param Y number
---@param X number
---@return number
function unreal.math.DegAtan2(Y, X) end

---The same with degrees.
---@param A number
---@return number
function unreal.math.DegCos(A) end

---@param A number
---@return number
function unreal.math.DegreesToRadians(A) end

---The same with degrees.
---@param A number
---@return number
function unreal.math.DegSin(A) end

---The same with degrees.
---@param A number
---@return number
function unreal.math.DegTan(A) end

---@param v1 table
---@param v2 table
---@return number
function unreal.math.Distance2D(v1, v2) end

---@param v1 table
---@param v2 table
---@return number
function unreal.math.DistanceSquared2D(v1, v2) end

---`a // b`. Unreal rounds towards 0, Lua down: they differ below 0.
---@param A integer
---@param B integer
---@return integer
function unreal.math.Divide_ByteByte(A, B) end

---`a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0.
---@param A number
---@param B number
---@return number
function unreal.math.Divide_FloatFloat(A, B) end

---@param A integer
---@param B integer
---@return integer
function unreal.math.Divide_Int64Int64(A, B) end

---`a // b`. Unreal rounds towards 0, Lua down: they differ below 0.
---@param A integer
---@param B integer
---@return integer
function unreal.math.Divide_IntInt(A, B) end

---@param A table
---@param B integer
---@return table
function unreal.math.Divide_IntPointInt(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Divide_IntPointIntPoint(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Divide_LinearColorLinearColor(A, B) end

---@param A table
---@param Scalar number
---@return table
function unreal.math.Divide_TimespanFloat(A, Scalar) end

---The same with two numbers.
---@param A table
---@param B number
---@return table
function unreal.math.Divide_Vector2DFloat(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Divide_Vector2DVector2D(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Divide_Vector4Vector4(A, B) end

---Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`.
---@param A table
---@param B number
---@return table
function unreal.math.Divide_VectorFloat(A, B) end

---Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`.
---@param A table
---@param B integer
---@return table
function unreal.math.Divide_VectorInt(A, B) end

---Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`.
---@param A table
---@param B table
---@return table
function unreal.math.Divide_VectorVector(A, B) end

---The dot product. For two directions of length 1: 1 when they are the same, 0 at a right angle, -1 when they are opposite. `DegAcos` makes the angle of it.
---@param A table
---@param B table
---@return number
function unreal.math.Dot_VectorVector(A, B) end

---The dot product. For two directions of length 1: 1 when they are the same, 0 at a right angle, -1 when they are opposite. `DegAcos` makes the angle of it.
---@param A table
---@param B table
---@return number
function unreal.math.DotProduct2D(A, B) end

---@param CurrentSample number
---@param PreviousSample number
---@param MaxDistance number
---@param MinWeight number
---@param MaxWeight number
---@return number
function unreal.math.DynamicWeightedMovingAverage_Float(CurrentSample, PreviousSample, MaxDistance, MinWeight, MaxWeight) end

---@param CurrentSample table
---@param PreviousSample table
---@param MaxDistance number
---@param MinWeight number
---@param MaxWeight number
---@return table
function unreal.math.DynamicWeightedMovingAverage_FRotator(CurrentSample, PreviousSample, MaxDistance, MinWeight, MaxWeight) end

---@param CurrentSample table
---@param PreviousSample table
---@param MaxDistance number
---@param MinWeight number
---@param MaxWeight number
---@return table
function unreal.math.DynamicWeightedMovingAverage_FVector(CurrentSample, PreviousSample, MaxDistance, MinWeight, MaxWeight) end

---Like `Lerp`, but not evenly: `EasingFunc` gives the curve, such as `"SinusoidalInOut"`, `"EaseOut"` or `"ExpoIn"`. *In* starts slowly, *Out* ends slowly. `BlendExp` is how strong `"EaseIn"`, `"EaseOut"` and `"EaseInOut"` are (2 is usual); `Steps` counts only for `"Step"`.
---@param A number
---@param B number
---@param Alpha number
---@param EasingFunc EEasingFunc
---@param BlendExp number
---@param Steps integer
---@return number
function unreal.math.Ease(A, B, Alpha, EasingFunc, BlendExp, Steps) end

---@param A table
---@param B table
---@return boolean
function unreal.math.Equal_IntPointIntPoint(A, B) end

---`a == b`. Objects and classes are paths in a script, so this is a comparison of texts. A name has no case in Unreal, but has in Lua.
---@param A boolean
---@param B boolean
---@return boolean
function unreal.math.EqualEqual_BoolBool(A, B) end

---`a == b`. Objects and classes are paths in a script, so this is a comparison of texts. A name has no case in Unreal, but has in Lua.
---@param A integer
---@param B integer
---@return boolean
function unreal.math.EqualEqual_ByteByte(A, B) end

---`a == b`. Objects and classes are paths in a script, so this is a comparison of texts. A name has no case in Unreal, but has in Lua.
---@param A string
---@param B string
---@return boolean
function unreal.math.EqualEqual_ClassClass(A, B) end

---@param A table
---@param B table
---@return boolean
function unreal.math.EqualEqual_DateTimeDateTime(A, B) end

---`a == b`. Objects and classes are paths in a script, so this is a comparison of texts. A name has no case in Unreal, but has in Lua.
---@param A number
---@param B number
---@return boolean
function unreal.math.EqualEqual_FloatFloat(A, B) end

---@param A integer
---@param B integer
---@return boolean
function unreal.math.EqualEqual_Int64Int64(A, B) end

---`a == b`. Objects and classes are paths in a script, so this is a comparison of texts. A name has no case in Unreal, but has in Lua.
---@param A integer
---@param B integer
---@return boolean
function unreal.math.EqualEqual_IntInt(A, B) end

---@param A table
---@param B table
---@return boolean
function unreal.math.EqualEqual_LinearColorLinearColor(A, B) end

---@param A table
---@param B table
---@param Tolerance number
---@return boolean
function unreal.math.EqualEqual_MatrixMatrix(A, B, Tolerance) end

---`a == b`. Objects and classes are paths in a script, so this is a comparison of texts. A name has no case in Unreal, but has in Lua.
---@param A string
---@param B string
---@return boolean
function unreal.math.EqualEqual_NameName(A, B) end

---`a == b`. Objects and classes are paths in a script, so this is a comparison of texts. A name has no case in Unreal, but has in Lua.
---@param A string
---@param B string
---@return boolean
function unreal.math.EqualEqual_ObjectObject(A, B) end

---@param A table
---@param B table
---@param Tolerance number
---@return boolean
function unreal.math.EqualEqual_QuatQuat(A, B, Tolerance) end

---Whether two are the same but for a small difference, `ErrorTolerance`.
---@param A table
---@param B table
---@param ErrorTolerance number
---@return boolean
function unreal.math.EqualEqual_RotatorRotator(A, B, ErrorTolerance) end

---@param A table
---@param B table
---@return boolean
function unreal.math.EqualEqual_TimespanTimespan(A, B) end

---Whether two are the same to the last digit.
---@param A table
---@param B table
---@return boolean
function unreal.math.EqualEqual_TransformTransform(A, B) end

---Whether two are the same but for a small difference, `ErrorTolerance`.
---@param A table
---@param B table
---@param ErrorTolerance number
---@return boolean
function unreal.math.EqualEqual_Vector2DVector2D(A, B, ErrorTolerance) end

---@param A table
---@param B table
---@param ErrorTolerance number
---@return boolean
function unreal.math.EqualEqual_Vector4Vector4(A, B, ErrorTolerance) end

---Whether two are the same but for a small difference, `ErrorTolerance`.
---@param A table
---@param B table
---@param ErrorTolerance number
---@return boolean
function unreal.math.EqualEqual_VectorVector(A, B, ErrorTolerance) end

---@param A table
---@param B table
---@return boolean
function unreal.math.EqualExactly_Vector2DVector2D(A, B) end

---@param A table
---@param B table
---@return boolean
function unreal.math.EqualExactly_Vector4Vector4(A, B) end

---Whether two are the same to the last digit.
---@param A table
---@param B table
---@return boolean
function unreal.math.EqualExactly_VectorVector(A, B) end

---@param A number
---@return number
function unreal.math.Exp(A) end

---The next whole number down, or up: Lua's `math.floor` and `math.ceil`.
---@param A number
---@return integer
function unreal.math.FCeil(A) end

---@param A number
---@return integer
function unreal.math.FCeil64(A) end

---Keeps a number between `Min` and `Max`.
---@param Value number
---@param Min number
---@param Max number
---@return number
function unreal.math.FClamp(Value, Min, Max) end

---The next whole number down, or up: Lua's `math.floor` and `math.ceil`.
---@param A number
---@return integer
function unreal.math.FFloor(A) end

---@param A number
---@return integer
function unreal.math.FFloor64(A) end

---@param Point table
---@param LineOrigin table
---@param LineDirection table
---@return table
function unreal.math.FindClosestPointOnLine(Point, LineOrigin, LineDirection) end

---@param Point table
---@param SegmentStart table
---@param SegmentEnd table
---@return table
function unreal.math.FindClosestPointOnSegment(Point, SegmentStart, SegmentEnd) end

---The turn with which something at `Start` looks at `target`.
---@param Start table
---@param target table
---@return table
function unreal.math.FindLookAtRotation(Start, target) end

---@param Segment1Start table
---@param Segment1End table
---@param Segment2Start table
---@param Segment2End table
---@return table Segment1Point
---@return table Segment2Point
function unreal.math.FindNearestPointsOnLineSegments(Segment1Start, Segment1End, Segment2Start, Segment2End) end

---`Ease` with `"EaseInOut"`.
---@param A number
---@param B number
---@param Alpha number
---@param Exponent number
---@return number
function unreal.math.FInterpEaseInOut(A, B, Alpha, Exponent) end

---Goes from `Current` towards `target`: fast while far away, slower as it comes near. `InterpSpeed` 5 is nearly there after a second, 10 after half of one. 0 jumps to the target.
---@param Current number
---@param target number
---@param DeltaTime number
---@param InterpSpeed number
---@return number
function unreal.math.FInterpTo(Current, target, DeltaTime, InterpSpeed) end

---The same at an even pace: `InterpSpeed` is how much it moves in a second, in units or degrees.
---@param Current number
---@param target number
---@param DeltaTime number
---@param InterpSpeed number
---@return number
function unreal.math.FInterpTo_Constant(Current, target, DeltaTime, InterpSpeed) end

---@param InCurrent number
---@param InDesired number
---@param InDeltaRate number
---@return number
function unreal.math.FixedTurn(InCurrent, InDesired, InDeltaRate) end

---@param Current number
---@param target number
---@param SpringState table
---@param Stiffness number
---@param CriticalDampingFactor number
---@param DeltaTime number
---@param Mass number
---@return number
---@return table SpringState
function unreal.math.FloatSpringInterp(Current, target, SpringState, Stiffness, CriticalDampingFactor, DeltaTime, Mass) end

---The larger or the smaller one: Lua's `math.max` and `math.min`.
---@param A number
---@param B number
---@return number
function unreal.math.FMax(A, B) end

---The larger or the smaller one: Lua's `math.max` and `math.min`.
---@param A number
---@param B number
---@return number
function unreal.math.FMin(A, B) end

---How often one number goes into the other, and what is left.
---@param Dividend number
---@param Divisor number
---@return integer
---@return number Remainder
function unreal.math.FMod(Dividend, Divisor) end

---@param A number
---@return number
function unreal.math.Fraction(A) end

---@param Days number
---@return table
function unreal.math.FromDays(Days) end

---@param Hours number
---@return table
function unreal.math.FromHours(Hours) end

---@param Milliseconds number
---@return table
function unreal.math.FromMilliseconds(Milliseconds) end

---@param Minutes number
---@return table
function unreal.math.FromMinutes(Minutes) end

---@param Seconds number
---@return table
function unreal.math.FromSeconds(Seconds) end

---Drops what is behind the point: -1.6 becomes -1.
---@param A number
---@return integer
function unreal.math.FTrunc(A) end

---@param A number
---@return integer
function unreal.math.FTrunc64(A) end

---@param InVector table
---@return table
function unreal.math.FTruncVector(InVector) end

---@param Value number
---@param Min number
---@param Max number
---@return number
function unreal.math.FWrap(Value, Min, Max) end

---@param A table
---@return table
function unreal.math.GetAbs2D(A) end

---@param A table
---@return number
function unreal.math.GetAbsMax2D(A) end

---All three at once: front, right, up.
---@param A table
---@return table X
---@return table Y
---@return table Z
function unreal.math.GetAxes(A) end

---@param InDirection table
---@param ReferenceFrame table
---@return number Azimuth
---@return number Elevation
function unreal.math.GetAzimuthAndElevation(InDirection, ReferenceFrame) end

---@param A table
---@return table
function unreal.math.GetDate(A) end

---@param A table
---@return integer
function unreal.math.GetDay(A) end

---@param A table
---@return integer
function unreal.math.GetDayOfYear(A) end

---@param A table
---@return integer
function unreal.math.GetDays(A) end

---@param From table
---@param To table
---@return table
function unreal.math.GetDirectionUnitVector(From, To) end

---@param A table
---@return table
function unreal.math.GetDuration(A) end

---The direction a turn points to: its front.
---@param InRot table
---@return table
function unreal.math.GetForwardVector(InRot) end

---@param A table
---@return integer
function unreal.math.GetHour(A) end

---@param A table
---@return integer
function unreal.math.GetHour12(A) end

---@param A table
---@return integer
function unreal.math.GetHours(A) end

---@param A table
---@return number
function unreal.math.GetMax2D(A) end

---The largest or smallest of the three numbers.
---@param A table
---@return number
function unreal.math.GetMaxElement(A) end

---@param A table
---@return integer
function unreal.math.GetMillisecond(A) end

---@param A table
---@return integer
function unreal.math.GetMilliseconds(A) end

---@param A table
---@return number
function unreal.math.GetMin2D(A) end

---The largest or smallest of the three numbers.
---@param A table
---@return number
function unreal.math.GetMinElement(A) end

---@param A table
---@return integer
function unreal.math.GetMinute(A) end

---@param A table
---@return integer
function unreal.math.GetMinutes(A) end

---@param A table
---@return integer
function unreal.math.GetMonth(A) end

---Lua's `math.pi`.
---@return number
function unreal.math.GetPI() end

---@param Point table
---@param LineOrigin table
---@param LineDirection table
---@return number
function unreal.math.GetPointDistanceToLine(Point, LineOrigin, LineDirection) end

---@param Point table
---@param SegmentStart table
---@param SegmentEnd table
---@return number
function unreal.math.GetPointDistanceToSegment(Point, SegmentStart, SegmentEnd) end

---@param Direction table
---@param SurfaceNormal table
---@return table
function unreal.math.GetReflectionVector(Direction, SurfaceNormal) end

---The right side and the top of a turn.
---@param InRot table
---@return table
function unreal.math.GetRightVector(InRot) end

---@param A table
---@param AngleDeg number
---@return table
function unreal.math.GetRotated2D(A, AngleDeg) end

---@param A table
---@return integer
function unreal.math.GetSecond(A) end

---@param A table
---@return integer
function unreal.math.GetSeconds(A) end

---@param MyRightYAxis table
---@param FloorNormal table
---@param UpVector table
---@return number OutSlopePitchDegreeAngle
---@return number OutSlopeRollDegreeAngle
function unreal.math.GetSlopeDegreeAngles(MyRightYAxis, FloorNormal, UpVector) end

---@return number
function unreal.math.GetTAU() end

---@param A table
---@return table
function unreal.math.GetTimeOfDay(A) end

---@param A table
---@return number
function unreal.math.GetTotalDays(A) end

---@param A table
---@return number
function unreal.math.GetTotalHours(A) end

---@param A table
---@return number
function unreal.math.GetTotalMilliseconds(A) end

---@param A table
---@return number
function unreal.math.GetTotalMinutes(A) end

---A length of time in seconds.
---@param A table
---@return number
function unreal.math.GetTotalSeconds(A) end

---The right side and the top of a turn.
---@param InRot table
---@return table
function unreal.math.GetUpVector(InRot) end

---@param Vectors table[]
---@return table
function unreal.math.GetVectorArrayAverage(Vectors) end

---@param InVec table
---@return number Yaw
---@return number Pitch
function unreal.math.GetYawPitchFromVector(InVec) end

---@param A table
---@return integer
function unreal.math.GetYear(A) end

---`a < b`, `a <= b`, `a > b`, `a >= b`.
---@param A integer
---@param B integer
---@return boolean
function unreal.math.Greater_ByteByte(A, B) end

---Whether `A` is later than `B`.
---@param A table
---@param B table
---@return boolean
function unreal.math.Greater_DateTimeDateTime(A, B) end

---`a < b`, `a <= b`, `a > b`, `a >= b`.
---@param A number
---@param B number
---@return boolean
function unreal.math.Greater_FloatFloat(A, B) end

---@param A integer
---@param B integer
---@return boolean
function unreal.math.Greater_Int64Int64(A, B) end

---`a < b`, `a <= b`, `a > b`, `a >= b`.
---@param A integer
---@param B integer
---@return boolean
function unreal.math.Greater_IntInt(A, B) end

---@param A table
---@param B table
---@return boolean
function unreal.math.Greater_TimespanTimespan(A, B) end

---`a < b`, `a <= b`, `a > b`, `a >= b`.
---@param A integer
---@param B integer
---@return boolean
function unreal.math.GreaterEqual_ByteByte(A, B) end

---@param A table
---@param B table
---@return boolean
function unreal.math.GreaterEqual_DateTimeDateTime(A, B) end

---`a < b`, `a <= b`, `a > b`, `a >= b`.
---@param A number
---@param B number
---@return boolean
function unreal.math.GreaterEqual_FloatFloat(A, B) end

---@param A integer
---@param B integer
---@return boolean
function unreal.math.GreaterEqual_Int64Int64(A, B) end

---`a < b`, `a <= b`, `a > b`, `a >= b`.
---@param A integer
---@param B integer
---@return boolean
function unreal.math.GreaterEqual_IntInt(A, B) end

---@param A table
---@param B table
---@return boolean
function unreal.math.GreaterEqual_TimespanTimespan(A, B) end

---Turns a vector: `{ X = 100 }` becomes 100 to the front of that turn.
---@param A table
---@param B table
---@return table
function unreal.math.GreaterGreater_VectorRotator(A, B) end

---@param Location number
---@param GridSize number
---@return number
function unreal.math.GridSnap_Float(Location, GridSize) end

---A colour by hue (0 to 360), saturation and brightness.
---@param H number
---@param S number
---@param V number
---@param A number
---@return table
function unreal.math.HSVToRGB(H, S, V, A) end

---@param HSV table
---@return table RGB
function unreal.math.HSVToRGB_Vector(HSV) end

---@param HSV table
---@return table
function unreal.math.HSVToRGBLinear(HSV) end

---@param Width number
---@param Height number
---@return number
function unreal.math.Hypotenuse(Width, Height) end

---Whether a number lies between two others. The last two inputs say whether the ends count.
---@param Value number
---@param Min number
---@param Max number
---@param InclusiveMin boolean
---@param InclusiveMax boolean
---@return boolean
function unreal.math.InRange_FloatFloat(Value, Min, Max, InclusiveMin, InclusiveMax) end

---@param Value integer
---@param Min integer
---@param Max integer
---@param InclusiveMin boolean
---@param InclusiveMax boolean
---@return boolean
function unreal.math.InRange_Int64Int64(Value, Min, Max, InclusiveMin, InclusiveMax) end

---Whether a number lies between two others. The last two inputs say whether the ends count.
---@param Value integer
---@param Min integer
---@param Max integer
---@param InclusiveMin boolean
---@param InclusiveMax boolean
---@return boolean
function unreal.math.InRange_IntInt(Value, Min, Max, InclusiveMin, InclusiveMax) end

---@return table
function unreal.math.IntPoint_Down() end

---@return table
function unreal.math.IntPoint_Left() end

---@return table
function unreal.math.IntPoint_One() end

---@return table
function unreal.math.IntPoint_Right() end

---@return table
function unreal.math.IntPoint_Up() end

---@return table
function unreal.math.IntPoint_Zero() end

---A place or a direction of the world, from something's point of view: `Y` above 0 is to its right.
---@param T table
---@param Direction table
---@return table
function unreal.math.InverseTransformDirection(T, Direction) end

---A place or a direction of the world, from something's point of view: `Y` above 0 is to its right.
---@param T table
---@param Location table
---@return table
function unreal.math.InverseTransformLocation(T, Location) end

---@param T table
---@param Rotation table
---@return table
function unreal.math.InverseTransformRotation(T, Rotation) end

---The transform that undoes this one.
---@param T table
---@return table
function unreal.math.InvertTransform(T) end

---@param A table
---@return boolean
function unreal.math.IsAfternoon(A) end

---@param Year integer
---@return boolean
function unreal.math.IsLeapYear(Year) end

---@param A table
---@return boolean
function unreal.math.IsMorning(A) end

---@param A table
---@param Tolerance number
---@return boolean
function unreal.math.IsNearlyZero2D(A, Tolerance) end

---@param Point table
---@param BoxOrigin table
---@param BoxExtent table
---@return boolean
function unreal.math.IsPointInBox(Point, BoxOrigin, BoxExtent) end

---Whether a place is inside a box that stands somewhere, turned. `BoxExtent` is half its size.
---@param Point table
---@param BoxWorldTransform table
---@param BoxExtent table
---@return boolean
function unreal.math.IsPointInBoxWithTransform(Point, BoxWorldTransform, BoxExtent) end

---@param A table
---@return boolean
function unreal.math.IsZero2D(A) end

---The mix of `A` and `B`: `Alpha` 0 is all `A`, 0.5 the middle, 1 all `B`.
---@param A number
---@param B number
---@param Alpha number
---@return number
function unreal.math.Lerp(A, B, Alpha) end

---`a < b`, `a <= b`, `a > b`, `a >= b`.
---@param A integer
---@param B integer
---@return boolean
function unreal.math.Less_ByteByte(A, B) end

---@param A table
---@param B table
---@return boolean
function unreal.math.Less_DateTimeDateTime(A, B) end

---`a < b`, `a <= b`, `a > b`, `a >= b`.
---@param A number
---@param B number
---@return boolean
function unreal.math.Less_FloatFloat(A, B) end

---@param A integer
---@param B integer
---@return boolean
function unreal.math.Less_Int64Int64(A, B) end

---`a < b`, `a <= b`, `a > b`, `a >= b`.
---@param A integer
---@param B integer
---@return boolean
function unreal.math.Less_IntInt(A, B) end

---@param A table
---@param B table
---@return boolean
function unreal.math.Less_TimespanTimespan(A, B) end

---`a < b`, `a <= b`, `a > b`, `a >= b`.
---@param A integer
---@param B integer
---@return boolean
function unreal.math.LessEqual_ByteByte(A, B) end

---@param A table
---@param B table
---@return boolean
function unreal.math.LessEqual_DateTimeDateTime(A, B) end

---`a < b`, `a <= b`, `a > b`, `a >= b`.
---@param A number
---@param B number
---@return boolean
function unreal.math.LessEqual_FloatFloat(A, B) end

---@param A integer
---@param B integer
---@return boolean
function unreal.math.LessEqual_Int64Int64(A, B) end

---`a < b`, `a <= b`, `a > b`, `a >= b`.
---@param A integer
---@param B integer
---@return boolean
function unreal.math.LessEqual_IntInt(A, B) end

---@param A table
---@param B table
---@return boolean
function unreal.math.LessEqual_TimespanTimespan(A, B) end

---Turns it back: what is the vector, seen from something with that turn?
---@param A table
---@param B table
---@return table
function unreal.math.LessLess_VectorRotator(A, B) end

---@return table
function unreal.math.LinearColor_Black() end

---@return table
function unreal.math.LinearColor_Blue() end

---@param InColor table
---@param InDesaturation number
---@return table
function unreal.math.LinearColor_Desaturated(InColor, InDesaturation) end

---@param C1 table
---@param C2 table
---@return number
function unreal.math.LinearColor_Distance(C1, C2) end

---@param InColor table
---@return number
function unreal.math.LinearColor_GetLuminance(InColor) end

---@param InColor table
---@return number
function unreal.math.LinearColor_GetMax(InColor) end

---@param InColor table
---@return number
function unreal.math.LinearColor_GetMin(InColor) end

---@return table
function unreal.math.LinearColor_Gray() end

---@return table
function unreal.math.LinearColor_Green() end

---@param A table
---@param B table
---@param Tolerance number
---@return boolean
function unreal.math.LinearColor_IsNearEqual(A, B, Tolerance) end

---@param InColor table
---@return table
function unreal.math.LinearColor_Quantize(InColor) end

---@param InColor table
---@return table
function unreal.math.LinearColor_QuantizeRound(InColor) end

---@return table
function unreal.math.LinearColor_Red() end

---@param InOutColor table
---@param InColor table
---@return table InOutColor
function unreal.math.LinearColor_Set(InOutColor, InColor) end

---@param InOutColor table
---@param H number
---@param S number
---@param V number
---@param A number
---@return table InOutColor
function unreal.math.LinearColor_SetFromHSV(InOutColor, H, S, V, A) end

---@param InOutColor table
---@param InColor table
---@return table InOutColor
function unreal.math.LinearColor_SetFromPow22(InOutColor, InColor) end

---@param InOutColor table
---@param InSRGB table
---@return table InOutColor
function unreal.math.LinearColor_SetFromSRGB(InOutColor, InSRGB) end

---@param InOutColor table
---@return table InOutColor
function unreal.math.LinearColor_SetRandomHue(InOutColor) end

---@param InOutColor table
---@param R number
---@param G number
---@param B number
---@param A number
---@return table InOutColor
function unreal.math.LinearColor_SetRGBA(InOutColor, R, G, B, A) end

---@param InOutColor table
---@param InTemperature number
---@return table InOutColor
function unreal.math.LinearColor_SetTemperature(InOutColor, InTemperature) end

---@param InColor table
---@param InOpacity number
---@return table
function unreal.math.LinearColor_ToNewOpacity(InColor, InOpacity) end

---@param InLinearColor table
---@return table
function unreal.math.LinearColor_ToRGBE(InLinearColor) end

---@return table
function unreal.math.LinearColor_Transparent() end

---@return table
function unreal.math.LinearColor_White() end

---@return table
function unreal.math.LinearColor_Yellow() end

---The mix of `A` and `B`: `Alpha` 0 is all `A`, 0.5 the middle, 1 all `B`.
---@param A table
---@param B table
---@param Alpha number
---@return table
function unreal.math.LinearColorLerp(A, B, Alpha) end

---@param A table
---@param B table
---@param Alpha number
---@return table
function unreal.math.LinearColorLerpUsingHSV(A, B, Alpha) end

---@param LineStart table
---@param LineEnd table
---@param APlane table
---@return boolean
---@return number T
---@return table Intersection
function unreal.math.LinePlaneIntersection(LineStart, LineEnd, APlane) end

---Whether a line meets a plane, how far along the line (0 to 1), and where.
---@param LineStart table
---@param LineEnd table
---@param PlaneOrigin table
---@param PlaneNormal table
---@return boolean
---@return number T
---@return table Intersection
function unreal.math.LinePlaneIntersection_OriginNormal(LineStart, LineEnd, PlaneOrigin, PlaneNormal) end

---@param A number
---@param Base number
---@return number
function unreal.math.Log(A, Base) end

---@param A number
---@return number
function unreal.math.Loge(A) end

---A box by its lowest and its highest corner: `{ Min = …, Max = …, IsValid = 1 }`.
---@param Min table
---@param Max table
---@return table
function unreal.math.MakeBox(Min, Max) end

---@param Min table
---@param Max table
---@return table
function unreal.math.MakeBox2D(Min, Max) end

---A colour from red, green, blue and alpha, and back.
---@param R number
---@param G number
---@param B number
---@param A number
---@return table
function unreal.math.MakeColor(R, G, B, A) end

---@param Year integer
---@param Month integer
---@param Day integer
---@param Hour integer
---@param Minute integer
---@param second integer
---@param Millisecond integer
---@return table
function unreal.math.MakeDateTime(Year, Month, Day, Hour, Minute, second, Millisecond) end

---@param Numerator integer
---@param Denominator integer
---@return table
function unreal.math.MakeFrameRate(Numerator, Denominator) end

---@param Point table
---@param Normal table
---@return table
function unreal.math.MakePlaneFromPointAndNormal(Point, Normal) end

---@param InCurrentTime number
---@param InPulsesPerSecond number
---@param InPhase number
---@return number
function unreal.math.MakePulsatingValue(InCurrentTime, InPulsesPerSecond, InPhase) end

---@param Frame table
---@param FrameRate table
---@param SubFrame number
---@return table
function unreal.math.MakeQualifiedFrameTime(Frame, FrameRate, SubFrame) end

---Numbers that come in the same order each time, by a starting number. A script keeps no stream: each call would start again from the one it is given.
---@param InitialSeed integer
---@return table
function unreal.math.MakeRandomStream(InitialSeed) end

---The other way round: `A`, seen from `RelativeTo`.
---@param A table
---@param RelativeTo table
---@return table
function unreal.math.MakeRelativeTransform(A, RelativeTo) end

---The turn by all three.
---@param Forward table
---@param Right table
---@param Up table
---@return table
function unreal.math.MakeRotationFromAxes(Forward, Right, Up) end

---A turn from its three angles, and the angles of a turn. Mind the order: Roll, Pitch, Yaw.
---@param Roll number
---@param Pitch number
---@param Yaw number
---@return table
function unreal.math.MakeRotator(Roll, Pitch, Yaw) end

---@param X table
---@return table
function unreal.math.MakeRotFromX(X) end

---The turn of a thing by two of its directions: X is its front, Y its right, Z its top. The first one is kept exactly, the second as well as it can be. To stand something on a slope, take `MakeRotFromZX(slope, front)`.
---@param X table
---@param Y table
---@return table
function unreal.math.MakeRotFromXY(X, Y) end

---The turn of a thing by two of its directions: X is its front, Y its right, Z its top. The first one is kept exactly, the second as well as it can be. To stand something on a slope, take `MakeRotFromZX(slope, front)`.
---@param X table
---@param Z table
---@return table
function unreal.math.MakeRotFromXZ(X, Z) end

---@param Y table
---@return table
function unreal.math.MakeRotFromY(Y) end

---The turn of a thing by two of its directions: X is its front, Y its right, Z its top. The first one is kept exactly, the second as well as it can be. To stand something on a slope, take `MakeRotFromZX(slope, front)`.
---@param Y table
---@param X table
---@return table
function unreal.math.MakeRotFromYX(Y, X) end

---The turn of a thing by two of its directions: X is its front, Y its right, Z its top. The first one is kept exactly, the second as well as it can be. To stand something on a slope, take `MakeRotFromZX(slope, front)`.
---@param Y table
---@param Z table
---@return table
function unreal.math.MakeRotFromYZ(Y, Z) end

---The turn whose top points this way. Where its front points is not said.
---@param Z table
---@return table
function unreal.math.MakeRotFromZ(Z) end

---The turn of a thing by two of its directions: X is its front, Y its right, Z its top. The first one is kept exactly, the second as well as it can be. To stand something on a slope, take `MakeRotFromZX(slope, front)`.
---@param Z table
---@param X table
---@return table
function unreal.math.MakeRotFromZX(Z, X) end

---The turn of a thing by two of its directions: X is its front, Y its right, Z its top. The first one is kept exactly, the second as well as it can be. To stand something on a slope, take `MakeRotFromZX(slope, front)`.
---@param Z table
---@param Y table
---@return table
function unreal.math.MakeRotFromZY(Z, Y) end

---@param Days integer
---@param Hours integer
---@param Minutes integer
---@param Seconds integer
---@param Milliseconds integer
---@return table
function unreal.math.MakeTimespan(Days, Hours, Minutes, Seconds, Milliseconds) end

---@param Days integer
---@param Hours integer
---@param Minutes integer
---@param Seconds integer
---@param FractionNano integer
---@return table
function unreal.math.MakeTimespan2(Days, Hours, Minutes, Seconds, FractionNano) end

---One from the three, and the three from one. The second gives a Rotator.
---@param Location table
---@param Rotation table
---@param Scale table
---@return table
function unreal.math.MakeTransform(Location, Rotation, Scale) end

---A table: `{ X = 1, Y = 2, Z = 3 }`.
---@param X number
---@param Y number
---@param Z number
---@return table
function unreal.math.MakeVector(X, Y, Z) end

---A table: `{ X = 1, Y = 2, Z = 3 }`.
---@param X number
---@param Y number
---@return table
function unreal.math.MakeVector2D(X, Y) end

---A table: `{ X = 1, Y = 2, Z = 3 }`.
---@param X number
---@param Y number
---@param Z number
---@param W number
---@return table
function unreal.math.MakeVector4(X, Y, Z, W) end

---Where `Value` lies between `InRangeA` and `InRangeB`, laid on the range from `OutRangeA` to `OutRangeB`: `MapRangeClamped(5, 0, 10, 0, 1)` is 0.5. What lies outside gives the nearer end.
---@param Value number
---@param InRangeA number
---@param InRangeB number
---@param OutRangeA number
---@param OutRangeB number
---@return number
function unreal.math.MapRangeClamped(Value, InRangeA, InRangeB, OutRangeA, OutRangeB) end

---The same, but a value outside goes on in a straight line.
---@param Value number
---@param InRangeA number
---@param InRangeB number
---@param OutRangeA number
---@param OutRangeB number
---@return number
function unreal.math.MapRangeUnclamped(Value, InRangeA, InRangeB, OutRangeA, OutRangeB) end

---@param M table
---@param Scale number
---@return table
function unreal.math.Matrix_ApplyScale(M, Scale) end

---@param M table
---@param Translation table
---@return table
function unreal.math.Matrix_ConcatenateTranslation(M, Translation) end

---@param M table
---@return boolean
function unreal.math.Matrix_ContainsNaN(M) end

---@param M table
---@param Column EMatrixColumns
---@return table
function unreal.math.Matrix_GetColumn(M, Column) end

---@param M table
---@return number
function unreal.math.Matrix_GetDeterminant(M) end

---@param M table
---@return boolean
---@return table OutPlane
function unreal.math.Matrix_GetFrustumBottomPlane(M) end

---@param M table
---@return boolean
---@return table OutPlane
function unreal.math.Matrix_GetFrustumFarPlane(M) end

---@param M table
---@return boolean
---@return table OutPlane
function unreal.math.Matrix_GetFrustumLeftPlane(M) end

---@param M table
---@return boolean
---@return table OutPlane
function unreal.math.Matrix_GetFrustumNearPlane(M) end

---@param M table
---@return boolean
---@return table OutPlane
function unreal.math.Matrix_GetFrustumRightPlane(M) end

---@param M table
---@return boolean
---@return table OutPlane
function unreal.math.Matrix_GetFrustumTopPlane(M) end

---@param M table
---@return table
function unreal.math.Matrix_GetInverse(M) end

---@param M table
---@param Tolerance number
---@return table
function unreal.math.Matrix_GetMatrixWithoutScale(M, Tolerance) end

---@param M table
---@return number
function unreal.math.Matrix_GetMaximumAxisScale(M) end

---@param InMatrix table
---@return table
function unreal.math.Matrix_GetOrigin(InMatrix) end

---@param M table
---@return table
function unreal.math.Matrix_GetRotator(M) end

---@param M table
---@return number
function unreal.math.Matrix_GetRotDeterminant(M) end

---@param M table
---@return table X
---@return table Y
---@return table Z
function unreal.math.Matrix_GetScaledAxes(M) end

---@param M table
---@param Axis EAxis
---@return table
function unreal.math.Matrix_GetScaledAxis(M, Axis) end

---@param M table
---@param Tolerance number
---@return table
function unreal.math.Matrix_GetScaleVector(M, Tolerance) end

---@param M table
---@return table
function unreal.math.Matrix_GetTransposeAdjoint(M) end

---@param M table
---@return table
function unreal.math.Matrix_GetTransposed(M) end

---@param M table
---@return table X
---@return table Y
---@return table Z
function unreal.math.Matrix_GetUnitAxes(M) end

---@param M table
---@param Axis EAxis
---@return table
function unreal.math.Matrix_GetUnitAxis(M, Axis) end

---@return table
function unreal.math.Matrix_Identity() end

---@param M table
---@param V table
---@return table
function unreal.math.Matrix_InverseTransformPosition(M, V) end

---@param M table
---@param V table
---@return table
function unreal.math.Matrix_InverseTransformVector(M, V) end

---@param M table
---@param MirrorAxis EAxis
---@param FlipAxis EAxis
---@return table
function unreal.math.Matrix_Mirror(M, MirrorAxis, FlipAxis) end

---@param M table
---@param Tolerance number
---@return table M
function unreal.math.Matrix_RemoveScaling(M, Tolerance) end

---@param M table
---@return table
function unreal.math.Matrix_RemoveTranslation(M) end

---@param M table
---@param Scale3D table
---@return table
function unreal.math.Matrix_ScaleTranslation(M, Scale3D) end

---@param M table
---@param Axis EAxis
---@param AxisVector table
---@return table M
function unreal.math.Matrix_SetAxis(M, Axis, AxisVector) end

---@param M table
---@param Column EMatrixColumns
---@param Value table
---@return table M
function unreal.math.Matrix_SetColumn(M, Column, Value) end

---@param M table
---@param NewOrigin table
---@return table M
function unreal.math.Matrix_SetOrigin(M, NewOrigin) end

---@param M table
---@return table
function unreal.math.Matrix_ToQuat(M) end

---@param M table
---@param V table
---@return table
function unreal.math.Matrix_TransformPosition(M, V) end

---@param M table
---@param V table
---@return table
function unreal.math.Matrix_TransformVector(M, V) end

---@param M table
---@param V table
---@return table
function unreal.math.Matrix_TransformVector4(M, V) end

---The larger or the smaller one: Lua's `math.max` and `math.min`.
---@param A integer
---@param B integer
---@return integer
function unreal.math.Max(A, B) end

---@param A integer
---@param B integer
---@return integer
function unreal.math.MaxInt64(A, B) end

---@param ByteArray integer[]
---@return integer IndexOfMaxValue
---@return integer MaxValue
function unreal.math.MaxOfByteArray(ByteArray) end

---The place of the largest or smallest number in a list, counted from 0, and the number.
---@param FloatArray number[]
---@return integer IndexOfMaxValue
---@return number MaxValue
function unreal.math.MaxOfFloatArray(FloatArray) end

---@param IntArray integer[]
---@return integer IndexOfMaxValue
---@return integer MaxValue
function unreal.math.MaxOfIntArray(IntArray) end

---The larger or the smaller one: Lua's `math.max` and `math.min`.
---@param A integer
---@param B integer
---@return integer
function unreal.math.Min(A, B) end

---@param InVerts table[]
---@param SampleSurfaceNormal table
---@param bDebugDraw boolean
---@return table OutRectCenter
---@return table OutRectRotation
---@return number OutSideLengthX
---@return number OutSideLengthY
function unreal.math.MinimumAreaRectangle(InVerts, SampleSurfaceNormal, bDebugDraw) end

---@param A integer
---@param B integer
---@return integer
function unreal.math.MinInt64(A, B) end

---@param ByteArray integer[]
---@return integer IndexOfMinValue
---@return integer MinValue
function unreal.math.MinOfByteArray(ByteArray) end

---The place of the largest or smallest number in a list, counted from 0, and the number.
---@param FloatArray number[]
---@return integer IndexOfMinValue
---@return number MinValue
function unreal.math.MinOfFloatArray(FloatArray) end

---The place of the largest or smallest number in a list, counted from 0, and the number.
---@param IntArray integer[]
---@return integer IndexOfMinValue
---@return integer MinValue
function unreal.math.MinOfIntArray(IntArray) end

---@param InVect table
---@param InNormal table
---@return table
function unreal.math.MirrorVectorByNormal(InVect, InNormal) end

---@param A integer
---@param B integer
---@return integer
function unreal.math.Multiply_ByteByte(A, B) end

---`a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0.
---@param A number
---@param B number
---@return number
function unreal.math.Multiply_FloatFloat(A, B) end

---@param A integer
---@param B integer
---@return integer
function unreal.math.Multiply_Int64Int64(A, B) end

---`a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0.
---@param A integer
---@param B number
---@return number
function unreal.math.Multiply_IntFloat(A, B) end

---`a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0.
---@param A integer
---@param B integer
---@return integer
function unreal.math.Multiply_IntInt(A, B) end

---@param A table
---@param B integer
---@return table
function unreal.math.Multiply_IntPointInt(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Multiply_IntPointIntPoint(A, B) end

---Each part by itself.
---@param A table
---@param B number
---@return table
function unreal.math.Multiply_LinearColorFloat(A, B) end

---Each part by itself.
---@param A table
---@param B table
---@return table
function unreal.math.Multiply_LinearColorLinearColor(A, B) end

---@param A table
---@param B number
---@return table
function unreal.math.Multiply_MatrixFloat(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Multiply_MatrixMatrix(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Multiply_QuatQuat(A, B) end

---The turn with its three angles multiplied.
---@param A table
---@param B number
---@return table
function unreal.math.Multiply_RotatorFloat(A, B) end

---@param A table
---@param B integer
---@return table
function unreal.math.Multiply_RotatorInt(A, B) end

---@param A table
---@param Scalar number
---@return table
function unreal.math.Multiply_TimespanFloat(A, Scalar) end

---The same with two numbers.
---@param A table
---@param B number
---@return table
function unreal.math.Multiply_Vector2DFloat(A, B) end

---The same with two numbers.
---@param A table
---@param B table
---@return table
function unreal.math.Multiply_Vector2DVector2D(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Multiply_Vector4Vector4(A, B) end

---Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`.
---@param A table
---@param B number
---@return table
function unreal.math.Multiply_VectorFloat(A, B) end

---Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`.
---@param A table
---@param B integer
---@return table
function unreal.math.Multiply_VectorInt(A, B) end

---Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`.
---@param A table
---@param B table
---@return table
function unreal.math.Multiply_VectorVector(A, B) end

---@param Value number
---@return number
function unreal.math.MultiplyByPi(Value) end

---`a * a`, `math.sqrt(a)` and `a ^ b`.
---@param Base number
---@param Exp number
---@return number
function unreal.math.MultiplyMultiply_FloatFloat(Base, Exp) end

---Whether two are the same but for a small difference, `ErrorTolerance`.
---@param A number
---@param B number
---@param ErrorTolerance number
---@return boolean
function unreal.math.NearlyEqual_FloatFloat(A, B, ErrorTolerance) end

---Whether two are the same but for a small difference, `ErrorTolerance`.
---@param A table
---@param B table
---@param LocationTolerance number
---@param RotationTolerance number
---@param Scale3DTolerance number
---@return boolean
function unreal.math.NearlyEqual_TransformTransform(A, B, LocationTolerance, RotationTolerance, Scale3DTolerance) end

---@param A table
---@return table
function unreal.math.Negated2D(A) end

---The turn that undoes this one.
---@param A table
---@return table
function unreal.math.NegateRotator(A) end

---The opposite direction: `{ X = -a.X, Y = -a.Y, Z = -a.Z }`.
---@param A table
---@return table
function unreal.math.NegateVector(A) end

---The same direction with length 1. A vector shorter than `Tolerance` gives 0.
---@param A table
---@param Tolerance number
---@return table
function unreal.math.Normal(A, Tolerance) end

---The same direction with length 1. A vector shorter than `Tolerance` gives 0.
---@param A table
---@return table
function unreal.math.Normal2D(A) end

---@param A table
---@param Tolerance number
---@return table A
function unreal.math.Normalize2D(A, Tolerance) end

---An angle as one from -180 to 180: 270 is -90.
---@param Angle number
---@return number
function unreal.math.NormalizeAxis(Angle) end

---How far to turn from `B` to `A`, each angle from -180 to 180.
---@param A table
---@param B table
---@return table
function unreal.math.NormalizedDeltaRotator(A, B) end

---@param Value number
---@param RangeMin number
---@param RangeMax number
---@return number
function unreal.math.NormalizeToRange(Value, RangeMin, RangeMax) end

---The same direction with length 1. A vector shorter than `Tolerance` gives 0.
---@param A table
---@param Tolerance number
---@return table
function unreal.math.NormalSafe2D(A, Tolerance) end

---The bits of whole numbers: `a & b`, `a | b`, `a ~ b`, `~a`.
---@param A integer
---@return integer
function unreal.math.Not_Int(A) end

---@param A integer
---@return integer
function unreal.math.Not_Int64(A) end

---`a and b`, `a or b`, `a ~= b`, `not (a and b)`, `not (a or b)`, `not a`.
---@param A boolean
---@return boolean
function unreal.math.Not_PreBool(A) end

---`a ~= b`.
---@param A boolean
---@param B boolean
---@return boolean
function unreal.math.NotEqual_BoolBool(A, B) end

---`a ~= b`.
---@param A integer
---@param B integer
---@return boolean
function unreal.math.NotEqual_ByteByte(A, B) end

---@param A string
---@param B string
---@return boolean
function unreal.math.NotEqual_ClassClass(A, B) end

---@param A table
---@param B table
---@return boolean
function unreal.math.NotEqual_DateTimeDateTime(A, B) end

---`a ~= b`.
---@param A number
---@param B number
---@return boolean
function unreal.math.NotEqual_FloatFloat(A, B) end

---@param A integer
---@param B integer
---@return boolean
function unreal.math.NotEqual_Int64Int64(A, B) end

---`a ~= b`.
---@param A integer
---@param B integer
---@return boolean
function unreal.math.NotEqual_IntInt(A, B) end

---@param A table
---@param B table
---@return boolean
function unreal.math.NotEqual_IntPointIntPoint(A, B) end

---@param A table
---@param B table
---@return boolean
function unreal.math.NotEqual_LinearColorLinearColor(A, B) end

---@param A table
---@param B table
---@param Tolerance number
---@return boolean
function unreal.math.NotEqual_MatrixMatrix(A, B, Tolerance) end

---`a ~= b`.
---@param A string
---@param B string
---@return boolean
function unreal.math.NotEqual_NameName(A, B) end

---`a ~= b`.
---@param A string
---@param B string
---@return boolean
function unreal.math.NotEqual_ObjectObject(A, B) end

---@param A table
---@param B table
---@param ErrorTolerance number
---@return boolean
function unreal.math.NotEqual_QuatQuat(A, B, ErrorTolerance) end

---Whether they differ by more than that.
---@param A table
---@param B table
---@param ErrorTolerance number
---@return boolean
function unreal.math.NotEqual_RotatorRotator(A, B, ErrorTolerance) end

---@param A table
---@param B table
---@return boolean
function unreal.math.NotEqual_TimespanTimespan(A, B) end

---@param A table
---@param B table
---@param ErrorTolerance number
---@return boolean
function unreal.math.NotEqual_Vector2DVector2D(A, B, ErrorTolerance) end

---Whether they differ by more than that.
---@param A table
---@param B table
---@param ErrorTolerance number
---@return boolean
function unreal.math.NotEqual_Vector4Vector4(A, B, ErrorTolerance) end

---Whether they differ by more than that.
---@param A table
---@param B table
---@param ErrorTolerance number
---@return boolean
function unreal.math.NotEqual_VectorVector(A, B, ErrorTolerance) end

---@param A table
---@param B table
---@return boolean
function unreal.math.NotEqualExactly_Vector2DVector2D(A, B) end

---@param A table
---@param B table
---@return boolean
function unreal.math.NotEqualExactly_Vector4Vector4(A, B) end

---@param A table
---@param B table
---@return boolean
function unreal.math.NotEqualExactly_VectorVector(A, B) end

---The computer's date and time, as text: `2026.12.23-15.44.39`.
---@return table
function unreal.math.Now() end

---@param A integer
---@param B integer
---@return integer
function unreal.math.Or_Int64Int64(A, B) end

---The bits of whole numbers: `a & b`, `a | b`, `a ~ b`, `~a`.
---@param A integer
---@param B integer
---@return integer
function unreal.math.Or_IntInt(A, B) end

---`a % b`, the rest of a division. Below 0, Unreal's rest is below 0 too and Lua's is not.
---@param A integer
---@param B integer
---@return integer
function unreal.math.Percent_ByteByte(A, B) end

---`a % b`, the rest of a division. Below 0, Unreal's rest is below 0 too and Lua's is not.
---@param A number
---@param B number
---@return number
function unreal.math.Percent_FloatFloat(A, B) end

---`a % b`, the rest of a division. Below 0, Unreal's rest is below 0 too and Lua's is not.
---@param A integer
---@param B integer
---@return integer
function unreal.math.Percent_IntInt(A, B) end

---@param Value number
---@return number
function unreal.math.PerlinNoise1D(Value) end

---@param Points table[]
---@param Tolerance number
---@return boolean
function unreal.math.PointsAreCoplanar(Points, Tolerance) end

---The nearest place on a plane, which is given by one of its places and the direction that stands on it.
---@param Point table
---@param PlaneBase table
---@param PlaneNormal table
---@return table
function unreal.math.ProjectPointOnToPlane(Point, PlaneBase, PlaneNormal) end

---What is left of a direction along a plane.
---@param V table
---@param PlaneNormal table
---@return table
function unreal.math.ProjectVectorOnToPlane(V, PlaneNormal) end

---@param V table
---@param target table
---@return table
function unreal.math.ProjectVectorOnToVector(V, target) end

---@param A table
---@param B table
---@return number
function unreal.math.Quat_AngularDistance(A, B) end

---@param A table
---@param B table
---@return table A
function unreal.math.Quat_EnforceShortestArcWith(A, B) end

---@param Q table
---@return table
function unreal.math.Quat_Euler(Q) end

---@param Q table
---@return table
function unreal.math.Quat_Exp(Q) end

---@param Q table
---@return number
function unreal.math.Quat_GetAngle(Q) end

---@param Q table
---@return table
function unreal.math.Quat_GetAxisX(Q) end

---@param Q table
---@return table
function unreal.math.Quat_GetAxisY(Q) end

---@param Q table
---@return table
function unreal.math.Quat_GetAxisZ(Q) end

---@param Q table
---@return table
function unreal.math.Quat_GetRotationAxis(Q) end

---@return table
function unreal.math.Quat_Identity() end

---@param Q table
---@return table
function unreal.math.Quat_Inversed(Q) end

---@param Q table
---@return boolean
function unreal.math.Quat_IsFinite(Q) end

---@param Q table
---@param Tolerance number
---@return boolean
function unreal.math.Quat_IsIdentity(Q, Tolerance) end

---@param Q table
---@return boolean
function unreal.math.Quat_IsNonFinite(Q) end

---@param Q table
---@return boolean
function unreal.math.Quat_IsNormalized(Q) end

---@param Q table
---@return table
function unreal.math.Quat_Log(Q) end

---@param Euler table
---@return table
function unreal.math.Quat_MakeFromEuler(Euler) end

---@param Q table
---@param Tolerance number
---@return table Q
function unreal.math.Quat_Normalize(Q, Tolerance) end

---@param Q table
---@param Tolerance number
---@return table
function unreal.math.Quat_Normalized(Q, Tolerance) end

---@param Q table
---@param V table
---@return table
function unreal.math.Quat_RotateVector(Q, V) end

---@param Q table
---@return table
function unreal.math.Quat_Rotator(Q) end

---@param Q table
---@param X number
---@param Y number
---@param Z number
---@param W number
---@return table Q
function unreal.math.Quat_SetComponents(Q, X, Y, Z, W) end

---@param Q table
---@param Euler table
---@return table Q
function unreal.math.Quat_SetFromEuler(Q, Euler) end

---@param Q table
---@return number
function unreal.math.Quat_Size(Q) end

---@param Q table
---@return number
function unreal.math.Quat_SizeSquared(Q) end

---@param Q table
---@param V table
---@return table
function unreal.math.Quat_UnrotateVector(Q, V) end

---@param Q table
---@return table
function unreal.math.Quat_VectorForward(Q) end

---@param Q table
---@return table
function unreal.math.Quat_VectorRight(Q) end

---@param Q table
---@return table
function unreal.math.Quat_VectorUp(Q) end

---Lua's `math.deg`.
---@param A number
---@return number
function unreal.math.RadiansToDegrees(A) end

---True half of the time.
---@return boolean
function unreal.math.RandomBool() end

---@param Stream table
---@return boolean
function unreal.math.RandomBoolFromStream(Stream) end

---True so often: 0.3 is 30%.
---@param Weight number
---@return boolean
function unreal.math.RandomBoolWithWeight(Weight) end

---@param Weight number
---@param RandomStream table
---@return boolean
function unreal.math.RandomBoolWithWeightFromStream(Weight, RandomStream) end

---A number from 0 to 1.
---@return number
function unreal.math.RandomFloat() end

---@param Stream table
---@return number
function unreal.math.RandomFloatFromStream(Stream) end

---A number between the two.
---@param Min number
---@param Max number
---@return number
function unreal.math.RandomFloatInRange(Min, Max) end

---Numbers that come in the same order each time, by a starting number. A script keeps no stream: each call would start again from the one it is given.
---@param Min number
---@param Max number
---@param Stream table
---@return number
function unreal.math.RandomFloatInRangeFromStream(Min, Max, Stream) end

---A whole number from 0 to `Max` - 1. 0 for a `Max` of 0.
---@param Max integer
---@return integer
function unreal.math.RandomInteger(Max) end

---@param Max integer
---@return integer
function unreal.math.RandomInteger64(Max) end

---@param Min integer
---@param Max integer
---@return integer
function unreal.math.RandomInteger64InRange(Min, Max) end

---@param Max integer
---@param Stream table
---@return integer
function unreal.math.RandomIntegerFromStream(Max, Stream) end

---A whole number from `Min` to `Max`, both included.
---@param Min integer
---@param Max integer
---@return integer
function unreal.math.RandomIntegerInRange(Min, Max) end

---@param Min integer
---@param Max integer
---@param Stream table
---@return integer
function unreal.math.RandomIntegerInRangeFromStream(Min, Max, Stream) end

---A place in a box. `Origin` is its middle, `BoxExtent` half its size.
---@param Origin table
---@param BoxExtent table
---@return table
function unreal.math.RandomPointInBoundingBox(Origin, BoxExtent) end

---@param bRoll boolean
---@return table
function unreal.math.RandomRotator(bRoll) end

---@param bRoll boolean
---@param Stream table
---@return table
function unreal.math.RandomRotatorFromStream(bRoll, Stream) end

---A direction by chance.
---@return table
function unreal.math.RandomUnitVector() end

---@param Stream table
---@return table
function unreal.math.RandomUnitVectorFromStream(Stream) end

---@param ConeDir table
---@param ConeHalfAngleInDegrees number
---@return table
function unreal.math.RandomUnitVectorInConeInDegrees(ConeDir, ConeHalfAngleInDegrees) end

---@param ConeDir table
---@param ConeHalfAngleInDegrees number
---@param Stream table
---@return table
function unreal.math.RandomUnitVectorInConeInDegreesFromStream(ConeDir, ConeHalfAngleInDegrees, Stream) end

---@param ConeDir table
---@param ConeHalfAngleInRadians number
---@return table
function unreal.math.RandomUnitVectorInConeInRadians(ConeDir, ConeHalfAngleInRadians) end

---@param ConeDir table
---@param ConeHalfAngleInRadians number
---@param Stream table
---@return table
function unreal.math.RandomUnitVectorInConeInRadiansFromStream(ConeDir, ConeHalfAngleInRadians, Stream) end

---@param ConeDir table
---@param MaxYawInDegrees number
---@param MaxPitchInDegrees number
---@return table
function unreal.math.RandomUnitVectorInEllipticalConeInDegrees(ConeDir, MaxYawInDegrees, MaxPitchInDegrees) end

---@param ConeDir table
---@param MaxYawInDegrees number
---@param MaxPitchInDegrees number
---@param Stream table
---@return table
function unreal.math.RandomUnitVectorInEllipticalConeInDegreesFromStream(ConeDir, MaxYawInDegrees, MaxPitchInDegrees, Stream) end

---@param ConeDir table
---@param MaxYawInRadians number
---@param MaxPitchInRadians number
---@return table
function unreal.math.RandomUnitVectorInEllipticalConeInRadians(ConeDir, MaxYawInRadians, MaxPitchInRadians) end

---@param ConeDir table
---@param MaxYawInRadians number
---@param MaxPitchInRadians number
---@param Stream table
---@return table
function unreal.math.RandomUnitVectorInEllipticalConeInRadiansFromStream(ConeDir, MaxYawInRadians, MaxPitchInRadians, Stream) end

---Like `Lerp`, but not evenly: `EasingFunc` gives the curve, such as `"SinusoidalInOut"`, `"EaseOut"` or `"ExpoIn"`. *In* starts slowly, *Out* ends slowly. `BlendExp` is how strong `"EaseIn"`, `"EaseOut"` and `"EaseInOut"` are (2 is usual); `Steps` counts only for `"Step"`.
---@param A table
---@param B table
---@param Alpha number
---@param bShortestPath boolean
---@param EasingFunc EEasingFunc
---@param BlendExp number
---@param Steps integer
---@return table
function unreal.math.REase(A, B, Alpha, bShortestPath, EasingFunc, BlendExp, Steps) end

---@param SpringState table
---@return table SpringState
function unreal.math.ResetFloatSpringState(SpringState) end

---@param Stream table
function unreal.math.ResetRandomStream(Stream) end

---@param SpringState table
---@return table SpringState
function unreal.math.ResetVectorSpringState(SpringState) end

---@param RGB table
---@return table
function unreal.math.RGBLinearToHSV(RGB) end

---@param InColor table
---@return number H
---@return number S
---@return number V
---@return number A
function unreal.math.RGBToHSV(InColor) end

---@param RGB table
---@return table HSV
function unreal.math.RGBToHSV_Vector(RGB) end

---Goes from `Current` towards `target`: fast while far away, slower as it comes near. `InterpSpeed` 5 is nearly there after a second, 10 after half of one. 0 jumps to the target.
---@param Current table
---@param target table
---@param DeltaTime number
---@param InterpSpeed number
---@return table
function unreal.math.RInterpTo(Current, target, DeltaTime, InterpSpeed) end

---The same at an even pace: `InterpSpeed` is how much it moves in a second, in units or degrees.
---@param Current table
---@param target table
---@param DeltaTime number
---@param InterpSpeed number
---@return table
function unreal.math.RInterpTo_Constant(Current, target, DeltaTime, InterpSpeed) end

---The same for two turns. With `bShortestPath` it takes the shorter way round.
---@param A table
---@param B table
---@param Alpha number
---@param bShortestPath boolean
---@return table
function unreal.math.RLerp(A, B, Alpha, bShortestPath) end

---Turns a vector by `AngleDeg` degrees around `Axis`.
---@param InVect table
---@param AngleDeg number
---@param Axis table
---@return table
function unreal.math.RotateAngleAxis(InVect, AngleDeg, Axis) end

---The turn by so many degrees around an axis.
---@param Axis table
---@param Angle number
---@return table
function unreal.math.RotatorFromAxisAndAngle(Axis, Angle) end

---The nearest whole number.
---@param A number
---@return integer
function unreal.math.Round(A) end

---@param A number
---@return integer
function unreal.math.Round64(A) end

---@param A number
---@param B number
---@return number
function unreal.math.SafeDivide(A, B) end

---@param Stream table
---@return table Stream
function unreal.math.SeedRandomStream(Stream) end

---One of two: `pick and a or b`.
---@param A string
---@param B string
---@param bSelectA boolean
---@return string
function unreal.math.SelectClass(A, B, bSelectA) end

---One of two: `pick and a or b`.
---@param A table
---@param B table
---@param bPickA boolean
---@return table
function unreal.math.SelectColor(A, B, bPickA) end

---One of two: `pick and a or b`.
---@param A number
---@param B number
---@param bPickA boolean
---@return number
function unreal.math.SelectFloat(A, B, bPickA) end

---One of two: `pick and a or b`.
---@param A integer
---@param B integer
---@param bPickA boolean
---@return integer
function unreal.math.SelectInt(A, B, bPickA) end

---@param A string
---@param B string
---@param bSelectA boolean
---@return string
function unreal.math.SelectObject(A, B, bSelectA) end

---One of two: `pick and a or b`.
---@param A table
---@param B table
---@param bPickA boolean
---@return table
function unreal.math.SelectRotator(A, B, bPickA) end

---One of two: `pick and a or b`.
---@param A string
---@param B string
---@param bPickA boolean
---@return string
function unreal.math.SelectString(A, B, bPickA) end

---One of two: `pick and a or b`.
---@param A table
---@param B table
---@param bPickA boolean
---@return table
function unreal.math.SelectTransform(A, B, bPickA) end

---One of two: `pick and a or b`.
---@param A table
---@param B table
---@param bPickA boolean
---@return table
function unreal.math.SelectVector(A, B, bPickA) end

---A table: `{ X = 1, Y = 2, Z = 3 }`.
---@param A table
---@param X number
---@param Y number
---@return table A
function unreal.math.Set2D(A, X, Y) end

---@param Stream table
---@param NewSeed integer
---@return table Stream
function unreal.math.SetRandomStreamSeed(Stream, NewSeed) end

---@param A number
---@return number
function unreal.math.SignOfFloat(A) end

---@param A integer
---@return integer
function unreal.math.SignOfInteger(A) end

---@param A integer
---@return integer
function unreal.math.SignOfInteger64(A) end

---With radians, as Lua's `math.sin` and the others.
---@param A number
---@return number
function unreal.math.Sin(A) end

---@param A table
---@return table
function unreal.math.Spherical2DToUnitCartesian(A) end

---`a * a`, `math.sqrt(a)` and `a ^ b`.
---@param A number
---@return number
function unreal.math.Sqrt(A) end

---`a * a`, `math.sqrt(a)` and `a ^ b`.
---@param A number
---@return number
function unreal.math.Square(A) end

---`a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0.
---@param A integer
---@param B integer
---@return integer
function unreal.math.Subtract_ByteByte(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Subtract_DateTimeDateTime(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Subtract_DateTimeTimespan(A, B) end

---`a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0.
---@param A number
---@param B number
---@return number
function unreal.math.Subtract_FloatFloat(A, B) end

---@param A integer
---@param B integer
---@return integer
function unreal.math.Subtract_Int64Int64(A, B) end

---`a + b`, `a - b`, `a * b`, `a / b`. Unreal's division by 0 gives 0.
---@param A integer
---@param B integer
---@return integer
function unreal.math.Subtract_IntInt(A, B) end

---@param A table
---@param B integer
---@return table
function unreal.math.Subtract_IntPointInt(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Subtract_IntPointIntPoint(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Subtract_LinearColorLinearColor(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Subtract_QuatQuat(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Subtract_TimespanTimespan(A, B) end

---@param A table
---@param B number
---@return table
function unreal.math.Subtract_Vector2DFloat(A, B) end

---The same with two numbers.
---@param A table
---@param B table
---@return table
function unreal.math.Subtract_Vector2DVector2D(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Subtract_Vector4Vector4(A, B) end

---Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`.
---@param A table
---@param B number
---@return table
function unreal.math.Subtract_VectorFloat(A, B) end

---@param A table
---@param B integer
---@return table
function unreal.math.Subtract_VectorInt(A, B) end

---Each of the three numbers by itself: `{ X = a.X + b.X, Y = a.Y + b.Y, Z = a.Z + b.Z }`.
---@param A table
---@param B table
---@return table
function unreal.math.Subtract_VectorVector(A, B) end

---@param A number
---@return number
function unreal.math.Tan(A) end

---Like `Lerp`, but not evenly: `EasingFunc` gives the curve, such as `"SinusoidalInOut"`, `"EaseOut"` or `"ExpoIn"`. *In* starts slowly, *Out* ends slowly. `BlendExp` is how strong `"EaseIn"`, `"EaseOut"` and `"EaseInOut"` are (2 is usual); `Steps` counts only for `"Step"`.
---@param A table
---@param B table
---@param Alpha number
---@param EasingFunc EEasingFunc
---@param BlendExp number
---@param Steps integer
---@return table
function unreal.math.TEase(A, B, Alpha, EasingFunc, BlendExp, Steps) end

---@param TimespanString string
---@return boolean
---@return table result
function unreal.math.TimespanFromString(TimespanString) end

---@return table
function unreal.math.TimespanMaxValue() end

---@return table
function unreal.math.TimespanMinValue() end

---@param A table
---@param B table
---@return number
function unreal.math.TimespanRatio(A, B) end

---@return table
function unreal.math.TimespanZeroValue() end

---@param Current table
---@param target table
---@param DeltaTime number
---@param InterpSpeed number
---@return table
function unreal.math.TInterpTo(Current, target, DeltaTime, InterpSpeed) end

---The same for place, turn and size together. `InterpMode` says how the turn goes: `"QuatInterp"` the shortest way, `"EulerInterp"` angle by angle.
---@param A table
---@param B table
---@param Alpha number
---@param InterpMode ELerpInterpolationMode
---@return table
function unreal.math.TLerp(A, B, Alpha, InterpMode) end

---@return table
function unreal.math.Today() end

---@param A table
---@return table OutDir
---@return number OutLength
function unreal.math.ToDirectionAndLength2D(A) end

---@param A table
---@return table
function unreal.math.ToRounded2D(A) end

---@param A table
---@return table
function unreal.math.ToSign2D(A) end

---@param Transform table
---@return number
function unreal.math.Transform_Determinant(Transform) end

---A place, a direction or a turn given from something's point of view, in the world. A direction does not change its length.
---@param T table
---@param Direction table
---@return table
function unreal.math.TransformDirection(T, Direction) end

---A place, a direction or a turn given from something's point of view, in the world. A direction does not change its length.
---@param T table
---@param Location table
---@return table
function unreal.math.TransformLocation(T, Location) end

---A place, a direction or a turn given from something's point of view, in the world. A direction does not change its length.
---@param T table
---@param Rotation table
---@return table
function unreal.math.TransformRotation(T, Rotation) end

---@param Matrix table
---@param Vec4 table
---@return table
function unreal.math.TransformVector4(Matrix, Vec4) end

---@return table
function unreal.math.UtcNow() end

---Like `Lerp`, but not evenly: `EasingFunc` gives the curve, such as `"SinusoidalInOut"`, `"EaseOut"` or `"ExpoIn"`. *In* starts slowly, *Out* ends slowly. `BlendExp` is how strong `"EaseIn"`, `"EaseOut"` and `"EaseInOut"` are (2 is usual); `Steps` counts only for `"Step"`.
---@param A table
---@param B table
---@param Alpha number
---@param EasingFunc EEasingFunc
---@param BlendExp number
---@param Steps integer
---@return table
function unreal.math.VEase(A, B, Alpha, EasingFunc, BlendExp, Steps) end

---@return table
function unreal.math.Vector2D_One() end

---@return table
function unreal.math.Vector2D_Unit45Deg() end

---@return table
function unreal.math.Vector2D_Zero() end

---Goes from `Current` towards `target`: fast while far away, slower as it comes near. `InterpSpeed` 5 is nearly there after a second, 10 after half of one. 0 jumps to the target.
---@param Current table
---@param target table
---@param DeltaTime number
---@param InterpSpeed number
---@return table
function unreal.math.Vector2DInterpTo(Current, target, DeltaTime, InterpSpeed) end

---The same at an even pace: `InterpSpeed` is how much it moves in a second, in units or degrees.
---@param Current table
---@param target table
---@param DeltaTime number
---@param InterpSpeed number
---@return table
function unreal.math.Vector2DInterpTo_Constant(Current, target, DeltaTime, InterpSpeed) end

---@param A table
---@param InVector table
---@return table A
function unreal.math.Vector4_Assign(A, InVector) end

---@param A table
---@param B table
---@return table
function unreal.math.Vector4_CrossProduct3(A, B) end

---@param A table
---@param B table
---@return number
function unreal.math.Vector4_DotProduct(A, B) end

---@param A table
---@param B table
---@return number
function unreal.math.Vector4_DotProduct3(A, B) end

---@param A table
---@return boolean
function unreal.math.Vector4_IsNAN(A) end

---@param A table
---@param Tolerance number
---@return boolean
function unreal.math.Vector4_IsNearlyZero3(A, Tolerance) end

---@param A table
---@return boolean
function unreal.math.Vector4_IsNormal3(A) end

---@param A table
---@param SquaredLenthTolerance number
---@return boolean
function unreal.math.Vector4_IsUnit3(A, SquaredLenthTolerance) end

---@param A table
---@return boolean
function unreal.math.Vector4_IsZero(A) end

---@param Direction table
---@param SurfaceNormal table
---@return table
function unreal.math.Vector4_MirrorByVector3(Direction, SurfaceNormal) end

---@param A table
---@return table
function unreal.math.Vector4_Negated(A) end

---@param A table
---@param Tolerance number
---@return table
function unreal.math.Vector4_Normal3(A, Tolerance) end

---@param A table
---@param Tolerance number
---@return table A
function unreal.math.Vector4_Normalize3(A, Tolerance) end

---@param A table
---@return table
function unreal.math.Vector4_NormalUnsafe3(A) end

---@param A table
---@param X number
---@param Y number
---@param Z number
---@param W number
---@return table A
function unreal.math.Vector4_Set(A, X, Y, Z, W) end

---@param A table
---@return number
function unreal.math.Vector4_Size(A) end

---@param A table
---@return number
function unreal.math.Vector4_Size3(A) end

---@param A table
---@return number
function unreal.math.Vector4_SizeSquared(A) end

---@param A table
---@return number
function unreal.math.Vector4_SizeSquared3(A) end

---@return table
function unreal.math.Vector4_Zero() end

---@param A table
---@param InAddVect table
---@param InRadius number
---@return table A
function unreal.math.Vector_AddBounded(A, InAddVect, InRadius) end

---@param A table
---@param InVector table
---@return table A
function unreal.math.Vector_Assign(A, InVector) end

---@return table
function unreal.math.Vector_Backward() end

---@param InVect table
---@param InBoxMin table
---@param InBoxMax table
---@return table
function unreal.math.Vector_BoundedToBox(InVect, InBoxMin, InBoxMax) end

---@param InVect table
---@param InRadius number
---@return table
function unreal.math.Vector_BoundedToCube(InVect, InRadius) end

---@param A table
---@param Min number
---@param Max number
---@return table
function unreal.math.Vector_ClampSize2D(A, Min, Max) end

---@param A table
---@param Max number
---@return table
function unreal.math.Vector_ClampSizeMax(A, Max) end

---@param A table
---@param Max number
---@return table
function unreal.math.Vector_ClampSizeMax2D(A, Max) end

---@param A table
---@param B table
---@return table
function unreal.math.Vector_ComponentMax(A, B) end

---@param A table
---@param B table
---@return table
function unreal.math.Vector_ComponentMin(A, B) end

---@param A table
---@param B table
---@return number
function unreal.math.Vector_CosineAngle2D(A, B) end

---How far two places are from each other, in centimetres.
---@param v1 table
---@param v2 table
---@return number
function unreal.math.Vector_Distance(v1, v2) end

---@param v1 table
---@param v2 table
---@return number
function unreal.math.Vector_Distance2D(v1, v2) end

---@param v1 table
---@param v2 table
---@return number
function unreal.math.Vector_Distance2DSquared(v1, v2) end

---The square of it. Enough to compare two distances.
---@param v1 table
---@param v2 table
---@return number
function unreal.math.Vector_DistanceSquared(v1, v2) end

---`{ Z = 1 }`, `{ Z = -1 }` and `{ X = 1, Y = 1, Z = 1 }`.
---@return table
function unreal.math.Vector_Down() end

---@return table
function unreal.math.Vector_Forward() end

---The vector without minus signs.
---@param A table
---@return table
function unreal.math.Vector_GetAbs(A) end

---@param A table
---@return number
function unreal.math.Vector_GetAbsMax(A) end

---@param A table
---@return number
function unreal.math.Vector_GetAbsMin(A) end

---@param A table
---@return table
function unreal.math.Vector_GetProjection(A) end

---@param A table
---@return table
function unreal.math.Vector_GetSignVector(A) end

---@param A table
---@return number
function unreal.math.Vector_HeadingAngle(A) end

---@param A table
---@return boolean
function unreal.math.Vector_IsNAN(A) end

---Whether all three numbers are nearly 0.
---@param A table
---@param Tolerance number
---@return boolean
function unreal.math.Vector_IsNearlyZero(A, Tolerance) end

---@param A table
---@return boolean
function unreal.math.Vector_IsNormal(A) end

---@param A table
---@param Tolerance number
---@return boolean
function unreal.math.Vector_IsUniform(A, Tolerance) end

---@param A table
---@param SquaredLenthTolerance number
---@return boolean
function unreal.math.Vector_IsUnit(A, SquaredLenthTolerance) end

---@param A table
---@return boolean
function unreal.math.Vector_IsZero(A) end

---@return table
function unreal.math.Vector_Left() end

---@param A table
---@param InPlane table
---@return table
function unreal.math.Vector_MirrorByPlane(A, InPlane) end

---The direction on the ground, with length 1 and `Z` 0.
---@param A table
---@param Tolerance number
---@return table
function unreal.math.Vector_Normal2D(A, Tolerance) end

---@param A table
---@param Tolerance number
---@return table A
function unreal.math.Vector_Normalize(A, Tolerance) end

---`Normal` without its check: a vector of length 0 gives no usable number.
---@param A table
---@return table
function unreal.math.Vector_NormalUnsafe(A) end

---`{ Z = 1 }`, `{ Z = -1 }` and `{ X = 1, Y = 1, Z = 1 }`.
---@return table
function unreal.math.Vector_One() end

---@param V table
---@param InNormal table
---@return table
function unreal.math.Vector_ProjectOnToNormal(V, InNormal) end

---@param A table
---@return table
function unreal.math.Vector_Reciprocal(A) end

---@return table
function unreal.math.Vector_Right() end

---@param A table
---@param X number
---@param Y number
---@param Z number
---@return table A
function unreal.math.Vector_Set(A, X, Y, Z) end

---@param InVect table
---@param InGridSize number
---@return table
function unreal.math.Vector_SnappedToGrid(InVect, InGridSize) end

---@param A table
---@return table
function unreal.math.Vector_ToDegrees(A) end

---@param A table
---@return table
function unreal.math.Vector_ToRadians(A) end

---@param A table
---@return table
function unreal.math.Vector_UnitCartesianToSpherical(A) end

---@param A table
---@return table A
function unreal.math.Vector_UnwindEuler(A) end

---`{ Z = 1 }`, `{ Z = -1 }` and `{ X = 1, Y = 1, Z = 1 }`.
---@return table
function unreal.math.Vector_Up() end

---@return table
function unreal.math.Vector_Zero() end

---@param Current table
---@param target table
---@param SpringState table
---@param Stiffness number
---@param CriticalDampingFactor number
---@param DeltaTime number
---@param Mass number
---@return table
---@return table SpringState
function unreal.math.VectorSpringInterp(Current, target, SpringState, Stiffness, CriticalDampingFactor, DeltaTime, Mass) end

---Goes from `Current` towards `target`: fast while far away, slower as it comes near. `InterpSpeed` 5 is nearly there after a second, 10 after half of one. 0 jumps to the target.
---@param Current table
---@param target table
---@param DeltaTime number
---@param InterpSpeed number
---@return table
function unreal.math.VInterpTo(Current, target, DeltaTime, InterpSpeed) end

---The same at an even pace: `InterpSpeed` is how much it moves in a second, in units or degrees.
---@param Current table
---@param target table
---@param DeltaTime number
---@param InterpSpeed number
---@return table
function unreal.math.VInterpTo_Constant(Current, target, DeltaTime, InterpSpeed) end

---The mix of `A` and `B`: `Alpha` 0 is all `A`, 0.5 the middle, 1 all `B`.
---@param A table
---@param B table
---@param Alpha number
---@return table
function unreal.math.VLerp(A, B, Alpha) end

---How long a vector is.
---@param A table
---@return number
function unreal.math.VSize(A) end

---How long a vector is.
---@param A table
---@return number
function unreal.math.VSize2D(A) end

---@param A table
---@return number
function unreal.math.VSize2DSquared(A) end

---The square of its length.
---@param A table
---@return number
function unreal.math.VSizeSquared(A) end

---How long it is on the ground, without its height.
---@param A table
---@return number
function unreal.math.VSizeXY(A) end

---@param A table
---@return number
function unreal.math.VSizeXYSquared(A) end

---@param CurrentSample number
---@param PreviousSample number
---@param Weight number
---@return number
function unreal.math.WeightedMovingAverage_Float(CurrentSample, PreviousSample, Weight) end

---@param CurrentSample table
---@param PreviousSample table
---@param Weight number
---@return table
function unreal.math.WeightedMovingAverage_FRotator(CurrentSample, PreviousSample, Weight) end

---@param CurrentSample table
---@param PreviousSample table
---@param Weight number
---@return table
function unreal.math.WeightedMovingAverage_FVector(CurrentSample, PreviousSample, Weight) end

---@param Value integer
---@param Min integer
---@param Max integer
---@return integer
function unreal.math.Wrap(Value, Min, Max) end

---@param A integer
---@param B integer
---@return integer
function unreal.math.Xor_Int64Int64(A, B) end

---The bits of whole numbers: `a & b`, `a | b`, `a ~ b`, `~a`.
---@param A integer
---@param B integer
---@return integer
function unreal.math.Xor_IntInt(A, B) end
