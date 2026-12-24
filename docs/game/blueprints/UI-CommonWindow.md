# Blueprints: UI / CommonWindow

Windows the whole game shares. `BPI_...` is how to use one, `BP_...` runs it, `WB_...` draws it.

How to call or watch them is under [the game's classes](../classes.md).

### BPI_CommonWindowCtrl_C

Answered by `BP_CommonWindowCtrl`.

`/Game/Blueprints/UI/CommonWindow/BPI_CommonWindowCtrl.BPI_CommonWindowCtrl_C`, a kind of `Interface`.

```lua
IActionWindowOpenByLabel(InPriority: E_WIDGET_PRIO, InScriptMessageAsset: ScriptMessageAsset, InLabel: name, InIconType: integer, InIconColor: integer)
IActionWindowClose()
IActionWindowIsActive() -> OutActive: boolean
IActionWindowOn()
IActionWindowOff()
IActionWindowOpenByIndex(InPriority: E_WIDGET_PRIO, InScriptMessageAsset: ScriptMessageAsset, InIndex: integer, InIconType: integer, InIconColor: integer)
IActionWindowOpenWithActionSpecifiedByLabel(InPriority: E_WIDGET_PRIO, InScriptMessageAsset: ScriptMessageAsset, InLabel: name, InAction: E_BTN_HELP_MAPPING_KEY_TYPE, InIconColor: integer)
IActionWindowOpenWithActionSpecifiedByIndex(InPriority: E_WIDGET_PRIO, InScriptMessageAsset: ScriptMessageAsset, InIndex: integer, InAction: E_BTN_HELP_MAPPING_KEY_TYPE, InIconColor: integer)
```

### BP_CommonWindowCtrl_C

The small window with a button, such as *Talk*.

`/Game/Blueprints/UI/CommonWindow/BP_CommonWindowCtrl.BP_CommonWindowCtrl_C`, a kind of `Actor`.

```lua
ClearAllScriptMessageAsset()
RemoveActionWindow()
SetInitializeParameter()
CalcIconDispMode()
Calc Key Board Language Type()
```

### BPI_CategoryWindowCtrl_C

Answered by `BP_CategoryWindowCtrl`.

`/Game/Blueprints/UI/CommonWindow/CategoryWindow/BPI_CategoryWindowCtrl.BPI_CategoryWindowCtrl_C`, a kind of `Interface`.

```lua
OpenCategoryWindow(WidgetPrio: E_WIDGET_PRIO, CategoryPattern: E_CATEGORY_PATTERN, FrameInPattern: E_CATEGORY_FRAMEIN_TYPE, DefaultCursorIdx: integer, IsSkipAnim: boolean) -> ReturnVal: boolean
CloseCategoryWindow(IsSkipAnim: boolean) -> ReturnVal: boolean
GetCategoryWindowState() -> State: E_CATEGORY_UI_STATE
MoveCategoryCursor(MoveDirection: E_CATEGORY_CURSOR_MOVE_DIRECTION) -> ReturnVal: boolean
SetPosition(Position: Vector2D) -> ReturnVal: boolean
SetCursorIndex(CursorIndex: integer) -> ReturnVal: boolean
GetCursorIndex() -> CursorIndex: integer
SetNewIconVisibility(CursorIdx: integer, IsVisible: boolean) -> ReturnVal: boolean
AlignNewIconAnim(Frame: number) -> ReturnVal: boolean
GetNewIconAnimFrame() -> Frame: number
```

### BP_CategoryWindowCtrl_C

The row of icons over a list that has kinds.

`/Game/Blueprints/UI/CommonWindow/CategoryWindow/BP_CategoryWindowCtrl.BP_CategoryWindowCtrl_C`, a kind of `CategoryWindowBase`.

```lua
BindMouseEvent()
UnbindMouseEvent()
OnClickedByMouse_CategoryIcon(InCategoryIdx: integer)
OnClickedByMouse_SlideL()
OnClickedByMouse_SlideR()
```

### WB_CategoryWindow_C

The row of icons over a list that has kinds.

`/Game/Blueprints/UI/CommonWindow/CategoryWindow/WB_CategoryWindow.WB_CategoryWindow_C`, a kind of `UserWidget`.

```lua
Init()
SetState(NewState: E_CATEGORY_UI_STATE)
SetCategoryPattern(Pattern: E_CATEGORY_PATTERN)
MoveCategoryCursor(CursorMoveDirection: E_CATEGORY_CURSOR_MOVE_DIRECTION)
OpenCategoryWindow(CategoryPattern: E_CATEGORY_PATTERN, FrameInType: E_CATEGORY_FRAMEIN_TYPE, DefaultCursorIdx: integer, SkipAnim: boolean)
CloseCategoryWindow(SkipAnim: boolean)
GetState() -> UIState: E_CATEGORY_UI_STATE
SetWindowPos(Position: Vector2D)
GetCursorIndex() -> CursorIndex: integer
SetCursorIndex(CursorIdx: integer)
UpdateIconAnimation()
ResetNewIcon()
SetNewIconVisibility(CursorIdx: integer, IsVisible: boolean)
AlignNewIconAnim(Frame: number)
GetNewIconAnimFrame() -> Frame: number
BindMouseEvent()
UnbindMouseEvent()
OnClickedIcon_ByMouse(InCategoryIdx: integer)
SetBtnHelpDispMode(IsGamePad: boolean)
```

### WB_CategoryWindowIcon_C

The row of icons over a list that has kinds.

`/Game/Blueprints/UI/CommonWindow/CategoryWindow/WB_CategoryWindowIcon.WB_CategoryWindowIcon_C`, a kind of `UserWidget`.

```lua
SetCategoryIconAnim(AnimPackName: name, IsSelectAnim: boolean)
SetNewIconVisibility(IsVisible: boolean)
AlignNewIconAnim(Frame: number)
GetNewIconAnimFrame() -> Frame: number
```

### BPI_CommonHelpWindowCtrl_C

Answered by `BP_CommonHelpWindowCtrl`.

`/Game/Blueprints/UI/CommonWindow/CommonHelpWindow/BPI_CommonHelpWindowCtrl.BPI_CommonHelpWindowCtrl_C`, a kind of `Interface`.

```lua
ICommonHelpWindowOpen(InPrio: E_WIDGET_PRIO)
ICommonHelpWindowClose()
ICommonHelpWindowIsOpened() -> OutFinished: boolean
ICommonHelpWindowIsClosed() -> OutFinished: boolean
ICommonHelpWindowSetWidgetVisibility(InVisibility: ESlateVisibility)
ICommonHelpWindowGetWidgetVisibility() -> Visibility: ESlateVisibility
ICommonHelpWindowExecutionOpen(InPrio: E_WIDGET_PRIO)
ICommonHelpWindowExecutionClose()
ICommonHelpWindowSetRichTextByLabel(InScriptMessageAsset: ScriptMessageAsset, InLabel: name, InChangeAnime: boolean, InExecutionText: boolean, InBuildText: boolean)
ICommonHelpWindowSetRichTextByIndex(InScriptMessageAsset: ScriptMessageAsset, InIndex: integer, InChangeAnime: boolean, InExecutionText: boolean, InBuildText: boolean)
ICommonHelpWindowSetExecutionRichText()
ICommonHelpWindowSetBuildRichText()
ICommonHelpWindowSetSkillId(InSkillId: integer)
ICommonHelpWindowSetItemId(InItemId: integer)
ICommonHelpWindowSetProgramValue(InIndex: integer, InString: string)
ICommonHelpWindowClearRichText(InChangeAnime: boolean)
ICommonHelpWindowSetValueParam(InIndex: integer, InParam: integer)
```

### BP_CommonHelpWindowCtrl_C

The line of help at the bottom.

`/Game/Blueprints/UI/CommonWindow/CommonHelpWindow/BP_CommonHelpWindowCtrl.BP_CommonHelpWindowCtrl_C`, a kind of `Actor`.

```lua
ChangeGstatusParam(InGstatus: E_COMMONHELPWINDOW_CTRL, InMain: boolean)
Gstatus_Init()
Gstatus_WaitOpenWindow()
Gstatus_WaitSetText()
Gstatus_WaitCloseWindow()
GStatus_End()
ClearAllScriptMessageAsset()
IsOpendWindow() -> Outparam: boolean
```

### WB_CommonHelpWindow_C

The line of help at the bottom.

`/Game/Blueprints/UI/CommonWindow/CommonHelpWindow/WB_CommonHelpWindow.WB_CommonHelpWindow_C`, a kind of `UserWidget`.

```lua
WindowOpen()
ExecutionWindowClose()
ExecutionWindowOpen()
TextChangeAnimetion(InChangeAnimation: boolean)
WindowClose()
IsFinishedOpenWindow() -> OutFinished: boolean
IsFinishedCloseWindow() -> OutFinished: boolean
SetExecutionRichText()
SetHelpRichTextByLabel(InScriptMessageAsset: ScriptMessageAsset, InLabel: name, InExecutionText: boolean, INBuildText: boolean)
SetHelpRichTextByIndex(InScriptMessageAsset: ScriptMessageAsset, InIndex: integer, InExecutionText: boolean, InBuildText: boolean)
SetBuildRichText()
ClearRichText()
SetHelpWindowProgramValue(InIndex: integer, InString: string)
SetHelpWindowSkillId(InSkillId: integer)
SetHelpWindowItemId(InItemId: integer)
ClearHelpRichText()
SetHelpWindowValueParam(InIndex: integer, InParam: integer)
UpdateMappingIcon()
UpdateLocalizationSetting()
```

### BPI_DialogCtrl_C

Answered by `BP_DialogCtrl`.

`/Game/Blueprints/UI/CommonWindow/Dialog/BPI_DialogCtrl.BPI_DialogCtrl_C`, a kind of `Interface`.

```lua
IOpenDialog()
IIsOpenedDialogWindow() -> OutFinished: boolean
IDialogOn(InPrio: E_WIDGET_PRIO)
ISetDialogText(InScriptMessageAsset: ScriptMessageAsset, InLabel: name, InBuildText: boolean)
IClearDialogText()
IIsSetDialogText() -> OutFinished: boolean
ICloseDialog()
IIsClosedDialogWindow() -> OutFinished: boolean
IExecutionOpenDialog(InUseRunningIcon: boolean)
IExecutionCloseDialog()
ISetDialogSelectText(InMenuNumber: integer, InInitCursorPosition: integer, InScriptMessageAsset: ScriptMessageAsset, InSelectItemName: list of name)
ISetDialogSelectTextByIndex(InMenuNumber: integer, InInitCursorPosition: integer, InScriptMessageAsset: ScriptMessageAsset, InSelectItemIndex: list of integer)
IMoveDialogSelectCursor(InParam: integer)
IDialogSelectTextOff()
IGetDialogSelectedCursorPosition() -> OutIndex: integer
ISetDialogTextFlag(InExecution: boolean, InBuild: boolean)
IDialogRunningIconOn(InExecutionFlag: boolean)
IDialogRunningIconOff(InExecutionFlag: boolean)
IDialogSetValueParam(InIndex: integer, InValueParam: integer)
IDialogSetBuildText()
IDialogSetProgramValue(InIndex: integer, InString: string)
IWasConfirmedByMouse(bReset: boolean) -> bConfirmed: boolean, ItemIndex: integer
```

### BP_DialogCtrl_C

A question in the middle of the screen, with its answers.

`/Game/Blueprints/UI/CommonWindow/Dialog/BP_DialogCtrl.BP_DialogCtrl_C`, a kind of `Actor`.

```lua
OnAnyItemSelected(ItemIndex: integer)
OnAnyItemClicked(ItemIndex: integer)
BeginPlay_DialogSelect()
ChangeGstatusParam(InGstatus: E_DIALOGCTRL_GSTATUS, InMain: boolean)
Gstatus_Init()
Gstatus_WindowOpen()
Gstatus_WaitWindowOpen()
Gstatus_WaitWindowClose()
ClearAllScriptMessageAsset()
IsOpenDialog() -> OutOpened: boolean
Gstatus_SetText()
Gstatus_WaitText()
CalcSelectMenuWheel() -> OutWheel: boolean
CalcClickedMenu()
StartIconAnimation()
StopIconAnimation()
IconAnimationProc(InDeltaTime: number)
InitializeMouse()
```

### WB_DialogSelect_C

A question in the middle of the screen, with its answers.

`/Game/Blueprints/UI/CommonWindow/Dialog/WB_DialogSelect.WB_DialogSelect_C`, a kind of `UserWidget`.

```lua
SetSelectItemName(InScriptMessageAsset: ScriptMessageAsset, InName: name)
SelectOut()
SelectIn()
SetSelectItemNameByIndex(InScriptMessageAsset: ScriptMessageAsset, InIndex: integer)
SetText()
SetTextByIndex()
GetRichTextParam() -> OutMessageRichText: MessageRichTextWidget, OutScriptMessageAsset: ScriptMessageAsset, OutLabel: name, OutIndex: integer, OutUseIndex: boolean
sSetRichTextParam()
SelectCursorOn()
SelectCursorOff()
SelectCursorIn()
SelectCursorOut()
SelectItemOff()
IsClosedSelect() -> Outparam: boolean
```

### WB_DialogSelectMenu_C

A question in the middle of the screen, with its answers.

`/Game/Blueprints/UI/CommonWindow/Dialog/WB_DialogSelectMenu.WB_DialogSelectMenu_C`, a kind of `UserWidget`.

```lua
OnMouseSelected(ItemIndex: integer)
OnMoueClicked(ItemIndex: integer)
Select_Out()
Select_In(MenuNum: integer, InDefaultCursor: integer)
SetSelectOut()
SetSelectIn()
DecSelect()
AddSelect()
SetSelectCursorText(CursorPos: integer)
SetSelectMessage(InScriptMessageAsset: ScriptMessageAsset, InLable0: name, InLabel1: name, InLabel2: name)
SetSelectCursorOffset(defaultcursoroffset: integer)
GetSelectCursorIndex() -> OutIndex: integer
SetSelectMessageByIndex(InScriptMessageAsset: ScriptMessageAsset, InSelectItem0: integer, InSelectItem1: integer, InSelectItem2: integer)
InitializeSelectCursorOffset(InCursorOffset: integer)
IsClosedSelect() -> OutParam: boolean
GetSelectWork(InIndex: integer) -> OutDeialogSelect: WB_DialogSelect_C
ClearSelectWork()
GetSelectCursorNum() -> OutNumber: integer
StartSelectInAnimation()
StopSelectInAnimation()
SelectInAnimationProc(InDeltaTime: number)
ResetSelectCursor(InIndex: integer)
```

### WB_DialogWindow_C

A question in the middle of the screen, with its answers.

`/Game/Blueprints/UI/CommonWindow/Dialog/WB_DialogWindow.WB_DialogWindow_C`, a kind of `UserWidget`.

```lua
OpenDialogWindow()
CloseDialogWindow()
RunningIconOut(InExecutionFlag: boolean)
RunningIconIn(InExecutionFlag: boolean)
BlackcurtainOut()
BlackcurtainIn()
IsOpenDialogWindow() -> OutFinished: boolean
IsCloseDialogWindow() -> OutFinished: boolean
SetMessageText(InScriptMessageAsset: ScriptMessageAsset, InLabel: name, InExecutionText: boolean, InBuildText: boolean)
IsSetMessageText() -> OutFinished: boolean
MessageClear()
ExecutionOpenDialogWindow(InUseRunningIcon: boolean)
ExecutionCloseDialogWindow()
SetDialogSelectMenu(InMunuNumber: integer, InInitCursorPosition: integer, InScriptMessageAsset: ScriptMessageAsset, InSelectItemNme: list of name) -> InSelectItemNme: list of name
SetDialogSelectMenuByIndex(InMenuNumber: integer, InInitCursorPosition: integer, InScriptMessageAsset: ScriptMessageAsset, InSelectItemIndex: list of integer) -> InSelectItemIndex: list of integer
AddDialogSelect()
DecDialogSelect()
SetDialogSelectCursorOffset(defaultcursorpos: integer)
SetDialogSelectMenuOff()
DecidesDialogSelectCursor() -> outparam: integer
SetInitPosition()
GetDialogCursorIndex() -> OutIndex: integer
DeleteDialogSelectWindow()
SetRichTextValueParam(InIndex: integer, InValueParam: integer)
SetRichTextBuildText()
SetRichTextProgramValue(InIndex: integer, InString: string)
SetRevealPageText()
GetDialogSelectNumber() -> OutNumber: integer
StartIconAnimation()
ExecutionIconAnimation()
```

### BPI_InfoWindowCtrl_C

Answered by `BP_InfoWindowCtrl`.

`/Game/Blueprints/UI/CommonWindow/InfoWindow/BPI_InfoWindowCtrl.BPI_InfoWindowCtrl_C`, a kind of `Interface`.

```lua
IInfoWindowCreate(InPrio: E_WIDGET_PRIO)
IInfoWindowOpen()
IIsFinishedInfoWindowOpen() -> OutFinished: boolean
IInfoWindowClose()
IIsFinishedInfoWindowClose() -> OutFinished: boolean
IInfoWindowDelete()
IInfoWindowSetMessage(InScriptMessageAsset: ScriptMessageAsset, InLabel: name, InExecutionText: boolean, InFrame: integer)
IInfoWindowSetMessageByIndex(InScriptMessageAsset: ScriptMessageAsset, InIndex: integer, InExecutionText: boolean, InFrame: integer)
IInfoWindowClearMessage()
IInfoWindowExecutionOpen()
IInfoWindowExecutionClose()
IInfoWindowSetVisibility(InVisibility: ESlateVisibility)
IInfoWindowGetVisibility() -> Visibility: ESlateVisibility
IInfoWindowSetRichTextProgramValue(InIndex: integer, InString: string)
IInfoWindowSetRichTextValueParam(InIndex: integer, InValueParam: integer)
```

### BP_InfoWindowCtrl_C

A message in a window.

`/Game/Blueprints/UI/CommonWindow/InfoWindow/BP_InfoWindowCtrl.BP_InfoWindowCtrl_C`, a kind of `Actor`.

```lua
ChangeGstatusParam(InGstatus: E_INFOWINDOWCTRL, InMain: boolean)
Gstatus_Init()
Gstatus_WaitWindowOpen()
Gstatus_SetText()
Gstatus_WaitMessage()
Gstatus_WaitWindowClose()
Gstatus_End()
ClearAllScriptMessageAsset()
```

### WB_InfoWindow_C

A message in a window.

`/Game/Blueprints/UI/CommonWindow/InfoWindow/WB_InfoWindow.WB_InfoWindow_C`, a kind of `UserWidget`.

```lua
InfoWindowOpen()
ExecutionInfoWindowClose()
ExecutionInfoWindowOpen()
InfoWindowClose()
IsFinishedOpenWindow() -> OutFinished: boolean
IsFinishedCloseWindow() -> OutFinished: boolean
SetInfoText(InScriptMessageAsset: ScriptMessageAsset, InLabel: name, InExecutionText: boolean)
SetInfoTextByIndex(InScriptMessageAsset: ScriptMessageAsset, InIndex: integer, InExecutionText: boolean)
ClearInfoText()
SetInfoRichTextProgramValue(InIndex: integer, InString: string)
SetInfoRichTextValueParam(InIndex: integer, InValeParam: integer)
```

### BPI_ItemWindowCtrl_C

Answered by `BP_ItemWindowCtrl`.

`/Game/Blueprints/UI/CommonWindow/ItemWindow/BPI_ItemWindowCtrl.BPI_ItemWindowCtrl_C`, a kind of `Interface`.

```lua
IItemWindowCreate(InPrio: E_WIDGET_PRIO)
IItemWindowOpen()
IIsFinishedItemWindowOpen() -> OutFinished: boolean
IItemWindowClose()
IIsFinishedItemWindowClose() -> OutFinished: boolean
IItemWindowDelete()
IItemWindowSetMessage(InScriptMessageAsset: ScriptMessageAsset, InLabel: name, InExecutionText: boolean, InFrame: integer)
IItemWindowSetMessageByIndex(InScriptMessageAsset: ScriptMessageAsset, InIndex: integer, InExecutionText: boolean, InFrame: integer)
IItemWindowCleaeMessage()
IItemWindowExecutionOpen()
IItemWindowExecutionClose()
IItemWindowGetMessage() -> OutMessage: AtRichText
IItemWindowSetParameter(InItemID: integer, InItemNum: integer, InItemAdd: integer)
IItemWindowSetItemName()
IItemWindowSetItemNumber()
```

### BP_ItemWindowCtrl_C

What was just received.

`/Game/Blueprints/UI/CommonWindow/ItemWindow/BP_ItemWindowCtrl.BP_ItemWindowCtrl_C`, a kind of `Actor`.

```lua
ChangeGstatusParam(InGstatus: E_ITEMWINDOWCTRL, InMain: boolean)
Gstatus_Init()
Gstatus_WaitWindowOpen()
ClearAllScriptMessageAsset()
Gstatus_WaitWindowClose()
```

### WB_ItemWindow_C

What was just received.

`/Game/Blueprints/UI/CommonWindow/ItemWindow/WB_ItemWindow.WB_ItemWindow_C`, a kind of `UserWidget`.

```lua
ExecutionItemWindowClose()
ExecutionItemWindowOpen(InItemId: integer)
ItemWindowClose()
ItemWindowOpen(InItemId: integer)
IsFinishedOpenWindow() -> OutFinished: boolean
IsFinishedCloseWindow() -> OutFinished: boolean
SetItemText(InScriptMessageAsset: ScriptMessageAsset, InLabel: name, InExecutionText: boolean)
SetItemTextByIndex(InScriptMessageAsset: ScriptMessageAsset, InIndex: integer, InExecutionText: boolean)
ClearItemText()
GetItemText() -> OutMessage: AtRichText
SetWindowPosition()
SetItemName(InItemID: integer)
SetItemNumber(InItemNumber: integer, InItemMax: integer)
```

### BPI_MagatsuhiGaugeCtrl_C

Answered by `BP_MagatsuhiGaugeCtrl`.

`/Game/Blueprints/UI/CommonWindow/MagatsuhiGauge/BPI_MagatsuhiGaugeCtrl.BPI_MagatsuhiGaugeCtrl_C`, a kind of `Interface`.

```lua
BI_GetWidgetBase() -> WidgetBase: UIBtlUpliftingGaugeBase
BI_SlideIn(UpperPos: boolean, InitialValue: integer, Immediately: boolean)
BI_SlideOut()
BI_SetGaugeValue(Value: integer)
BI_SetGaugeReduceFlash(Show: boolean)
BI_IncreaseGauge(Increase: integer)
BI_ReduceGauge(Reduce: integer)
BI_ChangeWidgetPrio(Prio: E_WIDGET_PRIO)
BI_GetCurrentWidgetPrio() -> CurrentPrio: E_WIDGET_PRIO
```

### WB_MagatsuhiGauge_C

The Magatsuhi gauge. It also has the functions of [`UIBtlUpliftingGaugeBase`](../classes/UIBtlUpliftingGaugeBase.md).

`/Game/Blueprints/UI/CommonWindow/MagatsuhiGauge/WB_MagatsuhiGauge.WB_MagatsuhiGauge_C`, a kind of `UIBtlUpliftingGaugeBase`.

```lua
CalcCurrentGauge()
StartGaugeMax()
EndGaugeMax()
SetGaugeProgress(Progress: integer)
PlayBG Anim(AnimIndex: integer, isLoop: boolean)
InitializePos()
Set Gauge Tip Reduce Loop(Show: boolean)
IsDisappeared() -> IsDisappeared: boolean
UpdateGauge()
SetGaugeTip(Show: boolean)
PlaySetGaugeTipFlash(IsIncrease: boolean)
SetGaugeTipFlash(Show: boolean)
SetSlideInPos(UpperPos: boolean)
SetSlideInImmediately(Immediately: boolean)
UpdateReduceGaugeFlash()
ForceGaugeStart()
```

### BPI_MakkaWindowCtrl2_C

Answered by `BP_MakkaWindowCtrl2`.

`/Game/Blueprints/UI/CommonWindow/MakkaWindow/MakkaWindow2/BPI_MakkaWindowCtrl2.BPI_MakkaWindowCtrl2_C`, a kind of `Interface`.

```lua
BPI_OpenMoneyWindow2(IsSkipAnimation: boolean, IsSetPartyMakka: boolean, WIthOpenTotalWindow: boolean) -> NotUse: boolean
BPI_OpenTotalWIndow2(IsSkipAnimation: boolean) -> NotUse: boolean
BPI_OpenCostWIndow2(IsSkipAnimation: boolean) -> NotUse: boolean
BPI_CloseMoneyWindow2(IsSkipAnimation: boolean) -> NotUse: boolean
BPI_CloseTotalWindow2(IsSkipAnimation: boolean) -> NotUse: boolean
BPI_CloseCostWindow2(IsSkipAnimation: boolean) -> NotUse: boolean
BPI_SetMoney(InNumber: integer, IsPlayAnimation: boolean, InDelayBeforeAnim: number, IsPlaySE: boolean, IsReflectGameData: boolean) -> NotUse: boolean
BPI_SetTotal(InNumber: integer, IsPlayAnimation: boolean, InDelayBeforeAnim: number) -> NotUse: boolean
BPI_SetCost(InNumber: integer, IsPlayAnimation: boolean, InDelayBeforeAnim: number) -> NotUse: boolean
BPI_AddMoney(InNumber: integer, IsPlayAnimation: boolean, InDelayBeforeAnim: number, IsPlaySE: boolean, IsReflectGameData: boolean) -> NotUse: boolean
BPI_AddTotal(InNumber: integer, IsPlayAnimation: boolean, InDelayBeforeAnim: number) -> NotUse: boolean
BPI_AddCost(InNumber: integer, IsPlayAnimation: boolean, InDelayBeforeAnim: number) -> NotUse: boolean
BPI_SkipNumberAnim_Money() -> NotUse: boolean
BPI_SkipNumberAnim_Total() -> NotUse: boolean
BPI_SkipNumberAnim_Cost() -> NotUse: boolean
BPI_IsPlayingNumberAnim_Money() -> IsPlaying: boolean
BPI_IsPlayingNumberAnim_Total() -> IsPlaying: boolean
BPI_IsPlayingNumberAnim_Cost() -> IsPlaying: boolean
BPI_GetAnimState_Money() -> AnimState: E_MakkaWindowAnimState
BPI_GetAnimState_Total() -> AnimState: E_MakkaWindowAnimState
BPI_GetAnimState_Cost() -> AnimState: E_MakkaWindowAnimState
BPI_SetCostColor(InColor: LinearColor) -> NotUse: boolean
```

### WB_MakkaWindow2_C

Macca: what the party has, the price, the sum.

`/Game/Blueprints/UI/CommonWindow/MakkaWindow/MakkaWindow2/WB_MakkaWindow2.WB_MakkaWindow2_C`, a kind of `UserWidget`.

```lua
Init()
UpdateNumberMoveAnim()
SetAnimState_MoneyWindow(InState: E_MakkaWindowAnimState)
SetAnimState_TotalWindow(InState: E_MakkaWindowAnimState)
SetAnimState_CostWindow(InState: E_MakkaWindowAnimState)
GetAnimState_MoneyWindow() -> AnimState: E_MakkaWindowAnimState
GetAnimState_TotalWindow() -> AnimState: E_MakkaWindowAnimState
GetAnimState_CostWindow() -> AnimState: E_MakkaWindowAnimState
SetNum_Money(InNewNum: integer, IsPlayAnim: boolean, InDelayBeforeAnim: number)
SetNum_Total(InNewNum: integer, IsPlayAnim: boolean, InDelayBeforeAnim: number)
SetNum_Cost(InNewNum: integer, IsPlayAnim: boolean, InDelayBeforeAnim: number)
AddNum_Money(InAddNum: integer, IsPlayAnim: boolean, InDelayBeforeAnim: number)
AddNum_Total(InAddNum: integer, IsPlayAnim: boolean, InDelayBeforeAnim: number)
AddNum_Cost(InAddNum: integer, IsPlayAnim: boolean, InDelayBeforeAnim: number)
SkipMoveNum_Money()
SkipMoveNum_Total()
SkipMoveNum_Cost()
GetMovingState_Money() -> IsMoving: boolean
GetMovingState_Total() -> IsMoving: boolean
GetMovingState_Cost() -> IsMoving: boolean
SetNumberColor_Cost(InColor: LinearColor)
```

### WB_MakkaWindowNumber_C

Macca: what the party has, the price, the sum.

`/Game/Blueprints/UI/CommonWindow/MakkaWindow/MakkaWindow2/WB_MakkaWindowNumber.WB_MakkaWindowNumber_C`, a kind of `UserWidget`.

```lua
Init()
SetNumber(InNumber: integer)
SetNumberColor(InColor: LinearColor)
```

### BPI_MiitsuWindowCtrl_C

Answered by `BP_MiitsuWindowCtrl`.

`/Game/Blueprints/UI/CommonWindow/MiitsuWindow/BPI_MiitsuWindowCtrl.BPI_MiitsuWindowCtrl_C`, a kind of `Interface`.

```lua
OpenMiitsuPointWindow(NotPlayAnim: boolean, IsUnderMakkaWin: boolean, WithOpenTotalWindow: boolean) -> ReturnVal: boolean
OpenMiitsuTotalWindow(NotPlayAnim: boolean, IsUnderMakkaWin: boolean) -> ReturnVal: boolean
CloseMiitsuPointWindow(NotPlayAnim: boolean) -> ReturnVal: boolean
CloseMiitsuTotalWinidow(NotPlayAnim: boolean) -> ReturnVal: boolean
SetMiitsuPoint(NewNum: integer, PlayAnim: boolean, PlaySE: boolean) -> ReturnVal: boolean
SetMiitsuTotal(NewNum: integer, PlayAnim: boolean) -> ReturnVal: boolean
AddMiitsuPoint(AddNum: integer, PlayAnim: boolean, PlaySE: boolean) -> ReturnVal: boolean
AddMIitsuTotal(AddNum: integer, PlayAnim: boolean) -> ReturnVal: boolean
SkipMiitsuPointAnim() -> ReturnVal: boolean
IsPlayingMiisuPointAnim() -> IsPlaying: boolean
IsPlayingMiitsuTotalAnim() -> IsPlaying: boolean
IsShowMiitsuWindow() -> IsShow: boolean
IsPlayingFrameIn() -> IsPlaying: boolean
IsPlayingFrameOut() -> IsPlaying: boolean
```

### WB_MiitsuWIndow_C

Glory.

`/Game/Blueprints/UI/CommonWindow/MiitsuWindow/WB_MiitsuWIndow.WB_MiitsuWIndow_C`, a kind of `UserWidget`.

```lua
Init()
SetPositionType(IsUnderMakkaWin: boolean)
SetAnimState_PointWindow(InState: E_MakkaWindowAnimState)
SetAnimState_TotalWindow(InState: E_MakkaWindowAnimState)
GetAnimState_PointWindow() -> AnimState: E_MakkaWindowAnimState
GetAnimState_TotalWindow() -> AnimState: E_MakkaWindowAnimState
SetPointNum(NewNum: integer, PlayAnim: boolean)
SetTotalNum(NewNum: integer, PlayAnim: boolean)
UpdateSsPartsPos()
UpdateNumberMoveAnim()
AddPointNum(AddNum: integer, PlayAnim: boolean)
AddTotalNum(AddNum: integer, PlayAnim: boolean)
SkipPointMoveAnim()
SkipTotalMoveAnim()
GetMovingState_Point() -> IsMoving: boolean
GetMovingState_Total() -> IsMoving: boolean
```

### BPI_SkillSearchSortCtrl_C

Answered by `BP_SkillSearchSortCtrl`.

`/Game/Blueprints/UI/CommonWindow/SortWindow/SkillSearchSort/BPI_SkillSearchSortCtrl.BPI_SkillSearchSortCtrl_C`, a kind of `Interface`.

```lua
BPI_CheckInputAndUpdate() -> IsDecideSkill: boolean, IsPressedClose: boolean
BPI_OpenWindow(IsSkipAnimation: boolean)
BPI_CloseWindow(IsSkipAnimation: boolean)
BPI_TabChange(InChangeDirection: E_CATEGORY_CURSOR_MOVE_DIRECTION)
BPI_TabSet(InElementIdx: integer)
BPI_DecideCurrentSlot(IsPlaySE: boolean) -> DecidedSkillID: integer
BPI_IsActiveSkillSearchWindow() -> IsActive: boolean
BPI_SetCursorAndOffset(InCursorIndex: integer, InScrollOffset: integer, IsISkipListIn: boolean, IsPlaySE: boolean)
BPI_CursorMove_Up(IsPlaySE: boolean)
BPI_CursorMove_Down(IsPlaySE: boolean)
BPI_Page_UP(IsPlaySE: boolean)
BPI_Page_Down(IsPlaySE: boolean)
BPI_GetCursorIdx() -> CursorIdx: integer
BPI_GetScrollOffset() -> ScrollOffset: integer
BPI_GetCurrentSkillListNum() -> SkillListNum: integer
BPI_CheckMouseWheel(IsPlaySE: boolean)
BPI_IsEnableMouseWheel() -> IsEnable: boolean
BPI_ScrollList(InScrollNum: integer, IsPlaySE: boolean)
BPI_GetCurrentTabIdx() -> TabIdx: integer
```

### BP_SkillSearchSortCtrl_C

Looking for a demon by its skills. It also has the functions of [`SkillSearchSortWindowBase`](../classes/SkillSearchSortWindowBase.md).

`/Game/Blueprints/UI/CommonWindow/SortWindow/SkillSearchSort/BP_SkillSearchSortCtrl.BP_SkillSearchSortCtrl_C`, a kind of `SkillSearchSortWindowBase`.

```lua
Init()
End()
ResetCursorParam()
SetupCursorParam()
OpenSkillSearchSort(IsSkipAnim: boolean)
CloseSkillSearchSort(IsSkipAnim: boolean)
SetElementTab(InElementIdx: integer)
ChangeElementTab(InChangeDirection: E_CATEGORY_CURSOR_MOVE_DIRECTION)
CheckTabChangeState()
DecideCurrentCursorSlot(IsPlaySE: boolean) -> DesideSkillID: integer
GetCategoryBySkillID(InSkillID: integer) -> Category: integer
UpdateWIdget_SlotText()
UpdateWIdget_ScrollBar()
UpdateWIdget_CursorSlot()
UpdateWIdget_DecideSlot()
UpdateWIdget_HelpWindow()
UpdateWidget_BtnHelp()
SetCursorAndOffset(InCursorIdx: integer, InScrollOffset: integer, IsSkipListIn: boolean, IsPlaySE: boolean)
CursorMove_Up(IsPlaySE: boolean)
CursorMove_Down(IsPlaySE: boolean)
Page_Up(IsPlaySE: boolean)
Page_Down(IsPlaySE: boolean)
ScrollList(InScrollNum: integer, IsPlaySE: boolean)
GetSlotDrawNum() -> SlotNum: integer
BindMouseInputEvent()
UnbindMouseInputEvent()
CheckMouseWheel(IsPlaySE: boolean)
IsEnableMouseWheel() -> IsEnable: boolean
OnHoveredSlot_ByMouse(InSlotIdx: integer)
OnClickedSlot_ByMouse(InSlotIdx: integer)
OnDraggedScrollBar_ByMouse(InScrollRate: number)
OnClickedCategory_L_ByMouse()
OnClickedCategory_R_ByMouse()
OnClickedElementIcon_ByMouse(InElementIdx: integer)
GetCurrentTabIdx() -> TabIdx: integer
```

### WB_ElementCategory_C

Looking for a demon by its skills.

`/Game/Blueprints/UI/CommonWindow/SortWindow/SkillSearchSort/WB_ElementCategory.WB_ElementCategory_C`, a kind of `UserWidget`.

```lua
Init()
SetAnimState(InNewState: E_CATEGORY_UI_STATE)
GetAnimState() -> UIState: E_CATEGORY_UI_STATE
OpenWindow(InFrameInType: E_CATEGORY_FRAMEIN_TYPE, IsSkipAnim: boolean)
CloseWindow(IsSkipAnim: boolean)
PlaySlideAnim(InSlideDirection: E_CATEGORY_CURSOR_MOVE_DIRECTION)
SetWidgetPos(InPosition: Vector2D)
GetCategoryCursor() -> CursorIndex: integer
SetCategoryCursor(InCursorIdx: integer)
SetBtnHelpDispMode(IsGamePad: boolean)
```

### WB_SkillSearchSort_C

Looking for a demon by its skills.

`/Game/Blueprints/UI/CommonWindow/SortWindow/SkillSearchSort/WB_SkillSearchSort.WB_SkillSearchSort_C`, a kind of `UserWidget`.

```lua
Init()
GetCategoryWidget() -> CategoryWidget: WB_ElementCategory_C
GetSortWindowWidget() -> SortWindowWidget: WB_SortWindow2_C
```

### BPI_SortWindowCtrl2_C

Answered by `BP_SortWindowCtrl2`.

`/Game/Blueprints/UI/CommonWindow/SortWindow/SortWindow2/BPI_SortWindowCtrl2.BPI_SortWindowCtrl2_C`, a kind of `Interface`.

```lua
BPI_OpenWindow(InSortScene: E_SORT_WINDOW_SORT_TYPE, InPosType: E_SORTWINDOW_POS_TYPE, IsSkipAnimation: boolean, IsAutoSetupCursor: boolean, IsAutoSetupDecideSlot: boolean)
BPI_CloseWindow(IsSkipAnimation: boolean)
BPI_SetDecideSlot(InListIndex: integer, IsSave_SortSetting: boolean, IsSave_SortOrder: boolean, IsPlaySE: boolean)
BPI_GetListNum() -> ListNum: integer
BPI_GetScrollOffset() -> ScrollOffset: integer
BPI_GetAnimState() -> AnimState: E_SORTWINDOW_ANIM_STATE
BPI_GetCursor() -> ListIndex: integer
BPI_SetCursorAndOffsetIdx(InListIndex: integer, InScrollOffset: integer, IsInitSetting: boolean, IsPlaySE: boolean)
BPI_SetCursorAndOffsetPattern(InListIndex: integer, InScrollOffsetPattern: E_SORTWINDOW_SCROLL_OFFSET_PATTERN, IsInitSetting: boolean, IsPlaySE: boolean)
BPI_MoveCursor_Up(IsPlaySE: boolean)
BPI_MoveCursor_Down(IsPlaySE: boolean)
BPI_Page_UP(IsPlaySE: boolean)
BPI_Page_Down(IsPlaySE: boolean)
BPI_MoveCursor_Top(IsPlaySE: boolean)
BPI_MoveCursor_Bottom(IsPlaySE: boolean)
BPI_GetDecideSlot() -> ListIndex: integer
BPI_HideDecideSlot()
BPI_GetAppliedSetting(InSortScene: E_SORT_WINDOW_SORT_TYPE) -> AppliedSetting: integer, AppliedOrder: E_SORT_WINDOW_SORT_ORDER
BPI_SetScrollOffsetPattern(InOffssetPattern: E_SORTWINDOW_SCROLL_OFFSET_PATTERN) -> ScrollOffset: integer
BPI_CheckMouseWheel(IsPlaySE: boolean)
BPI_IsEnableMouseWheel() -> IsEnable: boolean
BPI_ScrollList(InScrollNum: integer, IsPlaySE: boolean)
BPI_SetMouseHitVisibility(EnableMouseHit: boolean)
```

### BP_SortWindowCtrl2_C

The order of a list. It also has the functions of [`SortWindowBase`](../classes/SortWindowBase.md).

`/Game/Blueprints/UI/CommonWindow/SortWindow/SortWindow2/BP_SortWindowCtrl2.BP_SortWindowCtrl2_C`, a kind of `SortWindowBase`.

```lua
Init()
OpenSortWindow(InSortScene: E_SORT_WINDOW_SORT_TYPE, InPosType: E_SORTWINDOW_POS_TYPE, IsSkipAnimaiton: boolean, IsAutoSetupCursorPos: boolean, IsAutoSetupDecideSlot: boolean)
CloseSortWindow(IsSkipAnimation: boolean)
End()
ResetParam()
UpdateScrollBarRate()
UpdateWidgetInfo(IsUpdateText: boolean, IsUpdateScrollBar: boolean, IsUpdateCursorSlot: boolean, IsUpdateDecideSlot: boolean)
UpdateHelpMessage()
UpdateBtnHelp(IsInitSetting: boolean)
ClampCursorAndOffset(InCursor: integer, InOffset: integer) -> ClampCursor: integer, ClampOffset: integer
SetScrollOffsetPattern(InOffsetPattern: E_SORTWINDOW_SCROLL_OFFSET_PATTERN)
GetSlotDrawNum() -> SlotNum: integer
SetCursorAndOffsetIdx(InListIndex: integer, InScrollOffset: integer, IsInitSetting: boolean, IsPlaySE: boolean)
SetCursorAndOffsetPattern(InListIndex: integer, InScrollOffsetPattern: E_SORTWINDOW_SCROLL_OFFSET_PATTERN, IsInitSetting: boolean, IsPlaySE: boolean)
CursorMove_Up(IsPlaySE: boolean)
CursorMove_Down(IsPlaySE: boolean)
CursorMove_Top(IsPlaySE: boolean)
CursorMove_Bottom(IsPlaySE: boolean)
Page_Up(IsPlaySE: boolean)
Page_Down(IsPlaySE: boolean)
SetDecideSlot(InListIndex: integer, IsSaveSortSetting: boolean, IsSaveSortOrder: boolean, IsPlaySE: boolean)
HideDecideSlot()
GetDispMaxOffset() -> SlotNum: integer
BindMouseInputEvent()
UnbindMouseInputEvent()
CheckMouseWheel(IsPlaySE: boolean)
IsEnableMouseWheel() -> IsEnable: boolean
OnHoveredSlot_ByMouse(InSlotIdx: integer)
OnClickedSlot_ByMouse(InSlotIdx: integer)
OnMovedScrollBar_ByMouse(InScrollRate: number)
ScrollList(InScrollNum: integer, IsPlaySE: boolean)
SetMouseHitVisibility(EnableMouseHit: boolean)
```

### WB_SortWindow2_C

The order of a list.

`/Game/Blueprints/UI/CommonWindow/SortWindow/SortWindow2/WB_SortWindow2.WB_SortWindow2_C`, a kind of `UserWidget`.

```lua
Update_SsParts()
SetSlotListInfo(InListInfo: list of text) -> InListInfo: list of text
SetPosType(InPosType: E_SORTWINDOW_POS_TYPE)
SetAnimState(InAinmState: E_SORTWINDOW_ANIM_STATE)
SetAnimState_SlotOnly(InAinmState: E_SORTWINDOW_ANIM_STATE)
GetAnimState() -> AinmState: E_SORTWINDOW_ANIM_STATE
GetCursorIdx() -> CursorIdx: integer
SetCursorIdx(InSlotIdx: integer)
CursorMove_Up()
CursorMove_Down()
CursorMove_Top()
CursorMove_Bottom()
SetScrollBarRate(InScrollRate: number)
SetScrollBarVisibility(IsVisibleScrollBar: boolean)
Tick_Base()
Tick_In()
Tick_Out()
SetAppliedSlotIdx(InSlotIdx: integer)
GetAppliedSlotIdx() -> AppliedSlotIdx: integer
GetSlotMaxNum() -> SlotMaxNum: integer
CheckCursorPosAndSkipListIn()
GetElementCategoryPos() -> OutVec: Vector2D
BindMouseInputEvent()
UnbindMouseInputEvent()
OnHoveredSlot_ByMouse(SlotIdx: integer)
OnClickedSlot_ByMouse(SlotIdx: integer)
OnMovedScrollBar_ByMouse(ScrollRate: number)
IsEnableMouseWheel() -> IsEnableScroll: boolean
SetMouseHitVisibility(EnableMouseHit: boolean)
```

### WB_SortWindow_Slot2_C

The order of a list.

`/Game/Blueprints/UI/CommonWindow/SortWindow/SortWindow2/WB_SortWindow_Slot2.WB_SortWindow_Slot2_C`, a kind of `UserWidget`.

```lua
Init()
PlayAnim_Setup()
PlayAnim_In()
PlayAnim_Loop()
PlayAnim_Out()
UpdateSlotAnim()
UpdateCursorAnim()
SetTextInfo(InItemText: text) -> InItemText: text
SetCursorState(OnCursor: boolean)
GetSlotAssignAnim() -> AnimationName: name, IsPlaying: boolean
SetAppliedState(IsApplied: boolean)
GetCursorState() -> OnCursor: boolean
GetAppliedState() -> IsApplied: boolean
SetAnimPlayRate(InAnimPlayRate: number)
SetMouseHitVisibility(EnableMouseHit: boolean)
```

### WB_SortWindow_SlotList2_C

The order of a list.

`/Game/Blueprints/UI/CommonWindow/SortWindow/SortWindow2/WB_SortWindow_SlotList2.WB_SortWindow_SlotList2_C`, a kind of `UserWidget`.

```lua
Init()
SetSlotListInfo(InListInfo: list of text) -> InListInfo: list of text
GetCursorIdx() -> CursorIdx: integer
SetCursorIdx(InSlotIdx: integer)
SetAnimState(InState: E_SORTWINDOW_ANIM_STATE)
Tick_Base()
Tick_FrameIn()
Tick_FrameOut()
CursorMove_Up()
GetSlotMaxNum() -> SlotMaxNum: integer
CursorMove_Down()
CursorMove_Top()
CursorMove_Bottom()
CheckCursorPosAndSkipListIn()
GetAnimState() -> AinmState: E_SORTWINDOW_ANIM_STATE
SetAppliedSlotIdx(InSlotIdx: integer)
GetAppliedSlotIdx() -> AppliedSlotIdx: integer
SetAnimPlayRate(InAnimPlayRate: number)
BindMouseInputEvent()
OnHoveredMouse(SlotIdx: integer)
OnClickedMouse(SlotIdx: integer)
UnBindMouseInputEvent()
SetMouseHitVisibility(EnableMouseHit: boolean)
```

### BPI_TransportListCtrl2_C

Answered by `BP_TransportListCtrl2`.

`/Game/Blueprints/UI/CommonWindow/SortWindow/TransportList2/BPI_TransportListCtrl2.BPI_TransportListCtrl2_C`, a kind of `Interface`.

```lua
BPI_OpenWindow(InSlotInfo: list of RyuketsuFTList_st, InHeaderType: E_TRANSPORT_LIST_HEADER_TYPE, InSkipAnim: boolean)
BPI_CloseWindow(IsSkipAnim: boolean)
BPI_GetScrollOffset() -> ScrollOffset: integer
BPI_GetAnimState() -> AnimState: E_SORTWINDOW_ANIM_STATE
BPI_SetDecideSlot(InListIndex: integer, IsPlaySE: boolean)
BPI_GetDecideSlot() -> ListIndex: integer
BPI_HideDecideSlot()
BPI_GetCursor() -> ListIndex: integer
BPI_SetCursorAndOffsetIdx(InLIstIndex: integer, InScrollOffset: integer, IsInitSetting: boolean, IsPlaySE: boolean)
BPI_SetCursorAndOffsetPattern(InLIstIndex: integer, InScrollOffsetPattern: E_SORTWINDOW_SCROLL_OFFSET_PATTERN, IsInitSetting: boolean, IsPlaySE: boolean)
BPI_MoveCursor_Up(IsPlaySE: boolean)
BPI_MoveCursor_Down(IsPlaySE: boolean)
BPI_Page_UP(IsPlaySE: boolean)
BPI_Page_Down(IsPlaySE: boolean)
BPI_MoveCursor_Top(IsPlaySE: boolean)
BPI_MoveCursor_Bottom(IsPlaySE: boolean)
BPI_SetScrollOffsetPattern(InOffssetPattern: E_SORTWINDOW_SCROLL_OFFSET_PATTERN) -> ScrollOffset: integer
BPI_CHeckMouseWheel(IsPlaySE: boolean)
BPI_IsEnableMouseWheel() -> IsEnable: boolean
BPI_GetMouseEventActor() -> OutActor: BP_TransportListMouseEvent_C
```

### BP_TransportListCtrl2_C

The places a Leyline Fount leads to. It also has the functions of [`TransportListCtrlBase`](../classes/TransportListCtrlBase.md).

`/Game/Blueprints/UI/CommonWindow/SortWindow/TransportList2/BP_TransportListCtrl2.BP_TransportListCtrl2_C`, a kind of `TransportListCtrlBase`.

```lua
Init()
End()
ResetParam()
OpenTransportList(inListInfo: list of RyuketsuFTList_st, InHeaderType: E_TRANSPORT_LIST_HEADER_TYPE, IsSkipAnim: boolean)
UpdateScrollBarRate()
UpdateWidgetInfo(IsUpdateTextAndActiveSlot: boolean, IsUpdateScrollBar: boolean, IsUpdateCursorSlot: boolean, IsUpdateDecideSlot: boolean, IsUpdateAnim: boolean)
GetSlotDrawNum() -> SlotNum: integer
GetClampCursorAndOffset(In_Cursor: integer, In_Offset: integer) -> ClampCursor: integer, ClampOffset: integer
CloseTransportList(IsSkipAnim: boolean)
SetCursorAndOffsetIdx(InListIndex: integer, InScrollOffset: integer, IsInitSetting: boolean, IsPlaySE: boolean)
SetCursorAndOffsetPattern(InListIndex: integer, InScrollOffsetPattern: E_SORTWINDOW_SCROLL_OFFSET_PATTERN, IsInitSetting: boolean, IsPlaySE: boolean)
SetScrollOffsetPattern(InOffsetPattern: E_SORTWINDOW_SCROLL_OFFSET_PATTERN)
CursorMove_Up(IsPlaySE: boolean)
CursorMove_Down(IsPlaySE: boolean)
CursorMove_Top(IsPlaySE: boolean)
CursorMove_Bottom(IsPlaySE: boolean)
Page_Up(IsPlaySE: boolean)
Page_Down(IsPlaySE: boolean)
SetDecideSlot(InListIndex: integer, IsPlaySE: boolean)
BindMouseInputEvent()
HideDecideSlot()
UnbindMouseInputEvent()
CheckMouseWheel(IsPlaySE: boolean)
IsEnableMouseWheel() -> IsEnable: boolean
OnHoveredSlot_ByMouse(InSlotIdx: integer)
OnClickedSlot_ByMouse(InSlotIdx: integer)
OnDraggedScrollBar_ByMouse(InScrollRate: number)
```

### WB_TransportList2_C

The places a Leyline Fount leads to.

`/Game/Blueprints/UI/CommonWindow/SortWindow/TransportList2/WB_TransportList2.WB_TransportList2_C`, a kind of `UserWidget`.

```lua
Init()
GetSlotMaxNum() -> SlotMaxNum: integer
GetAnimState() -> AinmState: E_SORTWINDOW_ANIM_STATE
SetAnimState(InState: E_SORTWINDOW_ANIM_STATE)
Tick_Base()
Tick_In()
Tick_Out()
SetSlotListInfo(InListInfo2: list of TransportLocationSlotInfo, IsUpdateAnim: boolean) -> InListInfo2: list of TransportLocationSlotInfo
SetHeaderType(InHeaderType: E_TRANSPORT_LIST_HEADER_TYPE)
GetCursorIdx() -> CursorIdx: integer
SetCursorIdx(InSlotIdx: integer, IsUpdateAnim: boolean)
CursorMove_Up()
CursorMove_Down()
CursorMove_Top()
CursorMove_Bottom()
CheckCursorPosAndSkipListIn()
SetScrollBarRate(InScrollRate: number)
SetScrollBarVisibility(IsVisibleScrollBar: boolean)
SetAppliedSlotIdx(InSlotIdx: integer, IsUpdateAnim: boolean)
BindMouseInputEvent()
GetAppliedSlotIdx() -> CursorIdx: integer
UnbindMouseInputEvent()
OnHoveredSlot_ByMouse(InSlotIdx: integer)
OnClickedSlot_ByMouse(InSlotIdx: integer)
OnDraggedScrollBar_ByMouse(InScrollRate: number)
IsEnableMouseWheel() -> IsEnableScroll: boolean
```

### WB_Transport_LocationSlot2_C

The places a Leyline Fount leads to.

`/Game/Blueprints/UI/CommonWindow/SortWindow/TransportList2/WB_Transport_LocationSlot2.WB_Transport_LocationSlot2_C`, a kind of `UserWidget`.

```lua
Init()
UpdateSlotAnim()
UpdateCursorAnim()
PlayAnim_Setup()
PlayAnim_In()
PlayAnim_Loop()
PlayAnim_Out()
SetTextInfo(InText: text)
SetSlotState_IsActive(IsActiveSlot: boolean, UpdateAnim: boolean)
SetSlotState_IsApplied(IsAppliedSlot: boolean, UpdateAnim: boolean)
SetCursorState(OnCursor: boolean, UpdateAnim: boolean)
GetSlotAssignAnim() -> AnimationName: name, IsPlaying: boolean
GetCursorState() -> OnCursor: boolean
GetSlotState() -> IsActive: boolean, IsApplied: boolean
SetAnimPlayRate(InAnimPlayRate: number)
```

### WB_Transport_LocationSlotList2_C

The places a Leyline Fount leads to.

`/Game/Blueprints/UI/CommonWindow/SortWindow/TransportList2/WB_Transport_LocationSlotList2.WB_Transport_LocationSlotList2_C`, a kind of `UserWidget`.

```lua
Init()
SetSlotListInfo(InListInfo3: list of TransportLocationSlotInfo, IsUpdateAnim: boolean) -> InListInfo3: list of TransportLocationSlotInfo
GetCursorIdx() -> CursorIdx: integer
SetCursorIdx(InSlotIdx: integer, IsUpdateAnim: boolean)
SetAnimState(InState: E_SORTWINDOW_ANIM_STATE)
Tick_Base()
Tick_FrameIn()
Tick_FrameOut()
CursorMove_Up()
GetSlotMaxNum() -> SlotMaxNum: integer
CursorMove_Down()
CursorMove_Top()
CursorMove_Bottom()
CheckCursorPosAndSkipListIn()
GetAnimState() -> AinmState: E_SORTWINDOW_ANIM_STATE
SetAppliedSlotIdx(InSlotIdx: integer, IsUpdateAnim: boolean)
GetAppliedSlotIdx() -> AppliedSlotIdx: integer
SetAnimPlayRate(InAnimPlayRate: number)
BindMouseInputEvent()
UnbindMouseInputEvent()
OnHoveredMouse(InSlotIdx: integer)
OnClickedMouse(InSlotIdx: integer)
```

### BPI_TutorialWindowCtrl2_C

Answered by `BP_TutorialWindowCtrl2`.

`/Game/Blueprints/UI/CommonWindow/TutorialWindow/TutorialWindow2/BPI_TutorialWindowCtrl2.BPI_TutorialWindowCtrl2_C`, a kind of `Interface`.

```lua
BPI_OpenWIndow(InWidgetPrio: E_WIDGET_PRIO, IsPlaySE: boolean, IsSkipAnimation: boolean, IsDrawBlackCurtain: boolean, IsEscClose: boolean)
BPI_CloseWindow(IsPlaySE: boolean, IsSkipAnimation: boolean)
BPI_SetTextJustification(InJustification: ETextJustify)
BPI_CheckInputAndUpdateScroll(IsPlaySE: boolean)
BPI_GetScrollState() -> IsRequiredScroll: boolean, ScrollPosRate: number
BPI_SetScrollOffset(InScrollOffset: integer, IsPlaySE: boolean)
BPI_Scroll_Up(IsPlaySE: boolean)
BPI_Scroll_Down(IsPlaySE: boolean)
BPI_Page_Up(IsPlaySE: boolean)
BPI_Page_Down(IsPlaySE: boolean)
BPI_SetTitle_byID(InMessageAsset: ScriptMessageAsset, InMessageID: integer)
BPI_SetTitle_byLabel(InMessageAsset: ScriptMessageAsset, InMessageLabel: name)
BPI_SetMainText_byID(InMessageAsset: ScriptMessageAsset, InMessageID: integer)
BPI_SetMainText_byLabel(InMessageAsset: ScriptMessageAsset, InMessageLabel: name)
BPI_SetText_ReleasedKamui(IsOpenedByEvent: boolean, InEventMsgLabel: name, InOpenedKamuiID: list of integer)
BPI_SetText_AmuletMsg(InAmuletType: E_AmuletTutorial_MsgType)
BPI_SetText_MimanReward()
BPI_SetText_IconHelp()
BPI_SetText_ApplyDLC(InContentsMsgLabel: list of name)
BPI_SetText_InvalidDLC(InContentsMsgLabel: list of name)
BPI_SetText_BenefitItem(InTitleLabel: name, InItemMsgList: BenefitItemMsgDataList)
BPI_SetText_BenefitDevil(InTitleLabel: name, InDevilMsgList: BenefitDevilMsgDataList)
BPI_SetText_byEnum(InEnumPattern: E_TUTORIAL_WINDOW_MESSAGE_TYPE)
BPI_GetAnimState() -> AnimState: E_TutorialWindow_WidgetState
BPI_Move_Top(IsPlaySE: boolean)
BPI_Move_Bottom(IsPlaySE: boolean)
BPI_IsClickedByMouse() -> IsClicked: boolean
```

### BP_TutorialWindowCtrl2_C

A tutorial with its picture.

`/Game/Blueprints/UI/CommonWindow/TutorialWindow/TutorialWindow2/BP_TutorialWindowCtrl2.BP_TutorialWindowCtrl2_C`, a kind of `Actor`.

```lua
OnChangePlatformSetting()
OpenWindow(InWidgetPrio: E_WIDGET_PRIO, IsPlaySE: boolean, IsSkipAnimation: boolean, IsDrawBlacCurtain: boolean, IsEscCloseIcon: boolean)
CloseWindow(IsPlaySE: boolean, IsSkipAnimation: boolean)
SetTextJustification(InJustification: ETextJustify)
RemoveWidget()
SetScrollOffset(InScrollOffset: integer, IsPlaySE: boolean)
Scroll_Up(IsPlaySE: boolean)
Scroll_Down(IsPlaySE: boolean)
Page_Up(IsPlaySE: boolean)
Page_Down(IsPlaySE: boolean)
SetTitleText_byID(InMessageAsset: ScriptMessageAsset, InMessageID: integer) -> InMessageAsset: ScriptMessageAsset
SetTitleText_byLabel(InMessageAsset: ScriptMessageAsset, InMessageLabel: name) -> InMessageAsset: ScriptMessageAsset
SetMainText_byID(InMessageAsset: ScriptMessageAsset, InMessageID: integer) -> InMessageAsset: ScriptMessageAsset
SetMainText_byLabel(InMessageAsset: ScriptMessageAsset, InMessageLabel: name) -> InMessageAsset: ScriptMessageAsset
SetText_ReleasedKamui(IsOpenedByEvent: boolean, InEventMsgLabel: name, InOpenedKamuiID: list of integer) -> InOpenedKamuiID: list of integer
SetText_MimanReward()
SetText_AmuletMsg(InAmuletType: E_AmuletTutorial_MsgType)
SetText_ApplyDLC(InContentsMsgLabel: list of name) -> InContentsMsgLabel: list of name
SetText_InvalidDLC(InContentsMsgLabel: list of name) -> InContentsMsgLabel: list of name
SetText_byEnum(InEnumPattern: E_TUTORIAL_WINDOW_MESSAGE_TYPE)
Move_Top(IsPlaySE: boolean)
Move_Bottom(IsPlaySE: boolean)
CheckInputAndUpdateScroll(IsPlaySE: boolean)
OnDraggedScrollBar_ByMouse(InScrollRate: number)
SetText_BenefitItem(InTitleLabel: name, InItemMsgList: BenefitItemMsgDataList) -> InItemMsgList: BenefitItemMsgDataList
SetText_BenefitDevil(InTitleLabel: name, InDevilMsgList: BenefitDevilMsgDataList) -> InDevilMsgList: BenefitDevilMsgDataList
SetText_IconHelp()
TickUpdateBtnIcon()
```

### WB_TutorialWindow2_C

A tutorial with its picture.

`/Game/Blueprints/UI/CommonWindow/TutorialWindow/TutorialWindow2/WB_TutorialWindow2.WB_TutorialWindow2_C`, a kind of `UserWidget`.

```lua
Init()
GetAnimState() -> AnimState: E_TutorialWindow_WidgetState
SetAnimState(InState: E_TutorialWindow_WidgetState)
Tick_Base()
Tick_FrameIn()
Tick_FrameOut()
GetScrollState() -> IsRequiredScroll: boolean, ScrollPosRate: number, ScrollOffset: integer
GetMaxScrollOffset() -> MaxOffset: integer
SetScrollOffset(InScrollOffset: integer) -> IsScrolled: boolean
Scroll_Up() -> IsScrolled: boolean
Scroll_Down() -> IsScrolled: boolean
Page_Up() -> IsScrolled: boolean
Page_Down() -> IsScrolled: boolean
SetTitle_byID(InMessageAsset: ScriptMessageAsset, InMessageID: integer)
SetTitle_byLabel(InMessageAsset: ScriptMessageAsset, InMessageLabel: name)
SetJustification(InJustification: ETextJustify)
SetMainText_byID(InMessageAsset: ScriptMessageAsset, InMessageID: integer)
SetMainText_byLabel(InMessageAsset: ScriptMessageAsset, InMessageLabel: name)
SetText_ReleasedKamui(IsOpenedByEvent: boolean, InEventMsgLabel: name, InOpenedKamuiID: list of integer) -> InOpenedKamuiID: list of integer
SetText_MimanReward()
SetText_AmuletMsg(InAmuletType: E_AmuletTutorial_MsgType)
SetText_IconHelp()
SetText_ApplyDLC(InContentsMsgLabel: list of name) -> InContentsMsgLabel: list of name
SetVisibility_BlackCurtain(IsVivible: boolean)
SetText_InvalidDLC(InContentsMsgLabel: list of name) -> InContentsMsgLabel: list of name
SetText_byEnum(InEnumPattern: E_TUTORIAL_WINDOW_MESSAGE_TYPE)
Move_Top() -> IsScrolled: boolean
Move_Bottom() -> IsScrolled: boolean
IsEnableMouseWheel() -> IsEnableScroll: boolean
OnMovedScrollBar_ByMouse(InScrollRate: number)
SetBtnHelpMode(IsGamePad: boolean)
UpdateBtnHelpInfo()
SetText_BenefitItem(InTitleLabel: name, InItemMsgList: BenefitItemMsgDataList) -> InItemMsgList: BenefitItemMsgDataList
SetText_BenefitDevil(InTitleLabel: name, InDevilMsgList: BenefitDevilMsgDataList) -> InDevilMsgList: BenefitDevilMsgDataList
SetCloseIconType(IsEscClose: boolean)
ReloadMainText()
ReloadKeyboardHelpText()
```

### WB_CommonWindow_C

The small window with a button, such as *Talk*.

`/Game/Blueprints/UI/CommonWindow/WB_CommonWindow.WB_CommonWindow_C`, a kind of `UserWidget`.

```lua
ActionWindowOut()
ActionWindowIn()
SetActionWindowTextByLabel(InScriptMessageAsset: ScriptMessageAsset, InLabel: name)
ActionWindowOn()
ActionWindowOff()
SetActionWindowTextByIndex(InScriptMessageAsset: ScriptMessageAsset, InIndex: integer)
SetIcon(InIndex: integer, InActionMap: E_BTN_HELP_MAPPING_KEY_TYPE)
SetIconColor(InColorType: integer)
IsActionWindowActive() -> OutParam: boolean
SetIconDispMode(InMode: boolean)
CalcTranslation() -> OutVec: Vector2D
CalcIconPosition() -> OutVec: Vector2D
```
