# Blueprints: UI / PartyPanel

The panels with the party's faces, HP and MP. There is one kind for the battle, the menu, healing, the map and fusion: `BP_...` runs it, `WB_...` draws it.

How to call or watch them is under [the game's classes](../classes.md).

### BPI_BattleCharaPanelCtrl_C

Answered by `BP_BattleCharaPanelCtrl`.

`/Game/Blueprints/UI/PartyPanel/BPI_BattleCharaPanelCtrl.BPI_BattleCharaPanelCtrl_C`, a kind of `Interface`.

```lua
IBattleCharaPanelCreate(InPrio: E_WIDGET_PRIO, InStartPanel: boolean)
IBattleCharaPanelOn()
IBattleCharaPanelOff()
IBattleCharaPanelRemove()
IBattleCharaPanelActorPanelOn(InIndex: integer, IsSingleCheck: boolean)
IBattleCharaPanelActorPanelOff(InIndex: integer, IsSingleCheck: boolean)
IBattleCharaPanelCalcHP(InIndex: integer, InCalcHP: integer)
IBattleCharaPanelCalcMP(InIndex: integer, InCalcMP: integer, InFlag: boolean)
IBattleCharaPanelSetBst(InIndex: integer, InBst: integer)
IBattleCharaPanelResetBst(InIndex: integer, InBst: integer)
IBattleCharaPanelSetReserveMPParam(InIndex: integer, InMP: integer)
IBattleCharaPanelResetReserveMPParam(InIndex: integer, IsSingleCheck: boolean)
IBattleCharaPanelSetPanelType(InIndex: integer, InType: integer)
IBattleCharaPanelSetParam(InType: integer, InBtlParty: BtlParty)
IBattleCharaPanelSetEmptyPanelStack(InIndex: integer, InStartTime: number, InOptionCheck: boolean, InVisibleCheck: boolean)
IBattleCharaPanelSelectPanelOn(InIndex: integer, InSingleCheck: boolean)
IBattleCharaPanelSelectPanelOff(InIndex: integer, InSingleCheck: boolean)
IBattleCharaPanelCalcHPNoLimit(InIndex: integer, InCalcHP: integer, InLimitHp: integer)
IBattleCharaPanelSetDamageAnimation(InIndex: integer, IsSingleCheck: boolean)
IBattleCharaPanelSetRecoveryAnimation(InIndex: integer, IsSingleCheck: boolean, InCalcParam: integer, InType: integer)
IBattleCharaPanelSetSupport(InIndex: integer, InSupport: E_BTL_CNT, InValue: integer)
IBattleCharaPanelResetSupport(InIndex: integer, InSupport: E_BTL_CNT)
IBattleSummonCharaPanelCreate(InPrio: E_WIDGET_PRIO, InPartyIndex: integer, InUseSkillId: integer)
IBattleSummonCharaPanelProc() -> IsCanseled: boolean
IBattleSummonCharaPanelIsFinished() -> IsFinished: boolean
IBattleStatusCharaPanelCreate(InPrio: E_WIDGET_PRIO, InStartPartyIndex: integer)
IBattleStatusCharaPanelProc() -> IsCanseled: boolean
IBattleStatusCharaPanelStartProc()
IBattleStatusCharaPanelIsFinished() -> IsFinished: boolean
IBattleSummonGetBattleInParty(InType: integer, InIndex: integer) -> OutParam: integer
IBattleSummonIsCanseled() -> OutIsCanseled: boolean
IBattleCharaPanelSetBattleInterface(InBPIBattleMain: BPI_BattleMain_C, InBPIBattleParty: BPI_BattleParty_C)
IBattleStatusGetPartyIndexByIndex(InIndex: integer) -> OutPartyIndex: integer
IBattleStatusIsCanseled() -> IsCanseled: boolean
IBattleSelectCharaPanelCreate(InPrio: E_WIDGET_PRIO, InSelectType: integer, InPartyIndex: integer)
IBattleSelectCharaPanelProc() -> IsCanseled: boolean
IBattleSelectCharaPanelIsFinished() -> IsFinished: boolean
IBattleSelectCharaPanelGetPartyIndexByIndex(InIndex: integer) -> OutPartyIndex: integer
IBattleSelectCharaPanelIsCanseled() -> IsCanseled: boolean
IBattleCharaPanelEnhanceAnimationOn(InIndex: integer)
IBattleCharaPanelEnhanceAnimationOff(InIndex: integer)
IBattleSummonSetSelectedPanel()
IBattleCharaPanelCalcKishibari(InIndex: integer, InCalcHp: integer, InHp: integer, InType: integer)
IBattleCharaPanelUpdateBst(InIndex: integer, InBst: integer, InValue: integer)
IBattleCharaPanelFadeIn()
IBattleCharaPanelFadeOut()
IBattleCharaPanelIsFinishedBattleCharaPanel() -> OutFinished: boolean
IBattleCharaPanelSetPanelFadeOutStack(InIndex: integer, InStartTime: number, InOptionCheck: boolean, InVisibleCheck: boolean) -> OutParam: boolean
IBattleCharaPanelSetEmptyPanel(InIndex: integer) -> OutParam: boolean
IBattleCharaPanelSetParamStack(InType: integer, InBtlParty: BtlParty, InStartTime: number, InOptionCheck: boolean) -> OutParam: boolean
IBattleCharaPanelIsFinishedPanelFadeOut(InIndex: integer) -> OutFinished: boolean
IBattleCharaPanelCalcSupport(InIndex: integer, InBtlParty: BtlParty) -> OutParam: boolean
IBattleCharaPanelStartPanel() -> OutParam: boolean
IBattleCharaPanelSetReserveHPParam(InIndex: integer, InHP: integer)
IBattleCharaPanelResetReserveHPParam(InIndex: integer, InSingleCheck: boolean)
IBattleCharaPanelIsFinishedInitialized() -> OutFinished: boolean
```

### BPI_CampCharaPanelCtrl_C

Answered by `BP_CampCharaPanelCtrl`.

`/Game/Blueprints/UI/PartyPanel/BPI_CampCharaPanelCtrl.BPI_CampCharaPanelCtrl_C`, a kind of `Interface`.

```lua
ICampCharaPanelCreate(InPrio: E_WIDGET_PRIO, InMainPosition: Vector2D, InStockPosition: Vector2D)
ICampCharaPanelSetPanelType(InIndex: integer, InType: integer)
ICampCharaPanelRemove()
ICampCharaPanelProc() -> IsCanseled: boolean
ICampCharaPanelSetUseItem(InItemId: integer)
ICampCharaPanelItemUseProc() -> IsCanseled: boolean
IIsCampCharaPaneltemWaitTargetList() -> OutParam: boolean
ICampCharaPanelItemRetargetSelectItem()
IICampCharaPaneltemGetCanselType() -> OutType: integer
ICampCharaPanelSetUseSkill(InSkillId: integer, InNkmIndex: integer)
ICampCharaPanelSkillUseProc() -> IsCanseled: boolean
IIsCampCharaPanelSkillWaitTargetList() -> OutParam: boolean
ICampCharaPanelSkillRetargetSelectSkill()
ICampCharaPanelSkillGetCanselType() -> OutType: integer
ICampCharaPanelStartPanelProc()
ICampCharaPanelSetActorPanel(InNkmIndex: integer)
ICampCharaPanelResetActorPanel(InNkmIndex: integer)
ICampCharaPanelCreateAnalyzePanel(InPrio: E_WIDGET_PRIO, InMainPosition: Vector2D)
ICampCharaPanelAnalyzeProc() -> IsCanseled: boolean
ICampCharaPanelOff()
ICampCharaPanelOn()
IIsCampCharaPanelSetAnalyzeSkillList() -> OutParam: boolean
ICampCharaPanelGetAnalyzeDevilId() -> OutDevilId: integer
IIsCampCharaPanelSetPartySkillList() -> OutParam: boolean
ICampCharaPanelGetPartyNkmIndex() -> OutNkmIndex: integer
ICampCharaPanelCreateUtsusemiPanel(InPrio: E_WIDGET_PRIO, InMainPosition: Vector2D)
ICampCharaPanelUtsusemiProc() -> IsCanseled: boolean
IIsCampCharaPanelSetUtsusemiSkillList() -> OutParam: boolean
ICampCharaPanelGetUtsusemiDevilId() -> OutDevilId: integer
IIsCampCharaPanelSelectedUtsusemiSkillList() -> OutParam: boolean
ICampCharaPanelRestartUtsusemiSkillList()
ICampCharaPanelStopAnimation()
ICampCharaPanelSetFadeOut(InMenuType: integer)
ICampCharaPanelIsNewIconOfAllAnalyzesOff() -> Outparam: boolean
ICampCharaPanelIsNewIconOfAllUtsusemiOff() -> OutParam: boolean
ICampCharaPanelSetReserveMPCost(InSkillId: integer, InNkmIndex: integer)
ICampCharaPanelResetReserveMPCost(InNkmIndex: integer)
ICampCharaPanelGetAnalyzeCount() -> OutNumber: integer
ICampCharaPanelGetUtsusemiCount() -> OutNumber: integer
ICampCharaPanelGetSStatusType() -> OutType: integer
ICampCharaPanelGetSStatusStep() -> OutStep: integer
ICampCharaPanelSetSStatusStep(InStep: integer)
ICampCharaPanelIsDeleteSStatusSkillList() -> OutDelete: boolean
ICampCharaPanelSkillUserStatusCtrl() -> IsEnd: boolean
ICampCharaPanelSkillUserStatusCtrlStart() -> dummy: boolean
ICampCharaPanelSkillUserStatusCtrInit(NkmIndex: integer, IsParty: boolean) -> dummy: boolean
ICampCharaPanelCheckPartyButtonHelp()
ICampCharaPanelSetAStatusButtonHelp(InType: integer)
ICampCharaPanelSetUStatusButtonHelp(InType: integer)
ICampCharaPanelIsMainTitleOff() -> OutParam: boolean
ICampCharaPanelResetTitleOffFlag() -> OutParam: boolean
ICampCharaPanelIsMainTitleOn() -> OutParam: boolean
ICampCharaPanelResetTitleOnFlag() -> OutParam: boolean
ICampCharaPanelIsDeleteStatusItemList() -> OutDelete: boolean
ICampCharaPanelIsRestartItemList() -> OutParam: boolean
ICampCharaPanelSetSStatusButtonHelp(InType: integer)
ICampCharaPanelIsRestartSkillList() -> OutParam: boolean
ICampCharaPanelIsMenuBGOn() -> OutParam: boolean
ICampCharaPanelIsMenuBGOff() -> OutParam: boolean
ICampCharaPanelResetMenuBGOnFlag() -> OutParam: boolean
ICampCharaPanelResetMenuBGOffFlag() -> OutParam: boolean
ICampCharaPanelSetSkillReserveHPMPParam() -> OutParam: boolean
ICampCharaPanelIsFinishedCharaPanel() -> OutFinished: boolean
ICampCharaPanelResetAllNewIcon() -> OutParam: boolean
ICampCharaPanelSetPartyOffsetByNkmIndex(InNkmIndex: integer) -> OutParam: boolean
ICampCharaPanelUpdate() -> OutParam: boolean
ICampCharaPanelSetAnalyzeButtoneHelp() -> OutParam: boolean
ICampCharaPanelIsStateItemHelp() -> OutParam: boolean
ICampCharaPanelResetStateItemHelp() -> OutParam: boolean
ICampCharaPanelCalcCharaPanelMove(InType: integer) -> OutParam: boolean
ICampCharaPanelGetPanelDispNumber() -> OutNumber: integer
ICampCharaPanelResetAllActorPanel() -> OutParam: boolean
ICampCharaPanelResetUnselectablePanel() -> OutParam: boolean
ICampCharaPanelIsInitialized() -> OutFinished: boolean
ICampCharaPanelInitializeProc() -> OutParam: boolean
ICampCharaPanelSetPartyMouseFocus() -> OutParam: boolean
ICampCharaPanelResetPartyMouseFocus() -> OutParam: boolean
ICampCharaPanelResetPartyMouseFlag() -> OutParam: boolean
ICampCharaPanelIsLevelUp() -> OutLevelUp: boolean
ICampCharaPanelRestartLevelUp() -> OutFlag: boolean
ICampCharaPanelRestartLevelUpVisible() -> OutFlag: boolean
ICampCharaPanelLevelUpVisibleOff() -> OutFlag: boolean
ICampCharaPanelIsChangeParameter() -> OutFlag: boolean
ICampCharaPanelGetMaxNumberOfItem() -> OutLevel: integer
ICampCharaPanelSetItemNumPosition(InMainPosition: Vector2D, InStockPosition: Vector2D) -> Outparam: boolean
```

### BPI_HealCharaPanelCtrl_C

Answered by `BP_HealCharaPanelCtrl`.

`/Game/Blueprints/UI/PartyPanel/BPI_HealCharaPanelCtrl.BPI_HealCharaPanelCtrl_C`, a kind of `Interface`.

```lua
IHealCharaPanelCreate(InPrio: E_WIDGET_PRIO)
IHealCharaPanelRemove()
IHealCharaPanelHealUseProc() -> IsCanseled: boolean
IHealCharaPanelIsFinished() -> OutFinished: boolean
```

### BPI_MapCharaPanelCtrl_C

Answered by `BP_MapCharaPanelCtrl`.

`/Game/Blueprints/UI/PartyPanel/BPI_MapCharaPanelCtrl.BPI_MapCharaPanelCtrl_C`, a kind of `Interface`.

```lua
IMapCharaPanelCreate()
IMapCharaPanelOn(Immediate: boolean)
IMapCharaPanelOff()
IMapCharaPanelUpdate()
IMapCharaPanelSetHealHpMp(InNkmIndex: integer, InStartTime: number, InHealHp: integer, InHealMp: integer, InPrio: E_WIDGET_PRIO)
IMapCharaPanelResetRecoveryAnimation(InNkmIndex: integer)
IMapCharaPanelUpdateDevilTalkIcon(InAllUpdate: boolean, InNkmIndex: integer) -> OutParam: boolean
```

### BPI_UniteCharaPanelCrtl_C

Answered by `BP_UniteCharaPanelCtrl`.

`/Game/Blueprints/UI/PartyPanel/BPI_UniteCharaPanelCrtl.BPI_UniteCharaPanelCrtl_C`, a kind of `Interface`.

```lua
IUniteCharaPanelCreateParty()
IUniteCharaPanelOn()
IUniteCharaPanelRemove()
IUniteCharaPanelProc() -> IsCanseled: boolean
IUniteCharaPanelCreateUtsusemiPanel()
IUniteCharaPanelUtsusemiProc(InMenuCtrl: BPI_UniteMenuCtrl_C, InTime: number) -> IsFinished: boolean, IsCanseled: boolean
IUniteCharaPanelGetUtsusemiDevilId() -> OutSourceDevil: integer, OutResultNkmIndex: integer, bOutDefenceAishouMode: boolean
IUniteCharaPanelStartPanelProc()
IUniteCharaPanelCreateDevilBook(InMode: integer)
IUniteCharaPanelDevilBookProc(InMode: integer, InMenuCtrl: BPI_UniteMenuCtrl_C, InTime: number) -> IsCanseled: boolean
IUniteCharaPanelGetDevilBookDevilId() -> OutDevilId: integer, OutCategoryType: integer
IUniteCharaPanelCreateFusion(bSkipAnim: boolean)
IUniteCharaPanelStartFusion()
IUniteCharaPanelFusionOn()
IUniteCharaPanelAddToWidgetPrio(InPrio: E_WIDGET_PRIO)
IUniteCharaPanelFusionProc(InMenuCtrl: BPI_UniteMenuCtrl_C, InTime: number) -> IsFinished: boolean, IsCanseled: boolean
IUniteCharaPanelSetVisibility(bVisible: boolean) -> bOk: boolean
IUniteCharaPanelCreateSearchFusion(bUseDevilBook: boolean, bSkipAnim: boolean)
IUniteCharaPanelSearchFusionProc(InMenuCtrl: BPI_UniteMenuCtrl_C, InTime: number) -> IsFinished: boolean, IsCanseled: boolean
IUniteCharaPanelRestartFusionSecond()
IUniteCharaPanelGetFusionDevilId() -> Result: integer, Source1: integer, Source2: integer, Cost: integer
IUniteCharaPanelCreateSpecialFusion(bSkipAnim: boolean)
IUniteCharaPanelSpecialFusionProc(InMenuCtrl: BPI_UniteMenuCtrl_C, InTime: number) -> IsFinished: boolean, IsCanseled: boolean
IUniteCharaPanelGetSpecialFusionDevilId() -> OutResult: integer, OutSource1: integer, OutSource2: integer, OutSource3: integer, OutSource4: integer, OutCost: integer
IUniteCharaPanelRestartSpecialFusionSecond()
ISetStatusUICtrl(StatusUICtrl: Object, CharaChanger: Object, UIStatusDataObjUnite: Object) -> Success: boolean
IUniteCharaPanelStartSearchExListAsync(bInReSearch: boolean) -> bStart: boolean
IIsUniteCharaPanelCompleteSearchExList() -> bComplete: boolean
IIsUniteCharaPanelNowSearchExList() -> bNowSearching: boolean
IUniteCharaPanelResetCursor() -> bOk: boolean
ISetSkillUICtrl(InSkillCtrl: BPI_CampSkillCtrl_C) -> bOk: boolean
IUniteCharaPanelCreateUtsusemiFirst()
IIsDispUniteCharaStatus() -> bDisp: boolean
IUniteCharaPanelGetFlashEffectFlag() -> bFlag: boolean
IUniteCharaPanelSetFlashEffectFlag(bInFlag: boolean) -> bOutFlag: boolean
IUniteCharaPanelSetUniteCtrl(InUniteCtrl: UniteCtrl) -> bOk: boolean
IUniteCharaPanelGetRequestBgFlag() -> OutFlag: integer
IUniteCharaPanelSetRequestBgFlag(InFlag: integer) -> OutFlag: integer
IUniteCharaPanelDoubleExFusionProc(InMenuCtrl: BPI_UniteMenuCtrl_C, InTime: number) -> IsFinished: boolean, IsCanseled: boolean
IUniteCharaPanelCreateDoubleExFusion(bSkipAnim: boolean)
IUniteCharaPanelBackUpSStatusType() -> OutParam: boolean
```

### BP_BattleCharaPanelCtrl_C

In a battle. It also has the functions of [`BattleCharaPanelCtrlBase`](../classes/BattleCharaPanelCtrlBase.md).

`/Game/Blueprints/UI/PartyPanel/BP_BattleCharaPanelCtrl.BP_BattleCharaPanelCtrl_C`, a kind of `BattleCharaPanelCtrlBase`.

```lua
UpdateBattleCharaPanel(InCreatePanelFlag: boolean, InNkmIndexList: boolean, InSummonPanelOn: boolean)
BattleCharaPanelDeadHP(InIndex: integer, InCalcHP: integer)
CheckBadstatus(InIndex: integer, InBadstatus: integer)
StartSummonPanel()
CreateFadeInPanel()
UpdateBattleSummonCharaPanel(InCreateFlag: boolean)
CreateFadeInStatusPanel()
UpdateBattleStatusCharaPanel(InCreateFlag: boolean)
StartPanelFadeOut()
StopBattleStatusAnimation()
StartBattleStatusAnimation()
StopBattleSummonAnimation()
StartBattleSummonAnimation()
StopPanelAnimation()
StartPanelAnimation()
CalcInitEvent_Loadwe()
CalcInitEvent_Loadd()
ChangeGstatusParam(InGstatus: E_BATTLECHARAPANELCTRL_GSTATUS, InMain: boolean)
MoveSrcPanel(InSrcPanel: integer, InDstPanel: integer, InCreateFlag: boolean)
MoveDstPanel(InSrcPanel: integer, InDstPanel: integer)
Gstatus_Init()
Gstatus_MoveSrc()
Gstatus_MoveDst()
Gstatus_MoveProc()
Gstatus_MoveEnd() -> OutParam: boolean
padcheck()
SelectedSrcPanel(InIndex: integer)
ResetSrcPanel(InIndex: integer)
Gstatus_SInit()
Gstatus_SMoveSrc()
Gstatus_SStatus()
Gstatus_SEnd() -> OutFinished: boolean
Gstatus_SStatusDetailInit()
Gstatus_SStatusDetailCtrl()
ChangeSkillList(InIndex: integer)
Gstatus_CSInit()
Gstatus_CSMoveSrc()
Gstatus_CSSelect() -> IsSelected: boolean
Gstatus_CSEnd() -> IsFinished: boolean
CheckBattleInPartyIndexAsSrc(InIndex: integer) -> OutChooseable: boolean
SetSummonActorParameter(InIndex: integer, InPartyIndex: integer)
CheckBattleInPartyIndexAsDst(InIndex: integer) -> OutChooseable: boolean
SetUnSelectablePanelAfterSelectingSrc(InIndex: integer, InBaseOffset: integer)
SetPartyPanelAnimation()
Gstatus_MoveAnimeWait()
ChangeSStatus(InType: integer)
CalcSStatus() -> OutFlag: boolean
InitializeSStatus()
EndSStatus()
SetSStatusData(WithEnemy: boolean)
CheckSStatus()
BattleTopStatus()
CalcButtonHelp(InType: integer, InSelecterType: integer, InOnlyUseFadeIn: boolean)
StartSStatus()
GetSStatusNkmIndex(InIndex: integer) -> OutNkmIndex: integer
Gstatus_StatusDetailInit()
Gstatus_StatusDetailCtrl()
Gstatus_CSStatusDetailInit()
Gstatus_CSStatusDetailCtrl()
ReturnCreatePartyProc()
CalcPanelScrollBarRate(InType: integer)
CheckPanelScrollBar()
CalcStatusPanelScrollBarRate()
CheckStatusPanelScrollBar()
IsFinishedPanelFadeOut(InLoopIndex: integer) -> OutFinished: boolean
IsFinishedPanelFadeIn(InLoopIndex: integer) -> OutFinished: boolean
CalcStockActorPanel(InCharaPanel: BP_CharaPanel_C, InPartyIndex: integer, InActorPartyIndex: integer)
GetSStatusNkmIndexByType() -> OutNkmIndex: integer
ReturnUpdatePartyProc()
CalcSummonButtonHelp(InType: integer, InOnlyUseFadeIn: boolean)
CalcCharaSelectButtonHelp(InType: integer, InOnlyUseFadeIn: boolean)
SetBattleMsgWindowOn()
SetBattleMsgWindowOff()
IsPanelDraw(InIndex: integer, InCursorOffset: integer, InCheckCursorOffset: integer) -> OutRange: boolean
MovingCharaCursorCheck(InType: integer)
CalcSelectedPanel(InSrc: integer, InOffset: integer)
CheckSStatusSkillList()
CheckStatusButtonHelp(InReserve: boolean, InIndex: integer, InOffset: integer)
IsSummonActorDevil() -> OutParam: boolean
GetCharaSelectType() -> OutType: integer
GetCharaSelectNo() -> OutNo: integer
CalcCharaSelectReserveParam(InIndex: integer, InOffset: integer)
ResetCharaSelectReserve(InIndex: integer)
GetStockPartyIndex(InIndex: integer, InOffsetCursor: integer) -> OutPartyIndex: integer
SetCharaSelectActorUseMp(InIndex: integer)
IsSelectedCharaMaxHP(InIndex: integer, InOffset: integer) -> OutValue: boolean
CalcStockDeadSummonSelect(InIndex: integer, InOffset: integer, InBadstatus: integer)
ResetDstActorPanel(InIndex: integer, InOffset: integer)
CalcInActorPanel()
CalcDeadSummonHealHP(InIndex: integer, InPartyIndex: integer) -> outparam: boolean
CalcDeadSummonCharaSelect(InIndex: integer, InOffset: integer, InType: integer)
IsDeadSummonSelectSrc() -> OutSeleted: boolean
IsDeadSummonSelectDst() -> OutSelected: boolean
IsFinishedStatusEnd() -> OutFinished: boolean
CalcInitializeCreate() -> OutFinished: boolean
CalcInit_PanelAttach() -> OutFinished: boolean
SetWBPosition(InIndex: integer, InPosition: Vector2D)
CalcInit_PanelCreate() -> OutFinished: boolean
RemoveWBCharaPanel()
CreateWBCharaPanel(InIndex: integer) -> OutWidget: WB_CharaPanel_C
InitializeSummonPanelProc()
InitializeCharaSelectProc()
CreateStatusEnemyList()
SetPartyMouseFocus()
ResetPartyMouseFocus()
ResetPartyMouseFlag()
GetMouseOnClicked() -> OutIndex: integer
GetMouseOnHovered() -> OutIndex: integer
IsPartyRectArea() -> OutParam: boolean
IsStatusStockArea() -> OutParam: boolean
CalcStockMouseWheel(InType: integer) -> OutCalcFlag: boolean, OutIndex: integer
CalcStatusMouseWheel() -> OutCalcFlag: boolean, OutIndex: integer
CalcCSButtonHelpColor(InIndex: integer, InOffsetIndex: integer)
CalcStatusButtonHelpColor(InType: integer)
Reset Recovery Animation()
CalcIconHelp() -> RetBooting: boolean
SetTargetSelectHelpMessage(InType: integer)
```

### BP_CampCharaPanelCtrl_C

In the menu, with the number of an item to use. It also has the functions of [`CampCharaPanelCtrlBase`](../classes/CampCharaPanelCtrlBase.md).

`/Game/Blueprints/UI/PartyPanel/BP_CampCharaPanelCtrl.BP_CampCharaPanelCtrl_C`, a kind of `CampCharaPanelCtrlBase`.

```lua
InitializeProcEvt_StatusCharaModel()
InitializeProcEvt_StatusUI()
Private_LoadingEnv()
RestartPartyStatusCharaPanel(InType: integer)
UpdateCampCharaPanel(InCreateFlag: boolean)
CloseCampCharaPanel()
CampCharaPanelSetFadeOut(InMenuType: integer)
SetMPRecoverySE(InDelayTime: number)
SetHPRecoverySE(InDelayTime: number)
RebuildAnalyzePanel()
UpdateCampCharaPanelAnalyzeCategory()
UpdateCampCharaPanelAnalyze(InUpdateHelpMessage: boolean)
UpdateCampCharaPanelUtsusemi(InUpdateHelpMessage: boolean)
StartPanelOn()
StartPanelFadeOut()
StopPanelAnimation()
StartPanelAnimation()
ChangeGstatusParam(InGstatus: E_CAMPCHARAPANELCTRL_GSTATUS, InMain: boolean)
Gstatus_Init()
Gstatus_MoveSrc()
MoveSrcPanel(InSrcCursor: integer, InDstCursor: integer, InCreateFlag: boolean)
padcheck(InUseLRRepeat: boolean)
Gstatus_MoveDst()
MoveDstPanel(InSrcCursor: integer, InDstCursor: integer)
Gstatus_MoveEnd() -> OutEndFlag: boolean
Gstatus_MoveProc()
SelectedSrcPanel(InIndex: integer)
ResetSrcPanel(InIndex: integer)
GStatus_MoveAnimeWait()
Gstatus_SetDialogError()
Gstatus_WaitDialog()
Gstatus_SelectDeleteChara()
Gstatus_DeleteChara()
GStatus_DeleteCharaAnime()
Gstatus_WaitCloseDialog()
Gstatus_SelectDialogOn()
Gstatus_CreateTargetSelectItem()
Gstatus_TargetSelectItem()
Gstatus_EndItem() -> OutCanseled: boolean
Gstatus_UseItem()
Gstatus_WaitChangeItemList()
Gstatus_CreateTargetSelectSkill()
Gstatus_TargetSelectSkill()
Gstatus_EndSkill() -> OutCanseled: boolean
Gstatus_UseSkill()
Gstatus_WaitChangeSkillList()
Gstatus_AnalyzeMoveCursor()
Gstatus_AnalyzeMoveEnd() -> OutEndFlag: boolean
SetRecoveryAnimation(InIndex: integer, InParam: integer)
Gstatus_UtsusemiMoveEnd() -> retendflag: boolean
Gstatus_UtsusemiMoveCursor()
Gstatus_UtsusemiSkillList()
Gstatus_SetItemMessage()
Gstatus_WaitItemMessage()
CheckAnalyzePanelScrollBar()
CalcAnalyzePanelScrollBarRate()
CheckUtsusemiPanelScrollBar()
CalcUtsusemiPanelScrollBarRate()
NewIconAllOff()
MoveSrcPanelOnAll(InCreateFlag: boolean)
MoveSrcPanelOffAll()
Gstatus_MiitsuPoint_Add()
IsTargetSelectionOfItemWhole() -> OutAll: boolean
GStatus_CtrlItemStatusInit()
GStatus_CtrlItemStatus()
StartVNumberAnimation(InIndex: integer, InStartTime: number, InHp: integer, InMp: integer) -> IsAnime: boolean
SetUnselectablePanelAfterSelectingSrc(InIndex: integer)
GStatus_CtrlPartyStatus()
GStatus_CtrlPartyStatusInit()
CalcSkillCost(InIndex: integer, InMpCost: integer)
SetPartyPanelAnimation()
SetPanelPositionOfAll()
SetPartyPanelDeleteAnimation()
Gstatus_CalcSortPanel()
Gstatus_SortSelectPanel()
Gstatus_SortPanel()
Gstatus_ChangeSortPanel()
Gstatus_CalcSortAnalyze()
Gstatus_SortSelectAnalyze()
Gstatus_SortAnalyze()
Gstatus_ChangeSortAnalyze()
Gstatus_CalcSortUtsusemi()
Gstatus_SortSelectUtsusemi()
Gstatus_SortUtsusemi()
Gstatus_ChangeSortUtsusemi()
Gstatus_SetSkillMessage()
Gstatus_WaitSkillMessage()
GStatus_CtrlSkillStatusInit()
GStatus_CtrlSkillStatus()
ChangeSStatus(InType: integer)
ChangeAStatus(InType: integer)
CalcSStatus() -> OutFlag: boolean
InitializeSStatus()
EndSStatus()
SetSStatusData()
CheckSStatus()
SetAStatusData()
CheckAStatus()
CalcAStatus() -> OutFlag: boolean
CalcSStatusButtonHelp(InType: integer, InOnlyUseFadeIn: boolean)
CheckSStatusSkillList()
GStatus_CtrlAnalyzeStatusInit()
GStatus_CtrlAnalyzeStatus()
Calc AStatus Button Help(InOnlyUseFadeIn: boolean, InType: integer)
SetUtsusemiHelpMessage()
MovingCursorCheck(InType: integer)
SetAnalyzeHelpMessage()
SetPartyHelpMessage()
InitializeUtsusemiSortParameter()
InitializeAnalyzeSortParameter()
InitializeStockSortParameter()
CalcUStatus() -> OutFlag: boolean
SetUStatusData()
CheckUStatus()
ChangeUStatus(InType: integer)
CheckPartySrcButtonHelp()
CheckPartyDstButtonHelp()
InitializeSummonPanelUnselectable(InUnselectablePanelOn: boolean)
CalcAnalyzeSubGStatus() -> OutFlag: boolean
isFinishedPanelFadeOut() -> OutFinished: boolean
GetNewIconFrameByPlaying() -> OutFrame: integer
RestartNewIcon()
CheckPanelScrollBar(InDirectPlay: boolean)
CalcPanelScrollBarRate(InType: integer)
CalcSelectedPanel(InSrc: integer, InOffset: integer)
SetTopMenuParam()
ResetTopMenuParam()
CalcAnalyzeBible(InIndex: integer, InParty: boolean)
IsPanelDraw(InIndex: integer, InCursorOffset: integer, InCheckCursorOffset: integer) -> OutRange: boolean
MovingCharaCursorCheck(InType: integer)
CalcSkillButtonHelp()
CheckSkillButtonHelp()
CalcItemButtonHelp()
CheckItemButtonHelp()
CalcSelectedSkillPanel(InSrc: integer, InOffset: integer)
IsFinishedPanelFadeIn() -> OutFinished: boolean
SetFadeOutAStatus()
WaitFadeOutAStatus(InFinished: boolean) -> OutFinished: boolean
InitializeDeadPanelUnselectable(InUnselectablePanelOn: boolean, InNkmIndex: integer, InIndex: integer) -> OutCheck: boolean
SetRecoveryAllAnimation()
UpdateMW_AutoWait()
UpdateMW_FastState() -> OnFast: boolean
UpdateItemEffectAllSelectPanel(InCreateFlag: boolean)
ClearItemEffectAllSelectPanel()
UpdateSkillEffectAllSelectPanel(InCreateFlag: boolean)
ClearSkillEffectAllSelectPanel()
CalcCharaPanelMove()
padcheckcharamove()
MovingCharaCursorCheckTopMenu()
IsFinishedStatusEnd() -> OutFinished: boolean
IsDispDeleteStockPanel() -> OutParam: boolean
InitializeProc() -> OutFinished: boolean
InitializeProc_PanelAttach()
InitializeProc_AllHealWindow()
InitializeProc_StatusObj()
InitializeProc_StatusCtrl()
InitializeProc_StatusUI()
InitializeProc_StatusCharaModel()
Gstatus_ExtCalcSortUtsusemi()
Gstatus_ExtSortSelectUtsusemi()
Gstatus_ExtSortUtsusemi()
Gstatus_ExtChangeSortUtsusemi()
SetPartyMouseFocus()
ResetPartyMouseFocus()
ResetPartyMouseFlag()
GetMouseOnClicked() -> OutIndex: integer
GetMouseOnHovered() -> OutIndex: integer
IsPartyRectArea() -> OutParam: boolean
CalcMouseWheel(InType: integer) -> OutCalcFlag: boolean, OutIndex: integer
CalcMouseWheelAnalyze() -> OutIndex: integer
CalcMouseWheelUtsusemi() -> OutIndex: integer
Get Sort Mouse Parameter(MouseEventType: E_SORTWINDOW_MOUSE_EVENT_TYPE, SelectLstIdx: integer, SelectSlotIdx: integer, ListScrollOffset: integer)
LockSortMouse()
UnlockSortMouse()
IsMouseClickedByMessageProc() -> OutFinished: boolean
Analyze Category Window Clicked(MouseEventType: E_CATEGORYWINDOW_MOUSE_EVENT_TYPE, SelectCategoryIcon: integer)
ResetCategoryParameter()
ChangeAnalyzeCategoryWindow()
CalcUStatusButtonHelp(InOnlyUseFadeIn: boolean, InType: integer)
GetExtSortMouseParameter(MouseEventType: E_SKILLSEARCH_WINDOW_MOUSE_EVENT_TYPE, SelectLstIdx: integer, SelectSlotIdx: integer, ListScrollOffset: integer, SelectElementIdx: integer)
AnalyzeNewIconOff(InEnemyType: integer, InCursorOffset: integer, InIndex: integer)
ItemSelectionProc(InDesideSEFlag: boolean)
Gstatus_ItemLevelUp()
Gstatus_ChangeParameter()
Gstatus_MultipleSelectionItem()
CreateItemTargetList(InFirstCursor: integer)
SetMultipleItemSelectorPosition(InIndex: integer)
BindItemNumSelectorEvent()
UnbindItemNumSelectorEvent()
ClickedItemNumSelector(InClickedUp: boolean)
GetItemFirstTarget(InIndex: integer) -> OutIndex: integer
CheckMultipleItemButtonHelp()
```

### BP_CharaPanel_C

What they have in common. It also has the functions of [`CharaPanelBase`](../classes/CharaPanelBase.md).

`/Game/Blueprints/UI/PartyPanel/BP_CharaPanel.BP_CharaPanel_C`, a kind of `CharaPanelBase`.

```lua
SetCharaPanel(InType: integer)
SetCharaPanelWidget(InUserWidget: WB_CharaPanel_C)
CreateCharaPanelWidget()
CreateCharaPanel(InTYpe: integer)
ResetGardenTalkIcon()
CalcGardenTalkIcon(InNkmIndex: integer, InPlayer: boolean)
ResetReserveHPParamForBattle()
SetSupportIconLoop(InSupportIcon: E_CHARAPANEL_SUPPORTICON_TYPE, InTurn: integer)
CalcHPKuishibari(InCalcHP: integer, InFrame: integer, InSetHP: integer)
SetReserveMPParamAdd(InReserveMp: integer)
ActorPanelOn()
SetReserveHPParamAdd(InReserveHp: integer)
ActorPanelOff()
ResetReserveHPParam()
PresetBadstatus(InBadStatusType: E_BAD_STATUS)
CalcHPParamNoLimit(InCalcHP: integer, InFrame: integer, InLimitHP: integer)
DecisionDeadPanel()
ResetReserveMPParam()
SetReserveMPParam(InReserveMP: integer)
SelectPanelOn()
CalcMPParam(InCalcMP: integer, InFrame: integer)
CalcHPParam(InCalcHP: integer, InFrame: integer)
SelectPanelOff()
SetMPFontColor(InColorType: integer)
SetHPFontColor(InColorType: integer)
SetLevelFontColor(InType: integer)
SetLevel(InLevel: integer)
ResetSupportIcon(InSupportIcon: E_CHARAPANEL_SUPPORTICON_TYPE)
SetSupportIcon(InSupportIcon: E_CHARAPANEL_SUPPORTICON_TYPE)
ResetBadstatusIcon(InBadstatusType: E_BAD_STATUS)
SetBadstatusIcon(InBadstatusType: E_BAD_STATUS)
SetCharaTexture(InCharaID: integer)
SetDamageAnimation()
SetMPParam(InMP: integer, InMPMax: integer, InFrame: integer)
SetRaceNameText(InText: text)
SetRecoveryAnimation(InParam: integer, InType: integer)
SetCharaNameText(InText: text)
SetHPParam(InHP: integer, InHPMax: integer, InFrame: integer)
SummonPanelOn()
SummonPanelOff()
BalloonIconOff()
BalloonIconOn()
ProductIconOff()
ProductIconOn()
GuestTagOff()
GuestTagOn()
StartPanelOn()
ExistInPartyOn()
SetRecoveryVNumberBattle(InType: integer, InNumber: integer, InPrio: E_WIDGET_PRIO, InStartTime: number, InAnimeRate: number)
ExistInPartyOff()
ResetActorPanelMode()
SetActorPanelMoveMode(InMode: integer)
ActorPanelOffResetMove()
UnSelectablePanelOffOfNon()
UnSelectablePanelOnOfNon()
SetPanelNonFadeIn()
NonePanelOff()
NonePanelOn()
SetNewIconFrameRate(InFrame: integer)
CostPanelOn(InCostType: integer, InCost: integer)
CostPanelOff()
ActorPanelOffNoMove()
ResetRecoverryAnimation()
SetCostFontColor(InColorType: integer)
SetEnemyMpPanel(InDegits: integer)
SetUnknownEnemy(InType: integer)
SetPanelFadeInBySummon()
SetSummonAnimation()
SetPanelOn()
SetRecoveryAnimationTime(InParam: integer, InStartTime: number)
NewIconPanelOff()
NewIconPanelOn()
SetPanelFadeIn()
UnSelectablePanelOff()
UnSelectablePanelOn()
SetRecoveryVNumber(InType: integer, InNumber: integer, InPrio: E_WIDGET_PRIO, InStartTime: number)
SetPanelFadeOut()
SelectPanelOnAnimation(InAnimation: boolean)
ActorPanelOnAnimation(InAnimation: boolean)
UnenrolledPanelOff()
UnenrolledPanelOn()
ActorPanelOnNoMove()
UnknownPanelOff()
UnknownPanelOn()
InitializePanelAnimation()
SetPriority(InPrio: E_WIDGET_PRIO)
SetPosition(InPos: Vector2D)
SetPartyIndex(InIndex: integer)
GetPartyIndex() -> OutIndex: integer
CalcSelectOnPanel(InType: integer, InBadStatus: integer, InDeadOnFlag: boolean) -> RetPanelOn: boolean
CalcSelectOnPanelwithAddSummon(InType: integer, InBadStatus: integer, InSummonActorPartyIndex: integer, InPrtyIndex: integer)
CalcHPAnimation()
CalcMPAnimation()
IsDisplayPanel() -> OutDisplay: boolean
GetBstParameter(InPosition: integer) -> OutBst: E_BAD_STATUS
IsFinishedPanelFadeOut() -> OutFinished: boolean
GetNewIconFrameByPlaying() -> outrate: integer
IsFinishedPanelFadeIn() -> OutFinished: boolean
CalcGaugeAlpha()
SetWidgetPosition(InPos: Vector2D)
FinishedCalcGaugeAnimation(InType: integer)
ResetMouseFlag()
IsItClicked() -> OutClicked: boolean
IsItHovered() -> OutHovered: boolean
EnableMouseFocus()
DisableMouseFocus()
CharaPanelTickControl(InType: integer)
```

### BP_HealCharaPanelCtrl_C

While healing at a Leyline Fount. It also has the functions of [`HealCharaPanelCtrlBase`](../classes/HealCharaPanelCtrlBase.md).

`/Game/Blueprints/UI/PartyPanel/BP_HealCharaPanelCtrl.BP_HealCharaPanelCtrl_C`, a kind of `HealCharaPanelCtrlBase`.

```lua
InitializeProcEvt_StatusCharaModel()
InitializeProcEvt_StatusUI()
InitializeProcEvt_SkillList()
InitializeStartPanel(InStartPanel: boolean)
private_CharaPanelOn()
CreatePanel()
UpdateHealCharaPanel()
StartPanelOn()
StartPanelFadeOut()
StopPanelAnimation()
SetMPRecoverySE(InSEFlag: boolean, InDelayTime: number)
SetHPRecoverySE(InSEFlag: boolean, InDelayTime: number)
StartPanelAnimation()
ChangeGstatusParam(InGstatus: E_HEALCHARAPANELCTRL_GSTATUS, InMain: boolean)
Gstatus_Init()
MoveSrcPanel(InSCursor: integer, InDCursor: integer, InCreateFlag: boolean)
padcheck()
Gstatus_CreateTargetSelect()
Gstatus_TargetSelect()
Gstatus_HealT()
Gstatus_EndHeal() -> OutCanseled: boolean
Gstatus_WaitEndHeal()
SetRecoveryAllAnimation()
Gstatus_SetError()
Gstatus_WaitError()
Gstatus_HealAll()
Gstatus_WaitHealEnd()
Gstatus_SelectAllOn()
Gstatus_SelectAll()
StartVNumberAnimation(InIndex: integer, InStartTime: number, InCursorOffset: integer) -> IsAnime: boolean
Gstatus_CtrlStatusDetailInit()
Gstatus_CtrlStatusDetail()
ChangeSStatus(InType: integer)
CalcSStatus() -> OutFlag: boolean
InitializeSStatus()
EndSStatus()
SetSStatusData()
CheckSStatus()
HealTopStatus()
CalcButtonHelp(InDirectPlay: boolean, InOnlyUseFadeIn: boolean)
Gstatus_HealTWaitMessage()
CalcCreateTargetSelect()
SetCostFontColor(InCost: integer, InBPCharaPanel: BP_CharaPanel_C, InUseCost: integer)
padcheckd()
Gstatus_SingleHeal()
ReturnCreatePartyProc()
ReturnUpdatePartyProc()
CheckPanelScrollBar()
CalcPanelScrollBarRate()
MovingCursorCheck()
UpdateMW_AutoWait()
UpdateMW_FastState() -> OnFast: boolean
Calc Button Help Color()
IsFinishedPanelFadeOut() -> OutFinished: boolean
IsFinishedStatusEnd() -> OutFinished: boolean
ClearRecoveryAnimation()
InitializeProc() -> OutFinished: boolean
InitializeProc_AllHealWindow()
InitializeProc_PanelAttach()
InitializeProc_SkillList()
InitializeProc_StatusObjCreate()
InitializeProc_StatusUI()
InitializeProc_StatusCharaModel()
GetMouseOnClicked() -> OutIndex: integer
ResetPartyMouseFlag()
SetPartyMouseFocus()
ResetPartyMouseFocus()
GetMouseOnHovered() -> OutIndex: integer
IsPartyRectArea() -> OutParam: boolean
CalcMouseMove() -> OutCalcFlag: boolean, OutIndex: integer
```

### BP_MapCharaPanelCtrl_C

On the map. It also has the functions of [`MapCharaPanelCtrlBase`](../classes/MapCharaPanelCtrlBase.md).

`/Game/Blueprints/UI/PartyPanel/BP_MapCharaPanelCtrl.BP_MapCharaPanelCtrl_C`, a kind of `MapCharaPanelCtrlBase`.

```lua
StartPanelFadeOut()
StopPanelAnimation()
StartPanelAnimation()
CanBeDisplayedCharaPanel() -> OutDisplayed: boolean
StartVNumberAnimation(InIndex: integer, InStartTime: number, InHp: integer, InMp: integer, InPrio: E_WIDGET_PRIO) -> IsAnime: boolean
GetPanelIndexFromNkmIndex(InNkmIndex: integer) -> OutIndex: integer
CalcPanelHpMp(InIndex: integer, InHp: integer, InMp: integer, InFrame: integer)
SetHiddenAnimation()
```

### BP_UniteCharaPanelCtrl_C

In the World of Shadows. It also has the functions of [`UniteCharaPanelCtrlBase`](../classes/UniteCharaPanelCtrlBase.md).

`/Game/Blueprints/UI/PartyPanel/BP_UniteCharaPanelCtrl.BP_UniteCharaPanelCtrl_C`, a kind of `UniteCharaPanelCtrlBase`.

```lua
UpdateUniteCharaPanelForStatus()
UpdateUniteCharaPanel(InCreateFlag: boolean)
InitializePanelAnimationNonFade(InIndex: integer)
StartPanelFadeOut()
StopPanelAnimation()
StartPanelAnimation()
UniteCharaPanelCreateUtsusemiPanel()
UpdateUniteCharaPanelUtsusemi(IsPauseUtsusemiSkillList: boolean)
UpdateUniteCharaPanelDevilBookForStatus()
UpdateUniteCharaPanelDevilBook(IsPauseDevilBookSkillList: boolean)
UpdateUniteCharaPanelDevilBookCategory(CreatePanelFlag: boolean)
CloseUniteCharaPanelParty()
CloseUniteCharaPanelFusion()
CloseUniteCharaPanelDevilBook()
UpdateUniteCharaPanelFusionForStatus()
RestartFirstFusion(InCreateFlag: boolean, InDstFlag: boolean)
UpdateFusionCharaPanel(InCreateFlag: boolean)
MoveCharaPanelFusionSecond(bUpdatePanel: boolean, bUpdateHelp: boolean, bUpdateFrameUi: boolean)
UniteCharaPanelCreateSearchFusionSecond()
UpdateUniteCharaPanelFusionSecond(InCreateFlag: boolean)
UniteCharaPanelCreateFusionSecond()
UniteCharaPanelCreateDoubleEx(bSkipAnim: boolean)
ReSelectSeachFusion()
UpdateUniteCharaPanelSearchFusion(CreatePanelFlag: boolean)
ReSpecialFusionFirst()
UpdateUniteCharaPanelSpecialFusion(CreatePanelFlag: boolean)
UpdateUniteCharaPanelSpecialFusionSecond()
UniteCharaPanelCreateSpecialFusionSecond()
ChangeGstatusParame(InGstatus: E_UNITECHARAPANELCTRL_GSTATUS, InMain: boolean)
MoveSrcPanel(InSrcCursor: integer, InDstCursor: integer, InCreateFlag: boolean)
MoveDstPanel(InSrcCursor: integer, InDstCursor: integer)
padcheck()
SelectedSrcPanel(InIndex: integer)
ResetSrcPanel(InIndex: integer)
Gstatus_Init()
Gstatus_MoveSrc()
Gstatus_MoveDst()
Gstatus_MoveProc()
Gstatus_MoveEnd() -> OutEndFlag: boolean
GStatus_MoveAnimeWait()
Gstatus_UtsusemiMoveCursor()
Gstatus_UtsusemiSkillList()
Gstatus_UtsusemiMoveEnd() -> RetendFlag: boolean
Gstatus_SetDialogError()
Gstatus_WaitDialog()
Gstauts_SelectDialogOn()
Gstatus_SelectDeleteChara()
Gstatus_DeleteChara()
GStatus_DeleteCharaAnime()
Gstatus_WaitCloseDialog()
Gstatus_DevilBookMoveCursor()
Gstatus_DevilBookMoveEnd() -> OutEndFlag: boolean
Gstatus_FusionCreatePanel_First(InTime: number)
Gstatus_FusionMoveCursor_First(bInSearchFusion: boolean)
Gstatus_FusionEnd() -> OutEndflag: boolean
Gstatus_FusionCreatePanel_Second(InTime: number)
Gstatus_FusionMoveCursor_Second(bInSearchFusion: boolean)
Gstatus_DevilBookSetYesNo(InMenuCtrl: BPI_UniteMenuCtrl_C)
Gstatus_DevilBookWaitYesNo(InMenuCtrl: BPI_UniteMenuCtrl_C)
Gstatus_SetErrorMessage(InMenuCtrl: BPI_UniteMenuCtrl_C, InErrorType: E_UNITECHARAPANEL_ERRORTYPE, bInBookMessage: boolean)
Gstatus_WaitErrorMessage(InMenuCtrl: BPI_UniteMenuCtrl_C) -> bNext: boolean
Gstatus_DevilBookMoveCursor_Rewrite()
Gstatus_DevilBookMoveEnd_Rewrite() -> OutEndFlag: boolean
Gstatus_DevilBookSetYesNo_Rewrite(InMenuCtrl: BPI_UniteMenuCtrl_C)
Gstatus_DevilBookWaitYesNo_Rewrite(InMenuCtrl: BPI_UniteMenuCtrl_C)
Gstatus_SearchCreatePanel_First(InTime: number)
Gstatus_SearchMoveCursor_First()
Gstatus_SearchCreatePanel_Second(InTime: number)
Gstatus_SearchMoveCuusor_Second()
CreateSearchPanelByDevilId(InDevilid: integer, InCharaPanel: BP_CharaPanel_C, InPanelParam0: integer, bInCreate: boolean)
SetPanelParamFromNkm(InPanel: BP_CharaPanel_C, InNkmIndex: integer, InPanelIndex: integer, InCurosrOffset: integer, bInCheckSummon: boolean, bInUseExist: boolean, InDeadOnFlag: boolean) -> InPanel: BP_CharaPanel_C
Gstatus_SpaecialCreatePanel_First(InTime: number)
Gstatus_SpecialMoveCursor_First()
SetPanelParamFromDevilId(InCharaPanel: BP_CharaPanel_C, InDevilid: integer, InDataType: E_UNITECHARAPANEL_DEVILDATATYPE, InLv: integer, InHp: integer, InMp: integer, InCost: integer, bInPanelEffect: boolean, bInCreatePanel: boolean, bInNewIcon: boolean)
SetPanelParamFromDevilBook(InCharaPanel: BP_CharaPanel_C, InDevilid: integer, InCost: integer, InCostType: integer)
Gstatus_SpecialCreatePanel_Second(InTime: number)
Gstatus_SpecialMoveCursor_Second()
SetSpecialFusionMakka(InIndex: integer)
CreateFusionPanelByCursor_Second(InCursorOffset: integer, InCursorIndex: integer, InCursorType: integer, bInSecondDevil: boolean, InPosIndex: integer, InPanelIndex: integer, InMoveRate: number)
CheckFusionSecondScrollBar() -> bOutUse: boolean
StartFusionSecondScrollBar(bInAnim: boolean)
CalcFusionSecondScrollBarRate()
CalcFusionSecondScrollBarIndex(InRete: number) -> OutDataOffset: integer
CheckSearchScrollBar() -> bOutUse: boolean
StartSearchScrollBar(bInAnim: boolean)
CalcSearchScrollBarRate()
CheckSpFusionScrollBar() -> bOutUse: boolean
StartSpFusionScrollBar(bInAnim: boolean)
CalcSpFusionScrollBarRate()
CheckUtsusemiScrollBar() -> bOutUse: boolean
StartUtsusemiScrollBar(bInAnim: boolean)
CalcUtsusemiScrollBarRate()
CheckDevilBookScrollBar() -> bOutUse: boolean
StartDevilBookScrollBar()
CalcDevilBookScrollBarRate()
StatusDetailInit()
StatusDetailCtrl()
OpenCmnHelpWindow(bInForceOpen: boolean, bInAnim: boolean)
CloseCmnHelpWindow()
SetCmnHelpWindow(InLabel: name, bInForceOpen: boolean, bInAnim: boolean)
SetCmnHelpWindowForParty(bForceOpen: boolean, HelpType: integer, bInAnim: boolean)
CreateResultPanelByCursor_Second(InCursorOffset: integer, InCursorIndex: integer, InCursorType: integer, InPosIndex: integer, InPanelIndex: integer, InMoveRate: number)
OpenSortWindow()
InitSortWindowType(sortType: E_SORT_WINDOW_SORT_TYPE)
UpdateSortWindow() -> bDicsion: boolean, bClose: boolean
GetSortParam() -> OutSortIndex: integer, bOutAscending: boolean
Gstatus_SearchSortInit_First()
Gstatus_SearchSortCursor_First()
Gstatus_SearchSortApply_First()
Gstatus_SearchSortChange_First()
ApplySort_SearchFirst(InSelectPos: integer) -> OutSelectPos: integer
SetCmnHelpWindowForSearch(bForceOpen: boolean, bInAnim: boolean)
SetCmnHelpWindowForFusionSecond(bForceOpen: boolean, bInAnim: boolean)
Gstatus_FusionSortInit_Second()
Gstatus_FusionSortCursor_Second()
Gstatus_FusionSortApply_Second(InSearchFusion: boolean)
Gstatus_FusionSortChange_Second()
ApplySort_FusionSecond(InSelectPos: integer, InSearchFusion: boolean) -> OutSelectPos: integer
Gstatus_FusionSortInit_First()
Gstatus_FusionSortCursor_First()
Gstatus_FusionSortApply_First()
Gstatus_FusionSortChange_First()
ApplySort_FusionFirst(InSelectPos: integer) -> OutSelectPos: integer
SetCmnHelpWindowForFusionFirst(bForceOpen: boolean, bInAnim: boolean)
Gstatus_SpecialSortInit_First()
Gstatus_SpecialSortCursor_First()
Gstatus_SpecialSortApply_First()
Gstatus_SpecialSortChange_First()
ApplySort_SpecialFirst(InSelectPos: integer) -> OutSelectPos: integer
SetCmnHelpWindowForSpecialFirst(bForceOpen: boolean, bInAnim: boolean)
SetCmnHelpWindowForSpecialSecond(bForceOpen: boolean, bInAnim: boolean)
Gstatus_UtsusemiSortInit()
Gstatus_UtsusemiSortCursor()
Gstatus_UtsusemiSortApply()
Gstatus_UtsusemiSortChange()
ApplySort_Utsusemi(InSelectPos: integer, InSkillId: integer) -> OutSelectPos: integer
SetCmnHelpWindowForUtsusemi(bForceOpen: boolean, bInAnim: boolean)
Gstatus_DevilBookSortInit()
Gstatus_DevilBookSortCursor()
Gstatus_DevilBookSortApply()
Gstatus_DevilBookSortChange()
ApplySort_DevilBook(InSelectPos: integer) -> OutSelectPos: integer
SetCmnHelpWindowForDevilBook(bForceOpen: boolean, bInAnim: boolean)
Gstatus_UtsusemiSetSelectMenu(InMenuCtrl: BPI_UniteMenuCtrl_C)
Gstatus_UtsusemiWaitSelectMenu(InMenuCtrl: BPI_UniteMenuCtrl_C)
InitializeSStatus()
EndSStatus()
Gstatus_UtsusemiMoveCursor_First()
Gstatus_UtsusemiCreatePanel(InTime: number)
ChangeSStatus(InType: integer)
ChangeSStatusForUtsusemi(InType: integer)
CalcSStatus() -> OutFlag: boolean
DeleteSkillList()
CreateSkillList(InSStatusDevilType: E_UNITECHARAPANEL_DEVILDATATYPE, InSStatusDevilIndex: integer) -> bOk: boolean
UpdateSkillList(InSStatusDevilType: E_UNITECHARAPANEL_DEVILDATATYPE, InSStatusDevilIndex: integer)
SetSStatusTarget(SStatusDevilType: E_UNITECHARAPANEL_DEVILDATATYPE, SStatusDevilIndex: integer)
StartSStatus(SStatusDevilType: E_UNITECHARAPANEL_DEVILDATATYPE, SStatusDevilIndex: integer, IsSkipInAnimSStaus: boolean)
SetSStatusData(SStatusDevilIndex: integer)
UpdateSStatusTarget(SStatusDevilType: E_UNITECHARAPANEL_DEVILDATATYPE, SStatusDevilIndex: integer)
UpdateSStatusTargetForFusionSecond(bCreate: boolean)
UpdateSStatusTargetForSpecialSecond(bCreate: boolean, InIndex: integer)
UpdateSStatusTargetForDevilBook(bCreate: boolean, MenuMode: integer)
SetCmnHelpWindowForUtsusemiFirst(bForceOpen: boolean, bInAnim: boolean)
Gstatus_UtsusemiSortCursor_First()
CanBeSelectedAsDevilBookRewrite() -> bOk: boolean
MoveDevilBookCursor(InMoveIndex: integer, InMenuMode: integer)
SetPanelParamFromPlayer(InPanel: BP_CharaPanel_C, InPanelIndex: integer, bInUnSelect: boolean)
CheckPartyScrollBar() -> bOutUse: boolean
StartPartyScrollBar(bInAnim: boolean)
CalcPartyScrollBarRate()
PartyMoveSrcCursorCommon(bIsFusion: boolean) -> bMove: boolean
SetUnselectablePanelAfterSelectingSrc(InIndex: integer)
PartyMoveDstCursorCommon(bIsFusion: boolean) -> bMove: boolean
SetPartyPanelAnimation()
SetPartyPanelDeleteAnimation()
Gstatus_PartySortInit()
Gstatus_PartySortCursor()
Gstatus_PartySortApply()
Gstatus_PartySortChange()
ApplySort_Party(InSelectPos: integer) -> OutSelectPos: integer
CanBeSelectedAsFusionPanel(FusionPanelType: integer, PanelIndex: integer) -> bOk: boolean
SetButtonHelpCommon(inSetType: E_BTN_HELP_SET, InAnim: boolean)
SetButtonHelpForMenuType(InType: E_UNITECHARAPANEL_BTNHELPTYPE, bInAnim: boolean)
HiddenButtonHelp(inAnimation: boolean)
GetButtonHelpForFusionFirst(InType: integer) -> OutHelpType: E_BTN_HELP_SET
GetButtonHelpForFusionSecond(InType: integer) -> OutHelpType: E_BTN_HELP_SET
GetButtonHelpForSearch(InType: integer) -> OutHelpType: E_BTN_HELP_SET
GetButtonHelpForSpFirst(InType: integer) -> OutHelpType: E_BTN_HELP_SET
GetButtonHelpForSpSecond(InType: integer) -> OutHelpType: E_BTN_HELP_SET
GetButtonHelpForDevilBook(InType: integer) -> OutHelpType: E_BTN_HELP_SET
GetButtonHelpForUtsusemiFirst(InType: integer) -> OutHelpType: E_BTN_HELP_SET
GetButtonHelpForUtsusemiSecond(InType: integer) -> OutHelpType: E_BTN_HELP_SET
GetButtonHelpForPartySrc(InType: integer) -> OutHelpType: E_BTN_HELP_SET
GetButtonHelpForPartyDst(InType: integer) -> OutHelpType: E_BTN_HELP_SET
IsValidFusionSecondCursorDevil() -> bValid: boolean
CreateMagatsuhiSkillList(InSStatusDevilType: E_UNITECHARAPANEL_DEVILDATATYPE, InSStatusDevilIndex: integer) -> bOk: boolean
UpdateMagatsuhiSkillList(InSStatusDevilType: E_UNITECHARAPANEL_DEVILDATATYPE, InSStatusDevilIndex: integer)
CalcSStatusButtonHelp(InType: integer, InAnim: boolean)
CheckPartySrcButtonHelp()
CheckPartyDstButtonHelp()
CalcSelectedPanel(InSrc: integer, InOffset: integer)
InitializeSummonPanelUnselectable(InUnselectablePanelOn: boolean)
IsPanelDraw(InIndex: integer, InCursorOffset: integer, InCheckCursorOffset: integer) -> OutRange: boolean
UpdateFusionSecondPanelPos(InPosIndex: integer, InPanelIndex: integer, InMoveRate: number)
SetPanelFontColorForResult(InCharaPanel: BP_CharaPanel_C, InDevilId: integer, InLv: integer, InHp: integer, InMp: integer, InCost: integer)
InitializeDeadPanelUnselectable(InUnselectablePanelOn: boolean, InNkmIndex: integer, InIndex: integer) -> bOutCheck: boolean
MovingCharaCursorCheck(InType: E_UNITECHARAPANEL_MENUTYPE)
UpdateFusionSecondPanelMoveAnim()
CalcSStatusButtonForFusionFirst(InAnim: boolean)
CheckFusionFirstButtonHelp(bInReserve: boolean)
CalcSStatusButtonForFusionSecond(InAnim: boolean)
CheckFusionSecondButtonHelp(bInReserve: boolean)
CalcSStatusButtonForSearch(InAnim: boolean)
CheckSearchButtonHelp(bInReserve: boolean)
CalcSStatusButtonForSpFirst(InAnim: boolean)
CheckSpFirstButtonHelp(bInReserve: boolean)
CalcSStatusButtonForSpSecond(InAnim: boolean)
CheckSpSecondButtonHelp(bInReserve: boolean)
CalcSStatusButtonForUtsusemiFirst(InAnim: boolean)
CheckUtsusemiFirstButtonHelp(bInReserve: boolean)
CalcSStatusButtonForUtsusemiSecond(InAnim: boolean)
CheckUtsusemiSecondButtonHelp(bInReserve: boolean)
CalcSStatusButtonForDevilBook(InAnim: boolean)
CheckDevilBookButtonHelp(bInReserve: boolean)
CalcSStatusButtonForDevilBookRewrite(InAnim: boolean)
CheckDevilBookRewriteButtonHelp(bInReserve: boolean)
UpdateSortAfterPartyPanelPos()
CalcSStatusButtonForUtsusemiSkill(InAnim: boolean)
PreSortInit()
WaitSortStart() -> bEnd: boolean
WaitSortEnd() -> bEnd: boolean
StartFusionSecondPanelAnim()
Gstatus_SearchFusionEnd() -> OutEndflag: boolean
Gstatus_SpecialFusionEnd() -> OutEndflag: boolean
IsDispDeleteStockPanel() -> OutParam: boolean
GetNewIconFrameByPlaying() -> OutFrame: integer
CheckFusionSecondAnimWait(InPadTrigger: integer, InPadRepeat: integer) -> bWait: boolean
IsUseDevilBookSearch() -> bUse: boolean
Gstatus_CreatePanelDoubleEx(InTime: number)
CheckFusionPanelType() -> outType: integer
SetPartyMouseFocus()
ResetPartyMouseFocus()
ResetPartyMouseFlag()
SetFusion2ndMouseFocus()
ResetFusion2ndMouseFocus()
ResetFusion2ndMouseFlag()
GetMouseOnClicked() -> outIndex: integer
GetMouseOnHovered() -> outIndex: integer
Gstatus_DoubleExEnd() -> OutEndflag: boolean
Gstatus_UtsusemiSkillSortInit()
Gstatus_UtsusemiSkillSortCursor()
Gstatus_UtsusemiSkillSortApply()
Gstatus_UtsusemiSkillSortChange()
InitUtsusemiSortSkillID()
GetFusion2ndMouseOnClicked() -> outIndex: integer
GetFusion2ndMouseOnClicked2() -> outAddCursorOffset: integer, outSelectCursor: integer
GetFusion2ndMouseOnHovered() -> outIndex: integer
IsPartyRectArea() -> OutParam: boolean
CalcMouseWheelUtsusemi() -> OutIndex: integer
MoveDevilBookCursorBase(InOldCursor: integer, InOldOffsetCursor: integer, InMenuMode: integer)
CalcMouseWheelDevilBook() -> OutIndex: integer
MoveDevilBookMouse(InOldCursor: integer, InOldOffsetCursor: integer, InMenuMode: integer) -> bMoveCursor: boolean
CalcMouseWheelSearchFusion() -> OutIndex: integer
CalcMouseWheelSpecialFusion() -> OutIndex: integer
OnSortWindowMouseEvent(InMouseEventType: E_SORTWINDOW_MOUSE_EVENT_TYPE, InSelectListIdx: integer, InSelectSlotIdx: integer, InListDrawOffset: integer)
Mouse Click Category Window(InMouseEventType: E_CATEGORYWINDOW_MOUSE_EVENT_TYPE, InSelectCategoryIcon: integer)
CalcMouseWheel(Intype: integer, InOffset: integer) -> bOutCalcFlag: boolean, OutIndex: integer, OutOffset: integer
Get Utsusemi Skil Sort Mouse Parameter(MouseEventType: E_SKILLSEARCH_WINDOW_MOUSE_EVENT_TYPE, SelectLstIdx: integer, SelectSlotIdx: integer, ListScrollOffset: integer, SelectElementIdx: integer)
LockSortMouse()
UnlockSortMouse()
CalcIconHelp() -> OutBooting: boolean
CalcUtsusemiTutorial() -> OutBooting: boolean
UtsusemiTutorialProc()
SetUtsusemiTutorialMessage(InMessaType: E_TUTORIAL_WINDOW_MESSAGE_TYPE, InType: integer)
StartUtsusemiTutorial()
SetUtsusemiTutorialFirst()
SetUtsusemiTutorialSecond()
```

### BP_CharaPanelVNumberCtrl_C

The numbers that rise over a panel. It also has the functions of [`CharaPanelVNumberCtrlBase`](../classes/CharaPanelVNumberCtrlBase.md).

`/Game/Blueprints/UI/PartyPanel/Number/BP_CharaPanelVNumberCtrl.BP_CharaPanelVNumberCtrl_C`, a kind of `CharaPanelVNumberCtrlBase`.

```lua
clearvnumber()
StartNumberAnimation(InStartTime: number, InAddVec: Vector2D)
SetWidgetData(InPrio: E_WIDGET_PRIO, InPosition: Vector2D)
StopNumberAnimation()
GetMovePosition() -> OutYPosition: number
CalcMove()
SetAnimationRate(InRate: number)
```

### WB_CharaPanelVNumber_C

The numbers that rise over a panel.

`/Game/Blueprints/UI/PartyPanel/Number/WB_CharaPanelVNumber.WB_CharaPanelVNumber_C`, a kind of `UserWidget`.

```lua
SetVNumberFadeIn(InIndex: integer, InDataType: integer, InNumber: integer, InRate: number)
GetVNumberData(InIndex: integer) -> OutWidget: WB_VariousNumber_C
SetPosition(InPosition: Vector2D)
SetCenterPosition(InPosition: Vector2D)
SetSignPosition(InPosition: Vector2D)
SetMovePosition(InYPosition: number)
SetVNumberFadeOut(InIndex: integer, InDataType: integer)
IsAnimationEnd() -> OutFinished: boolean
CalcAnimeRate(InRate: number)
```

### WB_VariousNumber_C

The numbers that rise over a panel.

`/Game/Blueprints/UI/PartyPanel/Number/WB_VariousNumber.WB_VariousNumber_C`, a kind of `UserWidget`.

```lua
SetNumberType(InMode: integer, InType: integer, InParameter: integer)
StartAnimation()
EndAnimation()
SetFontColor(InColorType: integer)
IsAnimationEnd() -> OutFinished: boolean
SetAnimeRate(InRate: number)
```

### WB_VariousType_C

The numbers that rise over a panel.

`/Game/Blueprints/UI/PartyPanel/Number/WB_VariousType.WB_VariousType_C`, a kind of `UserWidget`.

```lua
StartAnimation()
EndAnimation()
SetType(InType: integer)
IsAnimationEnd() -> OutFinished: boolean
SetAnimeRate(InRate: number)
```

### WB_BattleCharaPanel_C

In a battle.

`/Game/Blueprints/UI/PartyPanel/WB_BattleCharaPanel.WB_BattleCharaPanel_C`, a kind of `UserWidget`.

```lua
GetWBCharaPanel(InIndex: integer) -> OutWidget: WB_CharaPanel_C
CharaPanelOn()
CharaPanelOff()
SetWBCharaPosition(InIndex: integer, InPosition: Vector2D)
SetMenuPosition(InMenuType: integer)
MemberMenuIn(InMenuType: integer)
MemberMenuOut()
MemberMenuOutSummon(InPanleOff: boolean)
SetStockNumber(InNumber: integer, InMax: integer)
UpdateStockNumber()
SetNumberFontColor(InColorType: integer)
GetCharaPanelPosition(InType: integer) -> OutVec2: Vector2D
SummonPanelOn()
SummonPanelOff()
EnemyPanelOn()
EnemyPanelOff()
MemberMenuOutStatus()
SetOffsetCursorAnimation(InOffsetIndex: integer, InAnimationType: integer, InInstanceFrameOn: boolean)
GetOffsetCursorAnimationWidget(InType: integer) -> OutWidget: SsPlayerWidget
SetOffsetCursorInstanceRate(InOffsetType: integer)
SetOffsetCursorFlag(InOffsetType: integer, InSwitch: boolean)
PanelScrollBarIn()
PanelScrollBarOut()
SetPanelScrollRate(InRate: number)
AddWBCharaPanel(InType: integer, InWBCharaPanel: WB_CharaPanel_C)
GetScrollBarValue() -> OutValue: number
ResetScrollBarFlag()
IsPartyStockArea() -> OutParam: boolean
IsStatusStockArea() -> OutParam: boolean
SetScrollNumber(InMaxNumber: integer, InDispNumber: integer)
```

### WB_CampCharaPanel_C

In the menu, with the number of an item to use.

`/Game/Blueprints/UI/PartyPanel/WB_CampCharaPanel.WB_CampCharaPanel_C`, a kind of `UserWidget`.

```lua
GetWBCharaPanel(InIndex: integer) -> OutWidget: WB_CharaPanel_C
CharaPanelOn()
CharaPanelOff()
SetWBCharaPosition(InIndex: integer, InPosition: Vector2D)
GetWBCharaPosition(InIndex: integer) -> OutVector2d: Vector2D
SetMenuPosition(InMenuType: integer)
MemberMenuIn(InMenuType: integer)
MemberMenuOut(InMenuType: integer)
SetStockNumber(InNumber: integer, InMax: integer)
UpdateStockNumber()
GetCategoryPosition() -> OutVector2D: Vector2D
AnalyzeNoDataOn()
AnalyzeNoDataOff()
SetNumberFontColor(InColorType: integer)
PanelScrollBarIn()
PanelScrollBarOut()
PanelScrollBarOn()
SetPanelScrollRate(InRate: number)
UtsusemiNoDataOn()
UtsusemiNoDataOff()
SetWBCharaPriority(InIndex: integer, InPrio: integer)
GetScrollBarValue() -> OutValue: number
IsPartyStockArea() -> OutParam: boolean
ResetScrollBarFlag()
SetScrollNumber(InMaxNumber: integer, InDispNumber: integer)
SetItemNumSelector(InNumber: integer)
ItemNumSelectorIn()
SetItemNumSelectorAnimeUp()
SetItemNumSelectorAnimeDown()
ItemNumSelectorOut()
SetWBItemNumSelectorPosition(InPosition: Vector2D)
BindItemNumSelectorEvent()
UnbindItemNumSelectorEvent()
On Clicked Item Num Selector(IsClicked_UP: boolean)
```

### WB_CampNumSelector_C

In the menu, with the number of an item to use.

`/Game/Blueprints/UI/PartyPanel/WB_CampNumSelector.WB_CampNumSelector_C`, a kind of `UserWidget`.

```lua
SetNumImgParam(InImg: Image, InNum: integer) -> InImg: Image
SetNumber(InNum: integer)
Play Anim Main(InState: name)
PlayAnim_Up()
PlayAnim_Down()
GetNumber() -> Number: integer
```

### WB_CharaPanel_C

What they have in common.

`/Game/Blueprints/UI/PartyPanel/WB_CharaPanel.WB_CharaPanel_C`, a kind of `UserWidget`.

```lua
CharaPanelOn(InType: integer)
BadstatusIconOn(InPos: integer, InBadstatus: E_BAD_STATUS)
BadstatusIconOff(InPos: integer)
SupportIconOn(InPos: integer, InParam: integer)
SupportIconOff(InPos: integer)
SetHPParamDec(InRatio: number, InCalcRatio: number, InHP: integer, InHPMax: integer)
SetPosition(InPos: Vector2D)
SetCharaNameText(InName: text)
SetRaceNameText(InText: text)
SetMPParamDec(InRatio: number, InCalcRatio: number, InMP: integer, InMPMax: integer)
SetCharaTexture(InCharaID: integer, InTextureRef: Texture)
SetLevel(InLevel: integer)
SetLevelFontColor(InType: integer)
SetHPFontColor(InType: integer)
SetMPFontColor(InType: integer)
ActorPanelOn()
ActorPanelOff()
SetMPParamAdd(InRatio: number, InCalcRatio: number, InMP: integer, InMPMax: integer)
SetReserveMPParamAdd(InBeforeRatio: number, InAfterRatio: number)
SelectPanelOn()
SelectPanelOff()
BadstatusPanelOn(InBadstatus: E_BAD_STATUS)
BadstatusPanelOff()
SetNameColor(InColor: LinearColor)
CreatePositionData(InVec: Vector2D, InSizeX: number, InSizeY: number) -> OutVec: Vector2D
GetPositionDataByPartsName(InPartsName: name, InSSData: SsPlayerWidget, InSizeX: number, InSizeY: number) -> OutVec: Vector2D
SetDamageAnimation()
SetRecoveryAnimation(InParam: integer, InType: integer)
SummonPanelOn()
SummonPanelOff()
ExistInPartyOn()
ExistInPartyOff()
InitPosition()
CostPanelOn(InCostType: integer, InCost: integer)
CostPanelOff()
SetPanelFadeIn(InStartTime: integer)
SetPanelFadeOut(InStartTime: integer)
SetPanelFadeInBySummon()
ActorPanelOnNoMove()
UnknownPanelOn()
UnknownPanelOff()
UnenrolledPanelOn()
UnenrolledPanelOff()
SetLevelUpAnimation(Immediate: boolean)
IsEndLevelUpAnimation() -> IsEnd: boolean
CloseLevelUpAnimation(immediate: boolean)
UnSelectablePanelOn()
UnSelectablePanelOff()
CalcHPMPBarDisp()
NewIconOn()
NewIconOff()
SetHPParamAdd(InRatio: number, InCalcRatio: number, InHP: integer, InHPMax: integer)
SetReserveMPParam(InBeforeRatio: number, InAfterRatio: number)
SetReserveHPParamAdd(InBeforeRatio: number, InAfterRatio: number)
SetPanelOn()
SetSummonAnimation()
SetBadStatusIcon(InPos: integer, InBadStatus: E_BAD_STATUS)
SetImageBadStatus(InImage: Image, InBadStatus: E_BAD_STATUS)
ResetBadStatusIcon(InPos: integer)
SetSupportIcon(InPos: integer, InSupportIndex: integer)
SetImageSupport(InImage: Image, InSupportIndex: integer)
ResetSupportIcon(InPos: integer)
GetImageSupport(InPos: integer) -> OutImage: Image
SetUnknownEnemy(InType: integer)
SetEnemyMpPanel(InDegits: integer)
SetCostFontColor(InFontColor: integer)
ResetRecoveryAnimation()
SetHiddenAnimation()
GetMainPosition() -> OutVec: Vector2D
IsFinishedFadeOut() -> OutFinished: boolean
ActorPanelOffNoMove()
NewIconOnByRate(InFrame: integer)
GetNewIconFrame() -> outrate: integer
NonePanelOn()
NonePanelOff()
SetOffsetPosition(InVec: Vector2D)
IsFinishedFadeIn() -> OutFinished: boolean
GetSupportIconSSPlayer(InIndex: integer) -> OutSSPlayer: SsPlayerWidget
SetSupportIconLoop(InIndex: integer, InTurn: integer)
UnSelectablePanelOnOfNon()
UnSelectablePanelOffOfNon()
SetGaugeAlpha(InType: integer, InAlpha: number)
CalcAddRatio(InBefore: number, InAfter: number) -> OutBefore: number, OutAfter: number
SetImageSize(InImage: Image, InScale: Vector2D)
SetGaugeAlphaAll(InAlpha0: number, InAlpha1: number, InAlpha2: number, InAlpha3: number)
GuestTagOn()
GuestTagOff()
SetProductIcon()
ResetProductIcon()
ProductIconOn()
ProductIconOff()
SetBalloonIcon()
ResetBalloonIcon()
BalloonIconOn()
BalloonIconOff()
ResetMouseFlag()
IsItClicked() -> OutClicked: boolean
IsItHovered() -> OutHovered: boolean
EnableMouseFocus()
DisableMouseFocus()
Calc Garden Talk Icon(InNkmIndex: integer, InPlayer: boolean)
GetGardenTalkIconUV(InIconType: E_MINIMAP_POI_ICON) -> OutU: number, OutV: number
ResetGardenTalkIcon()
CalcTickEvent()
```

### WB_HealCharaPanel_C

While healing at a Leyline Fount.

`/Game/Blueprints/UI/PartyPanel/WB_HealCharaPanel.WB_HealCharaPanel_C`, a kind of `UserWidget`.

```lua
GetWBCharaPanel(InIndex: integer) -> OutWidget: WB_CharaPanel_C
CharaPanelOn()
CharaPanelOff()
SetWBCharaPosition(InIndex: integer, InPosition: Vector2D)
SetMenuPosition(InMenuType: integer)
MemberMenuIn(InMenuType: integer)
MemberMenuOut()
SetStockNumber(InNumber: integer, InMax: integer)
UpdateStockNumber()
GetCategoryPosition() -> OutVector2D: Vector2D
AnalyzeNoDataOn()
AnalyzeNoDataOff()
GetCharaPanelPosition(InPosType: integer) -> OutPosition: Vector2D
SetNumberFontColor(InColorType: integer)
TopMenuIn()
TopMenuOut()
PanelScrollBarIn()
PanelScrollBarOut()
SetPanelScrollRate(InRate: number)
TopMenuBGIn()
TopMenuBGOut()
ResetScrollBarFlag()
GetScrollBarValue() -> OutValue: number
IsPartyStockArea() -> OutParam: boolean
SetScrollNumber(InMaxNumber: integer, InDispNumber: integer)
```

### WB_HealRecoveryAll_C

While healing at a Leyline Fount.

`/Game/Blueprints/UI/PartyPanel/WB_HealRecoveryAll.WB_HealRecoveryAll_C`, a kind of `UserWidget`.

```lua
SetRecoveryAllAnimation()
```

### WB_MapCharaPanel_C

On the map.

`/Game/Blueprints/UI/PartyPanel/WB_MapCharaPanel.WB_MapCharaPanel_C`, a kind of `UserWidget`.

```lua
GetWBCharaPanel(InIndex: integer) -> OutWidget: WB_CharaPanel_C
CharaPanelOn()
CharaPanelOff()
```

### WB_UniteCharaPanel_C

In the World of Shadows.

`/Game/Blueprints/UI/PartyPanel/WB_UniteCharaPanel.WB_UniteCharaPanel_C`, a kind of `UserWidget`.

```lua
GetWBCharaPanel(InIndex: integer) -> OutWidget: WB_CharaPanel_C
CharaPanelOn()
CharaPanelOff()
GetWBCharaPosition(InIndex: integer) -> OutVector2d: Vector2D
SetWBCharaPosition(InIndex: integer, InPosition: Vector2D)
SetMenuPosition(InMenuType: integer)
MemberMenuIn(InMenuType: integer, InAnim: boolean)
MemberMenuOut()
SetStockNumber(InNumber: integer, InMax: integer)
UpdateStockNumber()
GetCategoryPosition() -> OutVector2D: Vector2D
AnalyzeNoDataOn(InMsgLabel: name)
AnalyzeNoDataOff()
SetNumberFontColor(InColorType: integer)
GetCharaPanelPosition(InType: integer) -> OutVec: Vector2D
SetPossibleLv(InPossibleLv: integer)
SetRegistrationRate(InRegistrationRate: integer)
SecondFrameOn(InIndex: integer, bInAnim: boolean)
SecondFrameOff(InIndex: integer, bInAnim: boolean)
SecondFrameAllOff(bInAnim: boolean)
GetSecondFrameObj(InIndex: integer) -> OutFrameObj: SsPlayerWidget
SetSecondFrameVisibility(bInVisible: boolean)
SetSecondFramePosition()
GetSecondCharaPanelPosition(InIndex: integer) -> OutVec: Vector2D
PossibleLvOn(bInAnim: boolean)
PossibleLvOff()
SetPossibleLvVisibility(bInVisible: boolean)
PanelScrollBarIn_00(bInAnim: boolean)
PanelScrollBarOut_00()
SetPanelScrollRate_00(inRate: number)
PanelScrollBarIn_01(bInAnim: boolean)
PanelScrollBarOut_01()
SetPanelScrollRate_01(inRate: number)
SetWBCharaPriority(InIndex: integer, InPrio: integer)
RegistrationOn(InNumber: integer, bInAnim: boolean)
RegistrationOff()
SetCharaPanelOpacity(InIndex: integer, InOpacity: number)
SetCharaPanelOpacityAll(InOpacity: number)
UpdateSsEndPlaySelectFrame(AnimPackName: name, AnimName: name)
SetHitsNumber(InHitNumber: integer)
HitsNumberOn(bInAnim: boolean)
HitsNumberOff()
SetHitsNumberVisibility(bInVisible: boolean)
UpdateHitsNumber(InHitNumber: integer)
IsPartyStockArea() -> bOutParam: boolean
GetScrollBarValue00() -> OutValue: number
GetScrollBarValue01() -> OutValue: number
GetScrollBarValueBase(InScrollbarvalue: number, IsItScrollBar: boolean) -> OutValue: number
ResetScrollBarFlag00()
ResetScrollBarFlag01()
ScrollBarRateToTopIndex00(BarRate: number, ListNum: integer, DispNum: integer) -> OutIndex: integer
ScrollBarRateToTopIndex01(BarRate: number, ListNum: integer, DispNum: integer) -> OutIndex: integer
ResetSecondFrameMouseFlag()
EnableSecondFrameMouseFocus()
DisableSecondFrameMouseFocus()
IsItMouseClickedSecondFrame() -> bOutParam: boolean
```
