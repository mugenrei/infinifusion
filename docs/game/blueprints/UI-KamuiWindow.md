# Blueprints: UI / KamuiWindow

The Miracles.

How to call or watch them is under [the game's classes](../classes.md).

### BPI_KamuiWindowCtrl_C

Answered by `BP_KamuiWindowCtrl`.

`/Game/Blueprints/UI/KamuiWindow/BPI_KamuiWindowCtrl.BPI_KamuiWindowCtrl_C`, a kind of `Interface`.

```lua
GetKamuiWindowState() -> State: E_KAMUI_WINDOW_STATE
IsOpenKamuiWindow() -> IsOpen: boolean
OpenKamuiWIndow()
CloseKamuiWindow()
```

### BP_KamuiWindowCtrl_C

Runs their window, and draws it. It also has the functions of [`KamuiWindowBase`](../classes/KamuiWindowBase.md).

`/Game/Blueprints/UI/KamuiWindow/BP_KamuiWindowCtrl.BP_KamuiWindowCtrl_C`, a kind of `KamuiWindowBase`.

```lua
LearningAnim_Start()
OnClosed_MsgWindow()
OnFInished_FrameOutAnim()
UnBindEvent()
BindEvent()
SortWindow_Open()
SortWindow_Close()
MsgWindow_FrameOut()
SelectWindow_FrameIn()
MsgWindow_FrameIn()
PadCheck()
PadCheck_FrameIn()
PadCheck_SelectCursor()
PadCheck_ChangeCategory_Out()
PadCheck_LearningMessage()
PadCheck_LearningAnim()
PadCheck_SortDialog()
PadCheck_ErrorMessage()
SelectCursorMove()
Init()
End()
SetMainState(NewState: E_KAMUI_WINDOW_STATE)
UpdateHelpText(OnlySetText: boolean)
UpdateButtonHelp()
UpdateMiitsuTotalWindow()
Start_FrameIn()
Start_FrameOut()
Start_ChangeCategory_In()
UpdateCategoryWindowNewIcon()
MsgWindow_UpdateFastMode() -> OnFast: boolean
MsgWindow_UpdateVoiceCnt()
IsEnableMoveCategory(MoveDir: E_CATEGORY_CURSOR_MOVE_DIRECTION) -> IsEnable: boolean
DecideSkill()
BindMouseInputEvent()
UnbindMouseInputEvent()
CheckMouseWheel(IsPlaySE: boolean)
IsEnableMouseWheel() -> IsEnable: boolean
OnHoveredSlot_ByMouse(InSlotIdx: integer)
OnClickedSlot_ByMouse(InSlotIdx: integer)
OnDraggedScrollBar_ByMouse(InScrollRate: number)
MouseCheck_SortWindow(MouseEventType: E_SORTWINDOW_MOUSE_EVENT_TYPE, InSelectListIdx: integer, InSelectSlotIdx: integer, InListDrawOffset: integer)
MouseCheck_CategoryWindow(InMouseEventType: E_CATEGORYWINDOW_MOUSE_EVENT_TYPE, InSelectCategoryIcon: integer)
CulcNextSladeCategory(InSlideDirection: E_CATEGORY_CURSOR_MOVE_DIRECTION) -> NextSlideCategory: E_GODPARAMETER_TYPE
UpdateAchievementUnlock()
```

### WB_KamuiWindow_C

Runs their window, and draws it.

`/Game/Blueprints/UI/KamuiWindow/WB_KamuiWindow.WB_KamuiWindow_C`, a kind of `UserWidget`.

```lua
UnBindPanelList()
BindPanelList()
FrameIn(KamuiCategory: E_GODPARAMETER_TYPE)
FrameOut()
UpCursor()
DownCursor()
UpPage()
DownPage()
StartChangeCategory_Out_ByDir(SlideDir: E_CATEGORY_CURSOR_MOVE_DIRECTION)
Init()
GetNowSelectSkill() -> GodParameterID: integer
End()
UpdateScrollBar()
SetupPanellist(KamuiCategory: E_GODPARAMETER_TYPE, SelectIndex: integer, UpdateAnim: boolean)
OnDecideLearning()
InitSkillSortList()
ExecSort()
GetNowSortSetting() -> NowSortType: E_KAMUI_SORT_TYPE, IsDescend: boolean
OnDecideSortWindow()
InitSsPlayerPos()
ResetSsPlayerAnim()
StartChangeCategory_Out_ByCategory(InNextCaegory: E_GODPARAMETER_TYPE)
SetNextCategory(NextCategory: E_GODPARAMETER_TYPE)
SladeNextCategory(SlideDir: E_CATEGORY_CURSOR_MOVE_DIRECTION)
StartChangeCategory_In()
FrameIn_PanelList(KamuiCategory: E_GODPARAMETER_TYPE, SelectIndex: integer)
FrameOut_PanelList()
IsSelectTopSkill() -> IsTop: boolean
IsSelectBottomSkill() -> IsBottom: boolean
GetSelectCursor() -> CursorIdx: integer
GetFrameInStartPanelNum() -> FrameInPanelNum: integer
SkipPanelFrameIn()
IsExistNewIcon(KamuiCategory: E_GODPARAMETER_TYPE) -> ExistNewIcon: boolean
GetSkillArrayLength() -> Length: integer
ChangeAnim_ListBG(InAnimationName: name)
GetLastCursorIdx(KamuiCategory: E_GODPARAMETER_TYPE) -> LastCursorIdx: integer
BindMouseInputEvent()
UnbindMouseInputEvent()
OnHoveredSlot_ByMouse(InSlotIdx: integer)
OnClickedSlot_ByMouse(InSlotIdx: integer)
OnDraggedScrollBar_ByMouse(ScrollRate: number)
IsEnableMouseWheel() -> IsEnableScroll: boolean
IsRequiredScrollBar() -> ReturnVal: boolean
GetScrollOffset() -> Offset: integer
GetMaxScrollOffset() -> Offset: integer
SetCursorAndOffset(InCursor: integer, InOffset: integer)
GetDispSlotNum() -> SlotNum: integer
SetEnableMouseInput(IsEnable: boolean)
GetMouseOveredSlot() -> SlotIdx: integer
```

### WB_KamuiWindowPanel_C

The Miracles in it, one of them, and its price.

`/Game/Blueprints/UI/KamuiWindow/WB_KamuiWindowPanel.WB_KamuiWindowPanel_C`, a kind of `UserWidget`.

```lua
SetKamuiInfo(KamuiID: integer)
FrameInPanel()
FrameOut()
ResetAnim()
SetCursorState(OnCursor: boolean, UpdateAnim: boolean)
UpdateSkillNameColor()
UpdateNewIcon()
IsPlayingLoopAnim() -> IsPlaying: boolean
PlayLoopAnim()
GetPanelAnimTypeName() -> AnimTypeName: string
SetEnableMouseInput(IsEnable: boolean)
GetButtunParts() -> ButtonParts: ButtonS5
```

### WB_KamuiWindowPanelNum_C

The Miracles in it, one of them, and its price.

`/Game/Blueprints/UI/KamuiWindow/WB_KamuiWindowPanelNum.WB_KamuiWindowPanelNum_C`, a kind of `UserWidget`.

```lua
SetNumber(Num: integer)
SetNumberColor(IsRedColor: boolean)
SetNoNumber()
```

### WB_KamuiWindow_FlashAnim_C

The flash as one is learned.

`/Game/Blueprints/UI/KamuiWindow/WB_KamuiWindow_FlashAnim.WB_KamuiWindow_FlashAnim_C`, a kind of `UserWidget`.

```lua
PlayFlashAnim()
ResetAnim()
```

### WB_KamuiWindow_PanelList_C

The Miracles in it, one of them, and its price.

`/Game/Blueprints/UI/KamuiWindow/WB_KamuiWindow_PanelList.WB_KamuiWindow_PanelList_C`, a kind of `UserWidget`.

```lua
InitPanelArray()
GetPanelArray() -> PanelArray: list of WB_KamuiWindowPanel_C
StartFrameIn()
StartFrameOut()
SetupPanelList(m_SkillArray: list of integer, SelectArrayIndex: integer, UpdateAnim: boolean) -> m_SkillArray: list of integer
UpdateFrameIn()
GetButtonPartsArray() -> ButtonPartsArray: list of ButtonS5
IsRequiredScrollBar() -> ReturnVal: boolean
GetScrollRate() -> ReturnVal: number
GetSelectSkill() -> SkillID: integer
UpCursor()
ReloadPanelInfo(UpdateAnim: boolean)
DownCursor()
UpPage()
DownPage()
GetDispSkill() -> m_SkillArray: list of integer
UpdateFrameOut()
UpdateAllNewIconAnim()
GetSkillArrayLength() -> Length: integer
IsSelectTopSkill() -> IsTop: boolean
IsSelectBottomSkill() -> IsBottom: boolean
GetSelectCursor() -> CursorIdx: integer
GetFrameInStartPanelNum() -> FrameInPanelNum: integer
SkipPanelFrameIn()
BindMouseInputEvent()
UnbindMouseInputEvent()
OnHoveredMouse(InSlotIdx: integer)
OnClickedMouse(InSlotIdx: integer)
GetScrollOffset() -> Offset: integer
GetMaxScrollOffset() -> Offset: integer
SetCursorAndOffset(InCursor: integer, InOffset: integer)
GetDispSlotNum() -> SlotNum: integer
SetEnableMouseInput(IsEnable: boolean)
```
