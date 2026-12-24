# Blueprints: UI / ButtonHelp

The line that says what each button does, for controller, keyboard and mouse.

How to call or watch them is under [the game's classes](../classes.md).

### BPI_BtnHelpCtrl2_C

Answered by `BP_BtnHelpCtrl2`.

`/Game/Blueprints/UI/ButtonHelp/NewBtnHelp/BPI_BtnHelpCtrl2.BPI_BtnHelpCtrl2_C`, a kind of `Interface`.

```lua
FrameIn(InDirectionType: E_BTN_HELP_DIR, InPositionType: E_BTN_HELP_POS_TYPE, SkipAnimation: boolean) -> NotUse: boolean
FrameIn_AsChildOfCanvas(InDirectionType: E_BTN_HELP_DIR, InPositionType: E_BTN_HELP_POS_TYPE, SkipAnimation: boolean, InCanvasPanel: CanvasPanel) -> InCanvasPanel: CanvasPanel, NotUse: boolean
FrameOut(InDirectionType: E_BTN_HELP_DIR, SkipAnimation: boolean) -> NotUse: boolean
FrameOut_All(SkipAnimation: boolean) -> NotUse: boolean
SkipAnim(InDirectionType: E_BTN_HELP_DIR) -> NotUse: boolean
SetPositionType(InDirectionType: E_BTN_HELP_DIR, InPositionType: E_BTN_HELP_POS_TYPE) -> NotUse: boolean
SetInfo_PresetPattern(InDirectionType: E_BTN_HELP_DIR, InHelpPattern: E_BTN_HELP_SET) -> NotUse: boolean
SetInfo_ManualPattern(InDirectionType: E_BTN_HELP_DIR, InHelpPattern: list of BtnHelpInfo) -> NotUse: boolean
GetBtnHelpAnimState(InDirectionType: E_BTN_HELP_DIR) -> State: E_BTN_HELP_UI_STATE
SetVisibility(InDirectionType: E_BTN_HELP_DIR, IsVisible: boolean) -> NotUse: boolean
GetVisibility(InDirectionType: E_BTN_HELP_DIR) -> IsVisible: boolean
ChangeBtnHelp(InDirectionType: E_BTN_HELP_DIR, ChangeInfo: ST_BtnHelp_ChangeInfo2) -> NotUse: boolean
SetHoldEffect_byMapping(InDirectionType: E_BTN_HELP_DIR, TargetMapping: E_BTN_HELP_MAPPING_KEY_TYPE, IsHold: boolean) -> NotUse: boolean
SetHoldEffect_byIdx(InDirectionType: E_BTN_HELP_DIR, Index: integer, IsHold: boolean) -> NotUse: boolean
SetActiveColor_byMapping(InDirectionType: E_BTN_HELP_DIR, InActiveColorInfo: ST_BtnHelp_ColorInfo_byEnum) -> NotUse: boolean
SetActiveColor_byIdx(InDirectionType: E_BTN_HELP_DIR, InActiveColorInfo: ST_BtnHelp_ColorInfo_byIdx) -> NotUse: boolean
SetActiveColors_byIdx(InDirectionType: E_BTN_HELP_DIR, InActiveColorInfo: list of ST_BtnHelp_ColorInfo_byIdx) -> InActiveColorInfo: list of ST_BtnHelp_ColorInfo_byIdx, NotUse: boolean
GetActiveColor_ByMapping(InDirectionType: E_BTN_HELP_DIR, InTargetMapping: E_BTN_HELP_MAPPING_KEY_TYPE) -> IsActive: boolean
SetActiveColors_byMapping(InDirectionType: E_BTN_HELP_DIR, InActiveColorInfo: list of ST_BtnHelp_ColorInfo_byEnum) -> NotUse: boolean
SetActiveColors_All(InDirectionType: E_BTN_HELP_DIR, IsActive: boolean) -> NotUse: boolean
SetActiveColor_Reserve(InDirectionType: E_BTN_HELP_DIR, InActiveColorInfo: ST_BtnHelp_ColorInfo_byIdx) -> NotUse: boolean
SetActiveColors_Reserve(InDirectionType: E_BTN_HELP_DIR, InActiveColorInfo: list of ST_BtnHelp_ColorInfo_byIdx) -> InActiveColorInfo: list of ST_BtnHelp_ColorInfo_byIdx, NotUse: boolean
CancelReserveColors(InDirectionType: E_BTN_HELP_DIR) -> NotUse: boolean
SetHoldEffect_All2(InDirectionType: E_BTN_HELP_DIR, IsHold: boolean) -> NotUse: boolean
SetIconMode(IsGamePad: boolean) -> NotUse: boolean
AddWidgetToNormalViewport(InDirectionType: E_BTN_HELP_DIR) -> NotUse: boolean
```

### BP_BtnHelpCtrl2_C

Runs it. It also has the functions of [`ButtonHelpBase`](../classes/ButtonHelpBase.md).

`/Game/Blueprints/UI/ButtonHelp/NewBtnHelp/BP_BtnHelpCtrl2.BP_BtnHelpCtrl2_C`, a kind of `ButtonHelpBase`.

```lua
Init()
End()
SetMainAnimState(InDirectionType: E_BTN_HELP_DIR, InState: E_BTN_HELP_UI_STATE)
Tick_Base()
Tick_FrameIn(InDirectionType: E_BTN_HELP_DIR)
Tick_FrameOut(InDirectionType: E_BTN_HELP_DIR)
ReflectReserveColorInfo(InDirectionType: E_BTN_HELP_DIR)
Tick_ChangeFrameOut(InDirectionType: E_BTN_HELP_DIR)
GetKeyboardBG() -> Resource: MaterialInstance
```

### BPI_KeyboardIcon_C

Answered by `WB_KeyboardIcon`.

`/Game/Blueprints/UI/ButtonHelp/NewBtnHelp/KeyboardHelp/BPI_KeyboardIcon.BPI_KeyboardIcon_C`, a kind of `Interface`.

```lua
BPI_SetIconSize(InIconSize: E_BTN_ICON_SIZE) -> Ret: boolean
BPI_SetKeyInfo(InKeyInfo: Key) -> Ret: boolean
BPI_SetIconColor(InColor: LinearColor) -> Ret: boolean
BPI_SetIconColor_ByActiveState(InActiveColor: boolean) -> Ret: boolean
BPI_GetKeyText() -> KeyboardText: text
BPI_GetKeyTextFont() -> Font: SlateFontInfo
BPI_GetSsPlayerFrame() -> AnimFrame: integer
BPI_IsExternalFontIcon() -> IsExternalFont: boolean
BPI_UpdateParts() -> Ret: boolean
```

### BPI_MouseIcon_C

Answered by `WB_MouseIcon`.

`/Game/Blueprints/UI/ButtonHelp/NewBtnHelp/KeyboardHelp/BPI_MouseIcon.BPI_MouseIcon_C`, a kind of `Interface`.

```lua
BPI_SetIconSize(InSize: E_BTN_ICON_SIZE) -> Ret: boolean
BPI_SetIcon(InType: E_BTN_HELP_MOUSE_ICON_TYPE) -> Ret: boolean
BPI_SetIconColor(InColor: LinearColor) -> Ret: boolean
BPI_SetIconColor_ByActiveState(IsActiveColor: boolean) -> Ret: boolean
```

### WB_ExternalFontIcon_C

A key, or a button of the mouse.

`/Game/Blueprints/UI/ButtonHelp/NewBtnHelp/KeyboardHelp/WB_ExternalFontIcon.WB_ExternalFontIcon_C`, a kind of `UserWidget`.

```lua
SetIconSize(InSize2: E_BTN_ICON_SIZE)
SetIcon(InKeyInfo: Key)
SetIconColor(InColor: LinearColor)
```

### WB_MouseAndKeyboardIcon_C

A key, or a button of the mouse.

`/Game/Blueprints/UI/ButtonHelp/NewBtnHelp/KeyboardHelp/WB_MouseAndKeyboardIcon.WB_MouseAndKeyboardIcon_C`, a kind of `UserWidget`.

```lua
SetIconInfo(InKeyInfo: Key)
SetIconSize(InIconSize2: E_BTN_ICON_SIZE)
SetIconColor(InColor: LinearColor)
SetIconColor_ByActiveState(IsActiveColor: boolean)
SetClickedReactMapping(OnClickedReactType: E_BTN_HELP_MAPPING_KEY_TYPE, OnClickedReactIdx: integer)
UpdateButtonS5()
IsMouseIcon() -> IsMouse: boolean
IsExternalFont() -> IsExternalFont: boolean
GetKeyText() -> KeyboardText: text
GetKeyTextFont() -> Font: SlateFontInfo
GetKeyboardIconSsPlayerFrame() -> KeyboardText: integer
```

### WB_BtnHelp2_C

The line, and one entry.

`/Game/Blueprints/UI/ButtonHelp/NewBtnHelp/WB_BtnHelp2.WB_BtnHelp2_C`, a kind of `UserWidget`.

```lua
Init()
ResetPartsParam()
PlayAnim_Setup()
PlayAnim_In()
PlayAnim_Out()
PlayAnim_Loop()
SetHelpInfo(InInfo: list of BtnHelpInfo) -> InInfo: list of BtnHelpInfo
SetPosType(PosType: E_BTN_HELP_POS_TYPE)
SetDirectionType(HelpDir: E_BTN_HELP_DIR)
SetDispMode(IsGamePad: boolean)
GetNowAssignAnim() -> AnimationName: name, IsPlaying: boolean
UpdateBasePos()
SetActiveColor(BtnHelpIdx: integer, IsActiveColor: boolean)
SetHoldEffect(BtnHelpIdx: integer, IsDrawEffect: boolean)
SetActiveColor_All(IsActiveColor: boolean)
SetHoldEffect_All(IsDrawEffect: boolean)
GetActiveColor(BtnHelpIdx: integer) -> IsActive: boolean
UpdateHelpPos()
ReloadKeyboardText()
SetHelpMaxNum(InHelpMaxNum: integer)
GetHelpMaxNum() -> BtnHelpMaxNum: integer
```

### WB_BtnHelpSlot2_C

The line, and one entry.

`/Game/Blueprints/UI/ButtonHelp/NewBtnHelp/WB_BtnHelpSlot2.WB_BtnHelpSlot2_C`, a kind of `UserWidget`.

```lua
ResetParam()
SetHelpInfo2(InInfo2: BtnHelpInfo) -> InInfo2: BtnHelpInfo
SetActiveColor(IsActiveColor: boolean)
SetHoldEffect(IsDrawEffect: boolean)
SetCollapsedHoldEffect(IsCollapsed: boolean)
GetActiveColor() -> IsActiveColor: boolean
GetTextEndOffset() -> OffsetX: number
GetNowTextWidth() -> Width: number
GetLastCharWidth() -> LastCharWidth: number
SetDispMode(IsGamePad: boolean)
UpdatePartsLayout()
ReloadKeyboardText()
UpdateHoverKeyboardHelp()
UpdateClickKeyboardHelp()
ResetClickedKeyboardHelpInfo()
OnClickedKeyboardHelp(OnClickedHelpType: E_BTN_HELP_MAPPING_KEY_TYPE, OnClickedHelpIdx: integer)
OnReleasedKeyboardHelp(OnClickedHelpType: E_BTN_HELP_MAPPING_KEY_TYPE, OnClickedHelpIdx: integer)
```

### WB_BtnHelp_ActionMappingIcon_C

The picture of whatever key an action has now. It also has the functions of [`BtnHelp_ActionMappingIconBase`](../classes/BtnHelp_ActionMappingIconBase.md).

`/Game/Blueprints/UI/ButtonHelp/NewBtnHelp/WB_BtnHelp_ActionMappingIcon.WB_BtnHelp_ActionMappingIcon_C`, a kind of `BtnHelp_ActionMappingIconBase`.

```lua
Init()
SetSize(InSIze2: E_BTN_ICON_SIZE)
SetTranslation(InTranslation: Vector2D)
SetInfo(InHelpMappingType: E_BTN_HELP_MAPPING_KEY_TYPE)
SetColor(InColor: LinearColor)
SetColor_ByActiveState(IsActive: boolean)
SetDispMode(IsGamePad: boolean)
ReloadPadIcon()
ReloadKeyboardText()
OnClickedKeyboardIcon(OnClickedHelpType: E_BTN_HELP_MAPPING_KEY_TYPE, OnClickedHelpIdx: integer)
OnReleasedKeyboardIcon(OnClickedHelpType: E_BTN_HELP_MAPPING_KEY_TYPE, OnClickedHelpIdx: integer)
GetClickedKeyboardIconInfo() -> HelpMappingType: E_BTN_HELP_MAPPING_KEY_TYPE, DiscIconLastIdx: integer
UpdateKeyboardIconPos()
GetCurrentMappingType() -> MappingType: E_BTN_HELP_MAPPING_KEY_TYPE
```

### WB_BtnIcon2_C

A controller's button.

`/Game/Blueprints/UI/ButtonHelp/NewBtnHelp/WB_BtnIcon2.WB_BtnIcon2_C`, a kind of `UserWidget`.

```lua
OnChangePlatformSetting()
SetButtonSize(InSize2: E_BTN_ICON_SIZE)
SetButtonIcon(inType: E_BTN_HELP_MAPPING_KEY_TYPE)
SetButtonColor(InColor: LinearColor)
SetButtonColor_ByActiveState(IsActiveColor: boolean)
UpdatePlatfrormTexture()
Tick_UpdateIcon()
```
