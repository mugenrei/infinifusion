# Blueprints: UI / Camp

The pages of the player's menu. `BP_...Ctrl` runs one, `WB_...` draws it.

How to call or watch them is under [the game's classes](../classes.md).

### BPI_CampHelpCtrl_C

Answered by `BP_CampHelpCtrl`.

`/Game/Blueprints/UI/Camp/Help/BPI_CampHelpCtrl.BPI_CampHelpCtrl_C`, a kind of `Interface`.

```lua
ICampHelpCreate(InPrio: E_WIDGET_PRIO)
ICampHelpProc() -> OutFinished: boolean
ICampHelpGetListFadeOut() -> OutFlag: boolean
ICampHelpRemove()
```

### BP_CampHelpCtrl_C

The tutorials. It also has the functions of [`CampHelpCtrlBase`](../classes/CampHelpCtrlBase.md).

`/Game/Blueprints/UI/Camp/Help/BP_CampHelpCtrl.BP_CampHelpCtrl_C`, a kind of `CampHelpCtrlBase`.

```lua
RestartCampHelp()
StartCampHelp()
CreateWidget()
InitializeListAnimation(InStartCursorAnimation: boolean, InCursorLoop: boolean, InDarkMaskOn: boolean)
CalcGstatus()
ChangeGstatusParam(InParam: E_CAMPHELPCTRL_GSTATUS, InMainFlag: boolean)
Gstatus_Init()
CheckScrollBar()
Calc Scroll Bar Rate()
Gstatus_End()
padcheck()
Gstatus_MoveCursor()
Gstatus_Tutorial()
HelpTitleOn()
HelpTitleOff()
Gstatus_FadeOut()
MovingCursorCheck()
MovingHelpTypeCursorCheck()
ResetMouseParameter()
IsHelpListRectArea() -> OutParam: boolean
Help Category Window Clicked(MouseEventType: E_CATEGORYWINDOW_MOUSE_EVENT_TYPE, SelectCategoryIcon: integer)
ResetCategoryParameter()
SetButtonHelp(InActive: boolean)
SetHelpMessage(InNeedHelpText: boolean)
```

### WB_CampHelpList_C

The tutorials.

`/Game/Blueprints/UI/Camp/Help/WB_CampHelpList.WB_CampHelpList_C`, a kind of `UserWidget`.

```lua
DispOn()
DispOff()
IsAnimationEnd() -> OutParam: boolean
SetHelpCursorAnimation(InType: integer, InAnimeType: integer, InCursorOn: boolean, InCursorLoop: boolean, InNewIcon: boolean)
ResetMouseFlag()
SetHelpCursorAnimationUseAnimeType(InType: integer)
SetHelpSelectCursorAnimation()
SetIcon()
ResetIcon()
SetHelpNameFontColor(InUseHelp: integer)
SetHelpName(InCategoryId: integer, InHelpTextId: integer)
SetHelpPanel(InCategoryId: integer, InHelpId: integer, InUseHelpNo: integer, InDispOnFlag: boolean)
IsItClicked() -> OutClicked: boolean
IsItHovered() -> OutHovered: boolean
EnableMouseFocus()
DisableMouseFocus()
NewIconOn()
NewIconOff()
SynchronizedNewIcon(InFrame: number)
```

### WB_CampHelpWindow_C

The tutorials.

`/Game/Blueprints/UI/Camp/Help/WB_CampHelpWindow.WB_CampHelpWindow_C`, a kind of `UserWidget`.

```lua
CampHelpListOn()
CampHelpListOff()
SetInitPosition()
NoDataOn()
NoDataOff()
GetCampHelpList(InIndex: integer) -> OutCampHelpList: WB_CampHelpList_C
HelpScrollBarIn()
HelpScrollBarOut()
GetCategoryPosition() -> OutVec: Vector2D
SetPanelHelpName(InIndex: integer, InCategoryId: integer, InHelpId: integer)
SetPanelHelp(InIndex: integer, InCategoryId: integer, InHelpId: integer, InUseHelpNo: integer, InDispOnFlag: boolean)
PanelHelpOn(InIndex: integer)
PanelHelpOff(InIndex: integer)
HelpTitleOn()
HelpTitleOff()
SetPanelHelpNameColor(InIndex: integer, InUseHelpNo: integer)
SetScrollRate(InRate: number)
IsHelpListAnimationEnd() -> OutFinished: boolean
TopMenuPanelOn()
TopMenuPanelOff()
ResetMouseFlag()
GetMouseOnClicked() -> OutIndex: integer
GetMouseHovered() -> OutIndex: integer
EnableListMouseFocus()
DisableListMouseFocus()
GetScrollBarValue() -> OutValue: number
IsItAvobeScrollBar() -> OutParam: boolean
IsHelpListRectArea() -> OutParam: boolean
GetNewIconFrame() -> OutFrame: number
SetScrollNumber(InMaxNumber: integer, InDispNumber: integer)
```

### BPI_CampItemCtrl_C

Answered by `BP_CampItemCtrl`.

`/Game/Blueprints/UI/Camp/Item/BPI_CampItemCtrl.BPI_CampItemCtrl_C`, a kind of `Interface`.

```lua
ICampItemCreate(InPriority: E_WIDGET_PRIO)
ICampItemRemove()
ICampItemIsFinished() -> OutFinished: boolean
ICampItemProc() -> OutIsCanseled: boolean
ICampItemGetSelectedItemId() -> OutItemId: integer
IIsCampItemUseItemProc() -> OutUsed: boolean
ICampItemReselectItem(InType: integer) -> OutFinished: boolean
ICampItemRebuildItemList()
ICampItemGetReasonForCansel() -> OutParam: E_CAMPITEMLIST_CANSELTYPE
ICampItemGetItemNumber() -> OutNumber: integer
ICampItemGetListFadeOut() -> OutFlag: boolean
ICampItemSetListFadeOut()
ICampItemRestartItemList()
ICampItemSetItemHelp(InChangeAnimation: boolean) -> OutParam: boolean
ICampItemSetPartyNumber(InNumber: integer) -> OutParam: boolean
ICampItemSetItemSelectButtonHelp(InPartyNumber: integer, InInitialize: boolean) -> OutParam: boolean
ICampItemCalcReselectItem() -> OutFinished: boolean
ICampItemIsInSortMenu() -> OutSort: boolean
ICampItemALLOff() -> OutValue: boolean
ICampItemAllOn() -> OutValue: boolean
```

### BP_CampItemCtrl_C

Items. It also has the functions of [`CampItemCtrlBase`](../classes/CampItemCtrlBase.md).

`/Game/Blueprints/UI/Camp/Item/BP_CampItemCtrl.BP_CampItemCtrl_C`, a kind of `CampItemCtrlBase`.

```lua
CreateWidget()
StartCampItem()
InitializeItemListAnimation(InSelectCursorAnimation: boolean, InCursorLoop: boolean, InDarkMaskOn: boolean)
padcheck()
CalcGstatus()
ChangeGstatusParam(InParam: E_CAMPITEMCTRL_GSTATUS, InMain: boolean)
Gstatus_Init()
Gstatus_MoveCursor()
Gstatus_TargetSelect()
Gstatus_CalcItem()
Gstatus_End()
SetItemHelpMessage(InChangeAnimation: boolean)
ItemTitleOn()
ItemTitleOff()
CheckScrollBar()
CalcScrollBarRate()
Gstatus_CalcSortItem()
Gstatus_SortSelect()
Gstatus_Sort()
Gstatus_CampItemMessage()
Gstatus_WaitCampItemMessage()
Gstatus_PillarMessage()
Gstatus_SelectPillar()
MovingCursorCheck()
Gstatus_FadeOut()
SetNoItemHelpMessage()
InitializeSortParameter()
InitializeSortPosition(InType: integer)
SelectPillarDialog()
RestartSelectedItemList()
MovingSortCursorCheck(InItemType: integer)
MovingItemTypeCursorCheck()
UpdateMW_AutoWait()
UpdateMW_FastState() -> OnFast: boolean
CheckItemSelectButtonHelp(InInitialize: boolean)
CreateReselectItem(InItemType: integer) -> OutFinished: boolean
CalcReselectItem() -> OutFinished: boolean
IsItemListRectArea() -> OutParam: boolean
GetSortMouseParameter(MouseEventType: E_SORTWINDOW_MOUSE_EVENT_TYPE, SelectListIdx: integer, SelectSlotIdx: integer, ListDrawOffset: integer)
LockSortMouse()
UnlockSortMouse()
ItemCategoryWindowClicked(MouseEventType: E_CATEGORYWINDOW_MOUSE_EVENT_TYPE, SelectCategoryIcon: integer)
ResetCategoryParameter()
ResetMouseParameter()
IsMouseClickedByMsgProc() -> OutFinished: boolean
```

### WB_CampItemList_C

Items.

`/Game/Blueprints/UI/Camp/Item/WB_CampItemList.WB_CampItemList_C`, a kind of `UserWidget`.

```lua
SetItemName(InItemId: integer)
SetItemNumerator(InNumber: integer)
SetItemDenomibator(InDenominator: integer)
SetItemCursorAnimation(InType: integer, InAnimeType: integer, InCursorOn: boolean, InCursorLoop: boolean)
DispOn()
DispOff()
SetItemPanel(InItemId: integer, InNumerator: integer, InDenominator: integer, InUseItem: integer, InDispOnFlag: boolean)
SetNumberColor(InType: integer)
SetItemNameFontColor(InUseItem: integer)
DarkMaskOn()
DarkMaskOff()
GetUseItem() -> OutUseItem: integer
SetItemCursorAnimationUseAnimeType(InType: integer)
IsAnimationEnd() -> OutParam: boolean
SetItemSelectCursorAnimation()
ResetMouseFlag()
IsItClicked() -> OutClicked: boolean
IsItHovered() -> OutHovered: boolean
EnableMouseFocus()
DisableMouseFocus()
```

### WB_CampItemWindow_C

Items.

`/Game/Blueprints/UI/Camp/Item/WB_CampItemWindow.WB_CampItemWindow_C`, a kind of `UserWidget`.

```lua
CampItemListOn()
CampItemListOff()
SetPanelItemName(InIndex: integer, InItemId: integer)
GetCampItemList(InIndex: integer) -> OutCampItemList: WB_CampItemList_C
SetPanelItemNumerator(InIndex: integer, InNumerator: integer)
SetPanelItemDenominator(InIndex: integer, InDenominator: integer)
SetPanelItemCursorAnimation(InIndex: integer, InType: integer, InAnimeType: integer)
SetPanelItem(InIndex: integer, InItemId: integer, InNamerator: integer, InDenominator: integer, InUseItem: integer, InDispOnFlag: boolean)
PanelItemOn(InIndex: integer)
PanelItemOff(InIndex: integer)
PanelItemNoDataOn()
PanelItemNoDataOff()
SetCampItemListCursorAnimation(InAnimeType: integer)
SetCampItemListCursorPosition(InIndex: integer)
GetCategoryPosition() -> OutVector2D: Vector2D
SetInitPosition()
ItemTitleOn()
ItemTitleOff()
SetPanelItemNameColor(InIndex: integer, InUseItem: integer)
CampItemDarkMaskOn(InIndex: integer)
CampItemDarkMaskOff(InIndex: integer)
SetItemListAnimation()
IsFinishedItemListAnimation() -> OutFinished: boolean
ItemScrollBarIn()
ItemScrollBarOut()
SetScrollRate(InRate: number)
IsItemListAnimationEnd() -> OutParam: boolean
ResetMouseFlag()
GetMouseOnClicked() -> OutIndex: integer
GetMouseOnHovered() -> OutIndex: integer
EnableListMouseFocus()
DisableListMouseFocus()
GetScrollBarValue() -> OutValue: number
IsItemListArea() -> OutParam: boolean
SetScrollNumber(InMaxNumber: integer, InDispNumber: integer)
```

### BPI_UIMovieCtrl_C

Answered by `BP_UIMovieCtrlBase`.

`/Game/Blueprints/UI/Camp/Movies/BPI_UIMovieCtrl.BPI_UIMovieCtrl_C`, a kind of `Interface`.

```lua
Play(loop: boolean)
Stop()
IsPlaying() -> isPlaying: boolean
```

### BPI_CampQuestCtrl2_C

Answered by `BP_CampQuestCtrl2`.

`/Game/Blueprints/UI/Camp/Quest/NewQuest2/BPI_CampQuestCtrl2.BPI_CampQuestCtrl2_C`, a kind of `Interface`.

```lua
CampQuest_Open(InWidgetPrio: E_WIDGET_PRIO)
CampQuest_Close(SkipAnim: boolean)
CampQuest_Update()
CampQuest_LoadData()
CampQuest_GetState() -> CampQuestState: E_CampQuest_CtrlState
CampQuest_GetSubState() -> SubState: integer
CampQuest_AdvanceSubState()
CampQuest_IsExistNewIcon() -> ExistNewIcon: boolean
```

### BP_CampQuestCtrl2_C

Quests. It also has the functions of [`CampQuestWindowCtrlBase`](../classes/CampQuestWindowCtrlBase.md).

`/Game/Blueprints/UI/Camp/Quest/NewQuest2/BP_CampQuestCtrl2.BP_CampQuestCtrl2_C`, a kind of `CampQuestWindowCtrlBase`.

```lua
OpenMap()
Init()
End()
SetMainState(InState: E_CampQuest_CtrlState, OnlyStateChange: boolean)
Tick_Base()
SetupState_NotActive()
SetupState_FrameIn()
LoadData()
GetSlotDrawNum(InQuestCategory: E_MISSION_MAJOR_TYPE) -> SlotDrawNum: integer
GetDIspMaxOffset(InQuestCategory: E_MISSION_MAJOR_TYPE) -> DispMaxOffset: integer
GetLastSelectIdx(InQuestCategory: E_MISSION_MAJOR_TYPE) -> SlotDrawNum: integer
PadCheck_In()
PadCheck_Active()
PadCheck_ChangeTab_Out()
GetSelectQuestID() -> Quest ID: integer
UpdateWidgetInfo(IsSlotList: boolean, isQuestInfo: boolean)
CursorMove_UP()
CursorMove_Down()
CursorMove_Left()
CursorMove_Right()
PadCheck_Cursor()
Update Slot Icon Visible(UpdateGameData: boolean, UpdateWidgetVisible: boolean)
UpdateSlotScrollBarRate()
PadCheck_Tab(CheckSlotIcon: boolean, KeepSelectIndex: boolean)
SetupState_ChangeTab_In()
UpdateHelpMessage()
UpdateBtnHelp()
UpdateLastSelectIdx()
PadCheck_Map()
BindMouseInputEvent()
UnbindMouseInputEvent()
CheckMouseWheel()
OnHoveredMouseToSlot(InSlotIdx: integer)
OnMovedSlotListScrollBar_ByMouse(InScrollRate: number)
OnMovedSummaryScrollBar_ByMouse(InScrollRate: number)
OnCategoryWIndouMouseEvent(InMouseEventType: E_CATEGORYWINDOW_MOUSE_EVENT_TYPE, InSelectCategoryIcon: integer)
PadCheck_Purpose()
```

### WB_Quest2_C

Quests.

`/Game/Blueprints/UI/Camp/Quest/NewQuest2/WB_Quest2.WB_Quest2_C`, a kind of `UserWidget`.

```lua
Update_SsParts()
Play_FrameIn(SlotList: boolean, OtherParts: boolean)
Play_FrameOut(SlotList: boolean, OtherParts: boolean)
Play_Loop(SlotList: boolean, OtherParts: boolean)
Play_Setup(SlotList: boolean, OtherParts: boolean)
SetSlotListInfo(InListInfo: list of CampQuestListData) -> InListInfo: list of CampQuestListData
SetQuestInfo(InData: CampQuestListData) -> InData: CampQuestListData
SetNoneQuestInfo()
Update_RewardIcon(InQuestData: CampQuestListData)
GetScrollBarWidget() -> ScrollBar_Quest: WB_ScrollBar_C, ScrollBar_Summary: WB_ScrollBar_C
GetScrollBarPos() -> Pos_Quest: Vector2D, Pos_Summary: Vector2D
SetSlotScrollBarRate(InScrollRate: number)
SetSlotScrollBarVisibility(IsVisibleScrollBar: boolean)
SetNewIconState(InSlotIdx: integer, IsVisibleIcon: boolean)
SetUpdateIconState(InSlotIdx: integer, IsVisibleIcon: boolean)
GetCursorIndex() -> SlotIndex: integer
SetCursorIndex(InSlotIdx: integer)
CursorMove_Up()
CursorMove_Down()
CursorMove_Top()
CursorMove_Bottom()
SetSummaryScrollOffset(InScrollOffset: integer)
SummaryMove_Up()
SummaryMove_Down()
GetCategoryWIndowPos() -> Position: Vector2D
GetSlotMaxDraw() -> MaxDrawNum: integer
IsPlaying_INOUT() -> IsAnimPlaying: boolean
GetSummaryScrollState() -> IsScroll: boolean, ScrollRate: number, ScrollOffset: integer
Update_SummaryScrollBarAnim()
Tick_FrameIn(InDeltaTime: number)
SkipAnim_IfCursorOnNotListInSlot()
InitMouseWheelCanvas()
IsEnableMouseWheel() -> IsEnableScroll_L: boolean, IsEnableScroll_R: boolean
GetMaxSummaryScrollOffset() -> MaxOffset: integer
BindMouseInputEvent()
UnbindMouseInputEvent()
OnHoveredMouseToSlot(SlotIdx: integer)
OnMovedSlotListScrollBar_ByMouse(ScrollRate: number)
OnMovedSummaryScrollBar_ByMouse(ScrollRate: number)
```

### WB_QuestSlot2_C

Quests.

`/Game/Blueprints/UI/Camp/Quest/NewQuest2/WB_QuestSlot2.WB_QuestSlot2_C`, a kind of `UserWidget`.

```lua
Init()
PlayAnim_Setup()
PlayAnim_In()
PlayAnim_Loop()
PlayAnim_Out()
SetSlotInfo(InMsgID: integer, InQuestType: E_MISSION_TYPE, InQuestProgress: E_CAMP_QUEST_PROGRESS_STATE, IsNewIcon: boolean, IsUpdateIcon: boolean)
SetCursorState(OnCursor: boolean)
SetNewIconState(IsVisible: boolean)
SetUpdateIconState(IsVisible: boolean)
GetSlotAssignAnim() -> AnimationName: name, IsPlaying: boolean
GetNewIconAnimFrame() -> PlayFrame: number
GetUpdateIconAnimFrame() -> PlayFrame: number
SetIconAnimFrame(InAnimFrame: number, IsNewIcon: boolean, IsUpdateIcon: boolean)
UpdateColor()
UpdateCursorAnim()
GetSlotInfo() -> SlotInfo: ST_CampQuest_SlotInfo
GetCursorState() -> OnCursor: boolean
```

### WB_QuestSlotList2_C

Quests.

`/Game/Blueprints/UI/Camp/Quest/NewQuest2/WB_QuestSlotList2.WB_QuestSlotList2_C`, a kind of `UserWidget`.

```lua
Init()
SetSlotListInfo(InListInfo: list of CampQuestListData) -> InListInfo: list of CampQuestListData
GetCursorIndex() -> SlotIdx: integer
SetCursorIndex(InSlotIdx: integer)
CursorMove_Up()
CursorMove_Down()
CursorMove_Top()
CursorMove_Bottom()
SetAnimState(InState: E_CampQuest_SsAnimState, NotUpdateAnim: boolean)
Tick_Base()
Tick_FrameIn()
AlignIconAnimFrame()
Tick_FrameOut()
SetNewIconState(InSlotIdx: integer, IsVisibleIcon: boolean)
SetUpdateIconState(InSlotIdx: integer, IsVisibleIcon: boolean)
GetSlotDrawMax() -> MaxDrawNum: integer
GetSlotListAnimState() -> AnimState: E_CampQuest_SsAnimState
SkipAnim_IfCursorOnNotListInSlot()
BindMouseInputEvent()
UnbindMouseInputEvent()
OnHoveredMouse(OnHoveredSlot: integer)
```

### BPI_CampSkillCtrl_C

Answered by `BP_CampSkillCtrl`.

`/Game/Blueprints/UI/Camp/Skill/BPI_CampSkillCtrl.BPI_CampSkillCtrl_C`, a kind of `Interface`.

```lua
ICampSkillCreate(InPriority: E_WIDGET_PRIO)
ICampSkillRemove()
ICampSkillIsFinished() -> OutFinished: boolean
ICampSkillProc() -> OutIsCanseled: boolean
ICampSkillGetSelectedSkillId() -> OutSkillId: integer
IIsCampSkillUseSkillProc() -> OutUsed: boolean
ICampSkillReselectSkill(InType: integer)
ICampSkillRebuildSkillList()
ICampSkillGetReasonForCansel() -> OutParam: E_CAMPSKILLLIST_CANSELTYPE
ICampSkillGetSelectedNkmIndex() -> OutNkmIndex: integer
IIsCampSkillMoveCursor() -> OutMoved: boolean
ICampSkillCreateAnalyzeSkillList(InPriorty: E_WIDGET_PRIO, InDevilId: integer, InInitialize: boolean)
ICampSkillDeleteAnalyzeSkillList()
ICampSkillCreatePartySkillList(InPrio: E_WIDGET_PRIO, InNkmIndex: integer)
ICampSkillDeletePartySkillList()
ICampSkillCreateUtsusemiSkillList(InPrio: E_WIDGET_PRIO, InDevilId: integer)
ICampSkillDeleteUtsusemiSkillList()
ICampSkillUtsusemiProc() -> OutIsCanseled: boolean
ICampSkillCreateDevilBookSkillList(InPrio: E_WIDGET_PRIO, InDevilId: integer, InDevilBookType: integer)
ICampSkillDeleteDevilBookSkillList()
ICampSkillCreateFusionResultSkillList(InPrio: E_WIDGET_PRIO, InDevilId: integer, bInUnknown: boolean)
ICampSkillDeleteFusionResultSkillList()
ICampSkillUpdatePartySkillList(InPrio: E_WIDGET_PRIO, InNkmIndex: integer)
ICampSkillUpdateUtsusemiSkillList(InPrio: E_WIDGET_PRIO, InDevilId: integer)
ICampSkillUpdateAnalyzeSkillList(InPriorty: E_WIDGET_PRIO, InDevilId: integer)
ICampSkillGetListFadeOut() -> OutFlag: boolean
ICampSkillIsWaitPartyEnd() -> OutEnd: boolean
ICampSkillIsListAnimation() -> OutIsAnimation: boolean
ICampSkillSelectedUtsusemiSkillList()
ICampSkillCreateUtsusemiSkillListForCampOnly(InPrio: E_WIDGET_PRIO, InDevilId: integer)
ICampSkillUpdateUtsusemiSkillListForCampOnly(InPrio: E_WIDGET_PRIO, InDevilId: integer)
ICampSkillIsOpenStatus() -> CallStatusOpen: boolean
ICampSkillCreatePartyMagatsuhiSkillList(InPrio: E_WIDGET_PRIO, InNkmIndex: integer)
ICampSkillUpdatePartyMagatsuhiSkillList(InPrio: E_WIDGET_PRIO, InNkmIndex: integer)
ICampSkillCreateAnalyzeMagatsuhiSkillList(InPriority: E_WIDGET_PRIO, InDevilId: integer, InInitialize: boolean)
ICampSkillUpdateAnalyzeMagatsuhiSkillList(InPriority: E_WIDGET_PRIO, InDevilId: integer)
ICampSkillRestartSkillList()
ICampSkillUpdateDevilBookSkillList(InPrio: E_WIDGET_PRIO, InDevilId: integer, InDevilBookType: integer)
ICampSkillCreateDevilBookMagatsuhiSkillList(InPrio: E_WIDGET_PRIO, InDevilId: integer, InDevilBookType: integer)
ICampSkillUpdateDevilBookMagatsuhiSkillList(InPrio: E_WIDGET_PRIO, InDevilId: integer, InDevilBookType: integer)
ICampSkillUpdateFusionResultSkillList(InPrio: E_WIDGET_PRIO, InDevilId: integer, bInUnknown: boolean)
ICampSkillCreateFusionResultMagatsuhiSkillList(InPrio: E_WIDGET_PRIO, InDevilId: integer, bInUnknown: boolean)
ICampSkillUpdateFusionResultMagatsuhiSkillList(InPrio: E_WIDGET_PRIO, InDevilId: integer, bInUnknown: boolean)
ICampSkillIsClosedSortWindow() -> OutClosed: boolean
ICampSkillSetPartyNumber(InPartyNumber: integer) -> OutParam: boolean
ICampSkillSetSkillSelectButtonHelp(InNumber: integer, InInitialize: boolean) -> OutParam: boolean
ICampSkillIsInSortMenu() -> OutSort: boolean
```

### BP_CampSkillCtrl_C

Skills. It also has the functions of [`CampSkillCtrlBase`](../classes/CampSkillCtrlBase.md).

`/Game/Blueprints/UI/Camp/Skill/BP_CampSkillCtrl.BP_CampSkillCtrl_C`, a kind of `CampSkillCtrlBase`.

```lua
CreateWidget()
InitializeSkillListAnimation(InSelectCursorAnimation: boolean, InType: integer)
InitializeUseSkillListAnimation(InSelectCursorAnimation: boolean, InDarkMaskOn: boolean)
MagatsuhiGaugeFadeOut()
padcheck()
CalcGstatus()
ChangeGstatusParam(InParam: E_CAMPSKILLCTRL_GSTATUS, InMain: boolean)
SetSkillHelpMessage()
Gstattus_Init()
Gstatus_MoveCursor()
Gstatus_TargetSelect()
Gstatus_CalcSkill()
Gstatus_End()
RemoveWindow()
SetUtsusemiSkillHelpMessage()
CheckScrollBar()
CalcScrollBarRate()
Gstatus_CalcSortSkill()
Gstatus Sort Select()
Gstatus_Sort()
Gstatus_CampSkillMessage()
Gstatus_WaitCampSkillMessage()
MovingCursorCheck(InType: integer)
Gstatus_FadeOut()
SetNoSkillHelpMessage()
InitializeSortParameter()
RestartSelectedSkillList()
MovingSortCursorCheck()
UpdateMW_AutoWait()
UpdateMW_FastState() -> OnFast: boolean
CheckSkillSelectButtonHelp()
ReseteMouseParameter()
IsSkillListRectArea() -> OutParam: boolean
GetSortMouseParameter(MouseEventType: E_SORTWINDOW_MOUSE_EVENT_TYPE, SelectLstIdx: integer, SelectSlotIdx: integer, ListScrollOffset: integer)
LockSortMouse()
UnlockSortMouse()
```

### WB_CampSkillList_C

Skills.

`/Game/Blueprints/UI/Camp/Skill/WB_CampSkillList.WB_CampSkillList_C`, a kind of `UserWidget`.

```lua
SetSkillName(InSkillID: integer, InTekiselParam: integer)
SetSkillCost(InSkillCost: integer)
SetSkillCursorAnimation(InType: integer, InAnimeType: integer, InCursorOn: boolean)
DispOn()
DispOff()
SetSkillPanel(InSkillId: integer, InSkillCost: integer, InFaceIconId: integer, InUseSkill: integer, InTekiseiParam: integer, InUseType: integer, InDispOn: boolean)
DarkMaskOn()
DarkMaskOff()
SetNumberColor(InType: integer)
SetSkillNameFontColor(InUseSkill: integer)
GetUseSkill() -> OutUseSkill: integer
SetFaceIcon(InFaceIconId: integer)
SetFaceIconColor(InType: integer)
SetSkillCursorAnimationByAnimeType(InType: integer)
SetSkillSelectCursorAnimation()
IsAnimationEnd() -> OutParam: boolean
SetSkillPanelMagatsuhi(InSkillId: integer, InSkillCost: integer, InFaceIconId: integer, InUseSkill: integer, InTekiseiParam: integer, InUseType: integer, InDispOn: boolean)
SkillCostDispOff()
MagatsuhiDispOn(InCostOver: boolean)
MagatsuhiDispOff()
CalcMPDisp()
SetBlankPanel(InBlankType: integer, InFaceIconId: integer, InUseSkill: integer, InDispOn: boolean, InDispOnFaceIcon: boolean, InMagatsuhiDispOn: boolean)
SetBlankName(InBlankType: integer)
ResetMouseFlag()
IsItClicked() -> OutClicked: boolean
IsItHovered() -> RetHovered: boolean
EnableMouseFocus()
DisableMouseFocus()
SetSkillPanelUnique(InSkillId: integer, InSkillCost: integer, InFaceIconId: integer, InUseSkill: integer, InTekiseiParam: integer, InUseType: integer, InDispOn: boolean)
```

### WB_CampSkillWindow_C

Skills.

`/Game/Blueprints/UI/Camp/Skill/WB_CampSkillWindow.WB_CampSkillWindow_C`, a kind of `UserWidget`.

```lua
CampSkillListOn()
CampSkillListOff()
SetPanelSkillName(InIndex: integer, InSkillId: integer)
GetCampSkillList(InIndex: integer) -> OutList: WB_CampSkillList_C
SetPanelSkillCost(InIndex: integer, InCost: integer)
SetPanelSkillCursorAnimation(InIndex: integer, InType: integer, InAnimeType: integer)
SetPanelSkill(InIndex: integer, InSkillId: integer, InFaceIconId: integer, InCost: integer, InUseSkill: integer, InTekiseiParam: integer, InUseType: integer, InDispOn: boolean)
PanelSkillOn(InIndex: integer)
PanelSkillOff(InIndex: integer)
PanelSkillNoDataOn()
PanelSkillNoDataOff()
SetCampSkillListCursorPosition(InIndex: integer)
SetInitPosition()
SkillTitleOn()
SkillTitleOff()
SetPanelSkillNameColor(InIndex: integer, InUseSkill: integer)
CampSkillDarkMaskOn(InIndex: integer)
CampSkillDarkMaskOff(InIndex: integer)
SkillScrollBarIn()
SkillScrollBarOut()
SetSkillScrollRate(InRate: number)
SetFaceIconColor(InIndex: integer, InType: integer)
IsSkillListAnimationEnd() -> OutFinished: boolean
SetPanelMagatsuhi(InIndex: integer, InSkillId: integer, InFaceIconId: integer, InCost: integer, InUseSkill: integer, InTekiseiParam: integer, InUseType: integer, InDispOn: boolean)
IsMagatsuhiGaugeAnimationEnd() -> OutFinished: boolean
SetPanelBlank(InIndex: integer, InBlankType: integer, InFaceIconId: integer, InUseSkill: integer, InDispOn: boolean, InDispOnFaceIcon: boolean, InDispOnMagatsuhi: boolean)
Start Use Skill List Animation(InListAnimationFlag: boolean, InDarkMaskOn: boolean, InDisplayMax: integer)
CalcSkillListAnimation(InDeltaTime: number)
SetInitializeListAnimation(InStepCount: integer, InType: integer, InAmimeType: integer, InCursorOn: boolean)
StopListAnimation()
CalcSkillListAnimation_UseSkill()
SetUseSkillType(InIndex: integer, InUseType: integer)
ResetMouseFlag()
GetMouseOnClicked() -> OutIndex: integer
GetMouseHovered() -> OutIndex: integer
EnableListMouseFocus()
DisableListMouseFocus()
GetScrollBarValue() -> OutValue: number
IsItAvobeScrollBar() -> OutParam: boolean
IsSkillListRectArea() -> OutParam: boolean
SetPanelUnique(InIndex: integer, InSkillId: integer, InFaceIconId: integer, InCost: integer, InUseSkill: integer, InTekiseiParam: integer, InUseType: integer, InDispOn: boolean)
SetScrollNumber(InMaxNumber: integer, InDispNumber: integer)
```

### BPI_CampTopCtrl_C

Answered by `BP_CampTopCtrl`.

`/Game/Blueprints/UI/Camp/TopMenu/BPI_CampTopCtrl.BPI_CampTopCtrl_C`, a kind of `Interface`.

```lua
ICampTopCreate(InPrio: E_WIDGET_PRIO)
ICampTopRemove()
ICampTopIsFinished() -> OutFinished: boolean
ICampTopGetUsedPillar() -> OutParam: boolean
ICampTopSetUIMovieCtrl(UIMovieCtrl: Object)
ICampTopIsReturnTitle() -> OutReturnTitle: boolean
```

### BP_CampTopCtrl_C

The first page. It also has the functions of [`CampTopCtrlBase`](../classes/CampTopCtrlBase.md).

`/Game/Blueprints/UI/Camp/TopMenu/BP_CampTopCtrl.BP_CampTopCtrl_C`, a kind of `CampTopCtrlBase`.

```lua
EvtCreateCampResult()
TopMenuMouseOnClicked(InIndex: integer)
TopMenuMouseOnHovered(InIndex: integer)
SubMenuStopList()
InitializeSubMenuListIn(InStartTime: number)
TopMenuStopList()
InitializeTopMenuListIn()
BeginMouseEvent()
endOptionScreen()
startOptionScreen()
closeListBG()
EvtCreateCampSaveLoadCtrl()
SystemMenuMouseOnHovered(InIndex: integer)
SystemMenuMouseOnClicked(InIndex: integer)
ChangeGstatusParam(InParam: E_CAMPTOPCTRL_GSTATUS, InMain: boolean)
Gstatus_WaitLoad()
Gstatus_WaitEnd()
Gstatus_Party()
padcheck()
Gstatus_TopMenu()
ChangeCampHelpMessage(InHelpMessageNo: integer, InChangeAnime: boolean, InExecutionText: boolean)
CanCampStart() -> OutCando: boolean
IsLoadedCtrl() -> OutFinished: boolean
Gstatus_Item()
Gstatus_UseItem()
Gstatus_Skill()
Gstatus_UseSkill()
Gstatus_Quest()
Gstatus_Analyze()
Gstatus_System()
Gstatus_Utsusemi()
Gstatus_UtsusemiSkill()
changeSystemSubState(inState: E_CAMP_SYSTEM_STATE)
setSystemTickEnable(inEnable: boolean)
ChangeTopMeneSelectOn()
ChangeTopMenuSelectOff()
SetTopMenuNewIcon()
SetTopMenuColorType(InColorType: integer)
Gstatus_WaitPartyEnd()
SetWaitPartyEndParameter()
SubGstatus_TopMenuFadeOut() -> OutEnd: boolean
SetWaitAnalyzeEndParameter()
Gstatus_WaitAnalyzeEnd()
Gstatus_WaitUtsusemiEnd()
SetWaitUtsusemiParameter()
Gstatus_WaitQuestEnd()
Gstatus_ConfirmMission()
GSubstatus_ReturnTitle()
MovingCursorCheck(InType: integer)
Gstatus_SkillUserStatus()
InitializePartyProc()
ReturnCreatePartyProc()
ReturnUpdatePartyProc()
InitializeAnalyzeProc()
ReturnStatusCreateAnalyzeProc()
ReturnStatusUpdateAnalyzeProc()
InitializeUtsusemiProc()
CalcMainTitleOff()
CalcMainTitleOn()
RestartNewIcon()
CalcMenuBGOn()
CalcMenuBGOff()
SetTopMenuButtonHelp(InDirectPlay: boolean)
UpdatePartyPanelBySkillList()
IsInitializedOpenTopMenu() -> IsOpened: boolean
GSubstatus_Top()
GSubstatus_Load()
GSubstatus_Save()
SetTopMenuMouseMove(InIndex: integer)
IsTopMenuFocus() -> RetForcus: boolean
IsSystemMenuFocus() -> OutFocus: boolean
SystemMenuMouseMove(InIndex: integer)
SetTopMenuMouseFocus()
ResetTopMenuMouseFocus()
SetSystemMenuMouseFocus()
ResetSystemMenuMouseFocus()
GSubStatus_Help()
OpenMiitsuWindow(InSkipAnimation: boolean)
CloseMiitsuWindow(InSkipAnimation: boolean)
CalcIconHelp() -> OutProc: boolean
GSubstatus_CampResult() -> OurFinished: boolean
GSubstatus_CampChangeParameter() -> OurFinished: boolean
```

### WB_CampTopWindow_C

The first page.

`/Game/Blueprints/UI/Camp/TopMenu/WB_CampTopWindow.WB_CampTopWindow_C`, a kind of `UserWidget`.

```lua
SubMenuListIn()
TopMenuListIn()
TopMenuOn()
TopMenuOff()
ChangeTopMenuPanel(InType: integer, InDirectPlay: boolean)
SetTopMenuCursorOffset(InIndex: integer)
GetTopMenuListSSPlayer(InIndex: integer) -> OutSSPlayer: SsPlayerWidget
TopMenuListOut()
SetTopMenuPosition()
GetCharaPanelPosition(InType: integer) -> OutVector2D: Vector2D
TopMenuCursorSelectedOn()
TopMenuCursorSelectedOff()
GetSystemMenuListSSPlayer(InIndex: integer) -> OutWidget: SsPlayerWidget
SubMenuListOut()
SetSubMenuPosition(InIndex: integer)
SetSubMenuCursorOffset(InIndex: integer)
SetTopMenuPlayAnimation(InIndex: integer, InType: integer)
Set Sub Menu Play Animation(InIndex: integer)
SetTopMenuCursorPlayAnimation()
SetSubMenuCursorPlayAnimation()
ChangeTopMenuColor(InIndex: integer, InColorType: integer)
ChangeSubMenuColor(InIndex: integer, InColorType: integer)
TopMenuNewIconOn(InIndex: integer, InRate: number)
TopMenuNewIconOff(InIndex: integer)
TopMenuPanelOff()
IsTopMenuPanelVisibility() -> OutVisibility: boolean
TopMenuBGIn()
TopMenuBGOut()
TopMenuSetQuestion(InIndex: integer)
SetTopMenuPlayOn(InIndex: integer, InType: integer)
SetTopMenuCursorPlayOn()
GetMenuIndexByRect(InX: number, InY: number) -> OutMenuIndex: integer
GetTopMenuListButtonMouse(InIndex: integer) -> OutButtonMouse: ButtonS5
EnableTopMenuMouseFocus()
DisableTopMenuMouseFocus()
Get System Menu List Button Mouse(InIndex: integer) -> OutButton: ButtonS5
EnableSystemMenuMouseFocus()
DisableSystemMenuMouseFocus()
GetTopMenuQuestionButtonMouse(InIndex: integer) -> OutParam: ButtonS5
GetInstanceParts()
SetInstanceParts()
```
