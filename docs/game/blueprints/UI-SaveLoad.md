# Blueprints: UI / SaveLoad

How to call or watch them is under [the game's classes](../classes.md).

### BPI_SaveLoadCtrl_C

Answered by `BP_SaveLoadCtrl_2`.

`/Game/Blueprints/UI/SaveLoad/BPI_SaveLoadCtrl.BPI_SaveLoadCtrl_C`, a kind of `Interface`.

```lua
setupLoadMenu(inLocation: E_Load_LOCATION)
isEndSaveLoad() -> outEndType: E_SaveLoadEndType
startLoadMenu()
isCancel() -> outValue: boolean
setHiddenCommonWidget()
setupSaveMenu(inLocation: E_SAVE_LOCATION)
OnLoadScreen()
offLoadScreen()
setupInherit()
startSaveInherit()
isSetUpComplete() -> outValue: boolean
isStartedFieldReturnFade() -> isStarted: boolean
getMediator() -> mediator: Object
```

### BPI_SaveSlotHeaderList_C

Answered by `BP_SaveLoadCtrl_2`.

`/Game/Blueprints/UI/SaveLoad/BPI_SaveSlotHeaderList.BPI_SaveSlotHeaderList_C`, a kind of `Interface`.

```lua
IsValidIndex(Index: integer) -> IsValid: boolean
GetItemData(Index: integer) -> Data: SaveLoadHeaderData
GetNum() -> return: integer
```

### BP_SaveLoadCtrl_2_C

The list of saves, and one of them. It also has the functions of [`SaveLoadBase`](../classes/SaveLoadBase.md).

`/Game/Blueprints/UI/SaveLoad/BP_SaveLoadCtrl_2.BP_SaveLoadCtrl_2_C`, a kind of `SaveLoadBase`.

```lua
private_StartNameEntry()
ReturnEntry()
private_StartDlcAnnounce()
private_DlcAnnounceAfter()
private_DlcUpdateAfter()
private_DLCInitialize()
private_PlayRelicMakka()
private_InitDifficultSelect()
private_DataLoad()
private_DataSave()
private_InitWidget()
private_InitSlotData()
private_InitMovie()
StartCtrl_Save(Location: E_SAVE_LOCATION, StartTransition: integer, ReturnTransition: integer)
StartCtrl_Load(Location: E_Load_LOCATION, StartTransition: integer, ReturnTransition: integer)
StartInitializeSave(SaveLocationType: E_SAVE_LOCATION)
StartCtrl_InheritSave(StartTransition: integer, ReturnTransition: integer)
SaveTick()
LoadTick()
StartInitializeLoad(LoadLocationType: E_Load_LOCATION)
StartInitializeInheritSave()
IsInitialized_SelectSlot() -> m_MovieInitielizing: boolean
UpdateInput_Button()
UpdateInput_ButtonByClick()
UpdateInput_SlotCursor()
UpdateInput_SlotCursorBySlotClick()
MoveCursor_SelectSlot() -> Moved: boolean, LoopMove: boolean
SetSelfTickEnabled(Enable: boolean)
FadeIn(FadeType: integer, Time: number)
FadeOut(FadeType: integer, Time: number, UseCommonWait: boolean)
Finalize()
GetSaveLoadDialogPriarity() -> E_WIDGET_PRIO
OpenRunningDialog(Save: boolean)
OpenOldRunningDialog(MsgAsset: ScriptMessageAsset, Label: name)
OpenSelectableDialog(MainTextMsg: ScriptMessageAsset, MainTextLabel: name, ChoicesTextMsg: ScriptMessageAsset, ChoicesTextLabels: list of name, InitCursorPos: integer)
OpenDialog(InScriptMessageAsset: ScriptMessageAsset, DialogTextLabel: name, ItemName: list of name, InitCursorPosition: integer)
CloseDialog()
MW_UpdateAuto() -> IsAuto: boolean
MW_UpdateSkip() -> Skip: boolean
MW_ChekcNextText(SelectMenu: boolean) -> NewParam: boolean
MW_ClampAutoTime(MsgCtrl: Object)
OpenMsgWindow(MsgAsset: ScriptMessageAsset, TextLabel: name)
CloseMsgWindow()
OpenTutorialWindow(MessageAsset: ScriptMessageAsset, TitleLabel: name, TextLabel: name, IsDrawBlackCurtain: boolean)
UpdateInheritHelpMsg(Index: integer)
MoveCursor_InheritType() -> Moved: boolean
SetMsgCursorPos(NewIndex: integer)
OpenMsgChoices(MsgAsset: ScriptMessageAsset, InSelectItemName: list of name, SelectItemNew: list of boolean, InitCursorPos: integer)
CloseMsgChoices()
Public Start New Game(difficulty: E_GAME_DIFFICULTY, InheritType: E_GAME_START_MODE, OptionFlags: integer)
GetSaveLocationID() -> ID: integer
InheritSaveTick()
CloseTutorialWindow()
SaveGameData(SlotNum: integer)
LoadGameData(SlotNum: integer)
WB_OpenMainWidget(CallType: E_SaveLoadType, OpenType: integer, Index: integer, UseListBG: boolean)
WB_SetNewCurrent(LoopMove: boolean)
WB_CloseMainWidget(Selection: integer)
Test_OpenClose()
WB_UpdateCurrentSlot()
OpenHelp(BtnHelpType: E_BTN_HELP_SET, HelpMsgLabel: name, esecute: boolean)
Close Help(execution: boolean)
NeedBgMovieForSave(SaveLocation: E_SAVE_LOCATION) -> boolean
IsEventSave(SaveLocation: E_SAVE_LOCATION) -> boolean
BindFunc_OnMovedScrollBarByMouse(InScrollRate: number)
UpdateWheelInput()
BindFunc_OnClickedSlotByMouse(Index: integer)
UpdateInput_ButtonByMsgClick()
JumpTaoYokoRelic(Step: integer) -> Complete: boolean, FadeOut: boolean, CloseType: integer
LoadWindowIn(BeforeState: integer, LocationType: E_Load_LOCATION)
DestroyActor()
```

### WB_SaveLoadMain_2_C

The list of saves, and one of them.

`/Game/Blueprints/UI/SaveLoad/WB_SaveLoadMain_2.WB_SaveLoadMain_2_C`, a kind of `UserWidget`.

```lua
ShowLoadDebugMsg()
private_CtrlAnimSafetyFlag()
initPosition()
CreateSlotPosList()
SetSlotPreviewPos()
UpdateSlotData(CurrentIndex: integer, CenterCurrent: boolean)
Open_SlideIn(SaveSlotHeaderList: Object, m_CallType: E_SaveLoadType, FirstIndex: integer, UseListBG: boolean)
Open_FadeIn(SaveSlotHeaderList: Object, m_CallType: E_SaveLoadType, FirstIndex: integer, UseListBG: boolean)
Open_Execute(SaveSlotHeaderList: Object, m_CallType: E_SaveLoadType, FirstIndex: integer, UseListBG: boolean)
SetNewCurrent(SaveSlotHeaderList: Object, FromIndex: integer, NewCurrentIndex: integer, DeltaSeconds: number, LoopMove: boolean)
UpdateSlotPosAlpha(Offset: number)
GetSlotPos(Index: integer) -> Pos: Vector2D
GetAnimPosOffset() -> number
GetAnimTimeRate() -> number
GetVirtualIndex() -> number
GetDataListMax() -> return: integer
GetDataLastIndex() -> return: integer
SetTitle(TitleType: E_SaveLoadType, AnimType: integer)
SetBarState(Index: integer, LastIndex: integer, AnimType: integer)
SetListBG(AnimType: integer)
PlayAnim_SlotItem(AnimType: integer, CurrentIndex: integer)
Close_SlideOut()
Close_FadeOut()
Close_Execute()
IsEndFadeAnimation() -> Complete: boolean
UpdateCurrentOnly(SaveSlotHeaderList: Object, CurrentIndex: integer)
UpdateSlotData_Clamp(CurrentIndex: integer, MinIndex: integer, MaxIndex: integer, CenterCurrent: boolean)
GetAnimTimeRate_InOut() -> number
GetAnimPosOffset_InOut() -> number
BindFunc_OnMovedScrollBarByMouse(InScrollRate: number)
Bar Position to Top Index(BarPosition: number, ListDataNum: integer, ListSlotNum: integer) -> OutTopIndex: integer
FillBlack(Visible: boolean)
SkipSlideAnim(withInOut: boolean)
SrcDstLoopChange(TopLoop: boolean, UnderLoop: boolean)
```

### WB_SaveSlotItem_2_C

The list of saves, and one of them.

`/Game/Blueprints/UI/SaveLoad/WB_SaveSlotItem_2.WB_SaveSlotItem_2_C`, a kind of `UserWidget`.

```lua
setSlotNumber(inNumber: integer)
setLawIcon(isOn: boolean, IsVisible: boolean)
setNeutralIcon(inOn: boolean, IsVisible: boolean)
setChaosIcon(inOn: boolean, IsVisible: boolean)
setShinneutralIcon(inOn: boolean, isVisible: boolean)
setSaveLoadData(inData: SaveLoadHeaderData, IsSelected: boolean, AnimNum: integer)
setTimeStampNumber(inData: DateTime)
setPlayTimeNumber(inSeconds: integer)
SetText_Diffculty(inType: E_GAME_DIFFICULTY)
setRoundNumber(inRound: integer)
setFaceData(inPartyIndex: integer, inFaceID: integer, inLevel: integer)
setLocation(inId: integer, inClear: boolean)
setTaoIcon(inOn: boolean, isVisible: boolean)
setYokoIcon(inOn: boolean, isVisible: boolean)
setColor(inColor: LinearColor)
SetClearRootIcon(Visible: boolean, inAlignment: integer)
setFaceIcon(inImage: Image, inIconNum: integer)
ConvertFaceId(inId: integer) -> outPlayerId: integer
SetBG(IsSelected: boolean, IsNoData: boolean)
SetText_PlayerName(InString: string)
SetNum_ForImage_FillZero(TargetArray: list of Image, Num: integer)
SetNum_ForImage_NonFillZero(TargetArray: list of Image, Num: integer)
SetClearDataIcon(Visible: boolean)
Public_SetAlpha(Percent: number)
PlayBGAnim(AnimNum: integer, IsSelected: boolean, IsNoData: boolean)
ClosePartsForNoData()
```
