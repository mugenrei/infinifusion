# Blueprints: Camp / Status

The pages about one demon: stats, skills, resistances, biography. They open from the menu, in a battle, in the Compendium and at a fusion.

How to call or watch them is under [the game's classes](../classes.md).

### BPI_CharaStatus_C

Answered by `WB_CharaStatus`.

`/Game/Blueprints/Camp/Status/BPI_CharaStatus.BPI_CharaStatus_C`, a kind of `Interface`.

```lua
OpenStatus_Common(StatusCtrlObj: UIStatusCtrlDataObjBase, WithTitle: boolean) -> Dummy: boolean
ChangeChara_Common(MoveLR: integer, UseLRAnim: boolean) -> Dummy: boolean
HideUI_Common() -> Dummy: boolean
CloseStatus_Common() -> Dummy: boolean
ChangePage() -> Dummy: boolean
UpdateSkillSwap(TopIndex: integer, IsHolding: boolean) -> dummy: boolean
UpdateConditionCursor(TopIndex: integer) -> Dummy: boolean
UpdateBiography(Offset: integer) -> NewOffset: integer
SwapRightSlot(HoldSlot: integer, CursorSlot: integer) -> dummy: boolean
IsEndSwapSlide() -> End: boolean
EndSwap(TopIndex: integer) -> Dummy: boolean
```

### BPI_InheritStatusUICtrl_C

Answered by `BP_StatusUICtrl`.

`/Game/Blueprints/Camp/Status/BPI_InheritStatusUICtrl.BPI_InheritStatusUICtrl_C`, a kind of `Interface`.

```lua
BPI_InitInheritUI(CharaChanger: Object, UIStatusCtrlDataObjUnite: Object) -> Success: boolean
BPI_ShowInheritUI(ParentTop: integer, FirstCursorIndex: integer, ChildTop: integer, UseCostWindow: boolean) -> dummy: boolean
BPI_UpdateInheritUI(ParentTop: integer, ParentCurrent: integer, ChildTop: integer, ChildCategory: integer, ChildCurrent: integer) -> dummy: boolean
BPI_ShowFusionResultUI() -> dummy: boolean
BPI_CloseInheritUI(CloseUI: boolean, ReturnCamera: boolean, Immediate: boolean) -> dummy: boolean
BPI_TickFunc_InheritStatus(deltaTime: number) -> dummy: boolean
BPI_IsEndAnimation_InheritStatus() -> IsEnd: boolean
BPI_ShowResistancesInheritResultUI() -> dummy: boolean
BPI_TickFunc_InheritResult() -> Decide: boolean, Cancel: boolean
BPI_RestartResultCtrl_FromMessage() -> dummy: boolean
BPI_SetMouseMediator(MouseMediator: Object) -> Success: boolean
BPI_ClearMouseMediator() -> Success: boolean
BPI_CheckMouseHoverList() -> Main: boolean, Sub: boolean
BPI_GetHoverIndex() -> Main: integer, Sub: integer
BPI_SetVisibility(Visibility: ESlateVisibility) -> Success: boolean
BPI_ChangeBtnHelpStatus_StatusUI(Visibility: boolean) -> Success: boolean
```

### BPI_SimpeStatus_C

Answered by `BP_StatusUICtrl`.

`/Game/Blueprints/Camp/Status/BPI_SimpeStatus.BPI_SimpeStatus_C`, a kind of `Interface`.

```lua
BPI_Init_SimpleStatus(StatusData: Object, WidgetPriority: E_WIDGET_PRIO) -> success: boolean
BPI_Open_SimpleStatus(Immediate: boolean) -> dummy: boolean
BPI_ChangeStatus() -> dummy: boolean
BPI_Close_SimpleStatus(Immediate: boolean) -> dummy: boolean
BPI_IsEndAnimation_SimpleStatus() -> IsEnd: boolean
```

### BPI_StatusCharaChanger_C

Answered by `BP_CharaChanger_2DBase`, `BP_CharaChanger_Base`, `BP_CharaChanger_Battle2`, `BP_CharaChanger_Dummy`, `BP_CharaChanger_UniteResult`.

`/Game/Blueprints/Camp/Status/BPI_StatusCharaChanger.BPI_StatusCharaChanger_C`, a kind of `Interface`.

```lua
ViewStart()
ViewEnd()
Init(SpawnPos: Transform, Type: E_UI_STATUS_CTRL_TYPE)
ChangeChara(DevilID: integer, IsUnknown: boolean)
Init_Battle(SpawnPos: Transform, Type: E_UI_STATUS_CTRL_TYPE, StatusCtrlDataBtl: Object, useAnalyzeItem: boolean)
PreRequest(DevilID: integer)
IsEndPreparation(DevilID: integer) -> IsEnd: boolean
NewInit(DataObject: Object, SpawnTransform: Transform, WithModelLoad: boolean, WithModelSpawn: boolean) -> Success: boolean
CallVoice(VoiceType: EDevilVoiceType) -> dummy: boolean
NewInit_Battle(StatusCtrlDataBtl: Object, BattleParty: Object, Type: E_UI_STATUS_CTRL_TYPE, useAnalyzeItem: boolean) -> Dummy: boolean
DisableRotation(IsDisable: boolean) -> NoUse: boolean
SetDelayInInit(Num: integer) -> Dummy: boolean
```

### BPI_StatusUICtrl_C

Answered by `BP_StatusUICtrl`.

`/Game/Blueprints/Camp/Status/BPI_StatusUICtrl.BPI_StatusUICtrl_C`, a kind of `Interface`.

```lua
BPI_StartCtrl(DataObj: UIStatusCtrlDataObjBase, CtrlType: E_UI_STATUS_CTRL_TYPE, StatusCharaChanger: BPI_StatusCharaChanger_C, WidgetPriority: E_WIDGET_PRIO) -> Success: boolean
BPI_IsComplete() -> IsComplete: boolean
BPI_TickEvent(DeltaSeconds: number) -> StatusEnd: boolean
BPI_SetTaskBeforeViewEnd(Runner: Object) -> Success: boolean
```

### BPI_StatusUITask_BeforeViewEnd_C

Answered by `BattleCharAction`.

`/Game/Blueprints/Camp/Status/BPI_StatusUITask_BeforeViewEnd.BPI_StatusUITask_BeforeViewEnd_C`, a kind of `Interface`.

```lua
Do() -> Complete: boolean
```

### BP_CharaChanger_2DBase_C

Shows the demon's figure beside the pages and loads the next ones ahead.

`/Game/Blueprints/Camp/Status/BP_CharaChanger_2DBase.BP_CharaChanger_2DBase_C`, a kind of `Actor`.

```lua
private_MotionReset()
private_ActivateTextureStreamingArea()
private_LoadModel()
GetDevilYaw() -> Yaw: number
GetNearlyNum(LoopNum: integer) -> integer
GetModelClassReference(ID: integer) -> Pawn: class of CustomPawn
GetDevilCameraData(DevilID: integer) -> ST_StCameraSetUp
GetDevilCameraDistance(ST_StCameraSetUp: ST_StCameraSetUp) -> number
GetDevilCameraRotation(ST_StCameraSetUp: ST_StCameraSetUp) -> OutputPin: Rotator
GetDevilCameraCenter(ST_StCameraSetUp: ST_StCameraSetUp) -> Vector
NeutralSpawnTransform() -> m_DefaultTransform: Transform
DestroyDevilModelAll()
CheckLoadedModel() -> Complete: boolean, Loaded: boolean, Spawned: boolean, DevilID: integer
ResizeClassList()
PreparePreSpawnList()
HideActor()
ScaleCorrect(InputPin: Actor)
FocusNowCurrentActor(Target: CharaBase_C, DevilID: integer)
SetModelVisibility(Target: CharaBase_C, DevilID: integer)
PlayDevilMotion(CharaBase: CharaBase_C, DevilID: integer)
PreSpawnTransform() -> Transform
SetDevilMaterial(CharaBase: CharaBase_C, devilId: integer)
GetSpawnNeedMax(InputPin: UIStatusCtrlDataObjBase) -> integer
ConstLoadModelClassListMax() -> num: integer
ConstSpawnMax() -> Value: integer
CharaChangeGC()
SetIK(target: CustomPawn, DevilId: integer)
ProcessInputRotate(DeltaSeconds: number)
SetSelfTickEnable(bEnabled: boolean)
SetMaterialFunc(Material: Object, Mesh: PrimitiveComponent, ElementIndex: integer)
SetDevilMaterialForRotate(CharaBase: CustomPawn, devilId: integer)
GetDevilIDForAsset(InDevilID: integer) -> OutDevilID: integer
SetMotionTable(CharaBase: CharaBase_C, DevilId: integer)
GetSpawnDelay(step: integer) -> ret: integer
GetSpawnEarlyDelay(step: integer) -> ret: integer
GetDevilCameraRowName(ID: integer) -> ExtensionPart: string
```

### BP_CharaChanger_Base_C

Shows one demon's figure, with its light and its camera.

`/Game/Blueprints/Camp/Status/BP_CharaChanger_Base.BP_CharaChanger_Base_C`, a kind of `Actor`.

```lua
Private_SpawnDevilModel()
CheckIsChangedRequest() -> NoChange: boolean
DestroyDevilModel() -> destroyed: boolean
GetModelClassReference(ID: integer, IsPlayer: boolean) -> Pawn: class of CustomPawn
CameraReset() -> NoUse: boolean
GetSocketPos(Object: Actor) -> Transform: Vector
ScaleCorrect(InputPin: Actor)
GetDevilCameraData(SoftClassReference: class of Object) -> ST_StCameraSetUp, spot_intensity: number
GetDevilSpawnTransform() -> m_DefaultTransform: Transform, Rotation X (Roll): number
UpdatePostProcess() -> NoUse: boolean
SetSilhouette(IsSilhouette: boolean) -> NoUse: boolean
SetLight() -> NoUse: boolean
ResetLight() -> NoUse: boolean
SetSelfTransform() -> NoUse: boolean
ProcessInputRotate(DeltaSeconds: number)
ProcessInputMotion()
SetPlayerMaterial(InCharaBase: CharaBase_C) -> NoUse: boolean
SetDevilMaterial(InCharaBase: CharaBase_C, InDevilId: integer) -> NoUse: boolean
ResetPostProcess() -> NoUse: boolean
GetSelfTransform() -> SelfTransform: Transform
NeedToFinalize() -> IsNeedToFinalize: boolean
GetDevilIDForAsset(InDevilID: integer) -> OutDevilID: integer
SetDevilMotion(InCharaBase: CharaBase_C, InDevilId: integer) -> NoUse: boolean
ModifyCameraTableData(InCameraData: ST_StCameraSetUp) -> InCameraData: ST_StCameraSetUp, OutCameraData: ST_StCameraSetUp
SetLOD(DevilID: integer, InCharaBase: CharaBase_C)
IsNPCModel(InputPin: integer) -> boolean
Set Material Func(Material: Object, Mesh: PrimitiveComponent, ElementIndex: integer)
IsTao(Id: integer) -> Ret: boolean
```

### BP_CharaChanger_Battle2_C

The same in a battle, with the others hidden.

`/Game/Blueprints/Camp/Status/BP_CharaChanger_Battle2.BP_CharaChanger_Battle2_C`, a kind of `Actor`.

```lua
SpawnStockDevil()
DestroyDevilModel() -> destroyed: boolean
CameraReset(EnemyID: integer, ActorForwardVector: Vector, ActorTransform: Transform, CameraScale: number) -> ActorForwardVector: Vector, ActorTransform: Transform
GetSocketPos(Object: Actor) -> Transform: Vector
GetNearlyNum(InputPin: integer) -> integer
CalcBaseLocation(ActorForwardVector: Vector, ActorTransform: Transform) -> ActorForwardVector: Vector, ActorTransform: Transform
SetTargetChara(InActor: Actor)
CalcCamera(ActorTransform: Transform) -> ActorTransform: Transform, Eye: Vector, Look: Vector
ModifyEyeFromCameraScale(InEye: Vector, InLook: Vector, InCameraScale: number) -> OutEye: Vector
UpdateVisibilityForBattleMember(PartyIndex: integer)
SetTracedTransform(InChara: CharaBase_C, InTransform: Transform)
HideAllBattleMember()
GetEyeOffset() -> EyeOffset: Vector
GetLookOffset() -> LookOffset: Vector
SetBattleStatusData(EnemyID: integer) -> BattleCameraData: ST_StBattleCameraSetUp
GetTargetFaceLocation(ActorTransform: Transform) -> ActorTransform: Transform, Location: Vector
CheckIsChangedRequest() -> NoChange: boolean
NeedToFinalize() -> IsNeedToFinalize: boolean
SetTalkCameraOffsetTable(DevilID: integer, IsEnemy: boolean) -> CameraOffset: ST_TalkCameraOffset
NeedEnemyCameraData() -> boolean
```

### BP_CharaChanger_Camp2_C

The same in the menu.

`/Game/Blueprints/Camp/Status/BP_CharaChanger_Camp2.BP_CharaChanger_Camp2_C`, a kind of `BP_CharaChanger_2DBase_C`.

```lua
LoadMotionTable(Reference: Object, alreadyLoadedTable: CharaMotionTable) -> return: CharaMotionTable
```

### BP_CharaChanger_Jakyo_C

The same in the World of Shadows, where a demon can be a shadow.

`/Game/Blueprints/Camp/Status/BP_CharaChanger_Jakyo.BP_CharaChanger_Jakyo_C`, a kind of `BP_CharaChanger_Base_C`.

```lua
UpdatePostProcess_Silhouette(SilhouetteWeight: number)
```

### BP_CharaChanger_UniteResult_C

The same for the demon a fusion made.

`/Game/Blueprints/Camp/Status/BP_CharaChanger_UniteResult.BP_CharaChanger_UniteResult_C`, a kind of `Actor`.

```lua
SetResultDevilActor(m_ResultDevilActor: Actor)
```

### BP_StatusUICtrl_C

Runs those pages: which one is open, the buttons, the next demon.

`/Game/Blueprints/Camp/Status/BP_StatusUICtrl.BP_StatusUICtrl_C`, a kind of `Actor`.

```lua
private_InheritAnimStart(Duration: number)
private_AnimStart()
StartViewStatus() -> Success: boolean
EndViewStatus()
GetIsComplete() -> IsComplete: boolean
NewInit(UIStatusData: UIStatusCtrlDataObjBase, ControlType: E_UI_STATUS_CTRL_TYPE, StatusCharaChanger: BPI_StatusCharaChanger_C) -> UIStatusData: UIStatusCtrlDataObjBase, StatusCharaChanger: BPI_StatusCharaChanger_C
NewTickFunc() -> StatusEnd: boolean
FuncSkillTick(EnableSkillSwap: boolean, EnableChangeNewOld: boolean)
FuncConditionTick(EnableChangeNewOld: boolean) -> Pushed: boolean
FuncBiographyTick(EnableChangeNewOld: boolean) -> Pushed: boolean
FuncTWindowTick()
FuncHideUITick()
IsEnableButtonL(IsTrigger: boolean) -> boolean
IsEnableButtonR(IsTrigger: boolean) -> boolean
CloseUI()
CreateStatusWidget()
Change Button Help Page Change(PageType: E_UI_STATUS_PAGE_TYPE, CtrlType: E_UI_STATUS_CTRL_TYPE, ForceChange: boolean)
UpdateAnalyzeNewIcon()
IsHolding() -> boolean
ChangeCost()
GetWithTitle() -> boolean
GetCostColor(Difference: integer) -> LinearColor
OpenCommonWindow()
CloseCommonWindow()
MyMakkaWindowClose(inShowTotalWindow: boolean, inAnimation: boolean)
GetInputButton(EnableA: boolean, EnableX: boolean) -> InputNum: integer, Repeat: boolean
CommonTickFunc(InputNum: integer)
ResetCursorPos(PageType: E_UI_STATUS_PAGE_TYPE)
SlotType() -> MovableSkill: boolean, SwitchableKamui: boolean
SetHelpWindow(InputPin: UIStatusCtrlDataObjBase)
CheckOpenFlag(OpenFlag: integer, Status: E_UI_STATUS_OPEN) -> Open: boolean
CloseHelpWindow(Immediate: boolean)
GetHoldInputButton() -> InputNum: integer, Repeat: boolean
SkillPageChangeCursorButtonHelp()
IsActiveBibleSkillSwap() -> boolean
IsActivePartySkillSwap() -> boolean
GetEnableMouseCtrl() -> enable: boolean
BindFunc_OnMovedRightScrollBarByMouse(NewOffset: integer)
BindFunc_OnMovedParentScrollBarByMouse(NewOffset: integer)
Calc Move Index by Wheel(InOffset: integer, InMove: integer) -> CursorDataIndex: integer, ScrollStack: integer, CurosrMoved: boolean
BindFunc_OnHoveredRightSlot(Index: integer)
BindFunc_OnClickedRightSlot(Index: integer)
BindFunc_OnHoveredParentSlot(Index: integer)
BindFunc_OnClickedParentSlot(Index: integer)
BindFunc_OnClickedFaceBtnLR(move: integer)
DataStep(InMove: integer) -> Moved: integer
BindFunc_OnClickedFaceIcon(move: integer)
UpdateButtonHelp()
ButtonHelpIn(InSkipAnim: boolean, PageType: E_UI_STATUS_PAGE_TYPE, InCtrlType: E_UI_STATUS_CTRL_TYPE)
ButtonHelpOut(SkipAnimation: boolean)
```

### UIStatusCtrlDataObjBtl_C

Which demons the pages go through in a battle. It also has the functions of [`UIStatusCtrlDataObjBtlBase`](../classes/UIStatusCtrlDataObjBtlBase.md).

`/Game/Blueprints/Camp/Status/UIStatusCtrlDataObjBtl.UIStatusCtrlDataObjBtl_C`, a kind of `UIStatusCtrlDataObjBtlBase`.

```lua
Initialize(m_BpiBtlParty: BPI_BattleParty_C)
Initialize_CampLike(ターゲット: BPI_BattleParty_C)
Finalize()
RemoveDeadEnemy()
CreateStockList()
GetGroup_Test() -> m_ListType: integer
SetCurrentFromPartyIndex(PartyIndex: integer)
PrepareModel()
GetCurrentPartyIndex() -> PartyIndex: integer
SetCurrentFromPartyIndex_AnalyzeItem(PartyIndex: integer)
SetSimpleEmptyData()
SetCurrentFromPartyIndex_New(Type: integer, BtlPartyIndex: integer)
ConvertNkmIndex2BtlPartyIndex(InputPin: list of integer) -> InputPin: list of integer
```

### WB_CharaStatus_C

The pages as they are drawn.

`/Game/Blueprints/Camp/Status/WB_CharaStatus.WB_CharaStatus_C`, a kind of `UserWidget`.

```lua
private_MouseHoverGuard()
private_UpdateRightSlotLast(SlotType: E_UI_STATUS_SLOT)
SetLv(Level: integer, in_UpLv: integer, OpenFlag: integer)
SetNum(Number: integer, ImageList: list of Image, ZeroVisible: boolean) -> ImageList: list of Image, visibleCnt: integer
SetSlash(Image: Image)
SetFlagPlusMinus(Image: Image, Num: integer)
SetStatusBar(Params: list of integer, AddParams: list of integer) -> Params: list of integer, AddParams: list of integer
Test_SetRightSlotVisible()
SetExpHpMpBarLength(SsPlayerMpBar: SsPlayerWidget, rate: number) -> SsPlayerMpBar: SsPlayerWidget
SetName(DevilID: integer, OpenFlag: integer, IsDead: boolean)
SetName_Simple(DevilID: integer, OpenFlag: integer, IsDead: boolean)
SetEssenceIcon(Essence: E_UI_STATUS_ESSENCE_ICON, OpenFlag: integer)
SetExp(NowExp: integer, MaxExp: integer, AddedExp: integer, OpenFlag: integer)
SetHp(NowParam: integer, MaxParam: integer, AddedHp: integer, OpenFlag: integer)
SetMp(NowParam: integer, MaxParam: integer, AddedMp: integer, OpenFlag: integer)
SetResistances(Resistances: list of integer, UpResistances: list of integer, OpenFlag: integer, ResistancesOpeenFlag: integer) -> Resistances: list of integer, UpResistances: list of integer
SetResistancesBad(AfterResistances: list of integer, OpenFlag: integer) -> AfterResistances: list of integer
Set5Para(NowParam: integer, AddedParam: integer, Type: integer, ShowFlag: integer)
SetFluctuationExp(AddExp: integer, OpenFlag: integer)
SetFluctuationHpMp(AddHp: integer, AddMp: integer, OpenFlag: integer)
SetFluctuation5Para(AddStr: integer, AddVit: integer, AddMgi: integer, AddAgi: integer, AddLck: integer, OpenFlag: integer)
SetRemaining(NumeraNum: integer, DenomNum: integer)
SetAffinities(AfterAffinities: list of integer, AffinitiesColor: list of integer, OpenFlag: integer, AffinitiesOpenFlag: integer) -> AfterAffinities: list of integer, AffinitiesColor: list of integer
SetSlotData(In_IconImage: Image, In_Text: TextBlock, In_CostSSP: SsPlayerWidget, In_CostNumImage: list of Image, In_SlotData: UIStatusSlotItemData) -> In_IconImage: Image, In_Text: TextBlock, In_CostSSP: SsPlayerWidget, In_CostNumImage: list of Image, In_SlotData: UIStatusSlotItemData
SetFluctuationColor(NumImages: list of Image, FlagImage: Image, SSPlayerPanel: SsPlayerWidget, Num: integer) -> NumImages: list of Image, FlagImage: Image, SSPlayerPanel: SsPlayerWidget
GetPartsTextObjectRightItem(Index: integer) -> TextBlock
GetPartsResistanceSSPlayerItem(InputPin: integer) -> SsPlayerWidget
Set5ParaColor(NowParam: integer, FluctuationParam: integer, ParamNumImages: list of Image, BarLeft: SsPlayerWidget, BarRight: SsPlayerWidget) -> ParamNumImages: list of Image, BarLeft: SsPlayerWidget, BarRight: SsPlayerWidget
SetNumColor(NumImages: list of Image, InColorAndOpacity: LinearColor) -> NumImages: list of Image, InColorAndOpacity: LinearColor
PlayLevelUpInAnimation()
PlayLevelUpLoopAnimation(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
ResetColorStats()
ResetExpHpMpColor()
ResetFluctuationColor()
ResetAffinitiesColor()
SetSlotTextColor(Target: TextBlock, ColorType: E_UI_STATUS_SLOT)
SetSlotIcon(TargetImage: Image, IconID: integer) -> TargetImage: Image
GetPartsRightSlotCostSSP(Index: integer) -> SsPlayerRightSlotCost: SsPlayerWidget
CheckOpenFlag(OpenFlag: integer, Status: E_UI_STATUS_OPEN) -> Open: boolean
SetNumUnknown(ImageList: list of Image) -> ImageList: list of Image
SetNumHyphen(ImageList: list of Image, HyphenNum: integer) -> ImageList: list of Image
SetQuestion(Image: Image)
SetHyphen(Image: Image)
SetBiographyText(DevilID: integer, OpenFlag: integer, offset: integer) -> newOffset: integer, BarPosition: number
SetEncounterArea(DevilID: integer, OpenFlag: integer)
SetFaceIcon(IconNum: integer, TargetImage: Image) -> TargetImage: Image
Result_GetStepLvUpAnimation() -> Step: integer
Result_GetStepNewSkillTitleIn() -> Step: integer
Result_IsFinishedAnim() -> IsEnd: boolean
Result_IsFinishedResultUIClose() -> IsFinished: boolean
Result_IsFinishedNextSkillFlashAnimation() -> IsFinished: boolean
Result_CloseStatusUI()
Result_ShowUpParam(StatusDataObj: UIStatusCtrlDataObjBase) -> StatusDataObj: UIStatusCtrlDataObjBase
PlayCommonInOutAnimation_2(TargetSSPlayer: SsPlayerWidget, IsOut: boolean) -> TargetSSPlayer: SsPlayerWidget
InitPartPos(InPartsName: name, Widget: Widget)
InitSlotPartPos(InPartsName: name, Widget: Widget, offset: integer)
InitSkillPos()
GetPartsRightSlot(Index: integer) -> SsPlayerRightSlot: SsPlayerWidget
GetPartsParentSlot(Index: integer) -> SsPlayerRightSlot: SsPlayerWidget
InitSwapCursorPos(CursorSlotIndex: integer, HoldSlotIndex: integer)
SetSwapCursor(IsParent: boolean, SlotIndex: integer, WithInAnim: boolean)
PartsAnimTitle(InTitleType: E_UI_STATUS_TITLE, AnimNum: integer)
PartsAnimFaceIcons(AnimNum: integer, CtrlData: UIStatusCtrlDataObjBase)
PartsAnimBookIcon(InBookIconType: E_UI_STATUS_BOOK, AnimNum: integer)
PartsAnimNameLv(In_AddLv: integer, AnimNum: integer, UseLvUpGimmer: boolean)
MyTickFunc(DeltaSeconds: number)
PartsAnimExpHpMp(AnimNum: integer)
PartsAnimResistances(AnimNum: integer)
PartsAnimResistancesBad(AnimNum: integer)
PartsAnimStats(AnimNum: integer)
PartsAnimFluctuation(Exp: boolean, HpMp: boolean, 5Para: boolean, AnimNum: integer)
PartsAnimRemaining(Remaining: boolean, 5ParaCursor: boolean, CursorIndex: integer, AnimNum: integer, AddNum: integer)
PartsAnimAffinities(AnimNum: integer, ForceOut: boolean)
PartsAnimEncountArea(AnimNum: integer, ForceOut: boolean)
PartsAnimBiography(AnimNum: integer, ForceOut: boolean)
PartsAnimRightSlot(AnimNum: integer, In_CtrlDataObj: UIStatusCtrlDataObjBase, m_UseCursor: boolean, inOffset: integer)
GetPartsFaceIcon(Index: integer) -> Image
PartsAnimParentSlot(AnimNum: integer, TopIndex: integer, In_CtrlDataObj: UIStatusCtrlDataObjBase)
GetParts5ParaWhiteBar(Index: integer) -> SsPlayerWidget
GetParts5ParaColorBar(Index: integer) -> SsPlayerWidget
GetParts5ParaBarCanvas(Index: integer) -> Widget
Result_StartLvUpAnimation()
Result_SkipLvUpAnimation()
Result_StartHeroParamCtrl(Remaining: integer)
Result_SetParamCursor(ParamIndex: integer)
Result_SetParamAddNum(ParamIndex: integer, Param: integer, FlucParam: integer, Remaining: integer, AddNum: integer)
Result_StartNextSkillFlash(FlashCnt: integer)
Result_SkipNextFlashAnim()
Result_CtrlSelectDiscardSkill(In_CursorIndex: integer, In_Offset: integer, in_UseHPMPFluctuation: boolean, in_Use5ParaFluctuation: boolean)
Result_SkillEventInsertNewSkill(SkillIndex: integer)
Result_SkipSkillLearnAnim()
Result_StartNewSkillFlash(In_CtrlDataObj: UIStatusCtrlDataObjBase)
BindFuncResultFeedInUI(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
InitFlashPos()
GetPartsSlotFlash(Index: integer) -> SsPlayerRightSlot: SsPlayerWidget
GetPartsRightSlotIcon(Index: integer) -> Image
GetPartsTextObjectParentItem(Index: integer) -> TextBlock
PartsAnimSlotItem(SlotSSPlayer: SsPlayerWidget, SlotType: E_UI_STATUS_SLOT, AnimNum: integer)
SetNextSkillLv(NextExpLv: integer, AnimNum: integer, HeightIndex: integer, StartFrame: integer)
PlayCommonPartsAnimation(TargetSSPlayer: SsPlayerWidget, AnimNum: integer) -> TargetSSPlayer: SsPlayerWidget
BindFuncLearnOldSkillOut(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
BindFuncLearnNewSkill(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
Text---() -> NewParam: text
Text???() -> NewParam: text
BindFuncAkirameSkill(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
ConvertResistanceNum2AnimationName(ResistParam: integer, IsOpen: boolean) -> NewParam: name
SetSlotMpCost(CostImageList: list of Image, CostSSP: SsPlayerWidget, Cost: integer, IsMagatsuhi: boolean) -> CostImageList: list of Image, CostSSP: SsPlayerWidget
TextExitButton() -> NewParam: text
GetPartsParentSlotIcon(Index: integer) -> Image
GetPartsParentSlotCostSSP(Index: integer) -> SsPlayerWidget
GetPartsAffinitiesFlag(Index: integer) -> Image
GetPartsAffinitiesNumImage(Index: integer) -> Image
PartsAnimLvUpText(AnimNum: integer)
SetInheritEndIconAndText(IsGamePad: boolean)
SetSSPColor(In_SsPlayer: SsPlayerWidget, In_Color: LinearColor) -> In_SsPlayer: SsPlayerWidget, In_Color: LinearColor
SetFluctuation5ParaSingle(AddParam: integer, Type: integer)
CloseAllAnimParts()
BindFuncEndFlashAnim(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
BindFuncNewSkillInStart(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
BindFuncNewSkillInEnd(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
ResultFunc_UpdateSkillSlot(CursorIndex: integer, Offset: integer, In_CtrlDataObj: UIStatusCtrlDataObjBase)
ShowStatus_Battle(StatusDataObj: UIStatusCtrlDataObjBase, In_UIType: E_UI_STATUS_PAGE_TYPE, WithTitle: boolean, InOffset: integer) -> StatusDataObj: UIStatusCtrlDataObjBase
ChangeStatus_Battle(StatusDataObj: UIStatusCtrlDataObjBase, TopIndex: integer, MoveLR: integer, PageType: E_UI_STATUS_PAGE_TYPE, WithTitle: boolean, UseLRAnim: boolean) -> StatusDataObj: UIStatusCtrlDataObjBase
ChangePage_Battle(StatusDataObj: UIStatusCtrlDataObjBase, NextPageType: E_UI_STATUS_PAGE_TYPE, WithTitle: boolean) -> StatusDataObj: UIStatusCtrlDataObjBase
UpdateSkillSlot_Battle(DataObj: UIStatusCtrlDataObjBase, TopIndex: integer, PageType: E_UI_STATUS_PAGE_TYPE)
IsEnableCharaChange(CtrlData: UIStatusCtrlDataObjBase) -> CtrlData: UIStatusCtrlDataObjBase, IsEnable: boolean
TextOrder(Order: E_UI_STATUS_FUSION_ORDER) -> OrderText: text
ShowStatus_Inherit(StatusDataObj: UIStatusCtrlDataObjBase, In_UIType: E_UI_STATUS_PAGE_TYPE) -> StatusDataObj: UIStatusCtrlDataObjBase
UpdateStatus_Inherit(StatusDataObj: UIStatusCtrlDataObjBase, ParentTopIndex: integer, ChildTopIndex: integer) -> StatusDataObj: UIStatusCtrlDataObjBase
PartsAnimBar(TargetSSP: SsPlayerWidget, TargetBar: WB_ScrollBar_C, BarPosition: number, AnimNum: integer) -> TargetSSP: SsPlayerWidget
PartsAnimSlotCursor(IsParent: boolean, SlotNum: integer, AnimNum: integer, StartFrame: integer)
SetSlotCursorPos(IsParent: boolean, SlotNum: integer)
SetFaceIconPos(ShiftRate: number)
SetSlotCursorExitButton(IsUsedSlotCursor: boolean, AnimNum: integer)
Text???_Name() -> NewParam: text
Text???_Race() -> NewParam: text
Open_SimpleStatus(Data: UIStatusCtrlDataObjBase, AnimNum: integer)
ChangeStatus_SimpleStatus(Data: UIStatusCtrlDataObjBase)
Close_SimpleStatus(AnimNum: integer)
GetRightScrollBarRate(PageType: E_UI_STATUS_PAGE_TYPE, StatusCtrlDataObj: UIStatusCtrlDataObjBase, offset: integer) -> number
PartsAnimPlayerSelectOptionParts(AnimNum: integer, UIStatusCtrlObj: UIStatusCtrlDataObjBase)
AffinitiesPos(index: integer) -> number
SetEmptyData_SimpleStatus(AnimNum: integer)
SetEmptyNum3_SimpleStatus(ImageList: list of Image) -> ImageList: list of Image
ShowFusionResult_Inherit(DataObj: UIStatusCtrlDataObjBase)
ShowParentSkillSlotOnly_Inherit(In_CtrlDataObj: UIStatusCtrlDataObjBase)
Close_Inherit(Immediate: boolean)
TestUIOpen(m_UIStatusCtrlObj: UIStatusCtrlDataObjBase)
PartsAnimNextSlotFlash(Index: integer)
ResultFunc_UpdateNextSkillFlash()
SetUtsusemiData_SimpleStatus(AnimNum: integer, m_UIStatusCtrlObj: UIStatusCtrlDataObjBase)
GetPartsBadIconImage(Index: integer) -> Image: Image
GetPartsResistancesBadText(Index: integer) -> Text: TextBlock
ResultFunc_UpdateNewSkillText()
ResultFunc_UpdateNextSkillSlotPos(Widget: Widget, Index: integer, AddPosRate: number)
ResultFunc_StartNextSkillFlashAnim(Max: integer)
ResultFunc_RotationNextSkillSlot(UseSlot4: boolean)
ShowStatus_ResistancesInherit(StatusDataObj: UIStatusCtrlDataObjBase) -> StatusDataObj: UIStatusCtrlDataObjBase
CloseCursor(DataObj: UIStatusCtrlDataObjBase, TopIndex: integer)
ResultFunc_UpdateParamForGetSkill(StatusDataObj: UIStatusCtrlDataObjBase) -> StatusDataObj: UIStatusCtrlDataObjBase
SwapPartsRightSlot(Src: integer, Dst: integer)
SwapRateConverter(time: number, distance: integer) -> number
UpdateSwapIcon(Obj: UIStatusCtrlDataObjBase, TopIndex: integer, IsHolding: boolean) -> Obj: UIStatusCtrlDataObjBase
SetFaceIconData(UIStatusCtrlObj: UIStatusCtrlDataObjBase, Move: integer, UseLRAnim: boolean) -> UIStatusCtrlObj: UIStatusCtrlDataObjBase
VisualizationUI(TopIndex: integer, IsHolding: boolean)
ResetSlotColor(Index: integer)
ReturnInheritUI(StatusDataObj: UIStatusCtrlDataObjBase, ParentTopIndex: integer, ChildTopIndex: integer) -> StatusDataObj: UIStatusCtrlDataObjBase
BindFuncFluctiuationOpen(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
CancelPageChangeAnim()
CloseAllAnimPartsImmediate()
Update5ParaMaxFrame(Reset: boolean)
PlayCommonPartsAnimation_VariableStartFrame(TargetSSPlayer: SsPlayerWidget, AnimNum: integer, StartFrame: integer) -> TargetSSPlayer: SsPlayerWidget
PartsAnimSlotItem_Variable(SlotSSPlayer: SsPlayerWidget, SlotType: E_UI_STATUS_SLOT, AnimNum: integer, StartFrame: integer)
SetSlotKamuiSwitch(CostImageList: list of Image, CostSSP: SsPlayerWidget, IsOn: integer) -> CostImageList: list of Image, CostSSP: SsPlayerWidget
BindFunc_OnMovedRightScrollBarByMouse(InScrollRate: number)
UpdateRightSlotOffsetByMouse(Offset: integer)
BindFunc_OnMovedParentScrollBarByMouse(InScrollRate: number)
GetPartsRightSlotButton(Index: integer) -> ButtonS5_Right: ButtonS5
GetPartsParentSlotButton(Index: integer) -> ButtonS5_Right: ButtonS5
UpdateSkillSlot_ExSkillStart(DataObj: UIStatusCtrlDataObjBase, TopIndex: integer, PageType: E_UI_STATUS_PAGE_TYPE)
GardenResult_ShowUpParam(statusCtrlObj: UIStatusCtrlDataObjBase, useFluctuation: boolean)
GardenResult_SkipInAnim(useFluctuation: boolean) -> Complete: boolean
UpdateFaceIcon(Move: integer, InputPin: UIStatusCtrlDataObjBase) -> InputPin: UIStatusCtrlDataObjBase
GetWheelListHover() -> Parent: boolean, Right: boolean
GetHoverIndex() -> Right: integer, Parent: integer
SetBtnIconType(IsGamePad: boolean, UpdateLR: boolean, UpdateInheritEnd: boolean)
GetStatsListHover() -> Index: integer
BindFuncGardenResultFeedInUI(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
```
