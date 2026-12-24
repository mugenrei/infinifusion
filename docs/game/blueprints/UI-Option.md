# Blueprints: UI / Option

How to call or watch them is under [the game's classes](../classes.md).

### BPI_OptionCtrl_C

Answered by `BP_OptionCtrl_2`.

`/Game/Blueprints/UI/Option/BPI_OptionCtrl.BPI_OptionCtrl_C`, a kind of `Interface`.

```lua
InitializeOption(UseType: E_OptionUseType)
IsCompleteInitialize() -> IsComplete: boolean
StartCtrl()
IsEndOptionCtrl() -> IsEnd: boolean
GetFlagGotoTitle() -> Flag: boolean
```

### BPI_OptionDataList_C

Answered by `BP_OptionCtrl_2`.

`/Game/Blueprints/UI/Option/BPI_OptionDataList.BPI_OptionDataList_C`, a kind of `Interface`.

```lua
GetNum(category: integer) -> return: integer
IsValidIndex(category: integer, Index: integer) -> IsValid: boolean
GetData_SlotType(category: integer, Index: integer) -> SlotType: E_OptionSlotType
GetData_DataType(category: integer, Index: integer) -> DataType: integer
GetData_MainText(category: integer, Index: integer) -> Text: text
GetData_SubText(Desitnation: MessageTagInterface, category: integer, Index: integer)
GetData_Volume(category: integer, Index: integer) -> Volume: integer
GetData_KeySelect(subTextDst: MessageTagInterface, category: integer, index: integer) -> colorType: integer, Key: Key
GetData_BtnIcon(category: integer, index: integer) -> Type: E_BTN_HELP_MAPPING_KEY_TYPE
```

### BP_OptionCtrl_2_C

The options, and one of them. It also has the functions of [`OptionBase`](../classes/OptionBase.md).

`/Game/Blueprints/UI/Option/BP_OptionCtrl_2.BP_OptionCtrl_2_C`, a kind of `OptionBase`.

```lua
private_DlcUpdateTaskAfter()
private_StartDlcAnnounce()
private_DlcAnnounceAfter()
private_SystemDataInitialize()
FadeIn(FadeType: integer, Time: number)
FadeOut(FadeType: integer, Time: number)
CtrlStart(m_UserType: E_OptionUseType)
CreateWidget()
InitializeStart()
IsInitializedAll() -> boolean
GetInputButton() -> InputButtonNum: integer
GetInputCursor() -> InputCursorNum: integer, IsTriggerInput: boolean
UpdateIndex() -> MoveLR: integer, ChangeIndex: boolean, ErrorMove: boolean
OpenDialog_YesNo(DialogTextLabel: name, InitCursorPosition: integer)
TickMain()
OpenDialog_Announcement(DialogTextLabel: name)
CloseDialogWindow()
OpenTutorialWindow(MessageAsset: ScriptMessageAsset, TitleLabel: name, TextLabel: name, IsEscClose: boolean)
OpenTutorialWindow_ById(TitleMsgID: integer, TextMsgID: integer)
CloseTutorialWindow(IsPlaySE: boolean)
CtrlFinalize(Selection: E_OptionUseType, EndType: integer) -> NeedOptionSave: boolean
OpenMainWindow(UserType: E_OptionUseType)
CloseMainWindow(UserType: E_OptionUseType)
UpdateHelpMessText(Index: integer, InChangeAnime: boolean)
ChangeVoiceData()
PlaySampleVoice()
RefrectSettings_End(Selection: integer) -> IsChangedOption: boolean
CtrlEnd()
ChangeCategory(inMove: integer)
BindFunc_PageChangeInStart()
OnSlotSelected(SlotIndex: integer)
OnSlotArrowClicked(SlotIndex: integer, bLeft: boolean)
OnSlotGaugeBarClicked(SlotIndex: integer, ClickedNumber: integer)
UpdateLimitTime() -> ChangeCnt: boolean
SetLimitMessage(WithOpen: boolean, Cnt: integer)
PageChangeInStart()
CalcNewTopIndex(OldTopIndex: integer, NewCurrent: integer, DataMax: integer, SlotMax: integer) -> NewTopIndex: integer
UpdateTopByPad(NewCurrent: integer)
GetCurrentTop() -> Output: integer
OnScrolledByMouse(NewTopIndex: integer)
SetCurrentTop(NewTop: integer)
KeepCategoryMove(Move: integer, MoveLRIcon: integer)
Exist Unset Items() -> boolean
IsKeyConfigCategory(category: integer) -> boolean
IsSelectingSlot() -> boolean
OnClickedCategoryWindow(MouseEventType: E_CATEGORYWINDOW_MOUSE_EVENT_TYPE, SelectCategoryIcon: integer)
BtnHelpUpdate(ForceOpen: boolean)
BtnHelpUpdateEnd(Close: boolean)
OnSlotConfigAreaClicked(SlotIndex: integer)
RefrectSettings_PreEnd(Selection: integer)
RefrectSettings_OldEnd(Selection: integer) -> IsChangedOption: boolean
```

### WB_OptionSlotItem_2_C

The options, and one of them.

`/Game/Blueprints/UI/Option/Slot/WB_OptionSlotItem_2.WB_OptionSlotItem_2_C`, a kind of `UserWidget`.

```lua
GetCursorPlayFrame() -> PartsFrame: number
Get Sub Text Interface() -> SubText: MessageTagInterface
SetSlotData_Normal(SlotType: E_OptionSlotType, MainText: text)
SetSlotData_Volume(SlotType: E_OptionSlotType, MainText: text, Volume: integer)
GetTextColor(SlotType: E_OptionSlotType) -> SlateColor: SlateColor
SetGaugeBar(SetVisible: boolean, Volume: integer, SlotType: E_OptionSlotType)
SetArrow(SetVisible: boolean, Move: integer)
SetMainText(InText: text, SlotType: E_OptionSlotType)
SetSubText(SlotType: E_OptionSlotType, ClearText: boolean, ColorType: integer)
SetSlotData_Plane(SlotType: E_OptionSlotType, MainText: text)
SetSlotData_KeySelect(SlotType: E_OptionSlotType, MainText: text, ColorType: integer, Key: Key)
SetSlotData_BtnIcon(SlotType: E_OptionSlotType, MainText: text, ActionType: E_BTN_HELP_MAPPING_KEY_TYPE)
SetSlotAnim_In(DataType: integer, SlotType: E_OptionSlotType, inAnimFrame: number, UseCursorFrame: boolean)
SetSlotAnim_Loop(DataType: integer, SlotType: E_OptionSlotType, CursorPartFrame: number, UseCursorFrame: boolean)
SetSlotAnim_Out(DataType: integer, SlotType: E_OptionSlotType, UseCursorFrame: boolean)
SetKeyIcon(Key: Key, Clear: boolean, SlotType: E_OptionSlotType)
SetBtnIcon(IconType: E_BTN_HELP_MAPPING_KEY_TYPE, Clear: boolean, SlotType: E_OptionSlotType)
SetS5BtnVisibility(Visibility: boolean, DataType: integer, SlotType: E_OptionSlotType)
SetSlotIndex(SlotIndex: integer)
IsHoverMouosePointer() -> IsHover: boolean
```

### WB_Option_2_C

The options, and one of them.

`/Game/Blueprints/UI/Option/WB_Option_2.WB_Option_2_C`, a kind of `UserWidget`.

```lua
OnSlotKeyConfigAreaClicked(SlotIndex: integer)
private_MouseHoverGuard()
OnScrollBarScrolled(Position: number)
OnSlotGaugeBarClicked(SlotIndex: integer, ClickedNumber: integer)
OnSlotArrowClicked(SlotIndex: integer, bLeft: boolean)
OnSlotHovered(SlotIndex: integer)
private_CloseSimulation()
private_CreateSlotItem()
SetSsPlayerPos(Widget: Widget, InPartsName: name)
PlayAnim_ListBG(AnimType: integer, UserType: E_OptionUseType)
PlayAnim_ScrollBar(Index: integer, LastIndex: integer, AnimType: integer)
PlayAnim_Title(AnimType: integer)
PlayAnim_Index(AnimType: integer)
Open(BPI_OptionData: Object, UserType: E_OptionUseType, TopIndex: integer)
Close(BPI_OptionData: Object)
ChangeCurrentData(BPI_OptionData: Object, DataIndex: integer, Move: integer)
MoveCursor(BPI_OptionData: Object, DataIndex: integer, TopIndex: integer)
IsStartedInAnim_Index(Index: integer) -> Started: boolean
IsEndInAnim_All() -> IsEnd: boolean
UpdateSlotItemImmediate(BPI_OptionData: Object, TopIndex: integer, CurrentSlotIndex: integer)
UpdateSlotData(BPI_OptionData: Object, TopIndex: integer)
GetCursorAnimFrame() -> CursorPartFrame: number
PlayAnim_BlackCurtain(UserType: E_OptionUseType, AnimType: integer)
PlayAnim_SlotItemClose(BPI_OptionData: Object, TopIndex: integer, CurrentSlotIndex: integer)
IsEndFadeAnim() -> Complete: boolean
Close_Execute()
PlayAnim_SlotItemCloseExecute()
Open_Execute(BPI_OptionData: Object, UserType: E_OptionUseType, TopIndex: integer)
PlayAnim_SlotItemOpenExecute(BPI_OptionData: Object, TopIndex: integer, CurrentSlotIndex: integer)
CloseInitialize(BPI_OptionData: Object)
IsInitialized() -> IsInitialized: boolean
ChangePageOut(BPI_OptionData: Object)
ChangePageIn(Category: integer, DataIndex: integer, TopIndex: integer)
GetCategoryWindowPos() -> Position: Vector2D
GetMouseHover(CheckSlot: integer) -> IsHover: boolean
SetBarPositionByIndex(Index: integer, LastIndex: integer)
```
