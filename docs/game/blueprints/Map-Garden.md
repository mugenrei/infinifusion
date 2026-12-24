# Blueprints: Map / Garden

The Demon Haunt. Its rules are in [the Demon Haunt](../rules/demon-haunt.md).

How to call or watch them is under [the game's classes](../classes.md).

### BPI_GardenAnimBP_C

Answered by `Npc604_AnimBP_Garden`, `Npc617_AnimBP_Garden`, `Pla601_AnimBP_Garden`.

`/Game/Blueprints/Map/Garden/BPI_GardenAnimBP.BPI_GardenAnimBP_C`, a kind of `Interface`.

```lua
Proc No Animation()
Proc Yes Animation()
CheckGardenAnimation() -> IsPlaying: boolean
SetGardenRotation(NewHeadRotation: Rotator)
SetGardenRotateEnable(NewState: boolean)
```

### BPI_GardenDevil_C

Answered by `BP_GardenDevil`.

`/Game/Blueprints/Map/Garden/BPI_GardenDevil.BPI_GardenDevil_C`, a kind of `Interface`.

```lua
IsMessageInitDone() -> InitDone: boolean
TempHidden_Garden()
```

### BPI_GardenManager_C

Answered by `BP_GardenManager`.

`/Game/Blueprints/Map/Garden/BPI_GardenManager.BPI_GardenManager_C`, a kind of `Interface`.

```lua
StartGardenDevilTalk(DevilChara: Actor, DevilID: integer, IdleMotionID: E_CHARA_MOTION_ID, IsHitoshura: boolean)
StartGardenResult(GardenResultData: GardenResultData)
CheckGardenResultFinished() -> IsResultFinished: boolean
EndGardenDevilTalk()
CheckGardenMoveFinished() -> IsMoveFinished: boolean
Set Visibility Garden Devils(Visibility: boolean, ExcludedDevilID: integer)
RespawnGardenDevils(ExcludedDevilID: integer)
CheckValidGardenQuest(DevilID: integer) -> IsValid: boolean
SpawnGardenQuestSubLevel(DevilID: integer, QuestDevil: Actor) -> SpawnSuccess: boolean
CheckGardenQuestFinished() -> IsQuestFinished: boolean
CheckGardenQuestAccepted() -> IsQuestAccepted: boolean
DespawnGardenQuestSublevel() -> UnloadSuccess: boolean
CheckDespawnGardenQuestFinished() -> IsDespawnFinished: boolean
CheckValidTributeTarget() -> IsValid: boolean
SetGardenTributeTarget(TributeTarget: Actor)
TryActivateTribute()
EnableFreeCamera()
IsFreeCameraCollisionSwitchFinished() -> IsFinished: boolean
SetFreeCameraMode(IsFreeCameraMode: boolean)
SetUsedSPTList(New SPTData: list of GardenSPTData) -> New SPTData: list of GardenSPTData, dummy: boolean
GetUsedSPTList() -> UsedSPTDataList: list of GardenSPTData
SetMessageTalkFlag(SpeechType: E_TALK_TONE_TYPE, ChatMsgType: E_GARDEN_MSG_USE_TYPE, DevilID: integer, ChatMsgIndex: integer) -> dummy: boolean
CheckReplacementCharaID(DevilID: integer) -> ReplacementID: integer, HasReplacement: boolean
PlayWalkingMotion()
SetVisibilityPlayerTalkGodray(bNewVisibility: boolean)
StartPlayerTalkTutorial(GardenPlayer: Actor)
IsPlayerTalkFinished() -> IsFinished: boolean
UpdatePlayerMapIcon()
NeedsCollisionAdjust(DevilID: integer) -> NeedsAdjust: boolean, AdjustType: E_GARDEN_FC_DEVIL_COL_TYPE
GetAdjustRate(DevilID: integer) -> Rate: number
GetFreeCameraPawn() -> FC Pawn: SpectatorPawn
GetFreeCameraMS() -> Default Camera Movement Speed: number, Dash Camera Movement Speed: number, Sneak Camera Movement Speed: number, Default Turn Input Scale: number, Dash Turn Input Scale: number, Sneak Turn Input Scale: number, Mouse Turn Input Max: number
SetFreeCameraMS(Default Camera Movement Speed: number, Dash Camera Movement Speed: number, Sneak Camera Movement Speed: number, Default Turn Input Scale: number, Dash Turn Input Scale: number, Sneak Turn Input Scale: number, Mouse Turn Input Max: number) -> dummy: boolean
GetFCManager() -> FC Manager: ActorComponent
RepickGardenDevils()
SetDebugSpawnFlag(DebugSpawnOff: boolean) -> dummy: boolean
IncrementMessageCheck() -> dummy: boolean
CheckMessageLoadDone() -> AllMessageLoadDone: boolean
GetGardenCollisionScale(DevilID: integer) -> CollisionVal: GardenTalkCollision, Found: boolean
GetGardenTalkHeight(DevilID: integer) -> CameraParam: GardenTalkHeightOverride, Found: boolean
IsRespawning() -> RespawnFlag: boolean
```

### BP_GardenDevil_C

One demon there: its figure, sitting or standing, its icon. It also has the functions of [`GardenDevil`](../classes/GardenDevil.md).

`/Game/Blueprints/Map/Garden/BP_GardenDevil.BP_GardenDevil_C`, a kind of `GardenDevil`.

```lua
LoadModelAndStart()
SetGardenBoundsScale()
SetSitMotion()
SetStandingMotion()
Set Garden Talk(GardenTalk: BP_GardenTalk_C, IsSitting: boolean, IsLarge: boolean, SpotScale: boolean)
Set Garden Camera Param()
SetVisibility(Enabled: boolean)
Set Icon Talk(Speech Type: E_TALK_TONE_TYPE, Chat Msg Type: E_GARDEN_MSG_USE_TYPE, Chat Msg Index: integer)
Check Flags()
SetFreeCameraCollision(SetFreeCameraMode: boolean)
GetDevilFreeCameraDistance(SoftClassReference: class of Object) -> number
InitFreeCameraCollision()
Replace Material Check(Devil ClassAssetID: class of Object)
SetCanBeHiddenFlag(CanBeHidden: boolean)
Check Is Devil Shown() -> DevilIsVisible: boolean
```

### BP_GardenManager_C

Runs the place: who is there, in which mood, the music, the quests. It also has the functions of [`GardenManager`](../classes/GardenManager.md).

`/Game/Blueprints/Map/Garden/BP_GardenManager.BP_GardenManager_C`, a kind of `GardenManager`.

```lua
SetFreeCameraPlayerCollision(bFreeCameraMode: boolean)
SetGardenBGM(Asset: Object)
Activate Garden Quest()
GetValidPhaseData()
DebugSetParty()
Get Garden Table Rows()
DebugSpawnDevils()
GetDevilMsgData(DevilID: integer, UniqueDevilMsgData: GardenUniqueDevilMsgData, SpeechTypeMsgData: GardenSpeechTypeMsgData) -> SoftUniqueDevilMsgAsset: ScriptMessageAsset, SoftSpeechTypeMsgAsset: ScriptMessageAsset, CurrentGardenArea: E_RYUKETSU_GARDEN_TYPE, Valid Phases: list of integer
SetArea()
Set Visibility All Devils(Visibility: boolean, Devil_ID: integer)
GardenSpawnDevils()
DestroyGardenDevil(DevilID: integer)
Re-PickGardenDevil()
SpawnQuestSublevel(DevilID: integer, Quest Devil Ref: DevilBase_C) -> Success: boolean
DebugSetGardenDevilMessage(DevilID: integer, Chat Msg Type: E_GARDEN_MSG_USE_TYPE, Chat Msg Index: integer)
DebugInitFreeCameraDevilCollision()
Route Flag Check(Index: integer) -> boolean
TutorialSpawnDevils()
Set Devil Free Camera Collision Mode(IsFreeCameraMode: boolean)
Check Player Movement Stopped() -> boolean
SpawnDespawnGardenDevils(IsSpawn: boolean, DevilID: integer)
Init Garden Talk Params(GardenDevilInfo: GardenDevilInfo, UsedAnimation: E_GARDEN_SPAWN_ANIMATION, GardenDevil: BP_GardenDevil_C, GardenTalk: BP_GardenTalk_C, DevilID: integer)
Tick Hit()
```

### BP_GardenTalk_C

Talking with a demon there: gifts, level ups, quests. It also has the functions of [`GardenTalk`](../classes/GardenTalk.md).

`/Game/Blueprints/Map/Garden/BP_GardenTalk.BP_GardenTalk_C`, a kind of `GardenTalk`.

```lua
TributeMessage()
Play Devil Voice(DevilVoiceType: EDevilVoiceType)
QuestExecute()
EndMission()
CallDeactivate()
CheckActive()
SetInvalidWindow(Invalid: boolean)
ActionOut()
ActionIn()
EndQuest()
Deactivate()
AreaOut()
AreaIn()
ReadyQuest()
StartQuest()
EvtCloseCommonMsgWindow()
EvtOpenCommonMsgWindow()
EvtDrawCommonMsgTextIndex(ScriptMessageAsset: ScriptMessageAsset, Index: integer, SpeakingActor: Actor)
EvtDrawCommonMsgTextLabel(ScriptMessageAsset: ScriptMessageAsset, Label: name, SpeakingActor: Actor)
DeactivateBase()
ActivateBase()
StartMapEvent(PlayerVisible: boolean, NoStopPrioBGM: boolean, PlayerCameraEnable: boolean) -> Dummy: boolean
EndMapEvent() -> Dummy: boolean
FadeOutMapEvent() -> Delay: number
FadeInMapEvent() -> Delay: number
SetEndMapEventParam() -> Dummy: boolean
GetActive() -> IsActive: boolean
IsPlayerLooking() -> IsLooking: boolean
StartMapEvent_0(PlayerVisible: boolean, NoStopPrioBGM: boolean, PlayerCameraEnable: boolean) -> Dummy: boolean
EndMapEvent_0() -> Dummy: boolean
SetPlayerLookAt(Enable: boolean)
Stop Voice Component()
SetDevilAndStart_New(DevilBase: DevilBase_C, IconOffset: Vector, GardenTalkCameraParam: GardenTalkCameraParam)
SetDevilAndStart(GardenUniqueDevilMsgData: GardenUniqueDevilMsgData, GardenSpeechTypeMsgData: GardenSpeechTypeMsgData, CurrentGardenArea: E_RYUKETSU_GARDEN_TYPE, Valid Phases: list of integer, DevilBase: DevilBase_C, Unique: ScriptMessageAsset, SpeechType: ScriptMessageAsset, DevilID: integer, IconOffset: Vector, GardenTalkCameraParam: GardenTalkCameraParam) -> CurrentGardenArea: E_RYUKETSU_GARDEN_TYPE, Valid Phases: list of integer
StartWithErrors(DevilBase: DevilBase_C, DevilID: integer, Icon Offset: Vector, Garden Talk Camera Param: GardenTalkCameraParam)
Unset Devil Garden Talk Flag(FlagType: E_GARDEN_TALK_TYPE)
Add Tribute Points(DevilID: integer, IsRare: boolean)
RefreshMsgFlagStatus()
Draw Common Msg Text Label No Delay(ScriptMessageAsset: ScriptMessageAsset, Label: name, ExecutionText: boolean, ShowPageIconAfterCompleted: boolean)
Change Map Icon()
Initialize Map Icon(IconOffset: Vector)
SetMessageTagValue(Index: integer, Value: integer)
SetMessageProgramValue(InIndex: integer, Program String: string)
SetMessageEventFlag(EventFlag: boolean)
SetChatMessageIcon(L Chat Msg Type: E_GARDEN_MSG_USE_TYPE, L Raw Chat Msg Index: integer, L isInit: boolean)
PlayMsgDataVoiceMotion(GardenMsgData: GardenMsgData)
Check Debug Override Chat Message() -> GardenChatMsgData, m_UsedChatIndex: integer
Check Debug Override Powerup Message()
Check Debug Override Item Message()
Check Tribute() -> CanGiveTribute: boolean
Check Tribute Button() -> IsButton: boolean
Do Trophy Counter Process(GardenTrophyType: E_GARDEN_TROPHY_COUNTER_TYPE)
CheckRespawn_PickChatMsg(RespawnFlag: boolean, CurrentGardenArea: integer, ValidPhases: list of integer) -> CurrentGardenArea: integer, ValidPhases: list of integer, Success: boolean, SPTDataList: list of GardenSPTData
InitializeMessage(GardenUniqueDevilMsgData: GardenUniqueDevilMsgData, GardenSpeechTypeMsgData: GardenSpeechTypeMsgData, DevilID: integer, CurrentGardenArea: E_RYUKETSU_GARDEN_TYPE, ValidPhases: list of integer, UniqueMessageAsset: ScriptMessageAsset, SpeechTypeMessageAsset: ScriptMessageAsset) -> CurrentGardenArea: E_RYUKETSU_GARDEN_TYPE, ValidPhases: list of integer, Success: boolean
Set Chara Name by ID(Script Message: ScriptMessageAsset, DevilID: integer, MessageID: integer)
```

### BP_GardenExit_C

The way out.

`/Game/Blueprints/Map/Garden/Exit/BP_GardenExit.BP_GardenExit_C`, a kind of `MapEventHit_Type_AAction_C`.

```lua
SetVisible(Visible: boolean)
OnDestroyed_イベント_1(DestroyedActor: Actor)
```

### BP_FreeCameraController_C

The camera the player can fly there. It also has the functions of [`GardenFreeCameraController`](../classes/GardenFreeCameraController.md).

`/Game/Blueprints/Map/Garden/FreeCamera/BP_FreeCameraController.BP_FreeCameraController_C`, a kind of `GardenFreeCameraController`.

```lua
ActPadEvt_Map_AutoMap_K2Node_ActionPadEvent_0(Key: Key)
ActPadEvt_Map_Attack_K2Node_ActionPadEvent_1(Key: Key)
ActPadEvt_Utl_Cancel_K2Node_ActionPadEvent_2(Key: Key)
ActPadEvt_Map_Dash_K2Node_ActionPadEvent_3(Key: Key)
ActPadEvt_Map_Dash_K2Node_ActionPadEvent_4(Key: Key)
ActPadEvt_Map_Dash_R_K2Node_ActionPadEvent_5(Key: Key)
ActPadEvt_Map_Dash_R_K2Node_ActionPadEvent_6(Key: Key)
ModifyInput_KM_STICK(RawInput: number) -> ModifiedInput: number
ModifyInput_DPAD(RawInput: number) -> ModifiedInput: number
Set Input Speed(Default Camera Movement Speed: number, Dash Camera Movement Speed: number, Sneak Camera Movement Speed: number, Default Turn Input Scale: number, Dash Turn Input Scale: number, Sneak Turn Input Scale: number, MouseMax: number)
ResetFreeCamera()
Set Turn InputSpeed(Input Scale: number)
Clamp Mouse Max(Value: number) -> number
```

### BP_GardenFreeCameraManager_C

The camera the player can fly there. It also has the functions of [`GardenFreeCameraManager`](../classes/GardenFreeCameraManager.md).

`/Game/Blueprints/Map/Garden/FreeCamera/BP_GardenFreeCameraManager.BP_GardenFreeCameraManager_C`, a kind of `GardenFreeCameraManager`.

```lua
DelayWaitPlayerStop()
DelayDisableCamera()
DelayEnableCamera()
DestroyFreeCameraActors() -> DestroySuccess: boolean
AddNaviCollision()
DeleteNaviCollision()
Set Visibility Free Camera Unload Level(Should be Visible: boolean)
GetInputSpeed() -> Default Camera Movement Speed: number, Dash Camera Movement Speed: number, Sneak Camera Movement Speed: number, Default Turn Input Scale: number, Dash Turn Input Scale: number, Sneak Turn Input Scale: number, Mouse Turn Input Max: number
SetInputSpeed(Default Camera Movement Speed: number, Dash Camera Movement Speed: number, Sneak Camera Movement Speed: number, Default Turn Input Scale: number, Dash Turn Input Scale: number, Sneak Turn Input Scale: number, Mouse Turn Input Max: number)
CheckDebugValues()
Get FC Pawn() -> SpectatorPawn: SpectatorPawn
```

### BP_GardenDevilDitherComponent_C

Makes a demon see-through that stands in the camera's way.

`/Game/Blueprints/Map/Garden/GardenDither/BP_GardenDevilDitherComponent.BP_GardenDevilDitherComponent_C`, a kind of `ActorComponent`.

```lua
InitDitherComponent(FreeCameraDistance: number)
UpdateDither()
SetEnableDither(EnableDither: boolean)
```

### BP_GardenNaviCollision_C

Keeps the free camera out of a demon.

`/Game/Blueprints/Map/Garden/GardenNaviCollision/BP_GardenNaviCollision.BP_GardenNaviCollision_C`, a kind of `Actor`.

```lua
SetCollisionSize(InSphereRadius: number)
```

### BP_GardenSpawner_Chair_C

A place where a demon can sit, or stand. It also has the functions of [`GardenActorSpawner`](../classes/GardenActorSpawner.md).

`/Game/Blueprints/Map/Garden/GardenSpawner/BP_GardenSpawner_Chair.BP_GardenSpawner_Chair_C`, a kind of `GardenActorSpawner`.

```lua
メッシュ着地()
MeshInternal()
コリジョンチェック()
```

### BP_GardenTalkArea_C

The place and the camera of a talk.

`/Game/Blueprints/Map/Garden/GardenSpawner/BP_GardenTalkArea.BP_GardenTalkArea_C`, a kind of `Actor`.

```lua
StartResultScreen(GardenResultData: GardenResultData)
Change Yoroshiku Camera()
Evt_EndScene()
Evt_TalkStartBranch()
Evt_InitScene(DevilChara: CharaBase_C, Devil_ID: integer, IdleMotionID: E_CHARA_MOTION_ID)
SaveInitialTransform()
InitiChara()
FindLookAtRotation_Daath(Start: Vector, Target: Vector, ZOnly: boolean) -> Rotator
StartGaze()
GetTalkCameraOffsetTable(DevilID: integer) -> CameraOffset: ST_TalkCameraOffset
CheckIsMoveFinished() -> IsMoveFinished: boolean
WarpDevil()
Calc Yoro Adjust Scale()
DestoryTalkAreaComponents()
PlayerWarpBack(Player: Actor)
```

### BP_GardenSpawner_Standing_C

A place where a demon can sit, or stand. It also has the functions of [`GardenActorSpawner`](../classes/GardenActorSpawner.md).

`/Game/Blueprints/Map/Garden/GardenSpawner/Base/BP_GardenSpawner_Standing.BP_GardenSpawner_Standing_C`, a kind of `GardenActorSpawner`.

```lua
メッシュ着地()
平面チェック()
```

### BP_GardenPlayerTalkTutorial_C

The first visit, which explains the place.

`/Game/Blueprints/Map/Garden/GardenTutorial/BP_GardenPlayerTalkTutorial.BP_GardenPlayerTalkTutorial_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
WalkToBenchStop()
Set Visibility(Show: boolean)
```

### BP_GardenTutorial_C

The first visit, which explains the place. It also has the functions of [`GardenTutorialSettings`](../classes/GardenTutorialSettings.md).

`/Game/Blueprints/Map/Garden/GardenTutorial/BP_GardenTutorial.BP_GardenTutorial_C`, a kind of `GardenTutorialSettings`.

```lua
PlayWalkingMotion()
StartTutorialCamera(UsedSpotLocations: list of E_GARDEN_SPAWN_SIZE)
Set Post Process Blur(IsOff: boolean)
```

### SequenceDirector_C

The first visit, which explains the place.

`/Game/Blueprints/Map/Garden/GardenTutorial/GardenTutorialSequence_WarpIn.SequenceDirector_C`, a kind of `LevelSequenceDirector`.

```lua
PlayWalkingMotion()
```

### BP_Garden_PlayerTalk_C

Talking with Aogami, Tsukuyomi or the prime minister on the bench. It also has the functions of [`GardenTalk`](../classes/GardenTalk.md).

`/Game/Blueprints/Map/Garden/PlayerTalk/BP_Garden_PlayerTalk.BP_Garden_PlayerTalk_C`, a kind of `BP_GardenTalk_C`.

```lua
PrimeMinisterPowerupTalkFlow()
PrimeMinisterPlayOnceTalkFlow()
PrimeMinisterRepeatableTalkFlow()
AogamiPowerupTalkFlow()
AogamiPlayOnceTalkFlow()
AogamiRepeatableTalkFlow()
MoveTicker(Start: Transform, Target: Transform)
SetGodrayVisibility(bNewVisibility: boolean)
PrimeMinisterFlowStart()
AogamiFlowStart()
EndTalkCommon()
InitializeNahobinoTalk(GardenType: E_RYUKETSU_GARDEN_TYPE)
TutorialTalk(GardenPlayer: Actor)
EvtStartPlayerTalk_SP(ShouldRotate: boolean)
EvtMoveCamera(NewCameraType: E_GardenBenchCameraTypes, CloseWindow: boolean, ShouldCameraRotate: boolean)
EvtExecPowerUpFlow(PlaySP_Msg: boolean)
EvtDrawMessagePlayerTalk(Label: list of name)
EvtStartPlayerTalk()
Get Map Icon() -> E_MINIMAP_POI_ICON
Update Map Icon()
Set Visibility(Show: boolean)
SetNewCameraPosition(NewLocation: Vector, NewRotation: Rotator, HeightAdjust: number, NewArmLength: number, NewFieldOfView: number, RotationalAdjustValue: number)
InitGodray()
Has Power Up Talk() -> boolean
EndPowerUpTalk()
GetPowerUpFlagValue() -> 既読フラグ: integer
GetPowerUpIndex() -> Output: integer
Has Play Once Talk() -> boolean
EndPlayOnceTalk()
GetPlayOnceFlagValue() -> 既読フラグ: integer
GetPlayOnceIndex() -> Output: integer
Check Repeatable Read Flag() -> boolean
EndRepeatableTalk()
GetRepeatableFlagValue() -> 既読フラグ: integer
GetRepeatableIndex() -> Repeatable Talk Index: integer
GeneratePlayerTalkCameraSettingsMap() -> dummy: boolean
GetBenchCameraSettings(CameraType: E_GardenBenchCameraTypes) -> HeightAdjust: number, ArmLength: number, FOV: number, RotationalHeightAdjust: number
GeneratePlayerTalkMotionSettingsMap() -> dummy: boolean
GetDefaultLocationValues(MotionType: E_GardenBenchMotionTypes) -> DefaultLocation: Vector, DefaultRotation: Rotator
SetAnimationsImmediate(MotionType: E_GardenBenchMotionTypes) -> MotionType: E_GardenBenchMotionTypes
GetCameraTypeLookAtTransform(CameraType: E_GardenBenchCameraTypes) -> NewCameraLocation: Vector, NewCameraRotation: Rotator, ShouldStepMove: boolean
EndPlayerTalk()
Get Gaze Location(MotionType: E_GardenBenchMotionTypes) -> Location: Vector, Rotation: Rotator
CheckDebugOverride(pathName: name) -> data01: integer, NoOverride: boolean
SetNewCameraPosition_Duration(NewLocation: Vector, NewRotation: Rotator, HeightAdjust: number, NewArmLength: number, NewFieldOfView: number, Time: number, RotationalAdjustValue: number)
GetSocketValues(TargetActor: Actor, TargetSocketName: name) -> SocketLocation: Vector, SocketRotation: Rotator
IsTutorialEnd() -> IsFinished: boolean
AddRotations(A: Rotator, B: Rotator) -> Rotator
Add Location Rotation(RawLocation: Vector, RawRotation: Rotator, InTransform: Transform) -> CalcLocation: Vector, CalcRotation: Rotator
AddTransforms(InTransform: Transform, InTransform2: Transform) -> ReturnLocation: Vector, ReturnRotation: Rotator
ProcYesAnimation_Aogami()
OldTest_SetDevilEvalMesaageTag()
SetAnimationsInLoop(AnimationSetting: ST_GardenBench_MotionTypeAnimations) -> InAnimWait: number
SetAnimationsInLoop_SP(AnimationSetting: ST_GardenBench_MotionTypeAnimations) -> InAnimWait: number
GetMotionAnimSetting() -> AnimSetting: ST_GardenBench_MotionTypeAnimations
TryGetPlayLength(AnimSequence: AnimSequenceBase) -> number
Toggle Blink(Blink: boolean)
ToggleLookAtEachOther(NewLookState: boolean, Apply To Syounen: boolean, Apply To Aogami: boolean)
ProcNoAnimation_Aogami()
ProcYesAnimation_Syounen()
ProcNoAnimation_Syounen()
SetHeadLookUpMaximum(Target: E_GardenBench_CharType, AngleVerticalMin: number)
Set Garden Manual View Angle(NewHeadRotation: Rotator, EnableViewAngle: boolean, Target: E_GardenBench_CharType)
Set Rotation(Target: SkinnedMeshComponent, GazePoint: Vector, ViewPointBone: name, HeadBone: name, InAngleVerticalMin: number, InAngleVerticalMax: number, InAngleHorizontalMin: number, InAngleHorizontalMax: number) -> Rotation: Rotator
Set Eye Angles(ターゲット: CharaBase_C, AngleHorizontalMax: number, AngleHorizontalMin: number, AngleVerticalMax: number, AngleVerticalMin: number)
Set Head Angles(ターゲット: CharaBase_C, AngleHorizontalMax: number, AngleHorizontalMin: number, AngleVerticalMax: number, AngleVerticalMin: number)
Toggle Look at Internal(ON: boolean, IsAogami: boolean)
SetGardenRotation(GazeTargetActor: CharaBase_C, GazeTarget: name, RotatingActor: CharaBase_C)
PlayMotionSetStartOffsetTime(TotalPlayLength: number, MaxPlayLength: number, Animation: AnimSequenceBase, ターゲット: Object)
SetGardenAnimationBP()
```

### BP_RotateGardenCamera_C

A camera that turns around somebody.

`/Game/Blueprints/Map/Garden/PlayerTalk/BP_RotateGardenCamera.BP_RotateGardenCamera_C`, a kind of `BP_EventScriptCamera_C`.

```lua
Set Rotational Adjust Values(InitRotation: Rotator, RotationalAdjustValue: number)
```

### BP_Garden_PPMControl_C

Brightens and darkens the picture there.

`/Game/Blueprints/Map/Garden/PlayerTalk/Effect/BP_Garden_PPMControl.BP_Garden_PPMControl_C`, a kind of `ActorComponent`.

```lua
StartPPM_ANTEN(BlurDuration: number, CV_GardenPostGlobalIntensity: CurveFloat)
StartPPM_MEITEN(BlurDuration: number, CV_GardenPostGlobalIntensity: CurveFloat)
InitPPM()
ResetPPM()
Update PPM(Value: number)
Set PPMWeight(Weight: number)
```

### MP_GodRay_Movable_C

A ray of light that can move.

`/Game/Blueprints/Map/Garden/PlayerTalk/Godray/MP_GodRay_Movable.MP_GodRay_Movable_C`, a kind of `Actor`.

```lua
UpdateOpacity(NewOpacity: number)
InitializeGodray()
ModifyGodray(Width: number, Length: number, Color: LinearColor, Brightness: number, AnimatedEffect: number, AnimateSpeed: Vector)
```

### BP_GardenEventMissionBase_C

A quest that a demon there gives.

`/Game/Blueprints/Map/Garden/QuestBPs/BP_GardenEventMissionBase.BP_GardenEventMissionBase_C`, a kind of `BP_EventMissionBaseCommon_C`.

```lua
ReadyQuest()
EndQuest()
ActivateQuest(Quest Devil Ref: DevilBase_C)
StartQuest()
IsQuestTalkDone() -> IsFinished: boolean
Warp Actor(TargetLocation: Vector, TargetRotation: Rotator, WarpActor: Actor) -> WarpActor: Actor
SetLookAtPlayerForActors(Enable: boolean)
AcceptMission(missionId: integer)
TryForceAcceptQuestByDevilID(DevilID: integer) -> IsSuccessful: boolean
```
