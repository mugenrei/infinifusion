# Blueprints: Unit / Blueprints

The World of Shadows. Its rules are in [fusion](../rules/fusion.md).

How to call or watch them is under [the game's classes](../classes.md).

### BPI_UniteCtrlBase_C

Answered by `BP_UniteCtrl`.

`/Game/Blueprints/Unit/Blueprints/BPI_UniteCtrlBase.BPI_UniteCtrlBase_C`, a kind of `Interface`.

```lua
UniteGetMenuCtrl() -> IMenuCtrl: BPI_UniteMenuCtrl_C
UniteGetCharaPanelCtrl() -> ICharaPanel: BPI_UniteCharaPanelCrtl_C
UniteGetSkillPanelCtrl() -> ISkillPanel: BPI_CampSkillCtrl_C
UniteStartEventTutorial() -> bStart: boolean
UniteIsPlayEventTutorial() -> bPlay: boolean
UniteBgCtrl() -> bDisp: boolean
UniteStartFlash() -> bOh: boolean
UniteIsPlayFlash() -> bPlay: boolean
```

### BPI_UniteInheritCtrl_C

Answered by `BP_UniteCtrl`.

`/Game/Blueprints/Unit/Blueprints/BPI_UniteInheritCtrl.BPI_UniteInheritCtrl_C`, a kind of `Interface`.

```lua
BPI_UniteGetInheritUICtrl() -> InheritUICtrl: BPI_InheritStatusUICtrl_C
BPI_UniteInheritScrollUp() -> Result: E_SKILLINHERIT_RESULT
BPI_UniteInheritScrollDown() -> Result: E_SKILLINHERIT_RESULT
BPI_UniteInheritScrollPageUp() -> Result: E_SKILLINHERIT_RESULT
BPI_UniteInheritScrollPageDown() -> Result: E_SKILLINHERIT_RESULT
BPI_UniteInheritDecisionButton() -> Result: E_SKILLINHERIT_RESULT
BPI_UniteInheritCancelButton() -> Result: E_SKILLINHERIT_RESULT
BPI_UniteInheritEndButton() -> Result: E_SKILLINHERIT_RESULT
BPI_UniteUpdateInheritUI() -> bOk: boolean
BPI_UniteInheritIsAbleKeyPepeatUp() -> bAble: boolean
BPI_UniteInheritIsAbleKeyPepeatDown() -> bAble: boolean
BPI_UniteInheritGetListPos() -> OutParentTop: integer, OutParentCurrent: integer, OutChildTop: integer, OutChildCategory: integer, OutChildCurrent: integer
BPI_UniteInheritHoveredSlot(isMain: boolean, index: integer) -> Result: E_SKILLINHERIT_RESULT
BPI_UniteInheritClickedSlot(isMain: boolean, index: integer) -> moveResult: E_SKILLINHERIT_RESULT, decisionResult: E_SKILLINHERIT_RESULT
BPI_UniteInheritWheelUp(MainHover: boolean, SubHover: boolean, HoverPos: integer) -> TopMoved: boolean, CursorMoved: boolean, IsCurrentList: boolean
BPI_UniteInheritWheelDown(MainHover: boolean, Sub: boolean, HoverPos: integer) -> TopMoved: boolean, CursorMoved: boolean, IsCurrentList: boolean
BPI_UniteInheritDraggedScrollBar(IsMain: boolean, NewTopPos: integer) -> TopMoved: boolean, CursorMoved: boolean, IsCurrentList: boolean
BPI_UniteInheritSetUIVisibility(Visibility: ESlateVisibility) -> Success: boolean
BPI_UniteIheritSetStatusUIBtnHelpStatus(Visibility: boolean) -> Success: boolean
```

### BPI_UniteLevel_C

Answered by `LV_m114_BG`, `LV_m114_BG_unite_iti_test`.

`/Game/Blueprints/Unit/Blueprints/BPI_UniteLevel.BPI_UniteLevel_C`, a kind of `Interface`.

```lua
BPI_GetCamera() -> Actor: Actor
BPI_GetSozaiPos() -> Pos: list of Transform
BPI_GetResultDevilPos() -> Pos: Transform
BPI_GetSelectDevilPos() -> Pos: Transform
BPI_GetSophia() -> Pawn: Pawn
BPI_GetNahobino() -> Pawn: Pawn, SkeletalMesh: SkeletalMeshActor
BPI_GetSophiaCamera() -> Actor: Actor
BPI_GetBGCamera() -> Actor: Actor
BPI_GetPlayerCamera() -> Actor: Actor
BPI_GetStatusCamera() -> Actor: Actor
BPI_GetStatusDirectionalLight() -> Lights: list of DirectionalLight
BPI_Get_TopCamera() -> camera: CameraActor
BPI_Get_TopSophiaPos() -> Pos: Transform
BPI_Get_DetailCamera() -> camera: CameraActor
BPI_Get_Sophia_GazeTarget() -> target: SceneComponent
BPI_Get_kamiwaza_camera() -> camera: CameraActor
BPI_Get_Kamizawa_PlayerPos() -> Pos: Transform
BPI_EnableSophiaLight()
BPI_DisableSophiaLight()
BPI_EnablePlayerLight()
BPI_DisablePlayerLight()
BPI_Get Sophia_Gazetarget_Detail() -> target: SceneComponent
BPI_GetBGDirectionalLight() -> Light: DirectionalLight
BPI_GetPostProcessVolume() -> PostProcessVolume: PostProcessVolume
BPI_KamuiGetEffect()
```

### BPI_UniteMenuCtrl_C

Answered by `BP_UniteMenuCtrl`.

`/Game/Blueprints/Unit/Blueprints/BPI_UniteMenuCtrl.BPI_UniteMenuCtrl_C`, a kind of `Interface`.

```lua
IRequestMenu(MenuName: list of name, MenuCursorPos: integer, MenuNewIocn: list of boolean, bMenuWaitMsg: boolean, WindowMessage: name, bWindowExcution: boolean, bWindowSystemMsg: boolean) -> MenuName: list of name, MenuNewIocn: list of boolean, bOk: boolean
IRequestCloseMenu(bWindowClose: boolean, bWindowExcution: boolean) -> bOk: boolean
IRequestMenuMultiMsg(MenuName: list of name, MenuCursorPos: integer, MenuNewIocn: list of boolean, bMenuWaitMsg: boolean, WindowMessageList: list of name, bWindowExcution: boolean, bWindowSystemMsg: boolean) -> MenuName: list of name, MenuNewIocn: list of boolean, WindowMessageList: list of name, bOk: boolean
IRequestMenuTagValue(MenuName: list of name, MenuCursorPos: integer, MenuNewIocn: list of boolean, bMenuWaitMsg: boolean, WindowMessage: name, WindowTagInfo: list of FacilityMsgTagInfo, bWindowExcution: boolean, bWindowSystemMsg: boolean) -> MenuName: list of name, MenuNewIocn: list of boolean, WindowTagInfo: list of FacilityMsgTagInfo, bOk: boolean
IRequestMenuYesNo(WindowMessage: name, bWindowExcution: boolean, bWindowSystemMsg: boolean) -> bOk: boolean
IRequestMenuYesNoTagValue(WindowMessage: name, WindowTagInfo: list of FacilityMsgTagInfo, bWindowExcution: boolean, bWindowSystemMsg: boolean) -> WindowTagInfo: list of FacilityMsgTagInfo, bOk: boolean
IUpdateMenuInput(bPlayActionSE: boolean, bPlayCancelSE: boolean, bPlayCursorSE: boolean, bPlayMessageSE: boolean) -> bAction: boolean, bCancel: boolean, bMoveCursor: boolean, bSkipMessage: boolean
IGetMenuCursorPos() -> CursorPos: integer
IIsOpenMenu() -> bOpen: boolean
IRequestMessage(Label: name, bExecution: boolean, bNextIcon: boolean, bSystemMsg: boolean) -> bOk: boolean
IRequestMessageTagValue(Label: name, TagInfo: list of FacilityMsgTagInfo, bExecution: boolean, bNextIcon: boolean, bSystemMsg: boolean) -> TagInfo: list of FacilityMsgTagInfo, bOk: boolean
IRequestCloseMessage(bExcution: boolean) -> bOk: boolean
IUpdateMessageInput(bPlaySE: boolean) -> bRunningMsg: boolean, bCompleteMsg: boolean, bReqCompleteMsg: boolean, bReqNextPage: boolean, bMW_Off: boolean
IIsOpenWindow() -> bOpen: boolean
```

### BPI_UniteMsgCtrl_C

Answered by `BP_UniteCtrl`.

`/Game/Blueprints/Unit/Blueprints/BPI_UniteMsgCtrl.BPI_UniteMsgCtrl_C`, a kind of `Interface`.

```lua
BPI_GetSophia() -> Pawn: Pawn
```

### BP_UniteCtrl_C

Runs it. Its data and what it works out are in the native class it is a kind of. It also has the functions of [`UniteCtrl`](../classes/UniteCtrl.md).

`/Game/Blueprints/Unit/Blueprints/BP_UniteCtrl.BP_UniteCtrl_C`, a kind of `UniteCtrl`.

```lua
FirstGazeSet(First: boolean)
CameraChange_PlayerView(view: boolean)
CameraChange_SophiaView(view: boolean)
Evt_EndTutorial()
Evt_StartTutorial()
Evt_Exit()
Evt_ExitFadeOut()
Evt_CallEnd()
Evt_FadeEnd()
InUniteBGM()
OutUniteBGM()
FlowChange(Flow: E_UniteFlow)
FlowRun(Flow: E_UniteFlow, DeltaSeconds: number) -> NextFlow: E_UniteFlow
FlowEnd(Flow: E_UniteFlow)
FlowUpdate(DeltaSeconds: number)
FlowInit_TopMenu(Menu: E_UniteMenu)
FlowRun_TopMenu(DeltaSeconds: number) -> NextFlow: E_UniteFlow
FlowEnd_TopMenu()
FlowInit_PartyInfo()
FlowRun_PartyInfo(DeltaSeconds: number) -> NextFlow: E_UniteFlow
FlowEnd_PartyInfo()
FlowInit_UniteDouble()
FlowRun_UniteDouble(DeltaSeconds: number) -> NextFlow: E_UniteFlow
FlowEnd_UniteDouble()
FlowInit_BibleBrowse()
FlowRun_BibleBrowse(DeltaSeconds: number) -> NextFlow: E_UniteFlow
FlowEnd_BibleBrowse()
FlowInit_BibleRewrite()
FlowRun_BibleRewrite(DeltaSeconds: number) -> NextFlow: E_UniteFlow
FlowEnd_BibleRewrite()
FlowInit_UniteSearch(bUseDevilBook: boolean)
FlowRun_UniteSearch(DeltaSeconds: number) -> NextFlow: E_UniteFlow
FlowEnd_UniteSearch()
FlowInit_Utsusemi()
FlowRun_Utsusemi(DeltaSeconds: number) -> NextFlow: E_UniteFlow
FlowEnd_Utsusemi()
FlowInit_Kamui()
FlowRun_Kamui(DeltaSeconds: number) -> NextFlow: E_UniteFlow
FlowEnd_Kamui()
FlowDataInit()
FlowInit_UniteSpecial()
FlowRun_UniteSpecial(DeltaSeconds: number) -> NextFlow: E_UniteFlow
FlowEnd_UniteSpecial()
FlowInit_OpenInfo()
FlowRun_OpenInfo(DeltaSeconds: number) -> NextFlow: E_UniteFlow
FlowEnd_OpenInfo()
FlowInit_Enter()
FlowRun_Enter(DeltaSeconds: number) -> NextFlow: E_UniteFlow
FlowEnd_Enter()
FlowInit_Exit()
FlowRun_Exit(DeltaSeconds: number) -> NextFlow: E_UniteFlow
FlowEnd_Exit()
OpenLocationName(PlayAnim: boolean)
CloseLocationName(PlayAnim: boolean)
SetCamera(InBlendTime: number, Type: integer)
SetViewPlayer(bView: boolean)
SetViewSophia(bView: boolean)
FlowInit_Tutorial()
FlowRun_Tutorial(DeltaSeconds: number) -> NextFlow: E_UniteFlow
FlowEnd_Tutorial()
GetEnterMessage() -> label: name
StartSearchExAsync()
AddUniteMember(bCheckAccident: boolean)
EntryBookForFusionEvent()
FlowInit_UniteDoubleEｘ()
FlowRun_UniteDoubleEx(DeltaSeconds: number) -> NextFlow: E_UniteFlow
FlowEnd_UniteDoubleEx()
```

### BP_UniteTaskBase_C

What its pages have in common.

`/Game/Blueprints/Unit/Blueprints/BP_UniteTaskBase.BP_UniteTaskBase_C`, a kind of `ActorComponent`.

```lua
InitTask(InParam: integer, InParam2: integer) -> OutParam: integer
RunTask(DeltaSeconds: number) -> bDecision: boolean, bCancel: boolean, OutParam: integer
EndTask() -> OutParam: integer
GetMenuCtrl() -> OutIMenuCtrl: BPI_UniteMenuCtrl_C
GetPartyPanelCtrl() -> CharaPanel: BPI_UniteCharaPanelCrtl_C
GetSkillPanelCtrl() -> SkillPanel: BPI_CampSkillCtrl_C
StartEventTutorial()
IsPlayEventTutorial() -> bPlay: boolean
GetInheritCtrl() -> BPIUniteIneritCtrl: BPI_UniteInheritCtrl_C
StartUniteFlash()
IsUniteFlash() -> bPlay: boolean
```

### BP_UniteTaskBibleRewrite_C

Writing a demon of the party into the Compendium as it is now.

`/Game/Blueprints/Unit/Blueprints/BP_UniteTaskBibleRewrite.BP_UniteTaskBibleRewrite_C`, a kind of `BP_UniteTaskBase_C`.

```lua
PanelCategoryToSkillType(InPanelCategory: integer) -> OutSkllType: integer
```

### BP_UniteTaskDoubleExSelect_C

The same with the Compendium.

`/Game/Blueprints/Unit/Blueprints/BP_UniteTaskDoubleExSelect.BP_UniteTaskDoubleExSelect_C`, a kind of `BP_UniteTaskBase_C`.

```lua
GetDevilId() -> OutResultDevil: integer, OutSourceDevil_1: integer, OutSourceDevil_2: integer, OutCost: integer
```

### BP_UniteTaskDoubleSelect_C

Choosing two of the party.

`/Game/Blueprints/Unit/Blueprints/BP_UniteTaskDoubleSelect.BP_UniteTaskDoubleSelect_C`, a kind of `BP_UniteTaskBase_C`.

```lua
GetDevilId() -> OutResultDevil: integer, OutSourceDevil_1: integer, OutSourceDevil_2: integer
```

### BP_UniteTaskKamui_C

Learning Miracles.

`/Game/Blueprints/Unit/Blueprints/BP_UniteTaskKamui.BP_UniteTaskKamui_C`, a kind of `BP_UniteTaskBase_C`.

```lua
StartKamuiCtrl()
```

### BP_UniteTaskOpenInfo_C

What the place says as something new opens.

`/Game/Blueprints/Unit/Blueprints/BP_UniteTaskOpenInfo.BP_UniteTaskOpenInfo_C`, a kind of `BP_UniteTaskBase_C`.

```lua
GetOpenDevilID() -> NewDevilID: integer
GetOpenSpDevilID() -> NewDevilID: integer
StepOpenSpDevil() -> bEnd: boolean
StepOpenKamui() -> bEnd: boolean
StepOpenBase(InList: list of integer, InPreMsgLabel: name, InOpenMsgLabel: name) -> InList: list of integer, InPreMsgLabel: name, InOpenMsgLabel: name, bEnd: boolean
StepEvTutorial() -> bEnd: boolean
CheckNeedMessage() -> bNeed: boolean
CheckUniteAfterEvent() -> bNeed: boolean
```

### BP_UniteTaskSearchSelect_C

Choosing the result.

`/Game/Blueprints/Unit/Blueprints/BP_UniteTaskSearchSelect.BP_UniteTaskSearchSelect_C`, a kind of `BP_UniteTaskBase_C`.

```lua
GetDevilId() -> OutResultDevil: integer, OutSourceDevil_1: integer, OutSourceDevil_2: integer, OutCost: integer
```

### BP_UniteTaskSkillInherit_C

Choosing the skills that are passed on.

`/Game/Blueprints/Unit/Blueprints/BP_UniteTaskSkillInherit.BP_UniteTaskSkillInherit_C`, a kind of `BP_UniteTaskBase_C`.

```lua
OpenUI()
OpenUIForDefenceAishou()
CloseUI(Immediate: boolean)
IsEndUIAnim() -> bEnd: boolean
UpdateUI()
GetUICtrl() -> InheritUICtrl: BPI_InheritStatusUICtrl_C
UpdateInput() -> bNext: boolean, bBack: boolean, update: boolean, bError: boolean
IsKeyCheckBase(ActionMapping: E_ACTION_MAPPING_TYPE, bAbleKeyPepeat: boolean) -> bInput: boolean
IsKeyPepeatUp() -> bOutAble: boolean
IsKeyPepeatDown() -> bOutAble: boolean
UpdateDefenceInput() -> bNext: boolean, bBack: boolean, update: boolean
UpdateStatusCheckInput() -> bNext: boolean, bBack: boolean, update: boolean
RunSkillInherit() -> bOutDecison: boolean, bOutCancel: boolean
RunDefenceAishou() -> bOutDecison: boolean, bOutCancel: boolean
StartNextEffcet()
IsPlayNextEffect() -> bPlay: boolean
SetButtonHelp(InType: integer)
ReqeuestErrorMessage()
SetUniteCost(Cost: integer)
UpdatePreUiCloseTime(InTime: number)
StartPreUiClose()
CloseCmnHelp()
RestartCmnHelp()
OnClickedParentSlot(Index: integer)
OnClickedRightSlot(Index: integer)
OnHoveredParentSlot(Index: integer)
OnHoveredRightSlot(Index: integer)
OnMovedParentScrollBarbyMouse(NewOffset: integer)
OnMovedRightScrollBarbyMouse(NewOffset: integer)
SetMouseMediator()
```

### BP_UniteTaskSpecialSelect_C

Special fusion.

`/Game/Blueprints/Unit/Blueprints/BP_UniteTaskSpecialSelect.BP_UniteTaskSpecialSelect_C`, a kind of `BP_UniteTaskBase_C`.

```lua
GetDevilId() -> OutResultDevil: integer, OutSourceDevil_1: integer, OutSourceDevil_2: integer, OutSourceDevil_3: integer, OutSourceDevil_4: integer, OutCost: integer
```

### BP_UniteTaskTopMenu_C

The first menu.

`/Game/Blueprints/Unit/Blueprints/BP_UniteTaskTopMenu.BP_UniteTaskTopMenu_C`, a kind of `BP_UniteTaskBase_C`.

```lua
CreateMenu(Menu: E_UniteMenu, bNext: boolean, bPrev: boolean) -> bOk: boolean
IsOpenMenu(Menu: E_UniteMenu) -> bOpen: boolean
GetMenuTextLabel(Menu: E_UniteMenu) -> MenuName: name, MenuInfo: name
GetSelectMenu() -> OutSelectMenu: E_UniteMenu
FindMenuList(InSelectMenu: E_UniteMenu) -> OutSelectMenu: E_UniteMenu, OutMenuList: list of E_UniteMenu
FindMenuListNext(InSelectMenu: E_UniteMenu) -> OutSelectMenu: E_UniteMenu, OutMenuList: list of E_UniteMenu
FindMenuListPrev(InSelectMenu: E_UniteMenu) -> OutSelectMenu: E_UniteMenu, OutMenuList: list of E_UniteMenu
CreateMenuList(Menu: E_UniteMenu, bNext: boolean, bPrev: boolean) -> OutSelectMenu: E_UniteMenu, OutMenuList: list of E_UniteMenu
CreateMenuUI(SelectMenu: E_UniteMenu, MenuList: list of E_UniteMenu) -> MenuList: list of E_UniteMenu, bOk: boolean
CheckNewDisp(InSelectMenu: E_UniteMenu) -> bOutDisp: boolean
```

### BP_UniteTaskTutorial_C

Its tutorials.

`/Game/Blueprints/Unit/Blueprints/BP_UniteTaskTutorial.BP_UniteTaskTutorial_C`, a kind of `BP_UniteTaskBase_C`.

```lua
FindMenuList(InSelectMenu: E_UniteTutorialMenu) -> OutSelectMenu: E_UniteTutorialMenu, OutMenuList: list of E_UniteTutorialMenu
FindMenuListNext(InSelectMenu: E_UniteTutorialMenu) -> OutSelectMenu: E_UniteTutorialMenu, OutMenuList: list of E_UniteTutorialMenu
FindMenuListPrev(InSelectMenu: E_UniteTutorialMenu) -> OutSelectMenu: E_UniteTutorialMenu, OutMenuList: list of E_UniteTutorialMenu
GetMenuTitleLabel(Menu: E_UniteTutorialMenu) -> MenuName: name
GetMenuMsgLabel(Menu: E_UniteTutorialMenu) -> MsgName: name
IsOpenMenu(Menu: E_UniteTutorialMenu) -> bOpen: boolean
CreateMenuList(Menu: E_UniteTutorialMenu, bNext: boolean, bPrev: boolean) -> OutSelectMenu: E_UniteTutorialMenu, OutMenuList: list of E_UniteTutorialMenu
CreateMenuUI(SelectMenu: E_UniteTutorialMenu, MenuList: list of E_UniteTutorialMenu) -> MenuList: list of E_UniteTutorialMenu, bOk: boolean
IsNewDisp(InSelectMenu: E_UniteTutorialMenu) -> bOutDisp: boolean
UpdateMenu() -> bNext: boolean, bPrev: boolean
UpdateTutorialWindow() -> bNext: boolean, bPrev: boolean
GetForwardMsgLabel(Menu: E_UniteTutorialMenu) -> MenuName: name
GetTutorialType(Menu: E_UniteTutorialMenu) -> OutTutoType: E_TUTORIAL_WINDOW_MESSAGE_TYPE
IsUserOpenTurorial() -> bOpen: boolean
```

### BP_UniteTaskUniteEffect_C

The scene of the fusion and its result.

`/Game/Blueprints/Unit/Blueprints/BP_UniteTaskUniteEffect.BP_UniteTaskUniteEffect_C`, a kind of `BP_UniteTaskBase_C`.

```lua
WaitUniteEvLoad2()
WaitUniteEvLoad()
StartUniteEvent()
UnloadEventLevel()
LoadEventLevel()
SetParam(ResultDevil: integer, SourceDevil_1: integer, SourceDevil_2: integer, SourceDevil_3: integer, SourceDevil_4: integer, bAccident: boolean)
SetLevelLocation(EventLevelLocation: Vector)
```

### BP_UniteTaskUtsusemi_C

Fusing with an Essence.

`/Game/Blueprints/Unit/Blueprints/BP_UniteTaskUtsusemi.BP_UniteTaskUtsusemi_C`, a kind of `BP_UniteTaskBase_C`.

```lua
GetDevilId() -> OutResultDevil: integer, OutResultNkmIndex: integer, bOutDefenceAishouMode: boolean
```
