# Blueprints: Result

The screens after a battle.

How to call or watch them is under [the game's classes](../classes.md).

### BP_CampResult_C

The same screens as the player's menu opens them, for an item that gives a level.

`/Game/Blueprints/Result/BP_CampResult.BP_CampResult_C`, a kind of `Actor`.

```lua
private_StopSpawnParts()
private_SpawnParts(Immediate: boolean)
private_StartCampResult()
DeleteActors()
ResetCommonWindow()
```

### BP_GardenResult_C

The same screens in the Demon Haunt.

`/Game/Blueprints/Result/BP_GardenResult.BP_GardenResult_C`, a kind of `Actor`.

```lua
private_SpawnParts(Immediate: boolean)
private_StartGardenResult()
ImmediateSpawn()
DeleteActors()
ResetCommonWindow()
RemoveTransitionWidget()
```

### BP_LvUpEvent_C

The level ups: stats, skills, what a demon gives.

`/Game/Blueprints/Result/BP_LvUpEvent.BP_LvUpEvent_C`, a kind of `Actor`.

```lua
private_StartCtrl()
Private_EndLvUpProcess()
Private_LoadDevilMessageAsset()
IStartEvent(NewParam: LevelUpManager)
TickEventShowParam()
StartShowUpParam()
ButtonCheckShowParam()
StartHeroAllocateStartMess()
StartHeroParamUp()
TickEventHeroAllocateStartMess()
TickEventHeroParamUp()
ButtonCheckHeroParamUp()
TickEventHeroParamNotYetMess()
TickEventHeroParamDialog()
ButtonCheckSelectMsg()
StartHeroParamNotYetMess()
StartHeroParamDialog()
StartHeroCloseUI()
StartHeroGetGodParam()
TickEventHeroGetGodParam()
PlaySE(SE: ESystemSE)
GotoNextCharacter() -> allEventEnd: boolean
IsEnd() -> NewParam: boolean
TickEventNkmGetSkillMaeoki()
ButtonCheckNkmGetSkill()
TickEventNkmNextSkillFlash()
TickEventNkmDiscardStartMess()
TickEventNkmGetSkill()
ButtonCheckAnyButton()
StartNkmGetSkillMaeoki()
StartNkmNextSkillFlash()
StartNkmDiscardStartMess()
StartNkmGetSkill()
StartNkmLearnSkillAnim()
TickEventNkmGetSkillAkirame()
TickEventNkmLearnSkillAnim()
TickEventNkmGetSkillDecide()
StartNkmGetSkillAkirame()
StartNkmGetSkillDecide()
StartNkmGetExSkill()
StartNkmCloseUI()
StartNkmGetGift()
TickEventNkmGetGift()
EndAllEvent()
AddDistParam(Param: integer)
GetDistParam() -> Param: integer
GetCurrentSumParam() -> CurrentParam: integer
WaitSystemAnimCheck() -> Complete: boolean
OpenDialog(InScriptMessageAsset: ScriptMessageAsset, InLabel: name)
OpenMessage(argScriptMessageAsset: ScriptMessageAsset, DevilID: integer, argLabel: name, MsgSelectItemName: list of name, Program 0 Text: string) -> MsgSelectItemName: list of name
CloseMessage()
CloseDialog()
EventChangeFunc()
G_TickEvent()
SetNextEvent(NextEventType: E_LVUPMANAGER_GSTATUS, WaitDeltaSeconds: number, Immediate: boolean)
CharaChangeInit()
StartNkmGiftSystemMess()
TickEventNkmGiftSystemMess()
IsEmptySlotExist() -> Exist: boolean
GetStatusObj() -> StatudDataObj: Object
CloseMessageImmediate()
CloseHelpWindowImmediate()
VoiceRequest(m_VoiceReq: EDevilVoiceType)
StartNewCharaIn()
UpdateButtonHelp()
MW_UpdateAuto() -> IsAuto: boolean
MW_CheckButtonNext(SelectMenu: boolean) -> Return: boolean
MW_UpdateSkip() -> Skip: boolean
MW_InitAutoTime()
MW_SetAutoTime(msgCtrl: Object)
HW_WindowClose()
HW_SetLvUpMessage(InChangeAnime: boolean)
HW_SetGardenStartMessage(InChangeAnime: boolean)
SetSkillHelpMessage()
BindFunc_OnHoveredParamPanel(Index: integer)
BindFunc_OnClickedParamCursor(add: integer)
BindFunc_OnHoveredSkillSlot(Index: integer)
BindFunc_OnClickedSkillSlot(Index: integer)
Calc Move Index by Wheel(InOffset: integer, InMove: integer) -> CursorDataIndex: integer, ScrollStack: integer, CurosrMoved: boolean
BindFunc_OnMovedRightScrollBarByMouse(NewOffset: integer)
TickEventGardenShowParam()
StartGardenShowParam()
Pre Init Garden Result(gardenResultData: GardenResultData, gardenSystemMsg: ScriptMessageAsset) -> Success: boolean
StartGardenEvent(NewParam: LevelUpManager)
StartGardenTekiseiUpMess()
StartGardenParamUpMess()
TickEventGardenTekiseiUpMess()
TickEventGardenParamUpMess()
GetEnableMouseCtrl() -> boolean
BtnHelpUpdate(ForceOpen: boolean)
Close Btn Help(SkipAnimation: boolean)
TickEventGardenHeroAllocateStartMess()
TickEventGardenHeroParamUp()
TickEventGardenHeroParamNotYetMess()
TickEventGardenHeroParamDialog()
StartGardenHeroAllocateStartMess()
StartGardenHeroParamUp()
StartGardenHeroParamNotYetMess()
StartGardenHeroParamDialog()
PlayGardenFlashSE()
Grow Up For Camp Item(nkmIndex: integer, upLv: integer) -> ExistLvUpChara: boolean
PreInitCampAllocateResult(M Hero Bonus Point: integer) -> Success: boolean
StartCampAllocateEvent(NewParam: LevelUpManager)
```

### BP_ResultBtnHelpInfoGetter_C

Which buttons they show. It also has the functions of [`ButtonHelpBase`](../classes/ButtonHelpBase.md).

`/Game/Blueprints/Result/BP_ResultBtnHelpInfoGetter.BP_ResultBtnHelpInfoGetter_C`, a kind of `ButtonHelpBase`.

```lua
GetResultHelpInfo(InHelpPattern: E_BTN_HELP_SET) -> Info: list of BtnHelpInfo
```

### BP_ResultMain_C

Runs them: experience, items, level ups. It also has the functions of [`ResultMainBase`](../classes/ResultMainBase.md).

`/Game/Blueprints/Result/BP_ResultMain.BP_ResultMain_C`, a kind of `ResultMainBase`.

```lua
private_Init()
StartResult()
CalcLevelUp()
EndAllEvent()
private_SpawnEnvironment()
Initialize(FromBattle: boolean, GetMakkaInResult: boolean, GetItemInResult: boolean, EndFadeOutWhite: boolean) -> Success: boolean
ClearWidgetAndActor() -> Finished: boolean
DestroyEventDataObject()
CloseHelpWindow()
IsEndResult() -> IsEnd: boolean
ClearMsgText()
IsInitialized() -> Complete: boolean
SpawnComplete() -> complete: boolean
UpdateWidgetMode()
GetIsEndInTransition() -> IsEnd: boolean
SetOtherEnvWait(m_OtherEnvEndWait: boolean)
Hide Env Request(イベント: function)
```

### BP_Result_TopCtrl_C

The first page: Macca, items, experience.

`/Game/Blueprints/Result/BP_Result_TopCtrl.BP_Result_TopCtrl_C`, a kind of `Actor`.

```lua
DestroyUI()
ButtonCheck() -> boolean
PageChangeButton() -> boolean
PageChangeSeq()
ChangeTopCamera()
BindFunc_OnMovedScrollBarByMouse(InScrollRate: number)
```

### WB_GardenResultTransition_C

The same screens in the Demon Haunt.

`/Game/Blueprints/Result/WB_GardenResultTransition.WB_GardenResultTransition_C`, a kind of `UserWidget`.

```lua
StartTransition()
IsEndTransition() -> IsEnd: boolean
```

### WB_ResultCharaPanel_C

One demon on it, and its bar.

`/Game/Blueprints/Result/WB_ResultCharaPanel.WB_ResultCharaPanel_C`, a kind of `UserWidget`.

```lua
CharaPanelOn(InType: integer)
BadstatusIconOn(InPos: integer, InBadstatus: E_BAD_STATUS)
BadstatusIconOff(InPos: integer)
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
BadstatusPanelOn(InBadstatus: E_BAD_STATUS)
BadstatusPanelOff()
SetNameColor(InColor: LinearColor)
CreatePositionData(InVec: Vector2D, InSizeX: number, InSizeY: number) -> OutVec: Vector2D
GetPositionDataByPartsName(InPartsName: name, InSSData: SsPlayerWidget, InSizeX: number, InSizeY: number) -> OutVec: Vector2D
SetPanelFadeIn(InStartTime: integer)
SetPanelFadeOut(InStartTime: integer)
SetLevelUpAnimation(Immediate: boolean)
IsEndLevelUpAnimation() -> IsEnd: boolean
CloseLevelUpAnimation(immediate: boolean)
CalcHPMPBarDisp()
SetReserveMPParam(InBeforeRatio: number, InAfterRatio: number)
SetPanelOn()
SetBadStatusIcon(InPos: integer, InBadStatus: E_BAD_STATUS)
SetImageBadStatus(InImage: Image, InBadStatus: E_BAD_STATUS)
ResetBadStatusIcon(InPos: integer)
SetHiddenAnimation()
GetMainPosition() -> OutVec: Vector2D
IsFinishedFadeOut() -> OutFinished: boolean
SetOffsetPosition(InVec: Vector2D)
IsFinishedFadeIn() -> OutFinished: boolean
SetImageSize(InImage: Image, InScale: Vector2D)
GuestTagOn()
GuestTagOff()
```

### WB_ResultExpPanel_C

One demon on it, and its bar.

`/Game/Blueprints/Result/WB_ResultExpPanel.WB_ResultExpPanel_C`, a kind of `UserWidget`.

```lua
MyTickEvent(DeltaSeconds: number) -> ExpNumAnimEnd: boolean
Init(GetExp: integer, GaugePercent: integer, IsDead: boolean, MaxGauge: boolean)
SetPosition(InPosition: Vector2D)
GetNumImage(Digit: integer) -> ImageExpNum: Image
DispFunc_EndIn(NewParam: name, NewParam1: name, NewParam2: integer, NewParam3: integer)
ExpPanelOn()
ExpPanelOff()
SkipAnimation(AlreadyMaxBar: boolean, BarPercent: integer)
InitExpNumColor()
SetExpBar(Target: SsPlayerWidget, IsMaxBar: boolean, StartFrame: integer)
SetGaugePercent(Percent: integer) -> Moving: boolean
ChangeDataImmediate(GetExp: integer, GaugePercent: integer, AlreadyMax: boolean, IsDead: boolean)
IsEndOutAnimation() -> IsEnd: boolean
ExpPanelOnImmediate()
PlayExpFlash(Skip: boolean)
```

### WB_ResultTop_C

The first page: Macca, items, experience.

`/Game/Blueprints/Result/WB_ResultTop.WB_ResultTop_C`, a kind of `UserWidget`.

```lua
SetResultData(InResultDataObj: ResultTopDataObj)
TopMenuOn()
SetPartsPosition()
GetItemSlot(index: integer) -> SsPlayerItemSlot: SsPlayerWidget
TopMenuOff()
SkipTopAnimation()
Test_SetItemMax(Num: integer)
GetItemFlash(index: integer) -> SsPlayerItemSlot: SsPlayerWidget
Test_SetMoney(Money: integer)
GetMoneyImage(Selection: integer) -> Image: Image
InitMoneyColor()
SetItemNumColor()
GetItemNumImage(Slot: integer, Digit: integer) -> Image: Image
Test_SetItemData(Slot: integer, IconID: integer, TextID: integer, Num: integer)
GetItemIconImage(Selection: integer) -> Image: Image
GetItemTextBox(Selection: integer) -> ItemText: TextBlock
Test_SetExpData(NewParam: integer)
GetPartyCharaPanelWidget(Index: integer) -> WB_CharaPanelMain: WB_ResultCharaPanel_C
GetPartyExpPanelWidget(Selection: integer) -> WB_ResultExpMain: WB_ResultExpPanel_C
GetStockCharaPanelWidget(Index: integer) -> WB_CharaPanelStock: WB_ResultCharaPanel_C
GetStockExpPanelWidget(Selection: integer) -> WB_ResultExpStock: WB_ResultExpPanel_C
PartsCreateProcess(CreatePanelPerFrame: integer)
PartsDataSettingProcess(InitNumPerFrame: integer)
TransitionProcess(Geometry: Geometry, DeltaTime: number)
AnimationProcess(DeltaSeconds: number)
SkipTopAnimationProc()
ChangePage(NextPageIndex: integer)
SetCharaPanel_Private(Target: WB_ResultCharaPanel_C, CharaData: ResultTopCharaData)
SetItemData_Private(ItemData: ResultTopItem, Slot: integer)
ImmediateInit()
Button Help Hold Set(IsDrawEffect: boolean)
TransitionOutStart(White: boolean)
IsEndTopAnim() -> IsEnd: boolean
IsEndOutAnimation() -> IsEnd: boolean
UpdateExpBarAnimation(PastSeconds: number) -> AllEnd: boolean
SetMoney_Private(Money: integer)
SetCharaPanel_Scroll_Private(Target: WB_ResultCharaPanel_C, CharaData: ResultTopCharaData)
TopMenuStandby()
OnePanelImmediateIn() -> IsEnd: boolean
NextPartyPanelIn(Immediate: boolean) -> Complete: boolean
NextStockPanelIn(Immediate: boolean) -> Complete: boolean
IsEndCoverAnim() -> IsEnd: boolean
SetNewLvForCharaPanel(WB_CharaPanel: WB_ResultCharaPanel_C, Lv: integer, IsLvUp: boolean)
SetHelpMessage(InScriptMessageAsset: ScriptMessageAsset, InLabel: name, InChangeAnimation: boolean, InExecutionText: boolean, INBuildText: boolean)
HelpMessageOpen()
SetBtnHelp(NeedScroll: boolean)
ChangeBtnHelpActive(IsActiveColor: boolean)
InitHelpMessage()
SetSsPlayerInAnim(Target: SsPlayerWidget, AnimPackName: name, DeltaSeconds: number)
SetSsPlayerLoopAnim(Target: SsPlayerWidget, AnimPackName: name)
NeedScroll() -> boolean
IsValidExp() -> Valid: boolean
IsValidLvUp() -> Valid: boolean
CloseAnim_Private()
PartsDataSet_Private()
Start Top Anim()
IsEndTransitionOut() -> Complete: boolean
SetBonusData_Private(BonusMoney_x10: integer, BonusExp_x10: integer)
BindFunc_PlayBonusLoop(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
BindFunc_ScrollBar(ScrollRate: number)
BindScrollBarFunc()
BarPosToTopIndex(BarPosition: number, ListDataNum: integer, ListSlotNum: integer) -> OutTopIndex: integer
SetInitMode(ForField: boolean)
PartsInitProcess(Selection: integer)
```

### WB_ResultTopFillColor_C

The color behind it.

`/Game/Blueprints/Result/WB_ResultTopFillColor.WB_ResultTopFillColor_C`, a kind of `UserWidget`.

```lua
Fill Screen(Color: LinearColor)
```
