# Blueprints: Battle / Blueprint

What is put into the battle's scene: the scenes of skills and of the story, the cameras that travel, and the ground the fighters stand on.

How to call or watch them is under [the game's classes](../classes.md).

### BattleEventBase_C

What the scenes the story shows in the middle of a battle have in common: their cameras, their waiting and their end.

`/Game/Blueprints/Battle/Blueprint/BattleEvent/Common/BattleEventBase.BattleEventBase_C`, a kind of `BattleSkillActionBase_C`.

```lua
Evt_BattleUIOut()
ChangeMapDark(MapDarkID: integer)
BattleEventEnd()
SkillPerformance(Step: integer)
BattleEventFunc()
StartEvent(ScriptDataTable: DataTable, MessageAsset: ScriptMessageAsset)
AddCamera(WorldTransform: Transform, Tag: name)
CalcEnemyWorldTrans(LookAtSocket: name, OffsetLocation: Vector) -> Trans: Transform
AddBlankTask()
CalcHeroBustShotTrans() -> BustShot: Transform
CheckBattleEventEnd() -> Ret: boolean
GetBrankTaskID() -> ID: integer
GetUniqueName() -> string
ApplyAnimCamera(PartyIndex: integer, CameraAsset: CameraAnimationAsset, IdentifyScale: boolean)
CleanUpAnimCamera()
IsFinishedAnimCamera() -> IsFinished: boolean
GetAnimCamera() -> Camera: BattleAnimationCamera_C
UpdateDummyCamera()
IsEnemyLeaderDying() -> Dying: boolean
GetMapDark(MapDarkID: integer) -> MapDark: BattleMapDark_T
ApplyCamera(CamTag: name)
IsBossRush() -> BossRush: boolean
AddDestroyPool(Actors: list of Actor) -> Actors: list of Actor
SetEnemyVisibility(Visible: boolean)
SetAllyVisibility(visible: boolean)
AddEventActorList(Actor: Actor)
RecoverFading()
OnWindowActivationChanged(bActive: boolean)
```

### EB0170_HPCHECK1_TALK_C

A scene of battle event 0170, shown when somebody's HP fall to a limit.

`/Game/Blueprints/Battle/Blueprint/BattleEvent/Event/EB0170_ABDIEL_NAHOBINO/EB0170_HPCHECK1_TALK.EB0170_HPCHECK1_TALK_C`, a kind of `BattleEventBase_C`.

```lua
IsAllTaskFinished() -> IsFinished: boolean
ActivatePowerUpParticle()
```

### EB0210_MODECHANGE_1_C

A scene of battle event 0210, where the boss changes its form.

`/Game/Blueprints/Battle/Blueprint/BattleEvent/Event/EB0210_LUCIFER/EB0210_MODECHANGE_1.EB0210_MODECHANGE_1_C`, a kind of `BattleEventBase_C`.

```lua
StartScriptEvent()
IsAllInvalid(Level: list of LevelStreaming) -> Level: list of LevelStreaming, Invalid: boolean
IsAllStreamLevelLoaded() -> Loaded: boolean
```

### EB0210_MODECHANGE_2_C

A scene of battle event 0210, where the boss changes its form.

`/Game/Blueprints/Battle/Blueprint/BattleEvent/Event/EB0210_LUCIFER/EB0210_MODECHANGE_2.EB0210_MODECHANGE_2_C`, a kind of `BattleEventBase_C`.

```lua
StartScriptEvent()
IsAllInvalid(Array: list of LevelStreaming) -> Array: list of LevelStreaming, Invalid: boolean
IsAllSteramLevelLoaded() -> Loaded: boolean
```

### EB_GameOver_C

The film after a lost battle.

`/Game/Blueprints/Battle/Blueprint/BattleEvent/Event/GameOver/EB_GameOver.EB_GameOver_C`, a kind of `BattleEventBase_C`.

```lua
PrepareMovie()
```

### BP_RailActor_C

A camera's rail through the battle, with where on it the camera is and how fast it goes. It also has the functions of [`CustomCameraRig_Rail`](../classes/CustomCameraRig_Rail.md).

`/Game/Blueprints/Battle/Blueprint/CamRigRail/BP_RailActor.BP_RailActor_C`, a kind of `CustomRigRail_C`.

```lua
GetCurrentLocationAndRotation(length: number, loop: boolean) -> retLocation: Vector, retDirection: Vector, retRotation: Rotator
IsArrived(length: number) -> retValue: boolean
DbgPrintSplinePoint()
GetPlayInfo() -> m_PlayInfo: RigRailPlayInfo
GetSplinePointNum() -> retValue: integer
GetCameraSideType() -> BF_Type: E_CAMERA_SIDE_BF_TYPE, LR_Type: E_CAMERA_SIDE_LR_TYPE
SetPlayRate(PlayRate: number)
GetPlayRate() -> PlayRate: number
ResetTransformImpl()
AttachToSpringArm(Target: Actor, SpringArmName: name) -> IsAttached: boolean
GetCamFactory() -> Factory: BPI_BattleCamActorFactory_C
SetCamFactory(Factory: BPI_BattleCamActorFactory_C)
SetCommandCamInfo(CommandTargetIndex: integer, SelectedIndex: integer, TargetType: E_SKILL_TARGET, IsSelectingTarget: boolean)
IsSameCommandCamInfo(CommandTargetIndex: integer, SelectedIndex: integer, TargetType: E_SKILL_TARGET, IsSeletingTarget: boolean) -> IsSame: boolean
IsAttachToSpringArm() -> IsAttached: boolean
DetachToSpringArm()
```

### BP_RailMoveComponent_C

Moves something along a rail: a distance, a speed, pause and stop. It also has the functions of [`RailMoveComponentBase`](../classes/RailMoveComponentBase.md).

`/Game/Blueprints/Battle/Blueprint/CamRigRail/BP_RailMoveComponent.BP_RailMoveComponent_C`, a kind of `RailMoveComponentBase`.

```lua
Update(DeltaSec: number)
SetSpline(inRail: BP_RailActor_C)
IsArrived() -> retValue: boolean
GetSplineLength() -> retValue: number
SetMoveDistance(inDistance: number)
AddMoveDistance(addDistance: number)
ForceMove() -> Transform
Pause(isPause: boolean)
Play()
Stop()
VectorToOrientationRotate(inVec: Vector, inUp: Vector) -> retValue: Rotator
SetMoveSpeed()
GetFirstTransform() -> Transform
UpdateMoveDistance(tick: number)
SetPlayInfo(isLoop: boolean, isReturn: boolean, target: Vector, isLockTarget: boolean, changeSpeedPoint: number, firstSpeed: number, secondSpeed: number, IsPanCamera: boolean)
IsPlaying() -> retValue: boolean
UpdateTargetLocation()
SetTargetActor(Target: Actor)
SetOverrideTarget(SocketName: name)
ResetOverrideTarget()
CalcTargetLocation with Offset(TargetLocation: Vector, IsValidTargetLocation: boolean, IsOverrideTargetSocket: boolean) -> Vector
Reculc Camera Look At()
```

### BP_RailSightChecker_C

A rail that is tried first, to see whether anything stands in the camera's sight. It also has the functions of [`CustomCameraRig_Rail`](../classes/CustomCameraRig_Rail.md).

`/Game/Blueprints/Battle/Blueprint/CamRigRail/BP_RailSightChecker.BP_RailSightChecker_C`, a kind of `BP_RailActor_C`.

```lua
CheckObstruction(Divide: integer, TraceObject: list of EObjectTypeQuery) -> TraceObject: list of EObjectTypeQuery, IsClear: boolean
SetCheckData(Position: Transform, OffsetTransform: Transform, SplinePoint: list of CustomSplinePoint, PlayInfo: RigRailPlayInfo, AdjustScale: number) -> Position: Transform, OffsetTransform: Transform, SplinePoint: list of CustomSplinePoint, PlayInfo: RigRailPlayInfo
SetTargetLocation(Location: Vector)
ResetIgnoreActor()
AddIgnoreActor(IgnoreActor: Actor) -> IgnoreActor: Actor
```

### CustomRigRail_C

A rail for a camera. It also has the functions of [`CustomCameraRig_Rail`](../classes/CustomCameraRig_Rail.md).

`/Game/Blueprints/Battle/Blueprint/CamRigRail/CustomRigRail.CustomRigRail_C`, a kind of `CustomCameraRig_Rail`.

```lua
Reset Transform()
GetAdjustedCamOffsetTrans() -> Transform
```

### BPI_BattleField_C

Answered by `BattleField`.

`/Game/Blueprints/Battle/Blueprint/FieldChecker/BPI_BattleField.BPI_BattleField_C`, a kind of `Interface`.

```lua
BI_GetCommandBoxTransform() -> Trans: Transform
BI_ReplacePlayer(InDevilList: list of integer) -> NoUse: boolean
BI_IsReplaceFinished() -> IsFinished: boolean
BI_GetPlayerReplaceResult() -> TransformMap: map of integer to Transform
BI_GetAddPost(Index: integer) -> Output: SceneComponent
PrepareRenzokuBattle(EncountID: integer, IsEvent: boolean, EnemyIDs: list of integer, OnlyApplyEncountPostData: boolean)
GetRenzokuBattleEnemy() -> Enemy: list of CharaBase_C, EncountID: integer
IsEndPrepareRenzokuBattle() -> IsDone: boolean
```

### BattleField_C

The ground of a battle: it puts the enemies and the party in their places.

`/Game/Blueprints/Battle/Blueprint/FieldChecker/BattleField.BattleField_C`, a kind of `BattleFieldCheckerBase_C`.

```lua
ApplyEncount()
MakeEnemySide(symbolActor: CharaBase_C, aroundDevil: list of CharaBase_C, SpawnIDList: list of integer, IsRenzokuEncount: boolean) -> aroundDevil: list of CharaBase_C, SpawnIDList: list of integer
MakePlayerSide(isJump: boolean)
GetAddPost(index: integer) -> Output: SceneComponent
MakeEnemySideNoLoad(enemyList: list of CharaBase_C) -> enemyList: list of CharaBase_C
GetCommandBoxTransform() -> retValue: Transform
SetFieldCollisionEnable(sw: boolean)
```

### BattleFieldChecker_C

Looks for a place on the map where a battle fits, and says what was in the way.

`/Game/Blueprints/Battle/Blueprint/FieldChecker/BattleFieldChecker.BattleFieldChecker_C`, a kind of `Actor`.

```lua
Evt_Err_CeilingFinished()
Evt_Err_Chip_Angle_Finished()
Evt_Err_Chip_Ceiling(inMesh: Object, obstacle: Object)
Evt_Err_Chip_Bottom(inMesh: Object)
Evt_Err_Chip_Angle(inMesh: Object, angle: number)
Evt_Err_EnemyField(angle: number)
Evt_Err_PlayerField(angle: number)
Evt_Err_Origin()
Evt_AboutAngle()
Evt_Success()
Evt_TraceBottom()
Evt_TraceCeiling()
Evt_Failed()
Evt_TraceAngle()
StartTrace()
TraceGroundObject(Base: Vector, Direction: Vector, Length: number, Radius: number, DrawDebugType: EDrawDebugTrace) -> Hit: boolean, Location: Vector, Normal: Vector, Surface: EPhysicalSurface, HitActor: Actor, HitComponent: PrimitiveComponent
HiddenObject(actor: Actor)
AroundSearch()
TriNormal(v0: Vector, v1: Vector, v2: Vector) -> Vector
ChipNormal(inChip: SceneComponent) -> hit: boolean, location: Vector, normal: Vector
```

### BattleFieldCheckerBase_C

Looks for a place on the map where a battle fits: enough ground, no slope, no ceiling too low.

`/Game/Blueprints/Battle/Blueprint/FieldChecker/BattleFieldCheckerBase.BattleFieldCheckerBase_C`, a kind of `BattleFieldWorkBase`.

```lua
Evt_BattleFinished()
Evt_Err_Bottom(inMesh: Object)
Evt_CellingFinished()
Evt_Err_Celling(inMesh: Object, ErrorObject: Object)
Evt_ChipAngleFinished()
Evt_Err_ChipAngle(inMesh: Object, angle: number)
Evt_Err_Origin()
Evt_Err_EFAngle(angle: number)
Evt_Err_PFAngle(angle: number)
Evt_AboutAngle()
Evt_Success()
Evt_TraceBottom()
Evt_TraceCeiling()
Evt_Failed()
Evt_TraceAngle()
StartTrace()
TraceGroundObject(Base: Vector, Direction: Vector, Length: number, Radius: number, DrawDebugType: EDrawDebugTrace) -> Hit: boolean, Location: Vector, Normal: Vector, Surface: EPhysicalSurface, HitActor: Actor, HitComponent: PrimitiveComponent
HiddenObject(actor: Actor)
AroundSearch()
TriNormal(v0: Vector, v1: Vector, v2: Vector) -> Vector
ChipNormal(inChip: SceneComponent) -> hit: boolean, location: Vector, normal: Vector
Initialize()
SetAllVisibility(sw: boolean)
ChipTraceGround(chipLocationPoint: list of SceneComponent, upVector: Vector) -> chipLocationPoint: list of SceneComponent, hit: boolean, location: Vector, normal: Vector
DebugLog(str: string)
DisableMeshCollision()
GetEncountIDStr(inValue: integer) -> retValue: string
ApplyEncountPostData() -> IsDone: boolean
```

### EnemyFieldBase_C

The enemies' half of the ground.

`/Game/Blueprints/Battle/Blueprint/FieldChecker/EnemyFieldBase.EnemyFieldBase_C`, a kind of `Actor`.

```lua
DisableMeshCollision()
```

### EnemyPlaceInField_C

Loads the enemies' figures and puts them on the ground, the leader and those around it.

`/Game/Blueprints/Battle/Blueprint/FieldChecker/EnemyPlaceInField.EnemyPlaceInField_C`, a kind of `ActorComponent`.

```lua
OutPutSetting()
LoadFinish()
LoadDevil()
SettingEnd()
SpawnEnemy(enemyIDList: list of integer, PostArray: list of SceneComponent, symbolActor: CharaBase_C, aroundDevil: list of CharaBase_C, RawEnemyIDList: list of integer, IsRenzokuEncount: boolean) -> enemyIDList: list of integer, PostArray: list of SceneComponent, aroundDevil: list of CharaBase_C, RawEnemyIDList: list of integer
EndBlankPosArray()
ApplyAroundDevil()
GetNearPosIndexDistance(targetActor: Actor) -> distance: number, posIndex: integer
SetCharaPos(inVec: Vector, NewRotation: Rotator, targetActor: CharaBase_C, isMoveTo: boolean)
IsSpawningEnemy() -> IsSpawning: boolean
ApplyRandomLeader()
```

### PlayerFieldBase_C

The party's half of the ground, with the place of each fighter.

`/Game/Blueprints/Battle/Blueprint/FieldChecker/PlayerFieldBase.PlayerFieldBase_C`, a kind of `Actor`.

```lua
DisableMeshCollision()
CalcChipLocation()
GetChipLocationAndRotation() -> WorldLocation: list of Vector, Rotation: Rotator
```

### PlayerPlaceInField_C

Puts the party's figures on the ground, and exchanges them when somebody is replaced. It also has the functions of [`BattlePlaceInFieldComponent`](../classes/BattlePlaceInFieldComponent.md).

`/Game/Blueprints/Battle/Blueprint/FieldChecker/PlayerPlaceInField.PlayerPlaceInField_C`, a kind of `BattlePlaceInFieldComponent`.

```lua
Evt_ReplaceFinished()
ReplacePlayer(inDevilList: list of integer)
SpawnPlayer(ChipLocation: list of Vector, ChipRotation: Rotator, isJump: boolean)
Evt_LoadFinished(retValue: CharaBase_C)
Evt_BackStep()
Evt_NkmSpawn()
RetrieveDevilPostData(DevilAssetID: integer) -> DevilPostData: ST_DevilPostData
```

### BPI_BattleSkillActionBase_C

Answered by `BattleSkillActionBase`.

`/Game/Blueprints/Battle/Blueprint/SkillAction/Common/BPI_BattleSkillActionBase.BPI_BattleSkillActionBase_C`, a kind of `Interface`.

```lua
BI_Com_ActorSetMotion(waitCommandIndex: integer, motionID: E_CHARA_MOTION_ID, waitMotionFinished: boolean) -> Com Index: integer
BI_Com_AttackMoveActor(waitCommandIndex: integer) -> Com Index: integer
BI_CallEvt_SkillPerformance(Step: integer)
BI_BlinkHitLight(PartyIndex: integer)
BI_AddPointLight_Auto(SkillLightData: BTL_ADD_SKILL_LIGHT_TASK_DATA)
BI_BeginHitStop()
BI_FirstSetting()
BI_RegisterDecal(Decal: DevilSpawnDecal_C) -> NoUse: boolean
BI_RegisterDecalComponent(Decal: MaterialAnimDecalComponent_C) -> NoUse: boolean
```

### BattleHitStopCtrl_C

Holds the picture still for a moment when a blow lands.

`/Game/Blueprints/Battle/Blueprint/SkillAction/Common/BattleHitStopCtrl.BattleHitStopCtrl_C`, a kind of `Actor`.

```lua
EndHitStop()
BeginHitStop()
InitTimeLine()
SetOverrideHitStopParam(OverrideParam: BattleSkillHitStop_T)
```

### BattleSkillActionBase_C

What every skill's scene has in common. It leads through the scene: the start, each hit, critical, counterattack, death, the end. The scenes of the skills are its children.

`/Game/Blueprints/Battle/Blueprint/SkillAction/Common/BattleSkillActionBase.BattleSkillActionBase_C`, a kind of `Actor`.

```lua
End_HitStop()
Begin_HitStop()
Event_CallHit()
Seq_UpdateState()
Seq_Finalize()
Seq_Finish()
Seq_Idle()
Seq_Dead()
Seq_Counter()
Seq_Critical()
Seq_Hit()
Seq_Introduction()
Evt_ApplyHit(waitCommandIndex: integer, hitEffect: integer, RelativeTransform: Transform, IsWorldRelative: boolean, LifeSec: number, TranslucencyPriority: integer, RotRandMin: number, RotRandMax: number, ApplyBlur: boolean, StartBlurAmount: number, EndBlurAmount: number, BlurStartKeepSec: number, BlurLerpSec: number, mainWork: BPI_BattleMain_C, partySystem: BPI_BattleParty_C, taskFactory: BPI_BattleTaskFactory_C)
LoadLightFuncMaterials()
Add Target Party PointLight Impl(PartyIndex: list of integer, LightData: BTL_ADD_SKILL_LIGHT_TASK_DATA)
TargetPointLightAutoUpdate(GroupID: integer, Color: CurveLinearColor, Intensity: CurveFloat, Radius: CurveFloat)
ActorPointLightAutoUpdate(GroupID: integer, Color: CurveLinearColor, Intensity: CurveFloat, Radius: CurveFloat)
BlinkHitLight_Impl()
Add Target Point Light Impl(PartyIndex: list of integer, LightData: BTL_ADD_SKILL_LIGHT_TASK_DATA)
Add Actor Point Light Impl(PartyIndex: list of integer, LightData: BTL_ADD_SKILL_LIGHT_TASK_DATA)
CallEvent()
IntroductionFunc()
HitFunc()
CriticalFunc()
CounterFunc()
DeadFunc()
Com_ActorSetMotion(waitCommandIndex: integer, motionID: E_CHARA_MOTION_ID, waitMotionFinished: boolean, StartPosition: number, IsPlayOneScale: boolean) -> Com Index: integer
Initialize()
IsValidCommandIndex(index: integer) -> retValue: boolean
AddComandID(index: integer)
Com_End()
Com_SetCamActorRelative(waitCommandIndex: integer, cameraName: string, waitHokan: boolean) -> ComIndex: integer
GetComandID(index: integer) -> retValue: integer
Com_PlayEffectActor(waitCommandIndex: integer, playIndex: integer, socketName: string, RelativeTransform: Transform, IsWorldRelative: boolean, LifeSec: number, TranslucencyPriority: integer, RotYawRandMin: number, RotYawRandMax: number, IsIgnoreSideScale: boolean) -> ComIndex: integer
Com_PlayEffectTarget(waitCommandIndex: integer, playIndex: integer, socketName: string, RelativeTransform: Transform, IsWorldRelative: boolean, LifeSec: number, TranslucencyPriority: integer, RotYawRandMin: number, RotYawRandMax: number, HideInReflection: boolean, HideInAbsorbAndBlock: boolean, IsIgnoreSideScale: boolean) -> ComIndex: integer
Com_WaitTime(waitCommandIndex: integer, deltaTime: number) -> ComIndex: integer
IdleFunc()
CheckIntroduction()
Com_CamShake(waitCommandIndex: integer, CamShakeTableIndex: integer, ShakeScale: number, IsMultiHit: boolean, IsCheckHit: boolean) -> ComIndex: integer
Com_RadialBlurTarget(waitCommandIndex: integer, socketName: string, Offset: Vector, damageValue: number, StartAmount: number, EndAmount: number, StartKeepSec: number, LerpSec: number, HideInReflection: boolean, HideInAbsorbAndBlock: boolean) -> ComIndex: integer
Com_RadialBlurOff(waitCommandIndex: integer) -> ComIndex: integer
GetBeforCommandIndex() -> RetComIndex: integer
CheckHit()
Com_DeadTarget(waitCommandIndex: integer) -> ComIndex: integer
CheckDead()
FinishFunc()
IsFinished() -> retValue: boolean
CheckCounter()
Com_AttackMoveActor(waitCommandIndex: integer) -> ComIndex: integer
Com_SetCamTargetRelative(waitCommandIndex: integer, cameraName: string, waitHokan: boolean, IsConsiderActorLocation: boolean, ResetCharaParticle: boolean) -> ComIndex: integer
IsUnitMotionEndAll() -> retValue: boolean
Com_MessageShowSkillName(waitCommandIndex: integer) -> ComIndex: integer
Com_MessageHide(waitCommandIndex: integer) -> ComIndex: integer
FinalizeFunc()
CheckFinish()
ApplyHit_One(inTarget: SkillActionTargetInfo, hitEffect: integer, waitTaskList: list of integer, RelativeTransform: Transform, IsWorldRelative: boolean, LifeSec: number, TransPrio: integer, RotRandMin: number, RotRandMax: number, ApplyBlur: boolean, StartBlurAmount: number, EndBlurAmount: number, BlurStartKeepSec: number, BlurLerpSec: number, mainWork: BPI_BattleMain_C, partySystem: BPI_BattleParty_C, taskFactory: BPI_BattleTaskFactory_C, IsReflection: boolean, waitTaskList2: list of integer) -> waitTaskList: list of integer, waitTaskList2: list of integer, RetComIDs: list of integer, RetNecessaryWaitComID: list of integer
Com_ApplyHit(waitCommandIndex: integer, hitEffect: integer, RelativeTransform: Transform, IsWorldRelative: boolean, LifeSec: number, TranslucencyPriority: integer, RotYawRandMin: number, RotYawRandMax: number, ApplyBlur: boolean, StartBlurAmount: number, EndBlurAmount: number, BlurStartKeepSec: number, BlurLerpSec: number) -> ComIndex: integer
Com_PlayEffect(waitCommandIndex: integer, playIndex: integer, socketName: string, RelativeTransforn: Transform, IsWorldRelative: boolean, LifeSec: number, TranslucencyPriority: integer, RotYawRandMin: number, RorYawRandMax: number, IsIgnoreSideScale: boolean) -> ComIndex: integer
ApplyStateFunc()
ApplyUnitState()
CheckApplyUnitState()
HitPrevFunc()
CallApplyHitFunc()
Com_ReserveApplyHit() -> retValue: integer
ApplyPartyPanel()
FindUnit(PartyIndex: integer) -> Unit: CharaBase_C
Com_PlayEffectPair(waitCommandIndex: integer, playIndex: integer, LifeSec: number, TranslucencyPriority: integer, EfffectType: E_BTL_EFFECT_TYPE, EffectForm: E_BTL_EFFECT_FORM, ActorSocketName: string, ActorSocketRelative: Transform, TargetSocketName: string, BulletSpeed: number, BulletTangentDeg: integer, Gravity: number, ExtensionDistance: number, HideInReflection: boolean, HideInAbsorbAndBlock: boolean, KeepBallEffect: boolean) -> ComIndex: integer, EffectID: list of integer
BIGetMainWork() -> NewParam: BPI_BattleMain_C
ApplyDamageMotion(waitTaskList: list of integer, partyIndex: integer, partySystem: BPI_BattleParty_C, taskFactory: BPI_BattleTaskFactory_C, motionType: integer) -> waitTaskList: list of integer, retPecID: integer
Com_ActorAction(waitCommandIndex: integer, action: E_CHARA_ACTION_TYPE, option: integer) -> Com Index: integer
Com_SetCamOriginRelative(waitCommandIndex: integer, cameraName: string, waitHokan: boolean) -> ComIndex: integer
Com_Finish()
CheckAnimNotify()
Com_SetAnimNotifyEffect(EffectID: integer, TranslucencyPrio: integer)
Com_SetBiAttackWaitTime(DeltaTime: number)
BIGetTaskFactory() -> retValue: BPI_BattleTaskFactory_C
BIGetPartySystem() -> retValue: BPI_BattleParty_C
Com_AddActorPointLight(SocketName: name, OffsetPos: Vector, LightFuncMaterialIndex: integer, GroupID: integer, IsCastShadow: boolean, IsFollowSokect: boolean, IsCharaOnly: boolean)
Com_UpdateActorPointLight(GroupID: integer, Color: LinearColor, Intensity: number, AttenuationRadius: number, LightFalloffExponent: number)
Com_AddTargetPointLight(SocketName: name, OffsetPos: Vector, LightFuncMaterialIndex: integer, GroupID: integer, IsCastShadow: boolean, IsFollowSocket: boolean, HideInReflection: boolean, HideInAbsorbAndBlock: boolean, IsCharaOnly: boolean)
Com_UpdateTargetPointLight(GroupID: integer, Color: LinearColor, Intensity: number, AttenuationRadius: number, LightFalloutExponent: number)
InitAllPointLight()
OnApplyHitFunc()
Com_InitActorPointLight()
InitPointLight(PointLights: list of SkillActionPointLight_C) -> PointLights: list of SkillActionPointLight_C
Com_InitTargetPointLight()
UpdatePointLight(LightArray: list of SkillActionPointLight_C, NewLightColor: LinearColor, NewIntensity: number, NewRadius: number, NewLightFalloffExponent: number, GroupID: integer) -> LightArray: list of SkillActionPointLight_C
AddPointLight(socketName: name, partyIndex: integer, TargetArray: list of SkillActionPointLight_C, LightFuncMaterial: MaterialInterface, IsCastShadow: boolean, OffsetPos: Vector, IsFollowSocket: boolean, GroupID: integer, IsLightForBlink: boolean, IsPartyCentor: boolean, IsMagatsuhi: boolean, CheckSocketExist: boolean) -> TargetArray: list of SkillActionPointLight_C, AddedLight: SkillActionPointLight_C
PutOnRadialForce()
ActivateRadialForce()
ApplyDrain(waitTaskList: list of integer, waitTaskList2: list of integer) -> waitTaskList: list of integer, waitTaskList2: list of integer, retComIDs: list of integer
Skill Info Mess Task(waitTaskList: list of integer, timing: E_SKILL_INFO_MESS_TIMING, taskFactory: BPI_BattleTaskFactory_C, IsHandleAllSkills: boolean) -> waitTaskList: list of integer, TaｓｋID: integer
SkillMasterEffectTask(waitTaskList: list of integer) -> waitTaskList: list of integer, ComIndex: list of integer
ReservePerform_OnApplyHitFunc(WaitCommandList: list of integer) -> WaitCommandList: list of integer
Supervise_OnApplyHitFunc()
CallMainAction()
CalcAvoidDirection(TargetIndex: integer) -> RetVal: E_AVOID_DIRECTION
IsAnyHit() -> retValue: boolean
BIGetSound() -> retValue: BPI_BattleSoundManager_C
IsBstAny() -> retValue: boolean
Com_SetAnimCamActorRelative(waitCommandIndex: integer, asset: CameraAnimationAsset, blendInTime: number, blendOutTime: number, HideOtherActor: boolean, HideAllActor: boolean, HideOtherTarget: boolean, HideAllTarget: boolean, OriginTransSocket: name, OffsetTrans: Transform, HaveToCleanUp: boolean, IsPlayOneScale: boolean, ResetCharaParticle: boolean) -> ComIndex: integer
Com_SetAnimCamTargetRelative(waitCommandIndex: integer, asset: CameraAnimationAsset, blendInTime: number, blendOutTime: number, HideOtherActor: boolean, HideAllActor: boolean, HideOtherTarget: boolean, HideAllTarget: boolean, OriginTransSocket: name, OffsetTrans: Transform, HaveToCleanUp: boolean, ResetCharaParticle: boolean) -> ComIndex: integer
Com_SetAnimCamOriginRelative(waitCommandIndex: integer, asset: CameraAnimationAsset, blendInTime: number, blendOutTime: number, OffsetTrans: Transform, HideOtherActor: boolean, HideAllActor: boolean, HideOtherTarget: boolean, HideAllTarget: boolean, HaveToCleanUp: boolean, IsPlayOneScale: boolean) -> ComIndex: integer
RetrieveHitEffect(DamageType: E_BTL_DAMAGE_HIT_TYPE, EffectIndex: integer, CriticalLevel: integer, IsAnimNotify: boolean, IsPlaySkillEffect: boolean, mainWork: BPI_BattleMain_C, partySystem: BPI_BattleParty_C, isReflection: boolean) -> SkillEffect: SkillActionEffect, IsHitStamp: boolean, IsCritical: boolean, IsAddCriticalSE: boolean
AddRandomRoll(InTransform: Transform, min: number, Max: number) -> Transform, InTransform: Transform
Com_PlayEffectActorParty(waitCommandIndex: integer, playIndex: integer, socketName: string, RelativeTransform: Transform, IsWorldRelative: boolean, LifeSec: number, TranslucencyPriority: integer, RotYawRandMin: number, RotYawRandMax: number) -> ComIndex: integer
GetPartyCenter(PartyIndex: integer, SocketName: name, partySystem: BPI_BattleParty_C) -> Pos: Vector, Normal: Vector, forward: Vector
Com_PlayEffectTargetParty(waitCommandIndex: integer, playIndex: integer, socketName: string, RelativeTransform: Transform, IsWorldRelative: boolean, LifeSec: number, TranslucencyPriority: integer, RotYawRandMin: number, RotYawRandMax: number) -> ComIndex: integer
Com_CallSkillPerformance(WaitCommandIndex: integer, PerformanceStep: integer, RemainSec: number) -> ComIndex: integer
GetTargetPartyIndex() -> index: list of integer
GetTargetCenter(PartyIndex: list of integer, SocketName: name, partySystem: BPI_BattleParty_C, forMagatsuhiSkill: boolean) -> PartyIndex: list of integer, Pos: Vector, Normal: Vector, forward: Vector, DefenseArea: number
Com_PlayerEscape(waitCommandIndex: integer, length: number, moveTime: number, waitMoveFinish: boolean) -> ComIndex: integer
Com_MemberAction(waitCommandIndex: integer, action: E_CHARA_ACTION_TYPE, option: integer) -> Com Index: integer
Com_MessageShowCommonMessage(waitCommandIndex: integer, commonMsgID: integer) -> ComIndex: integer
Com_IgnoreCounterStop(Actor: Actor)
BIGetPostProcess() -> retValue: BPI_BattlePostProcessCtrl_C
Com_ActorMoveToTarget(waitCommandIndex: integer, DistanceFromTarget: number, moveTime: number, waitMoveFinish: boolean, CheckTargetDefenseArea: boolean, CheckActorAttackReach: boolean, ConsiderActorScale: boolean, IgnoreCharaCollision: boolean) -> ComIndex: integer
GetShakeScale(targetPartyIndex: integer) -> retValue: number
OnSkillHitFunc()
CallApplyHit_OnPlayEffectFunc()
Com_FadeOut(WaitCommandIndex: integer, IsWhite: boolean, DurationSec: number) -> ComIndex: integer
Com_FadeIn(WaitCommandIndex: integer, IsWhite: boolean, DurationSec: number) -> ComIndex: integer
IsWaitComDone(WaitComIDs: list of integer) -> WaitComIDs: list of integer, IsDone: boolean
Com_AddDecalActor(WaitCommandIndex: integer, DecalMaterial: MaterialInstance, MaterialAnimSetting: list of MaterialAnimSetting_T, DecalSize: Vector, OffsetLocation: Vector, AttachPointName: name, OverrideLifeSec: number, LocationType: EAttachLocation, Rotation: Rotator, RotationRandMin: number, RotationRandMax: number, AbsolutelyNoRotation: boolean, CastOnlyStaticMesh: boolean) -> MaterialAnimSetting: list of MaterialAnimSetting_T, ComIndex: integer
Com_AddDecalTarget(WaitCommandIndex: integer, DecalMaterial: MaterialInstance, MaterialAnimSetting: list of MaterialAnimSetting_T, DecalSize: Vector, OffsetLocation: Vector, AttachPointName: name, OverrideLifeSec: number, LocationType: EAttachLocation, Rotation: Rotator, RotationRandMin: number, RotationRandMax: number, HideInReflection: boolean, HideInAbsorbAndBlock: boolean, AbsolutelyNoRotation: boolean, CastOnlyStaticMesh: boolean) -> MaterialAnimSetting: list of MaterialAnimSetting_T, RetPecID: integer
Com_AddDecalActorParty(WaitCommandIndex: integer, DecalMaterial: MaterialInstance, MaterialAnimSetting: list of MaterialAnimSetting_T, DecalSize: Vector, OffsetLocation: Vector, AttachPointName: name, Rotation: Rotator, RotationRandMin: number, RotationRandMax: number, AbsolutelyNoRotation: boolean, CastOnlyStaticMesh: boolean) -> MaterialAnimSetting: list of MaterialAnimSetting_T, ComIndex: integer
Com_AddDecalTargetParty(WaitCommandIndex: integer, DecalMaterial: MaterialInstance, MaterialAnimSetting: list of MaterialAnimSetting_T, DecalSize: Vector, OffsetLocation: Vector, AttachPointName: name, Rotation: Rotator, RotationRandMin: number, RotationRandMax: number, AbsolutelyNoRotation: boolean, CastOnlyStaticMesh: boolean) -> MaterialAnimSetting: list of MaterialAnimSetting_T, ComIndex: integer
BlinkHitLight(PartyIndex: integer)
GetHitLightData() -> IsValid: boolean, LightData: BattleSkillLight_t
LoadBattleSkillLightList()
SetPlayRate(PlayRate: number)
GetPlayRate() -> PlayRate: number
Com_CamShakeByRowName(waitCommandIndex: integer, TableRowName: string, ShakeScale: number, IsMultiHit: boolean, IsCheckHit: boolean) -> ComIndex: integer
Com_AddActorPointLight_Auto(WaitCommandIndex: integer, SocketName: name, OffsetPos: Vector, LightFuncMaterialIndex: integer, GroupID: integer, IsCastShadow: boolean, IsFollowSokect: boolean, Color: CurveLinearColor, Intensity: CurveFloat, Radius: CurveFloat, LightFalloffExponent: CurveFloat, IsCharaOnly: boolean) -> ComIndex: integer
InitLightUpdaterTimeline(Timeline: TimelineComponent, ColorCurve: CurveLinearColor, IntensityCurve: CurveFloat, RadiusCurve: CurveFloat)
AddActorPointLight_Auto_Impl(SkillLightData: BTL_ADD_SKILL_LIGHT_TASK_DATA)
AddTargetPointLight_Auto_Impl(SkillLightData: BTL_ADD_SKILL_LIGHT_TASK_DATA)
Com_AddTargetPointLight_Auto(WaitCommandIndex: integer, SocketName: name, OffsetPos: Vector, LightFuncMaterialIndex: integer, GroupID: integer, IsCastShadow: boolean, IsFollowSokect: boolean, Color: CurveLinearColor, Intensity: CurveFloat, Radius: CurveFloat, LightFalloffExponent: CurveFloat, HideInReflection: boolean, HideInAbsorbAndBlock: boolean, IsCharaOnly: boolean) -> ComIndex: integer
Com_CamShakeByClass(waitCommandIndex: integer, CamShakeClass: class of MatineeCameraShake, ShakeScale: number, IsMultiHit: boolean, IsCheckHit: boolean) -> ComIndex: integer
Com_RadialBlurActor(waitCommandIndex: integer, socketName: string, Offset: Vector, damageValue: number, StartAmount: number, EndAmount: number, StartKeepSec: number, LerpSec: number, IgnoreSideScale: boolean) -> ComIndex: integer
Com_RadialBlurTargetParty(waitCommandIndex: integer, socketName: string, Offset: Vector, damageValue: number, StartAmount: number, EndAmount: number, StartKeepSec: number, LerpSec: number) -> ComIndex: integer
Com_RadialBlurActorParty(waitCommandIndex: integer, socketName: string, Offset: Vector, damageValue: number, StartAmount: number, EndAmount: number, StartKeepSec: number, LerpSec: number) -> ComIndex: integer
Com_AddActorPartyPointLight(SocketName: name, OffsetPos: Vector, LightFuncMaterialIndex: integer, GroupID: integer, IsCastShadow: boolean, IsFollowSokect: boolean, IsCharaOnly: boolean)
Com_AddTargetPartyPointLight(SocketName: name, OffsetPos: Vector, LightFuncMaterialIndex: integer, GroupID: integer, IsCastShadow: boolean, IsFollowSocket: boolean, IsCharaOnly: boolean)
Com_AddActorPartyPointLight_Auto(WaitCommandIndex: integer, SocketName: name, OffsetPos: Vector, LightFuncMaterialIndex: integer, GroupID: integer, IsCastShadow: boolean, IsFollowSokect: boolean, Color: CurveLinearColor, Intensity: CurveFloat, Radius: CurveFloat, LightFalloutExponent: CurveFloat, IsCharaOnly: boolean) -> ComIndex: integer
Com_AddTargetPartyPointLight_Auto(WaitCommandIndex: integer, SocketName: name, OffsetPos: Vector, LightFuncMaterialIndex: integer, GroupID: integer, IsCastShadow: boolean, IsFollowSokect: boolean, Color: CurveLinearColor, Intensity: CurveFloat, Radius: CurveFloat, LightFalloffExponent: CurveFloat, IsCharaOnly: boolean) -> ComIndex: integer
ActivatePointLightUpdate(PointLight: SkillActionPointLight_C, LightData: BTL_ADD_SKILL_LIGHT_TASK_DATA) -> LightData: BTL_ADD_SKILL_LIGHT_TASK_DATA
Com_AddDecalToEffect(WaitCommandIndex: integer, EffectID: list of integer, DecalMaterial: MaterialInstance, MaterialAnimSetting: list of MaterialAnimSetting_T, LoopTimes: integer, CycleSec: number, Rotation: Rotator, RotationRandMin: number, RotationRandMax: number, Size: Vector, AbsolutelyNoRotation: boolean, CastOnlyStaticMesh: boolean) -> EffectID: list of integer, MaterialAnimSetting: list of MaterialAnimSetting_T, ComIndex: integer
IsExistNotifyInMotion(ActorIndex: integer, MotionID: E_CHARA_MOTION_ID, NotifyName: string) -> IsExist: boolean
CheckIntorAnimNotify()
AddIntroForceBreakTask(PecID: integer)
AddRandomYaw(InTransform: Transform, min: number, Max: number) -> Transform, InTransform: Transform
PrepareReflexCam()
AddTargetDeadTask(WaitList: list of integer, DeadTarget: list of integer, SkillActionTargetInfo: SkillActionTargetInfo) -> WaitList: list of integer, DeadTarget: list of integer
CalcReflexTarget(TargetIndex: integer) -> IsExist: boolean, ReflexTargetIndex: integer
GetDamageMotionType(partyIndex: integer, damageHitType: E_BTL_DAMAGE_HIT_TYPE, isDead: boolean, bst: integer, partySystem: BPI_BattleParty_C, isResist: boolean, isGuard: boolean, IsWeak: boolean) -> DamageMotionIndex: integer
GetBstSEArray(badstatus: integer, appear: E_CHARA_BAD_STATUS_APPEAR) -> retValue: list of SoundAtomCue
AddPointLightAuto_Impl(SkillLightData: BTL_ADD_SKILL_LIGHT_TASK_DATA)
AddBarrierReactionTask(TaskFactory: BPI_BattleTaskFactory_C, WaitTaskList: list of integer, TargetIndex: integer, Reaction: E_BTL_REFLECT_RES_TYPE, WaitSec: number) -> WaitTaskList: list of integer, RetPecIDs: list of integer
Com_OverrideBarrierTiming(WaitCommandIndex: integer)
CalcAttackMoveSec(Attacker: CharaBase_C, TargetLocation: Vector, TargetDefenseArea: number) -> Sec: number
Com_ReserveApplyDrain()
Com_ApplyDrain(WaitCommandIndex: integer) -> ComIndex: integer
BIGetMainInterface() -> AsBPI Main Interface: BPI_MainInterface
PartyUtil() -> PartyUtil: BPI_PTUtilInterface
BIGetPTUnitInterface() -> AsBPI PTBPInterface: BPI_PTBPInterface_C
BIGetPTBadStatusInterface() -> AsBPI PTBad Status Interface: BPI_PTBadStatusInterface
AddMagGaugeTask(waitTaskList: list of integer) -> waitTaskList: list of integer, ComIndex: list of integer
Com_ActorLookTarget(waitCommandIndex: integer, LookSpeed: number, waitLookFinish: boolean) -> ComIndex: integer
AdjustCameraName(Input: string) -> Output: string, IsAttack: boolean
Com_Introduction_100_Series(WaitCommandIndex: integer, cameraName: string) -> ComIndex: integer
Com_Introduction_200_Series(WaitCommandIndex: integer, cameraName: string) -> ComIndex: integer
Com_Introduction_300_Series(WaitCommanIndex: integer, cameraName: string) -> ComIndex: integer
Com_Introduction_400_Series(WaitCommandIndex: integer, cameraName: string) -> ComIndex: integer
Com_Introduction_500_Series(WaitCommandIndex: integer, cameraName: string) -> ComIndex: integer
Com_Introduction_600_Series(WaitCommandIndex: integer, cameraName: string) -> ComIndex: integer
Com_Introduction_700_Series(WaitCommandIndex: integer, cameraName: string) -> ComIndex: integer
Com_Introduction_800_Series(WaitCommandIindex: integer, cameraName: string) -> ComIndex: integer
Com_Introduction_900_Series(WaitCommandIndex: integer, cameraName: string) -> ComIndex: integer
AddReichiPointTask(waitTaskList: list of integer) -> waitTaskList: list of integer, ComIndex: list of integer
AddActorBstTask(waitTaskList: list of integer) -> waitTaskList: list of integer, ComIndex: list of integer
IsTargetHitStan() -> IsStan: boolean
StartLookAt(Socket: name)
StopLookAt()
StartLookAt_OnlyTarget(Socket: name)
StopLookAt_OnlyTarget()
IsOverrideTargetLocation(PartyIndex: integer) -> IsOverride: boolean, OverrideSocket: name
Com_PlayEffectAbsorption(WaitCommandIndex: integer, AbsorptionPointSocket: name, AbsorptionPointOffset: Vector, AbsorptionParam: CurveVector, IsReverse: boolean) -> ComIndex: integer
ActorBeHomePerformance()
IsEndActorBeHomePerformance() -> IsEnd: boolean
ActorAppearPerformance()
CheckAnimNotify_RapidReturn()
Com_EnemyAction(waitCommandIndex: integer, action: E_CHARA_ACTION_TYPE, option: integer) -> Com Index: integer
Com_EnemyMotion(waitCommandIndex: integer, Motion: E_CHARA_MOTION_ID, IgnoreBst: list of E_BAD_STATUS) -> IgnoreBst: list of E_BAD_STATUS, Com Index: integer
IsTargetDead() -> IsDead: boolean
OnJustBeforeApplyHitFunc()
IsJustBeforeApplyHitTiming(PartyIndex: integer) -> IsTiming: boolean
RetrieveNotifyTiming(ActorIndex: integer, MotionID: E_CHARA_MOTION_ID, NotifyName: string, IsReverseSearch: boolean) -> Timing: number, IsExist: boolean
Com_ReserveJustBeforeApplyHit(JustBeforeSec: number, IsDefaultTiming: boolean)
Com_MemberMotion(waitCommandIndex: integer, Motion: E_CHARA_MOTION_ID, IgnoreBst: list of E_BAD_STATUS) -> IgnoreBst: list of E_BAD_STATUS, Com Index: integer
SetHitStopParameter(Parameter: BattleSkillHitStop_T)
Com_BeginSkillHitStop(WaitCommandIndex: integer) -> ComIindex: integer
UI_IConTask(taskFactory: BPI_BattleTaskFactory_C, waitTaskList: list of integer, targetIndex: integer, resist: boolean, guard: boolean, combo: boolean, weak: boolean, miss: boolean, block: boolean) -> waitTaskList: list of integer, retList: list of integer
CalcUnitSocketLocation(PartyIndex: integer, SocketName: name, BPI_BattleParty: BPI_BattleParty_C, forTarget: boolean) -> Root: Vector, SocketLocation: Vector, Rotate: Rotator, Valid: boolean
GetSkillArea() -> E_SKILL_TARGET
IsThisOneTargetSkill() -> IsOneTarget: boolean
Com_SetAnimCamActorRelative_BySize(waitCommandIndex: integer, asset: list of CameraAnimationAsset, LarpAlpha: CurveFloat, blendInTime: number, blendOutTime: number, HideOtherActor: boolean, HideAllActor: boolean, HideOtherTarget: boolean, HideAllTarget: boolean, OriginTransSocket: name, OffsetTrans: Transform, HaveToCleanUp: boolean, IsPlayOneScale: boolean, ResetCharaParticle: boolean) -> asset: list of CameraAnimationAsset, ComIndex: integer
CalcTargetCamAnim(CameraAnims: list of CameraAnimationAsset, LeapAlpha: CurveFloat) -> CameraAnims: list of CameraAnimationAsset, CameraAnim: CameraAnimationAsset, CameraAnim2nd: CameraAnimationAsset, LerpAlpha: number
Com_SetAnimCamTargetRelative_BySize(waitCommandIndex: integer, asset: list of CameraAnimationAsset, LerpAlpha: CurveFloat, blendInTime: number, blendOutTime: number, HideOtherActor: boolean, HideAllActor: boolean, HideOtherTarget: boolean, HideAllTarget: boolean, OriginTransSocket: name, OffsetTrans: Transform, HaveToCleanUp: boolean, ResetCharaParticle: boolean) -> asset: list of CameraAnimationAsset, ComIndex: integer
Com_SetAnimCamOriginRelative_BySize(waitCommandIndex: integer, asset: list of CameraAnimationAsset, LerpAlpha: CurveFloat, blendInTime: number, blendOutTime: number, OffsetTrans: Transform, HideOtherActor: boolean, HideAllActor: boolean, HideOtherTarget: boolean, HideAllTarget: boolean, HaveToCleanUp: boolean, IsPlayOneScale: boolean) -> asset: list of CameraAnimationAsset, ComIndex: integer
Com_CamDepthOfField(WaitCommandIndex: integer, FocalDistance: number, Scale: number, DurationSec: number) -> ComIndex: integer
Com_Introduction_Item() -> ComIndex: integer
IntroductionItemFunc()
GetActorPartyIndex() -> index: integer
Com_TargetMotion(waitCommandIndex: integer, Motion: E_CHARA_MOTION_ID, RandomTiming: boolean) -> Com Index: integer
TargetLookToActor(waitTaskList: list of integer) -> waitTaskList: list of integer
IsHitTarget(TargetIndex: integer) -> IsHit: boolean
Com_SetSequencerCamTargetRelative(waitCommandIndex: integer) -> ComIndex: integer
Com_Introduction_Melee(WaitCommandIndex: integer, MeleeStartDistance: number) -> ComIndex: integer
CalcMotionStartPosition(PartyIndex: integer, MotionID: E_CHARA_MOTION_ID, NotifyName: string, OffsetPosition: number) -> StartPosition: number
ApplyDebugParam()
IsTargetOnlyActor() -> boolean
IsTargetContainsActor() -> boolean
CalcUnitTall(PartyIndex: integer) -> Tall: number
UndoDebugParam()
CalcPartyVisibilitySituation(HideOtherActor: boolean, HideAllActor: boolean, HideOtherTarget: boolean, HideAllTarget: boolean) -> VisiblePartyIndex: list of integer, InvisiblePartyIndex: list of integer
IsNormalAttack() -> boolean
GetPlayParam(OutEffectPlayParam: list of BTL_EFFECT_PLAY_PARAM, OutLightPlayParam: list of BTL_LIGHT_PLAY_PARAM, TrashActor: list of Actor, TrashComponent: list of ActorComponent) -> OutEffectPlayParam: list of BTL_EFFECT_PLAY_PARAM, OutLightPlayParam: list of BTL_LIGHT_PLAY_PARAM, TrashActor: list of Actor, TrashComponent: list of ActorComponent
IsSkippable() -> IsSkipable: boolean
IsReflected() -> IsReflected: boolean
Com_PlayEffectPairTargetParty(waitCommandIndex: integer, playIndex: integer, LifeSec: number, TranslucencyPriority: integer, EfffectType: E_BTL_EFFECT_TYPE, EffectForm: E_BTL_EFFECT_FORM, ActorSocketName: string, ActorSocketRelative: Transform, TargetSocketName: string, BulletSpeed: number, BulletTangentDeg: integer, Gravity: number, ExtensionDistance: number, HideInReflection: boolean, HideInAbsorbAndBlock: boolean) -> ComIndex: integer, EffectID: list of integer
Update(DeltaSec: number)
OutOfBattleSetting(ActorIndex: integer)
FirstSetting()
BIGetPTFlagInterface() -> AsBPI PTFlag Interface: BPI_PTFlagInterface
AddFirstSettingTask(WaitTaskList: list of integer) -> WaitTaskList: list of integer
CheckLastAnimCamera()
AnimNotifyState_Reset()
GetNahobinoMotion(Skill ID: integer) -> E_NAHOBINO_SKILL_MOTION
IsForcedSkip() -> Skip: boolean
CheckBarrierReactionEnd()
CheckUseReflexCam()
SetAlreadyCameraChanged(IsTrue: boolean)
DamageResultSetting() -> IsReflected: boolean, Is1vs1Reflect: boolean
SetChantCameraFront(Enable: boolean)
GetSkillHitStampType() -> E_SKILL_HIT_STAMP_TYPE
CalcAttackMotion(ActorIndex: integer) -> AttackMotion: E_CHARA_MOTION_ID
CalcSkillMotion(ActorIndex: integer) -> MotionID: E_CHARA_MOTION_ID
ValueSelect(PlayerSideValue: number, EnemySideValue: number) -> Distance: number
NoApplyHit()
IsBstOnlySkill() -> IsBstOnly: boolean
IsSkillForActorSide() -> IsForActorSide: boolean
GetHeroIndex() -> Index: integer
TranslateExtraActionToBadStatus(ExtraAction: E_BTL_EXTRA_ACTION) -> BadStatus: E_BAD_STATUS
AddNoticeSkillChangedTask(BadStatusType: list of E_BAD_STATUS)
CalcRandomNumPos(DirectionNum: integer, DivisionNum: integer, MinimumNum: integer, RandomPos: list of integer) -> RandomPos: list of integer
CalcSkipCameraName(IsReflected: boolean) -> CameraName: string
CheckChangeCamera()
CalcDamagePosOffset(PosNo: integer, NumPosDirection: integer) -> PosNo: integer, Offset: Vector
CheckTargetResType(SkillActionTargetInfo: SkillActionTargetInfo, ResType: E_BTL_REFLECT_RES_TYPE) -> IsTheSameResType: boolean
KuishibariInfoMessTask(waitTaskList: list of integer, timing: E_SKILL_INFO_MESS_TIMING, taskFactory: BPI_BattleTaskFactory_C) -> waitTaskList: list of integer, TaｓｋID: list of integer
CalcMoveDestLocation() -> Location: Vector, Ave: Vector, DistFromTarget: number
Com_ActorMoveToTargetLocation(waitCommandIndex: integer, DestLocation: Vector, LookLocation: Vector, moveTime: number, waitMoveFinish: boolean) -> ComIndex: integer
IsInvalidData(HitType: E_BTL_DAMAGE_HIT_TYPE, Damage: integer, DamgeReal: integer, Rec: integer, DamageMP: integer, RecMP: integer) -> IsInvalid: boolean
GetPartyRotation(PartyIndex: integer) -> Rotation: Rotator
InitAllDecals()
AddStopAllSE Task(WaitCommandIndex: integer) -> WaitPecID: integer
SetActorDitherOff()
InitActorDither()
MakeSkillName(id: integer, ActorIndex: integer) -> string, Aptitude: integer
IsAlreadyCameraChanged() -> Changed: boolean
IsUseAnimCam() -> IsUsed: boolean
IsThisCallSkill() -> IsCall: boolean
GetSkillType() -> Type: E_SKILL_TYPE
IsThisOneTargetCallSkill() -> IsOneTarget: boolean
Com_SetIgnoreSkip(waitCommandIndex: integer)
SetIgnoreSkillSkip()
AddStopAllParticleTask(WaitCommandIndex: integer) -> WaitPecID: integer
SetSkiped()
OverrideActorPartyIndex(PartyIndex: integer)
CalcActorLocation() -> ActorLocation: Vector
GetSkillID() -> ID: integer
IsCallWhiteOut() -> boolean
IsHeroDeadByReflection() -> IsDead: boolean
CheckMagatsuhiSkill() -> IsMagatsuhiSkill: boolean, IsFixMemberSkill: boolean
Check Model Load()
CheckCameraHinder(Delta: number)
CheckDoWhiteOut()
IsDeadImmortalBoss(PartyIndex: integer, KuishibariLevel: E_KUISHIBARI_LEVEL) -> IsDead: boolean
IsAllTargetDead() -> IsDead: boolean
IsWarpAtIntroductionMelee() -> m_IsWarpAtIntroductionMelee: boolean
SelectActorCameraName(PlayerSide: string, EnemySide: string) -> Camera: string
SelectTargetCameraName(PlayerSide: string, EnemySide: string) -> Camera: string
FinalizeCameraHinder(Immediately: boolean)
RestoreCharaScale()
Com_MagatsuhiActorSetPosition(waitCommandIndex: integer, PutOnRelativeDegree: boolean, RelativeDegree: number) -> Com Index: integer
Com_MagatsuhiActorResetVisibilityAndScale(waitCommandIndex: integer, ActorVisible: boolean) -> Com Index: integer
Com_PlayEffectMagatsuhiActorParty(waitCommandIndex: integer, playIndex: integer, socketName: string, RelativeTransform: Transform, IsWorldRelative: boolean, LifeSec: number, TranslucencyPriority: integer, RotYawRandMin: number, RotYawRandMax: number) -> ComIndex: integer
GetMagatsuhiPartyCenter(SocketName: name, partySystem: BPI_BattleParty_C) -> Pos: Vector, Normal: Vector, forward: Vector
Com_PlayEffectMagatsuhiActor(waitCommandIndex: integer, playIndex: integer, socketName: string, RelativeTransform: Transform, IsWorldRelative: boolean, LifeSec: number, TranslucencyPriority: integer, RotYawRandMin: number, RotYawRandMax: number, IsIgnoreSideScale: boolean) -> ComIndex: integer
Com Add Magatsuhi Actor Point Light Auto(WaitCommandIndex: integer, SocketName: name, OffsetPos: Vector, LightFuncMaterialIndex: integer, GroupID: integer, IsCastShadow: boolean, IsFollowSokect: boolean, Color: CurveLinearColor, Intensity: CurveFloat, Radius: CurveFloat, LightFalloffExponent: CurveFloat, IsCharaOnly: boolean, CheckSocketExist: boolean) -> ComIndex: integer
Com_AddMagatsuhiActorPartyPointLight_Auto(WaitCommandIndex: integer, SocketName: name, OffsetPos: Vector, LightFuncMaterialIndex: integer, GroupID: integer, IsCastShadow: boolean, IsFollowSokect: boolean, Color: CurveLinearColor, Intensity: CurveFloat, Radius: CurveFloat, LightFalloutExponent: CurveFloat, IsCharaOnly: boolean) -> ComIndex: integer
Com_AddDecalMagatsuhiActor(WaitCommandIndex: integer, DecalMaterial: MaterialInstance, MaterialAnimSetting: list of MaterialAnimSetting_T, DecalSize: Vector, OffsetLocation: Vector, AttachPointName: name, OverrideLifeSec: number, LocationType: EAttachLocation, Rotation: Rotator, RotationRandMin: number, RotationRandMax: number, AbsolutelyNoRotation: boolean, CastOnlyStaticMesh: boolean) -> MaterialAnimSetting: list of MaterialAnimSetting_T, ComIndex: integer
Com_AddDecalMagatsuhiActorParty(WaitCommandIndex: integer, DecalMaterial: MaterialInstance, MaterialAnimSetting: list of MaterialAnimSetting_T, DecalSize: Vector, OffsetLocation: Vector, AttachPointName: name, Rotation: Rotator, RotationRandMin: number, RotationRandMax: number, AbsolutelyNoRotation: boolean, CastOnlyStaticMesh: boolean) -> MaterialAnimSetting: list of MaterialAnimSetting_T, ComIndex: integer
Com Load Servant Model Task(Load ID: integer, SpawnAtHome: boolean, RegisterAsAnEnemy: boolean) -> PecID: integer
Com_BeginCtrlServant()
Com_EndCtrlServant()
Destroy Loaded Model()
Com_ServantSetVisibility(waitCommandIndex: integer, Visible: boolean) -> Com Index: integer
LoadMagatsuhiOtherActorModel()
IsModelLoaded() -> Done: boolean
MakeSkillUserTransformTask(WaitTaskList: list of integer, Root: Transform, PutOnRelativeDegree: boolean, RelativeDegree: number) -> WaitTaskList: list of integer
Com_Introduction_Summoner(WaitCommandIndex: integer, CameraName: string, Distance: number, MotionID: E_CHARA_MOTION_ID) -> PecID: integer
Com_Introduction_Servant_100_Series(WaitCommandIndex: integer, cameraName: string, DistanceFromSummoner: number, DegreeFromForward: number, MotionStartSec: number, DelayPlayMotionSec: number) -> ComIndex: integer
Com_Introduction_Servant_200_Series(WaitCommandIndex: integer, cameraName: string, DistanceFromSummoner: number, DegreeFromForward: number, MotionStartSec: number, DelayPlayMotionSec: number) -> ComIndex: integer
Com_Introduction_Servant_300_Series(WaitCommandIndex: integer, cameraName: string, DistanceFromSummoner: number, DegreeFromForward: number, MotionStartSec: number, DelayPlayMotionSec: number) -> ComIndex: integer
Com_Introduction_Servant_400_Series(WaitCommandIndex: integer, cameraName: string, DistanceFromSummoner: number, DegreeFromForward: number, MotionStartSec: number, DelayPlayMotionSec: number) -> ComIndex: integer
Com_Introduction_Servant_500_Series(WaitCommandIndex: integer, cameraName: string, DistanceFromSummoner: number, DegreeFromForward: number, MotionStartSec: number, DelayPlayMotionSec: number) -> ComIndex: integer
Com_Introduction_Servant_600_Series(WaitCommandIndex: integer, cameraName: string, DistanceFromSummoner: number, DegreeFromForward: number, MotionStartSec: number, DelayPlayMotionSec: number) -> ComIndex: integer
Com_Introduction_Servant_700_Series(WaitCommandIndex: integer, cameraName: string, DistanceFromSummoner: number, DegreeFromForward: number, MotionStartSec: number, DelayPlayMotionSec: number) -> ComIndex: integer
Com_Introduction_Servant_800_Series(WaitCommandIndex: integer, cameraName: string, DistanceFromSummoner: number, DegreeFromForward: number, MotionStartSec: number, DelayPlayMotionSec: number) -> ComIndex: integer
Com Introduction Servant 900 Series(WaitCommandIndex: integer, cameraName: string, DistanceFromSummoner: number, DegreeFromForward: number, MotionStartSec: number, DelayPlayMotionSec: number) -> ComIndex: integer
Com_Introduction_Servant_Melee(WaitCommandIndex: integer, FromSummoner: boolean, Distance: number, DegreeFromForward: number) -> ComIndex: integer
GetServantPartyIndex() -> PartyIndex: integer
Com_ActorMoveFromTargetTrans(WaitCommandIndex: integer, Distance: number, Degree: number) -> PecID: integer
SetSkippingInProgress()
AddLightFuncMaterial(Material: MaterialInterface) -> Material: MaterialInterface
Com_EnableManualCamShake()
Com_CamShake_Impl(waitCommandIndex: integer, ShakeScale: number, IsMultiHit: boolean, CamShakeTableIndex: integer, RowName: string, ShakeClass: class of MatineeCameraShake, IsCheckHit: boolean) -> ComIndex: integer
Com_CtrlPostProcess(WaitComIndex: integer, Material: list of MaterialInstance, MaterialAnimSetting: list of MaterialAnimSetting_T) -> Material: list of MaterialInstance, MaterialAnimSetting: list of MaterialAnimSetting_T, ComIndex: integer
PursuitAddDrawPressIcon()
Com_PlaySound2D(WaitComIndex: integer, AtomCue: SoundAtomCue, SE Sync Playback Speed: boolean) -> ComIndex: integer
Check Light Func Material Load()
IsLightFuncMaterialLoaded() -> Done: boolean
CheckActorsUniqueSkillExtraEffect(ExtraEffect: E_AUTO_SKILL_EXTRA_EFFECT) -> Collect: boolean
IsAnyCritical() -> retValue: boolean
GetCriticalTargetPartyIndex() -> index: list of integer
ReturnTargetTask(WaitTaskList: list of integer, TargetIndex: list of integer) -> WaitTaskList: list of integer, TargetIndex: list of integer, RetTaskIDs: list of integer
CheckUniqueSkillEfficacy(UniqueSkillID: integer, PartyIndex: integer) -> Efficacy: boolean
GetItemID() -> ID: integer
BIGetPTMemDataInterface() -> AsBPI PTMemData: BPI_PTMemDataInterface
ResetTargetCharaParticle(WaitTaskList: list of integer)
ResetActorCharaParticle(WaitTaskList: list of integer)
UnlockOpeningAchievement(WaitTaskList: list of integer) -> WaitTaskList: list of integer
UnlockHIttingAchievement(WaitTaskList: list of integer) -> WaitTaskList: list of integer
GetTargetInfo() -> Info: list of SkillActionTargetInfo
SeparateTargetInfo()
GetTargetInfoLength() -> length: integer
GetFirstTargetInfo() -> Info: SkillActionTargetInfo, valid: boolean
GetReflexInfo() -> Info: list of SkillActionTargetInfo
GetReflexInfoLength() -> length: integer
GetMagatsuhiOtherActors() -> actors: list of integer
GetMagatsuhiOtherActorsLength() -> length: integer
GetExtraAction() -> ExtraAction: E_BTL_EXTRA_ACTION
GetDrainInfo() -> m_DrainInfo: SkillActionDrainInfo
GetFirstReflexInfo() -> Info: SkillActionTargetInfo, valid: boolean
GetAddMagGauge() -> AddMagGauge: integer
GetAddReichi() -> AddReichi: integer
GetActorBst() -> Bst: integer
Com_SecondApplyHit(waitCommandIndex: integer, hitEffect: integer, RelativeTransform: Transform, IsWorldRelative: boolean, LifeSec: number, TranslucencyPriority: integer, RotYawRandMin: number, RotYawRandMax: number, ApplyBlur: boolean, StartBlurAmount: number, EndBlurAmount: number, BlurStartKeepSec: number, BlurLerpSec: number) -> ComIndex: integer
Com_BeginSecondPerformance()
IsSkiped() -> Skiped: boolean
DisableUpliftingEffect()
EnableUpliftingEffect()
StopAttachedSkeletalMeshActor()
AddNahobinoMotion(Motion: E_CHARA_MOTION_ID)
RemoveNahobinoMotion(Motion: E_CHARA_MOTION_ID)
Com_AddUplifting(WaitCommandIndex: integer) -> ComIndex: integer
Com_OtherMagatsuhiActorsMotion(waitCommandIndex: integer, Motion: E_CHARA_MOTION_ID) -> Com Index: integer
UpdatePlayRate_SkelMeshParticle(SkelMesh: SkeletalMeshActor) -> SkelMesh: SkeletalMeshActor
UpdatePlayRate_SkelMeshCompParticle(SkelMeshComp: SkeletalMeshComponent) -> SkelMeshComp: SkeletalMeshComponent
Invisible Loaded Model()
Com_ServantReturn(WaitCommandIndex: integer, WaitSec: number) -> ComIndex: integer
GetActorSide() -> Side: E_BTL_SIDE
PrepareCounter()
PrepareServantSkillVoiceSetting()
PrepareMagatsuhiSkillVoiceSetting()
IsBlockOrAbsorb() -> BlockOrAbsorb: boolean
```

### BeginRenzokuEncount_C

Shows the next group of enemies arriving in a [battle that goes on](../rules/battle.md#another-battle-at-once).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Common/BeginRenzokuEncount.BeginRenzokuEncount_C`, a kind of `BattleSkillActionBase_C`.

```lua
OnEncountSceneEnd(DestroyedActor: Actor)
Performance(Step: integer)
CallEnemySpawn()
CallEncountCamera()
CallInfoMessTask()
```

### CallReinforcement_C

The scene of an enemy who calls others.

`/Game/Blueprints/Battle/Blueprint/SkillAction/Common/CallReinforcement.CallReinforcement_C`, a kind of `BattleSkillActionBase_C`.

```lua
Performance(Step: integer)
Call()
```

### EndOfBattle_C

The last scene of a battle.

`/Game/Blueprints/Battle/Blueprint/SkillAction/Common/EndOfBattle.EndOfBattle_C`, a kind of `BattleSkillActionBase_C`.

```lua
Performe(Step: integer)
```

### EnemyEscape_C

The scene of an enemy who flees.

`/Game/Blueprints/Battle/Blueprint/SkillAction/Common/EnemyEscape.EnemyEscape_C`, a kind of `BattleSkillActionBase_C`.

```lua
Performance(Step: integer)
```

### EnemyOOMAGATOKI_C

The scene of an enemy who gathers Magatsuhi. Skill 950, Magatsuhi Harvest, shows it.

`/Game/Blueprints/Battle/Blueprint/SkillAction/Common/EnemyOOMAGATOKI.EnemyOOMAGATOKI_C`, a kind of `BattleSkillActionBase_C`.

```lua
Performance(Step: integer)
```

### EscapeFailed_C

The scene of a flight that failed.

`/Game/Blueprints/Battle/Blueprint/SkillAction/Common/EscapeFailed.EscapeFailed_C`, a kind of `BattleSkillActionBase_C`.

```lua
SkillPerform(Step: integer)
```

### EscapeSuccess_C

The scene of a flight that worked.

`/Game/Blueprints/Battle/Blueprint/SkillAction/Common/EscapeSuccess.EscapeSuccess_C`, a kind of `BattleSkillActionBase_C`.

```lua
EscapelPerformance(Step: integer)
```

### OOMAGATOKI_C

The scene as the party takes in Magatsuhi from a full gauge.

`/Game/Blueprints/Battle/Blueprint/SkillAction/Common/OOMAGATOKI.OOMAGATOKI_C`, a kind of `BattleSkillActionBase_C`.

```lua
Performance(Step: integer)
RecoverFading()
```

### SkillActionPointLight_C

A light that belongs to a skill's scene and follows a point of a figure.

`/Game/Blueprints/Battle/Blueprint/SkillAction/Common/SkillActionPointLight.SkillActionPointLight_C`, a kind of `Actor`.

```lua
ActivateUpdateTimeline(Color: CurveLinearColor, OverrideColor: LinearColor, Intensity: CurveFloat, OverrideIntensity: number, Radius: CurveFloat, OverrideRadius: number, FalloffExponent: CurveFloat, OverrideFalloffExponent: number)
UpdateLocation()
GetGroupID() -> GroupID: integer
CalcLightScale() -> RetVal: number
SetLightParam(Color: LinearColor, Intensity: number, Radius: number, FalloffExponent: number)
SetFollowSocket(FollowActor: BPI_CharaBaseAccessor_C, FollowSocketName: name)
SetPlayRate(Rate: number)
```

### sk_DamageResultOnly_C

What is shown instead of a skill's scene when the player skips it: only the numbers.

`/Game/Blueprints/Battle/Blueprint/SkillAction/Common/sk_DamageResultOnly.sk_DamageResultOnly_C`, a kind of `BattleSkillActionBase_C`.

```lua
Performance(Step: integer)
SetPlayParam(EffectPLayParam: list of BTL_EFFECT_PLAY_PARAM, LightPlayParam: list of BTL_LIGHT_PLAY_PARAM, IsUsedAnimCam: boolean, TrashActor: list of Actor, TrashComponent: list of ActorComponent) -> EffectPLayParam: list of BTL_EFFECT_PLAY_PARAM, LightPlayParam: list of BTL_LIGHT_PLAY_PARAM, TrashActor: list of Actor, TrashComponent: list of ActorComponent
SkipInitialize()
ForceDestroyLoadedModels()
ForceRestoreActorScale()
IsItemTelescope() -> IsTelescope: boolean
DestroyTrashActors()
StopMagatsuhiOtherActorsMotion()
Invisible Loaded Models()
```

### Npc611_sk_981_C

The scene of a skill that person 611 uses.

`/Game/Blueprints/Battle/Blueprint/SkillAction/Guest/Npc611/Npc611_sk_981.Npc611_sk_981_C`, a kind of `BattleSkillActionBase_C`.

```lua
Performance(Step: integer)
```

### sk_090_C

The scene of Sakanagi (292).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_090.sk_090_C`, a kind of `BattleSkillActionBase_C`.

```lua
Performance(Step: integer)
BeforeUpper()
Derived()
```

### sk_091_C

The scene of Divine Arrowfall (293).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_091.sk_091_C`, a kind of `BattleSkillActionBase_C`.

```lua
Perform(Step: integer)
```

### sk_092_C

The scene of Murakumo (294).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_092.sk_092_C`, a kind of `BattleSkillActionBase_C`.

```lua
Perform(Step: integer)
```

### sk_093_C

The scene of Aramasa (298).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_093.sk_093_C`, a kind of `BattleSkillActionBase_C`.

```lua
Perform(Step: integer)
```

### sk_094_C

The scene of Wrath Tempest (299).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_094.sk_094_C`, a kind of `BattleSkillActionBase_C`.

```lua
Perform(Step: integer)
```

### sk_097_C

The scene of Moonlight Frost (924).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_097.sk_097_C`, a kind of `BattleSkillActionBase_C`.

```lua
SkillPerformance(Step: integer)
```

### sk_099_C

The scene of Paraselene Blur (918).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_099.sk_099_C`, a kind of `BattleSkillActionBase_C`.

```lua
Perform(Step: integer)
```

### sk_101_C

The scene of Agilao (3), Burning Aspiration (895).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_101.sk_101_C`, a kind of `BattleSkillActionBase_C`.

```lua
OnRep_NewVar_0()
```

### sk_122_C

The scene of Hellish Brand (221).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_122.sk_122_C`, a kind of `BattleSkillActionBase_C`.

```lua
Performance(Step: integer)
DestroyHinoshi()
```

### sk_128_C

The scene of Falling Star (347).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_128.sk_128_C`, a kind of `BattleSkillActionBase_C`.

```lua
Kill Dev452()
```

### sk_207_C

The scene of Mabufubarion (27), Hailstorm of God (330).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_207.sk_207_C`, a kind of `BattleSkillActionBase_C`.

```lua
Performance(Step: integer)
```

### sk_225_C

The scene of Moonlight Frost (255).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_225.sk_225_C`, a kind of `BattleSkillActionBase_C`.

```lua
SkillPerformance(Step: integer)
```

### sk_226_C

The scene of Falling Star (348).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_226.sk_226_C`, a kind of `BattleSkillActionBase_C`.

```lua
Kill Dev453()
```

### sk_228_C

The scene of Jack Tempest (872).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_228.sk_228_C`, a kind of `BattleSkillActionBase_C`.

```lua
Perform(Step: integer)
```

### sk_322_C

The scene of Rising Storm Dragon (286), Rising Storm Dragon (359), Rising Storm Dragon (360), Rising Storm Dragon (361), Rising Storm Dragon (362).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_322.sk_322_C`, a kind of `BattleSkillActionBase_C`.

```lua
SkillPerformance(Step: integer)
```

### sk_421_C

The scene of Sacrifice of Clay (273).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_421.sk_421_C`, a kind of `BattleSkillActionBase_C`.

```lua
SkillPerformance(Step: integer)
SpawnDoll(ID: integer, Distance: number, Degreee: number, Scale: number)
MoveForward(ID: integer, MoveSpeed: number)
RemoveDoll(ID: integer)
CalcCoreData()
PrepareDOGU(MinDist: number, MaxDist: number, MinDeg: number, MaxDeg: number, Num: integer)
SafeDOGUAdd(Dist: number, Deg: number, Scale: number) -> added: boolean
DestroyDolls()
```

### sk_422_C

The scene of Mirage Assailment (832).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_422.sk_422_C`, a kind of `BattleSkillActionBase_C`.

```lua
Performance(Step: integer)
IsActorAnEnemy() -> IsEnemy: boolean
```

### sk_515_C

The scene of Heavenly Counter (117).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_515.sk_515_C`, a kind of `BattleSkillActionBase_C`.

```lua
SkillPerformance(Step: integer)
```

### sk_712_C

The scene of Mesektet's Path (322).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_712.sk_712_C`, a kind of `BattleSkillActionBase_C`.

```lua
Performance(Step: integer)
```

### sk_720_C

A scene no skill has.

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_720.sk_720_C`, a kind of `BattleSkillActionBase_C`.

```lua
Performance(Step: integer)
```

### sk_721_C

The scene of Morning Star (349).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_721.sk_721_C`, a kind of `BattleSkillActionBase_C`.

```lua
Kill Dev454()
```

### sk_727_C

The scene of Abyssal Beckoning (861).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_727.sk_727_C`, a kind of `BattleSkillActionBase_C`.

```lua
SetActorMoveValidRangedSkill(Valid: boolean)
```

### sk_750_C

The scene of Qadištu Entropy (826), Qadištu Entropy (889).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_750.sk_750_C`, a kind of `BattleSkillActionBase_C`.

```lua
Performance(Step: integer)
```

### sk_820_C

The scene of Frolic (229).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_820.sk_820_C`, a kind of `BattleSkillActionBase_C`.

```lua
SkillPerformance(Step: integer)
```

### sk_924_C

The scene of Matriarch's Love (277), Matriarch's Love (279).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_924.sk_924_C`, a kind of `BattleSkillActionBase_C`.

```lua
SkillPerformance(Step: integer)
```

### sk_929_C

The scene of Blossoming Sakura (857).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_929.sk_929_C`, a kind of `BattleSkillActionBase_C`.

```lua
Performance(Step: integer)
FindOyamatsumi() -> Oyamatsumi: CharaBase_C
SetOyamatumiRockParam(RefOyamatsumiRock: StaticMeshActor, Mesh: StaticMesh, RefMIDs: list of MaterialInstanceDynamic) -> RefOyamatsumiRock: StaticMeshActor, RefMIDs: list of MaterialInstanceDynamic
```

### sk_930_C

The scene of Luminescent Mirage (926).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_930.sk_930_C`, a kind of `BattleSkillActionBase_C`.

```lua
Performance(Step: integer)
```

### sk_981_C

The scene of Trafuri (154).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_981.sk_981_C`, a kind of `BattleSkillActionBase_C`.

```lua
Performance(Step: integer)
```

### sk_984_C

A scene no skill has.

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_984.sk_984_C`, a kind of `BattleSkillActionBase_C`.

```lua
Performance(Step: integer)
```

### sk_999_C

The scene of Omnipotent Succession (928).

`/Game/Blueprints/Battle/Blueprint/SkillAction/Skill/sk_999.sk_999_C`, a kind of `BattleSkillActionBase_C`.

```lua
Performance(Step: integer)
RecoverFading()
```
