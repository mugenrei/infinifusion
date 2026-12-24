# Blueprints: Facility / Blueprints

What the shop and the World of Shadows share.

How to call or watch them is under [the game's classes](../classes.md).

### BP_FacilityMenuCtrlBase_C

The same, with a menu of choices.

`/Game/Blueprints/Facility/Blueprints/BP_FacilityMenuCtrlBase.BP_FacilityMenuCtrlBase_C`, a kind of `BP_FacilityMsgCtrlBase_C`.

```lua
RequestSelectMenu(MenuName: list of name, MenuCursorPos: integer, MenuNewIocn: list of boolean, MenuOpenDelay: number, bMenuWaitMsg: boolean, WindowMessage: name, bWindowExcution: boolean, bWindowSystemMsg: boolean, SpeakingActor: Actor, ButtonFastToneDown: boolean) -> MenuName: list of name, MenuNewIocn: list of boolean, bOk: boolean
RequestCloseSelectMenu(bWindowClose: boolean, bWindowExcution: boolean) -> bOk: boolean
ClearRequestSeletMenuInfo()
ApplyReuestSelectMenu() -> bReq: boolean
ClearSeletMenuInfo()
ApplyRequestYesNoMenu() -> bOk: boolean
UpdateSelectMenuInput(bPlayActionSE: boolean, bPlayCancelSE: boolean, bPlayCursorSE: boolean, bPlayMessageSE: boolean) -> bAction: boolean, bCancel: boolean, bMoveCursor: boolean, bSkipMessage: boolean
IsOpenSelectMenu() -> bOpen: boolean
GetSelectMenuCursorPos() -> CursorPos: integer
RequestSelectMenuMultiMsg(MenuName: list of name, MenuCursorPos: integer, MenuNewIocn: list of boolean, MenuOpenDelay: number, bMenuWaitMsg: boolean, WindowMessageList: list of name, bWindowExcution: boolean, bWindowSystemMsg: boolean, ButtonFastToneDown: boolean) -> MenuName: list of name, MenuNewIocn: list of boolean, WindowMessageList: list of name, bOk: boolean
RequestSelectMenuTagValue(MenuName: list of name, MenuCursorPos: integer, MenuNewIocn: list of boolean, MenuOpenDelay: number, bMenuWaitMsg: boolean, WindowMessage: name, WindowTagInfo: list of FacilityMsgTagInfo, bWindowExcution: boolean, bWindowSystemMsg: boolean, ButtonFastToneDown: boolean) -> MenuName: list of name, MenuNewIocn: list of boolean, WindowTagInfo: list of FacilityMsgTagInfo, bOk: boolean
RequestYesNoMenu(MenuOpenDelay: number, WindowMessage: name, bWindowExcution: boolean, bWindowSystemMsg: boolean, SpeakingActor: Actor) -> bOk: boolean
RequestYesNoMenuTagValue(MenuOpenDelay: number, WindowMessage: name, WindowTagInfo: list of FacilityMsgTagInfo, bWindowExcution: boolean, bWindowSystemMsg: boolean, SpeakingActor: Actor) -> WindowTagInfo: list of FacilityMsgTagInfo, bOk: boolean
CheckRequestWait() -> bWait: boolean
RequestSelectMenuBase(MenuName: list of name, MenuCursorPos: integer, MenuNewIocn: list of boolean, MenuOpenDelay: number, bMenuWaitMsg: boolean, bWindowExcution: boolean, WindowMessage: name, bWindowNextIcon: boolean, bWindowSystemMsg: boolean, SpeakingActor: Actor, ButtonFastToneDown: boolean) -> MenuName: list of name, MenuNewIocn: list of boolean, bOk: boolean
MoveMouseSelectCursor(InPosition: integer) -> OutIndex: integer
```

### BP_FacilityMsgCtrlBase_C

The line of text the owner says.

`/Game/Blueprints/Facility/Blueprints/BP_FacilityMsgCtrlBase.BP_FacilityMsgCtrlBase_C`, a kind of `ActorComponent`.

```lua
ReqOutWindw()
InitCtrl(ScriptAsset: ScriptMessageAsset) -> bOK: boolean
EndCtrl() -> bOk: boolean
IsValidCtrl() -> bValid: boolean
InWindow(bExecution: boolean)
OutWindow(bExecution: boolean)
RequestMessage(Label: name, bExecution: boolean, bNextIcon: boolean, bSystemMsg: boolean, SpeakingActor: Actor, ButtonFastToneDown: boolean) -> bOk: boolean
RequestMessageTagValue(Label: name, TagInfo: list of FacilityMsgTagInfo, bExecution: boolean, bNextIcon: boolean, bSystemMsg: boolean, SpeakingActor: Actor, ButtonFastToneDown: boolean) -> TagInfo: list of FacilityMsgTagInfo, bOk: boolean
ApplyMessage() -> bOk: boolean
ClearRequestMessage()
ClearStateInfo()
IsOpenWindow() -> bOpen: boolean
RequestCloseMessage(Excution: boolean) -> bOk: boolean
GetNowMsgIndex() -> NowMsgIndex: integer
GetMsgScriptAsset() -> MsgScriptAsset: ScriptMessageAsset
GetMsgCtrlActor() -> MsgCtrlActor: Actor
RequestMessageIndex(Index: integer, bExecution: boolean, bNextIcon: boolean, bSystemMsg: boolean, SpeakingActor: Actor, ButtonFastToneDown: boolean) -> bOk: boolean
IsCompletedMsg() -> bFinished: boolean
RequestCompleMessage() -> bOk: boolean
ApplyMessageComplete() -> bOk: boolean
UpdateMessageInput(bPlaySE: boolean, bSelectMenu: boolean) -> bRunningMsg: boolean, bCompleteMsg: boolean, bReqCompleteMsg: boolean, bReqNextPage: boolean, bMW_Off: boolean
CheckButtonNext(bSelectMenu: boolean) -> boolean
IsRunningMsg() -> bRunning: boolean
IsRequestMessage() -> boolean
IsDispMessage() -> boolean
IsRunningWindowAnim() -> boolean
CheckButtonFast() -> boolean
CheckButtonAuto() -> boolean
StartLipSync()
StopLipSync()
DestoryLipSyncActor()
ClearLipSync()
SetButtonhelpFunction(Is: boolean)
UpdateButtonHelpAppearance()
CheckVoice() -> IsEnd: boolean
ClearButtonHelpAppearance()
CheckStopLipSync()
```
