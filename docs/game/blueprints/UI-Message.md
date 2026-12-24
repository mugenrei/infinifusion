# Blueprints: UI / Message

The window people and demons speak in.

How to call or watch them is under [the game's classes](../classes.md).

### BPI_MsgCtrl_C

Answered by `BP_MsgCtrl`.

`/Game/Blueprints/UI/Message/BPI_MsgCtrl.BPI_MsgCtrl_C`, a kind of `Interface`.

```lua
IMsgWindowIn(InPriority: E_WIDGET_PRIO)
ICanSetMsg() -> OutFinished: boolean
ISetMsgText(argScriptMessageAsset: ScriptMessageAsset, argLabel: name, argExecutionText: boolean, argShowPageIconAfterCompleted: boolean)
IMsgWindowOut()
IExecutionMsgWindowIn(InPriority: E_WIDGET_PRIO)
IIsFinishedWindowOut() -> OutFinished: boolean
IMsgSelectMenuOff()
ISetMsgSelectMenu(InMenuNumber: integer, InInitCursorPosition: integer, InScriptMessageAsset: ScriptMessageAsset, InSelectItemName: list of name, InUseNewIcon: boolean, InSelectItemNewIcon: list of boolean, InSelectTextDisabledColor: list of boolean)
IMoveSelectCursor(InParam: integer)
IGetSelectedCursorPosition() -> OutIndex: integer
ISetMsgTextByIndex(ArgScriptMessageAsset: ScriptMessageAsset, argIndex: integer, ArgExecutionText: boolean, argShowPageIconAfterCompleted: boolean)
ISetMsgSelectMenuByIndex(InMenuNumber: integer, InInitCursorPosition: integer, InScriptMessageAsset: ScriptMessageAsset, InSelectItemIndex: list of integer, InUseNewIcon: boolean, InSelectItemNewIcon: list of boolean, InSelectTextDisabledColor: list of boolean) -> InSelectTextDisabledColor: list of boolean
IClearMsgText()
IIsFinishedWindowIn() -> OutFinished: boolean
IExecutionMsgWindowOut()
IIsCompletedMsg() -> OutFinished: boolean
IExecutionMsgText()
IMsgWindowPageIconOff()
ISetRichMsgTextByLable(InScriptMessageAsset: ScriptMessageAsset, InLabel: name, InExecutionText: boolean, InShowPageIconAfterCompleted: boolean, InBuildText: boolean)
ISetRichMsgTextByIndex(InScriptMessageAsset: ScriptMessageAsset, InIndex: integer, InExecutionText: boolean, InShowPageIconAfterCompleted: boolean, InBuildText: boolean)
ISetRichMsgBuildText()
IMsgWindowVoiceOn()
IMsgWindowVoiceOff()
IMsgWindowSettings(InType: integer)
IMsgWindowGetCentering() -> OutCentering: boolean
IMsgWindowGetVoiceCompornent() -> OutVoiceCompornent: AtomComponent
ISetMsgSelectMenuByIndexAfterBuild(InMenuNumber: integer, InInitCursorPosition: integer, InScriptMessageAsset: ScriptMessageAsset, nSelectItemIndex: list of integer, InUseNewIcon: boolean, InSelectItemNewIcon: list of boolean, InSelectTextDisabledColor: list of boolean, InBuildTextLater: boolean) -> InSelectTextDisabledColor: list of boolean
ISetMsgSelectBuildText()
ISetMsgSelectMenuByLabelAfterBuild(InMenuNumber: integer, InInitCursorPosition: integer, InScriptMessageAsset: ScriptMessageAsset, InSelectItemName: list of name, InUseNewIcon: boolean, InSelectItemNewIcon: list of boolean, InSelectTextDisabledColor: list of boolean, InBuildTextLater: boolean) -> InSelectTextDisabledColor: list of boolean
ISetMsgEventFlag(InEventFlag: boolean)
IMsgSetRichSelectTextValueParam(InSelectIndex: integer, InValueIndex: integer, InValueParam: integer)
IMsgSetRichTextValueParam(InIndex: integer, InValueParam: integer)
IMsgGetDrawStrLen() -> integer
IMsgSetRichTextProgramValue(InIndex: integer, InValue: string)
IIsCompletedPage() -> IsFinish: boolean
IClearSelectWindow()
IIsVisibleWindow() -> IsVisible: boolean
ISetWindowVisibility(IsVisible: boolean) -> RerurnVisible: boolean
IMsgSetSelectCursorMin() -> OutParam: boolean
IMsgSetSelectCursorMax() -> OutParam: boolean
IGetSelectCursorNum() -> OutCursorNum: integer
IMsgGetStrLenExcludingTag() -> StrLen: integer
IMsgWindowIsNextPageIconClicked() -> OutClicked: boolean
IMsgWindowIsConfirmedMouse() -> OutFinished: boolean, OutSelectedIndex: integer
IMsgWindowIsMovedCursorMouse() -> OutMoved: boolean
IMsgSetGardenTalkIcon(InCursorIndex: integer) -> OutParam: boolean
IMsgResetGardenTalkIcon(InCursorIndex: integer) -> OutParam: boolean
IMsgCtrl_GetIsMacroEnd() -> IsEnd: boolean
IMsgCtrl_DrawCommonMsgTextIndex(MessageAsset: ScriptMessageAsset, Index: integer, ExecutionText: boolean, ShowPageIconAfterCompleted: boolean, SpeakingActor: Actor, FullvoiceText: boolean)
IMsgCtrl_DrawCommonMsgTextLabel(ScriptMessageAsset: ScriptMessageAsset, Label: name, ExecutionText: boolean, ShowPageIconAfterCompleted: boolean, SpeakingActor: Actor, FullvoiceText: boolean)
IMsgCtrl_DrawCommonMsgTextLipSync(ScriptMessageAsset: ScriptMessageAsset, Label: name, ExecutionText: boolean, ShowPageIconAfterCompleted: boolean, SpeakingActor: Actor)
IMsgCtrl_DrawCommonMsgSelectEx(SelectAsset: ScriptMessageAsset, SelectArray: list of name, SelectNum: integer, CursorPosition: integer, GrayText: list of boolean, EnterDelay: boolean, UseCancel: boolean)
IMsgCtrl_DrawCommonMsgSelectExIndex(SelectAsset: ScriptMessageAsset, SelectArray: list of integer, SelectNum: integer, CursorPosition: integer, GrayText: list of boolean, EnterDelay: boolean, UseCancel: boolean)
IMsgCtrl_GetValueMacroEnd() -> Return: integer
IMsgWindowResetConfirmedMouse() -> OutParam: boolean
IMsgWindowStopVoicePlay()
IMsg Select Menu Hover Off() -> OutParam: boolean
IMsgSetMouseMaskFlag(InMaskOn: boolean) -> OutParam: boolean
```

### BP_MsgCtrl_C

Runs it. A library with the same functions is [`smtvv.msg_ctrl`](../msg_ctrl.md).

`/Game/Blueprints/UI/Message/BP_MsgCtrl.BP_MsgCtrl_C`, a kind of `Actor`.

```lua
ClearAllScriptMessageAsset()
OnAnyItemSelected(InIndex: integer)
OnAnyItemClicked(InIndex: integer)
BeginPlay_SelectMouse()
padcheck()
Gstatus_Init()
Gstatus_WaitInit()
ChangeGstatusParam(InGstatus: E_MSGCTRL_GSTATUS)
Gstatus_MsgWindowIn()
Gstatus_WaitMsgSet()
Gstatus_RunningMsg()
CanSetMsg() -> OutFinished: boolean
SetMsgText(argScriptMessageAsset: ScriptMessageAsset, argLabel: name, argExecutionText: boolean)
Gstatus_WaitMsg()
Gstatus_End()
Gstatus_WaitEnd()
ExecutionMsgWindowIn()
MsgWindowOut()
IsFinishedWindowOut() -> OutFinished: boolean
AddWidget(InPriority: E_WIDGET_PRIO)
IsCompletedMsg() -> OutFinished: boolean
SetMsgSelectMenu(InMenuNumber: integer, InInitCursorPosition: integer, InScriptMessageAsset: ScriptMessageAsset, InSelectItemName: list of name, InSelectItemNewIcon: list of boolean, InSelectTextDisabledColor: list of boolean) -> InSelectItemName: list of name, InSelectItemNewIcon: list of boolean, InSelectTextDisabledColor: list of boolean
MoveSelectCursor(InParam: integer)
MsgSelectMenuOff()
SetMsgTextByIndex(ArgScriptMessageAsset: ScriptMessageAsset, argIndex: integer, ArgExecutionText: boolean)
SetMsgSelectMenuByIndex(InMenuNumber: integer, InInitCursorPosition: integer, InScriptMessageAsset: ScriptMessageAsset, InSelectItemIndex: list of integer, InSelectItemNameIcon: list of boolean, InSelectTextDisabledColor: list of boolean) -> InSelectItemIndex: list of integer, InSelectItemNameIcon: list of boolean, InSelectTextDisabledColor: list of boolean
ClearMsgText()
GetSelectedCursorPosition() -> OutIndex: integer
MsgWindowIn()
PlayNextPageSE()
IsCompletedPage() -> ret: boolean
CalcSelectMenuWheel() -> OutWheel: boolean
CalcClickedMenu()
```

### WB_Message_C

The same for the scenes of the story. It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Blueprints/UI/Message/WB_Message.WB_Message_C`, a kind of `PauseUserWidget`.

```lua
UnInit()
Ev_StopVoiceOnly()
Ev_StopLipSync()
Ev_PlayLipSync(LipSync: CharaLipSync)
Ev_StopVoice()
Ev_PlayVoice(SoundCure: SoundAtomCue, LipSync: CharaLipSync)
StartMessage(InScriptMessage: ScriptMessageAsset, InMessageID: integer, IsReveal: boolean, MessType: E_MESSAGE_TYPE, IsWindow: boolean, IsSystem: boolean, Chara: BPI_CharaLipSync_C, TimeFix: number, UseFrameFix: boolean, MovieText: boolean)
SetRevealPage()
IsPageCompleted() -> IsComplet: boolean
IsMessageCompleted() -> IsComplet: boolean
ToNextPage(IsReveal: boolean)
EndMessage(IsWindowClose: boolean, IsKeepVoice: boolean)
SetView(IsView: boolean)
SetPosition(InAnchors: Anchors, InPosition: Vector2D, InAlignment: Vector2D)
SetJustification(InJustification: ETextJustify)
ClearMessage(IsKeepVoice: boolean)
GetVoiceName() -> VoiceName: string
StartMessage_Label(InScriptMessage: ScriptMessageAsset, InMessageLabel: name, IsReval: boolean, Selection: E_MESSAGE_TYPE, IsWindow: boolean, IsSystem: boolean, Chara: BPI_CharaLipSync_C, TimeFix: number, UseFrameFix: boolean)
GetSpeakerName() -> SpeakerName: string
Choice_StartMessage(InScriptMessage: ScriptMessageAsset, InMessageIdArray: list of integer) -> InMessageIdArray: list of integer
Choice_EndMessage()
Choice_MoveCursor(add: integer, isLimitStop: boolean) -> IsMove: boolean
Choice_StartMessage_Lebel(ScriptMessageAsset: ScriptMessageAsset, MessageLabelArray: list of name) -> MessageLabelArray: list of name
Choice_GetSelData() -> CursorIndex: integer, MessageId: integer, MessageLabel: name
Choice_AddPage(ScriptMessAsset: ScriptMessageAsset, MassageIdArray: list of integer) -> MassageIdArray: list of integer, PageId: integer
Choice_AddPage_Label(ScriptMessageAsset: ScriptMessageAsset, MessageLabelArray: list of name) -> MessageLabelArray: list of name, PageId: integer
Choice_ToNextPage(IsBack: boolean)
Choice_SetPosition(InAnchors: Anchors, InAlignment: Vector2D, InPosition: Vector2D)
Choice_SetView(IsView: boolean)
StartVoice()
IsPlayVoice() -> IsPlay: boolean
EndVoice()
StartButtonHelp()
EndButtonHelp()
Play_AnimAuto(IsOn: boolean)
ChangeButtonHelp(SetId: E_BTN_HELP_SET)
IsNextPage() -> ret: boolean
SetWindowView(IsView: boolean)
GetScriptMessageWidget() -> ScriptMessage: MessageRichTextWidget
Choice_SetCursor(Index: integer) -> IsMove: boolean
EndVoiceOnly()
SetOutlineAlphaNormal(Alpha: number)
SetOpacity(InOpacity: number)
```

### WB_Message_Base_C

The same for the scenes of the story. It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Blueprints/UI/Message/WB_Message_Base.WB_Message_Base_C`, a kind of `PauseUserWidget`.

```lua
LoadVoice()
StartMessage(InScriptMessage: ScriptMessageAsset, InMessageID: integer, IsReval: boolean, FontColor: SlateColor, NoVoice: boolean)
SetRevealPage(IsVoiceEnd: boolean)
IsPageComplet(IsCheckVoice: boolean) -> IsComplet: boolean
IsMessageCompleted() -> IsComplet: boolean
GetVoiceName() -> VoiceName: string
GetSpeakerName() -> SpeakerName: string
SetJustification(InJustification: ETextJustify)
ToNextPage(IsReveal: boolean)
SetPosition(InAnchors: Anchors, InPosition: Vector2D, InAlignment: Vector2D)
ClearMessage()
StartMessage_Label(InScriptMessage: ScriptMessageAsset, InMessageLabel: name, IsReval: boolean, FontColor: SlateColor)
IsNextPage() -> ret: boolean
SetFontColor(InColorAndOpacity: SlateColor)
SetVoiceAsset()
PlayMessage()
GetVoiceAsset(Name: string) -> Array Element: SoundAtomCue
DeleteMessage()
GetLipSyncAsset(Name: string) -> Array Element: CharaLipSync
SetSearchPath(IsUse: boolean, VoicePath: name, LipSyncPath: name)
```

### WB_Message_ButtonEffect_C

The same for the scenes of the story.

`/Game/Blueprints/UI/Message/WB_Message_ButtonEffect.WB_Message_ButtonEffect_C`, a kind of `UserWidget`.

```lua
Play_AutoAnim(IsOn: boolean)
```

### WB_Message_Select_C

The same for the scenes of the story.

`/Game/Blueprints/UI/Message/WB_Message_Select.WB_Message_Select_C`, a kind of `UserWidget`.

```lua
StartMessage(InScriptMessage: ScriptMessageAsset, InMessageIdArray: list of integer) -> InMessageIdArray: list of integer
AddMessagePage(ScriptMessAsset: ScriptMessageAsset, MassageIdArray: list of integer) -> MassageIdArray: list of integer, PageId: integer
AddMessagePage_Label(ScriptMessageAsset: ScriptMessageAsset, MessageLabelArray: list of name) -> MessageLabelArray: list of name, PageId: integer
ChangePage(PageId: integer)
ClearAllData()
EndMessage()
ClearNowWidget()
AddWidget(InScriptMessage: ScriptMessageAsset, MessData: MessageData)
SetView(IsView: boolean)
SetBgSize()
MoveCursor(add: integer, isLimitStop: boolean) -> IsMove: boolean
ChangeCursor(BackCursor: integer, NewCursor: integer)
GetSelData() -> CursorIndex: integer, MessageId: integer, MessageLabel: name
StartMessage_Label(ScriptMessageAsset: ScriptMessageAsset, MessageLabelArray: list of name) -> MessageLabelArray: list of name
ToNextPage(IsBack: boolean)
SettingCursor(Index: integer) -> IsMove: boolean
```

### WB_Message_SelectItem_C

The same for the scenes of the story.

`/Game/Blueprints/UI/Message/WB_Message_SelectItem.WB_Message_SelectItem_C`, a kind of `UserWidget`.

```lua
Setting(InScriptMessage: ScriptMessageAsset, MessageData: MessageData)
SetSelect(IsOn: boolean)
```

### WB_MsgSelect_C

The window, its answers, and one of them.

`/Game/Blueprints/UI/Message/WB_MsgSelect.WB_MsgSelect_C`, a kind of `UserWidget`.

```lua
InitializeMsgSelect()
MsgSelect_In(InNewIconFrame: integer)
SelectCursorOut()
SelectCursorIn()
SetSelectItemNameByIndex(ArgScriptMessageLabel: ScriptMessageAsset, ArgIndex: integer, InAfterBuild: boolean)
MsgSelect_Out()
SetSelectItemName(argscriptmessagelabel: ScriptMessageAsset, argselectitemname: name, InAfterBuild: boolean)
GetText() -> outtext: text
SetText(InAfterBuild: boolean)
SetNewIcon()
NewIconOn(InStartFrame: integer, InInitialize: boolean)
NewIconOff()
ResetNewIcon()
IsNewIconOn() -> outnewicon: boolean
SetTextByIndex(InAfterBuild: boolean)
SelectCursorNewIconOn()
SelectCursorNewIconOff()
SetSelectCursorTextParam()
ClearSelectCursorText()
SelectCursorOn()
SelectCursorOff()
sSetSelectCursorTextParam()
SetBuildTextLater()
SetRichTextValueParam(InIndex: integer, InValueParam: integer)
IsFinishedSelect() -> OutParam: boolean
InitVisibleFlag()
GetNewIconFrame(InType: integer) -> OutFrame: number
SetTextColor(Disabled: boolean)
GetSelectText() -> Text: MessageTagInterface
SetGardenTalkIcon()
ResetGardenTalkIcon()
GetGardenTalkIconUV(InIconType: E_MINIMAP_POI_ICON) -> OutU: number, OutV: number
```

### WB_MsgSelectMenu_C

The window, its answers, and one of them.

`/Game/Blueprints/UI/Message/WB_MsgSelectMenu.WB_MsgSelectMenu_C`, a kind of `UserWidget`.

```lua
OnMouseSelected(InIndex: integer)
OnMouseClicked(InIndex: integer)
InitializeSelectMenu()
SetMsgSelectOut()
SetMsgSelectIn()
MessageSelect_Out()
MessageSelect_In(menunum: integer, InDefaultCursor: integer)
MessageSelectEnd()
AddSelect()
DecSelect()
SetSelectCursorOffset(defaultcursorpos: integer, InInitPositionFlag: boolean)
SetSelectMessage(scriptmessageasset: ScriptMessageAsset, selectitem0: name, selectitem1: name, selectitem2: name, selectitem3: name, selectitem4: name, selectitem5: name, selectitem6: name, selectitem7: name)
SetSelectCursorText(cursorpos: integer)
SetSelectNewIcon(argnewicon0: boolean, argnewicon1: boolean, argnewicon2: boolean, argnewicon3: boolean, argnewicon4: boolean)
PresetSelectNewIcon()
SetSelectCursorNewIcon()
ResetSelectNewIcon()
GetSelectCursorIndex() -> outcursorindex: integer
SetSelectMessageByIndex(InScriptMessageAsset: ScriptMessageAsset, InSelectItem0: integer, InSelectItem1: integer, InSelectItem2: integer, InSelectItem3: integer, InSelectItem4: integer, InSelectItem5: integer, InSelectItem6: integer, InSelectItem7: integer)
SetSelectMessageBuildLater(InBuildLater: boolean)
SetSelectMessageBuildText()
SetRichSelectTextValueParam(InSelectIndex: integer, InIndex: integer, InValueParam: integer)
IsFinishedSelectMenu() -> OutParam: boolean
GetNewIconFrame() -> OutFrame: integer
SetSelectTextColor(Disabled: list of boolean) -> Disabled: list of boolean
SetSelectNewIconArray(UseNew: boolean, New: list of boolean) -> New: list of boolean
SetMenuNum(MenuNum: integer)
SetSelectCursorMin()
SetSelectCursorMax()
GetSelectCursorNum() -> OutCursorNum: integer
CreateMsgSelectWork()
GetMsgSelectWork(InIndex: integer) -> OutMsgSelctWork: WB_MsgSelect_C
SetGardenTalkIcon(InCursorIndex: integer)
ResetGardenTalkIcon(InCursorIndex: integer)
OldSelectCursorOff(InAllClear: boolean)
```

### WB_MsgWindow_C

The window, its answers, and one of them.

`/Game/Blueprints/UI/Message/WB_MsgWindow.WB_MsgWindow_C`, a kind of `UserWidget`.

```lua
NextPageIconForceOff()
ClearShowIconAfterCompleted()
MessageWindow_ONOFF()
MessageWindow_Out()
MessageWindow_In()
LoadVoiceData()
StopVoicePlay()
StartVoice()
GetText_0() -> text
messagetextstop(InNonClearText: boolean)
messagetextplay() -> OutCompleted: boolean
IsNameText() -> namewindow: boolean
AddSelect()
DecSelect()
SetSelectCursorOffsest(DefaultCursorPos: integer)
SetNameWindow(InExecution: boolean)
MessageAutoOnOff()
PresetSelectNewIcon()
DecidesSelectCursor() -> outparam: integer
SelectMenuOff()
CreatePositionData(InVec: Vector2D, InSizeX: number, InSizeY: number) -> OutVec: Vector2D
GetPositionDataByPartsName(InPartsName: name, InSSData: SsPlayerWidget, InSizeX: number, InSizeY: number) -> OutVec: Vector2D
SetMessageWindowPosition()
DeleteMsgSelectWidget()
IsFinishedWindowIn() -> OutFinished: boolean
SetMessageText(argScriptMessageAsset: ScriptMessageAsset, InLabel: name, InExecutionText: boolean, InShowIconAfterCompleted: boolean)
IsSetMessageText() -> OutFlag: boolean
ExecutionWindowIn()
IsFinishedWindowOut() -> OutFinished: boolean
SetSelectMenu(InMenuNumber: integer, InInitCursorPosition: integer, InScriptMessageAsset: ScriptMessageAsset, InSelectItemName: list of name, InUseNewIcon: boolean, InSelectItemNewIcon: list of boolean, InSelectTextDisabledColor: list of boolean) -> InSelectItemName: list of name, InSelectItemNewIcon: list of boolean, InSelectTextDisabledColor: list of boolean
SetMessageTextByIndex(InScriptMessageAsset: ScriptMessageAsset, InIndex: integer, InExecutionText: boolean, InShowIconAfterCompleted: boolean)
SetSelectMenuByIndex(InMenuNumber: integer, InInitCursorPosition: integer, InScriptMessageAsset: ScriptMessageAsset, InSelectItemIndex: list of integer, InUseNewIcon: boolean, InSelectItemNewIcon: list of boolean, InSelectTextDisabledColor: list of boolean) -> InSelectItemIndex: list of integer, InSelectItemNewIcon: list of boolean, InSelectTextDisabledColor: list of boolean
ExecutionWindowOut()
IsMessageCompleted() -> OutFinished: boolean
IsPressNextPageButton() -> OutNextPage: boolean
SetMessageRichTextByLabel(InScriptMessageAsset: ScriptMessageAsset, InLabel: name, InExecutionText: boolean, InShowIconAfterCompleted: boolean, InBuildText: boolean)
SetBuildText()
SetMessageRickTextByIndex(InScriptMessageAset: ScriptMessageAsset, InIndex: integer, InExecutionText: boolean, InShowIconAfterCompleted: boolean, InBuildText: boolean)
GetVoiceName() -> OutVoiceName: string
GetVoiceAsset(InName: string) -> OutSoundAtomCue: SoundAtomCue
VoiceLoadProc() -> IsLoaded: boolean
InitializeVoiceWork()
MsgVoiceOn()
MsgVoiceOff()
SetMsgSettings(InType: integer)
GetVoiceCompornent() -> OutVoiceCompornent: AtomComponent
SetPageIconPosition()
SetSelectMessageBuildLater(InBuildLater: boolean)
SetSelectMessageBuildText()
SetEventMessageFlag(InEventFlag: boolean)
SetRichSelectTextValueParam(InSelectIndex: integer, InIndex: integer, InValueParam: integer)
SetRichTextValueParam(InIndex: integer, InValueParam: integer)
GetRichTextDrawStrLen() -> outparam: integer
SetRichTextProgramValue(InIndex: integer, InValue: string)
IsPageCompleted() -> OutFinished: boolean
InitializeTextSelectMenu(InNonClearText: boolean)
MessageTextStopNoSelectMenuOff(InNonClearText: boolean)
SelectMenuOffHaveBeenCreatedSelect()
InitVisibleFlag()
ClearSelectWindow()
SetSelectCursorPosMin()
SetSelectCursorPosMax()
GetSelectCursorNum() -> outparam: integer
GetRichTextStrLenExcludingTag() -> StrLen: integer
ResetPageIconClicked()
GetNextPageIconClicked() -> OutClicked: boolean
OldSelectCursorOff(InAllClear: boolean)
IsMouseHover() -> OutHover: boolean
MouseHoverOff()
ResetSelectCursor()
```
