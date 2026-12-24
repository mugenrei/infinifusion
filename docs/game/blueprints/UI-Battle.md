# Blueprints: UI / Battle

What a battle draws. `WB_...` is a picture made in the editor, the actors hold it in the world.

How to call or watch them is under [the game's classes](../classes.md).

### WB_BtlCommandMenu_C

The commands of a turn, and one of them.

`/Game/Blueprints/UI/Battle/BtlCommandMenu/WB_BtlCommandMenu.WB_BtlCommandMenu_C`, a kind of `UserWidget`.

```lua
Start Cursor Input()
Start Cursor Anim()
InitWidget()
AddMenu(Menu: E_BTL_UI_COMMAND, Selectable: boolean)
DecidePos()
PlayTitleAnim(AnimIndex: integer, IsLoop: boolean)
PlayBG Anim(AnimIndex: integer, IsLoop: boolean)
PlayCursorAnim(AnimIndex: integer, IsLoop: boolean)
SlideOut()
SlideIn()
CursorCtrl(Direction: integer) -> CursorMoved: boolean
DecideCursor()
GetResult() -> Return: E_BTL_UI_COMMAND, Selectable: boolean
CreateMenu()
RegisterMenu(PartyData: BtlParty, InitialCursor: E_BTL_UI_COMMAND, ExistNkm: boolean, Escapable: boolean, IsBlock: boolean, IsHeroSleeped: boolean, IsHero: boolean, IsGuest: boolean) -> PartyData: BtlParty
DecideMenuPos(MenuIndex: integer, Widget: Widget)
CreateMenuList(Menu: list of E_BTL_UI_COMMAND, Selectable: list of boolean, IsHero: boolean, ExistNkm: boolean, Escapable: boolean, IsBlock: boolean, IsHeroSleeped: boolean, IsGuest: boolean) -> Menu: list of E_BTL_UI_COMMAND, Selectable: list of boolean
CreateMenuList_Nkm(Menu: list of E_BTL_UI_COMMAND, Selectable: list of boolean) -> Menu: list of E_BTL_UI_COMMAND, Selectable: list of boolean
Constructinit(SSPlayer: SsPlayerWidget) -> SSPlayer: SsPlayerWidget
IsAllSlideInFinished() -> Finished: boolean
SideInImmediately()
DebugCheckDisappeared()
OnListHovered(Result: E_BTL_UI_COMMAND)
OnListClicked(Result: E_BTL_UI_COMMAND)
OnListUnHovered()
MouseWheel(MouseWheelDelta: number)
```

### WB_BtlCommandMenuPart_C

The commands of a turn, and one of them.

`/Game/Blueprints/UI/Battle/BtlCommandMenu/WB_BtlCommandMenuPart.WB_BtlCommandMenuPart_C`, a kind of `UserWidget`.

```lua
Slide Out()
Slide In(DelayRemainTick: integer, Immediately: boolean)
SetSelected(Selected: boolean)
GetAnimPack() -> name
CalcMaterial()
SetSelectable(Selectable: boolean)
GetResult() -> Result: E_BTL_UI_COMMAND, Selectable: boolean
PlayMenuAnim(AnimIndex: integer, IsLoop: boolean)
IsFinishSlideIn() -> isFinished: boolean
IsDisappeared() -> IsDisappeared: boolean
```

### WBPI_BtlCommon_C

Answered by `WB_BtlCommandMenu`, `WB_BtlListMenuPart`, `WB_BtlListMenu`, `WB_BtlNumericalValue`, `WB_BtlTargetDevil_AishouNotice`, `WB_BtlTargetDevil_Aishou`, `WB_BtlTargetDevil_HP`, `WB_BtlTargetDevil_Info`, `WB_BtlUtilIcon`.

`/Game/Blueprints/UI/Battle/BtlCommon/WBPI_BtlCommon.WBPI_BtlCommon_C`, a kind of `Interface`.

```lua
Appear(Rate: number, Immediately: boolean)
Disappear(Rate: number, Immediately: boolean)
IsDisappeared() -> IsDisappeared: boolean
InitDisappeared()
CallTick(Delta: number)
```

### WB_BtlListMenu_C

The list of skills or items, and one line.

`/Game/Blueprints/UI/Battle/BtlListMenu/WB_BtlListMenu.WB_BtlListMenu_C`, a kind of `UserWidget`.

```lua
AppearCursor()
PlayBG Anim(AnimIndex: integer, IsLoop: boolean)
PlayDownAnim(AnimIndex: integer, IsLoop: boolean)
PlayUpAnim(AnimIndex: integer, IsLoop: boolean)
PlayTitleAnim(AnimIndex: integer, IsLoop: boolean)
CreateListParts()
SetSkillData(SkillData: list of BtlUISkill_UseData_st) -> SkillData: list of BtlUISkill_UseData_st
SetItemData(ItemData: list of BtlUIItemData) -> ItemData: list of BtlUIItemData
SetInitialCursorIndex(Index: integer)
ApplyInitialPartsData(isComeFromDown: boolean, SetScrollBarPos: boolean)
CalcPartPos(Weight: number) -> Pos: Vector2D, Alpha: number
UpdateListPos(DeltaTime: number)
CalcDestPosWeight(DataIndex: integer) -> DestWeight: number
EaseInOut(Current: number, Dest: number, Alpha: number, Exp: number, DeltaTime: number) -> number, Finished: boolean
GetSelectedListIndex() -> Index: integer
Initialize(IsComeFromDown: boolean, SetScrollBarPos: boolean)
UpdateScrollPos(DeltaTime: number)
ApplyCursorData()
CursorCtrl(Direction: integer) -> CursorMoved: boolean
GetDataLastIndex() -> integer
RequestPooledPart(RequestIndex: integer) -> Part: WB_BtlListMenuPart_C, PoolIndex: integer
RemoveListPart(Part: WB_BtlListMenuPart_C) -> Part: WB_BtlListMenuPart_C
AddListPart(DataIndex: integer, Part: WB_BtlListMenuPart_C, DestPosWeight: number, CurrentPosWeight: number, PoolIndex: integer, AddTop: boolean, ListIndex: integer) -> Part: WB_BtlListMenuPart_C
CalcInitialPartPosWeight(IsComeFromDown: boolean, CurrentIndex: integer, ListTopIndex: integer, ListLastIndex: integer) -> number
GetResult() -> CursorIndex: integer, ID: integer, IsUsable: boolean, IsSkill: boolean
GetInputEnable() -> Enable: boolean
GetLabelConcealed() -> Concealed: boolean
GetSelectedSkillData() -> Data: BtlUISkill_UseData_st
GetSelectedItemData() -> Data: BtlUIItemData
FindPart(ListIndex: integer) -> Part: WB_BtlListMenuPart_C, Valid: boolean
DebugCheckListNum()
DebugCheckDisappeared()
CalcScrollPos()
OnListPartsClicked(Index: integer)
OnWorkScrollBar(Position: number)
MouseWheel(MouseWheelDelta: number)
Debug_GetUsableSkillID(ListIndex: integer) -> SkillID: integer, Usable: boolean
CreateOneListPart()
DebugCheckPartsUsage()
RemoveAllListPart()
```

### WB_BtlListMenuPart_C

The list of skills or items, and one line.

`/Game/Blueprints/UI/Battle/BtlListMenu/WB_BtlListMenuPart.WB_BtlListMenuPart_C`, a kind of `UserWidget`.

```lua
SetSkill(SkillID: integer, Cost: integer, Usable: boolean, Aptitude: integer, CostOk: boolean, DataIndex: integer, NotEnoughMember: boolean)
SetItem(ItemID: integer, Numerator: integer, Denominator: integer, Usable: boolean, DataIndex: integer)
ApplyParam()
ApplyUsable()
PlayBG Anim(AnimIndex: integer, IsLoop: boolean)
GetResult() -> ID: integer, IsUsable: boolean
SetSelected(Selected: boolean, NoPlayAnim: boolean)
SetLabelConceal(IsConcealed: boolean)
IsLabelConcealed() -> IsConcealed: boolean
UpdateBG()
SetAlpha(Alpha: number)
MakeSkillName() -> Name: text
PlayMagatsuhi Anim()
PauseBG Anim()
SetSkillText()
SetItemText()
SetWidgetVisibility(SsPlayer: SsPlayerWidget, Visible: boolean) -> SsPlayer: SsPlayerWidget
SetAllWidgedTick(Enable: boolean)
```

### BPI_BattleMessage_C

Answered by `WB_BtlMessage`.

`/Game/Blueprints/UI/Battle/BtlMessage/BPI_BattleMessage.BPI_BattleMessage_C`, a kind of `Interface`.

```lua
IBattleMessageShow(InMessageID: integer, ShowPos: integer, IsSkillOrItemName: boolean, SkillID: integer, SkillAptitude: integer, ItemID: integer)
IBattleMessageHide()
IBattleMessageSetProgramString(InIndex: integer, InStr: string)
IBattleMessageRemove()
IBattleMessageVisibility(InVisibility: ESlateVisibility)
IBattleMessageSetIconElement(ElementNumber: integer)
```

### WB_BtlInfoMess_C

The line at the top: a skill's name or what happened.

`/Game/Blueprints/UI/Battle/BtlMessage/WB_BtlInfoMess.WB_BtlInfoMess_C`, a kind of `UserWidget`.

```lua
ShowBySkill(skillID: integer, srcActorName: string, dstActorName: string, isMaster: boolean, overwriteSkillMesID: integer)
Hide()
EndSeq()
IsAnimationExcuting() -> NewParam: boolean
IsDispOn() -> retValue: boolean
ShowExtActMess(messageIndex: E_BTL_EXTRA_ACTION, programStr: list of string) -> programStr: list of string
Setup()
ShowByCommonMess(messageID: integer)
ReserveCommonInfoTagParam(String: string)
SetWidgetVisibility(IsVisible: boolean)
ShowByCommonMessLabel(messageIDLabel: name, SelectSkillScriptMessage: boolean)
ShowInfoWindow(InScriptMessage: ScriptMessageAsset, InMessageID: integer, inProgramValue: list of string) -> inProgramValue: list of string
ShowInfoWindowByLabel(InScriptMessage: ScriptMessageAsset, InMessageIDLabel: name, inProgramValue: list of string) -> inProgramValue: list of string
```

### WB_BtlMessage_C

A text over a fighter.

`/Game/Blueprints/UI/Battle/BtlMessage/WB_BtlMessage.WB_BtlMessage_C`, a kind of `UserWidget`.

```lua
SetScriptMessageAsset(inAsset: ScriptMessageAsset)
Show(messageID: integer, ShowPos: integer, IsSkillOrItemName: boolean, SkillID: integer, SkillAptitude: integer, ItemID: integer)
Hide()
SetProgramString(index: integer, inStr: string)
SetProgramNum(index: integer, num: integer)
PlayPanelAnim(AnimIndex: integer, IsLoop: boolean)
CalcShowPos(ShowPos: integer) -> Pos: Vector2D
UpdatePanelPos(DeltaTime: number) -> Finished: boolean
SetItemName(ItemID: integer)
SetSkillName(SkillID: integer, SkillAptitude: integer)
```

### BattleTargetDevilInfoActor_C

Everything shown at a target. It holds the next five.

`/Game/Blueprints/UI/Battle/BtlTargetDevil/BattleTargetDevilInfoActor.BattleTargetDevilInfoActor_C`, a kind of `Actor`.

```lua
GetBIMainWork() -> retValue: BPI_BattleMain_C
GetBIPartySystem() -> ret: BPI_BattleParty_C
PlayHpBar(AddParam: integer, AnimTime: number, Overflow: boolean)
GetWidget_HPBar() -> Widget: WB_BtlTargetDevil_HP_C
IsPlayHpBar() -> IsPlay: boolean
StopPlayHpBar()
DrawSwitch_HpBar(Sw: boolean, UsingDamage: boolean, Use2Line: boolean, Immediately: boolean, IsUseSkipTarget: boolean)
GetPartyData_Hp(partyIndex: integer) -> Hp: integer, HpMax: integer, IsAnalyzed: boolean
UpDateHpBar(UpdateHPGauge: boolean)
DrawSwitch_HpBarIsDraw(Sw: boolean)
SetCharaData()
GetWidget_Name() -> Widget: WB_BtlTargetDevil_Info_C
DrawSwitch_Name(Sw: boolean, Immediately: boolean)
DrawSwich_ComboHitLarge(Sw: boolean)
UpDateCombo()
GetComboWidget() -> AsBattle Target Devil Hit Combo: WB_BtlTargetDevil_HitCombo_C
AddComboHit()
DrawSwich_ComboHitSmall(Sw: boolean)
AutoHide(deltaTime: number)
AttachToCameraManager(sw: boolean)
UpdatePosition()
UpdateHPBarPosition()
GetWidget_Aishou() -> widget: WB_BtlTargetDevil_Aishou_C
DrawSwitch_Aishou(Sw: boolean, Immediately: boolean)
IsNextAct(partyIndex: integer) -> retValue: boolean
GetBIMainInterface() -> retValue: BPI_MainInterface
GetBIMemInterface() -> retValue: BPI_PTMemDataInterface
FindUnit(partyIndex: integer) -> retValue: CharaBase_C
SetAllWidgetMasterVisibility(IsVisible: boolean)
GetWidget_AishouNotice() -> widget: WB_BtlTargetDevil_AishouNotice_C
DrawSwitch_AishouNotice(DefenceAishou: E_ATTRIBUTE_TYPE, IsShowAll: boolean, Sw: boolean, IsSelected: boolean, Immediately: boolean, IsPenetration: boolean)
UpdateDevilInfo()
CalcScreenPos(InTransform: Transform) -> ScreenPosition: Vector2D
SetEnableUpdatePosition(Enable: boolean)
ShowCureExpection(ExpectedHP: integer)
Reregister()
CheckBarriorAishou(BtlCnt: list of integer, BtlCntAttr: E_BTL_CNT) -> BtlCnt: list of integer, Barriored: boolean
CheckKarnAishou(Attr: E_ATTRIBUTE_TYPE, BtlCnt: list of integer) -> BtlCnt: list of integer, Karn: boolean
CheckBreakAishou(Attr: E_ATTRIBUTE_TYPE, BtlCnt: list of integer) -> BtlCnt: list of integer, Break: boolean
AnalyzeCheck(DevID: integer, PartyIndex: integer, Attribute: E_ATTRIBUTE_TYPE) -> IsOpened: boolean
GetInfoHP() -> HP: integer
IsUtsusemiInShop() -> boolean
Calc Utsusemi status() -> Status: E_UI_STATUS_ESSENCE_ICON
OnUnitSelected(PartyIndex: integer)
OnUnitDicided(PartyIndex: integer)
SetButtonVisibility(Vilibility: ESlateVisibility)
OnHPBarDisappeared()
```

### WB_BtlTargetDevil_Aishou_C

Its resistances, and what the chosen skill would do.

`/Game/Blueprints/UI/Battle/BtlTargetDevil/WB_BtlTargetDevil_Aishou.WB_BtlTargetDevil_Aishou_C`, a kind of `UserWidget`.

```lua
SetCharaParam(attr: list of E_ATTRIBUTE_TYPE, AishouData: list of integer, BaseAishouData: list of integer, isOpen: list of boolean) -> attr: list of E_ATTRIBUTE_TYPE, AishouData: list of integer, BaseAishouData: list of integer, isOpen: list of boolean
ResistanceToPackName(Resistance: E_DEFENCE_RESISTANCE, IsOpened: boolean) -> PackIndex: name
GetSSPlayer_Resist(index: integer) -> Resist: SsPlayerWidget
SetResistance(AttrIndex: integer)
PlayBG Anim(AnimIndex: integer, IsLoop: boolean, IsEndOfAnim: boolean)
CompareResistance(A: E_DEFENCE_RESISTANCE, B: E_DEFENCE_RESISTANCE) -> AnimIndex: integer
SetAllWidgetTick(Enable: boolean)
```

### WB_BtlTargetDevil_AishouNotice_C

Its resistances, and what the chosen skill would do.

`/Game/Blueprints/UI/Battle/BtlTargetDevil/WB_BtlTargetDevil_AishouNotice.WB_BtlTargetDevil_AishouNotice_C`, a kind of `UserWidget`.

```lua
SetAishouNotice(DefenceAishou: integer, IsKnown: boolean, IsShowAll: boolean)
PlayAishou(PackName: name, AnimIndex: integer, IsLoop: boolean, IsEndOfAnim: boolean)
AishouAnimCtrl(IsAppear: boolean, IsRefresh: boolean, IsEndOfAnim: boolean)
PlaySelected(AnimIndex: integer, IsLoop: boolean, IsEndOfAnim: boolean)
SetSelect(Select: boolean, Immediately: boolean)
SetAllWidgetTick(Enable: boolean)
```

### WB_BtlTargetDevil_HP_C

Its HP bar.

`/Game/Blueprints/UI/Battle/BtlTargetDevil/WB_BtlTargetDevil_HP.WB_BtlTargetDevil_HP_C`, a kind of `UserWidget`.

```lua
SettingParam(Param: integer, ParamMax: integer, ParamResult: integer, IsAnalyzed: boolean)
StartAddAnim(AddParam: integer, Time: number, Overflow: boolean)
EndAddAnim()
PlayDamageAnim(Time: number)
IsPlayDamageAnim() -> m_PlayDamageAnim: boolean
DebugPrint(InString: string)
PlayHPBarAnim(AnimIndex: integer, IsLoop: boolean, IsEndOfAnim: boolean)
UpDataHPBarColor()
PlayHPBarInnerAnim(AnimIndex: integer, IsLoop: boolean)
SetSsPlayerPartSize(SsPlayer: Widget, PartSize: Vector2D)
ApplyHP Num()
PauseHPBarAnim()
ApplyHPGauge(InnerGauge: integer, Destination: integer)
ShowCureExpection(ExpectedHP: integer)
GetCurrentHP() -> HP: integer
SetAllWidgetTick(Enable: boolean)
```

### WB_BtlTargetDevil_HitCombo_C

The number of hits.

`/Game/Blueprints/UI/Battle/BtlTargetDevil/WB_BtlTargetDevil_HitCombo.WB_BtlTargetDevil_HitCombo_C`, a kind of `UserWidget`.

```lua
GetDigit_2() -> SlateBrush
GetImage(number: integer) -> retImage: Object
GetDigit_1() -> SlateBrush
PlayComboHitAnim()
GetDigit_2S() -> SlateBrush
GetDigit_1S() -> SlateBrush
GetVisibilityS() -> ESlateVisibility
GetVisibilityL() -> ESlateVisibility
ShowLarge()
HideLarge()
ShowSmall()
HideSmall()
SetNowCombo(combo: integer)
AddNowCombo()
SetNextPlusCombo(nextPlusCombo: integer)
```

### WB_BtlTargetDevil_Info_C

Its name, race and level, ailments and what was raised.

`/Game/Blueprints/UI/Battle/BtlTargetDevil/WB_BtlTargetDevil_Info.WB_BtlTargetDevil_Info_C`, a kind of `UserWidget`.

```lua
ApplyDevilName()
ApplyRaceName()
SetInfoParam(m_DevilID: integer, level: integer, BadStatus: integer, Supports: list of integer, EnenrollStatus: integer, IsPlayerSide: boolean, IsUplifting: boolean, IsUtsusemiProduct: boolean, UtsusemiStatus: E_UI_STATUS_ESSENCE_ICON) -> Supports: list of integer
ApplyLv()
PlayBGAnim(AnimIndex: integer, IsLoop: boolean, IsEndOfAnim: boolean)
ApplyBadStatus()
ApplySupport()
GetSupportIcon(index: integer) -> Icon: WB_NSupportIcon_C
ApplyEnenroll()
PlayEndNoticeAnim(index: integer, RemainTurn: integer)
ApplyEssence()
SetButtonVisibility(Visibility: ESlateVisibility)
SetAllWidgetTick(Enable: boolean)
```

### BattleUtilIconActor_C

A sign over a fighter, such as the one who acts.

`/Game/Blueprints/UI/Battle/BtlUtilIcon/BattleUtilIconActor.BattleUtilIconActor_C`, a kind of `Actor`.

```lua
Show(type: E_BTL_UTIL_ICON_TYPE, location: Vector, playRate: number)
IsFinished() -> retValue: boolean
ShowByPartyIndex(type: E_BTL_UTIL_ICON_TYPE, playRate: number, partyIndex: integer, socketName: name)
GetBIPartySystem() -> retValue: BPI_BattleParty_C
GetBIMainWork() -> retValue: BPI_BattleMain_C
UpdateActorPosition(tick: number)
SetWidgetVisibility(IsVisible: boolean)
OnDisappearFInished()
Hide()
```

### WB_BtlUtilIcon_C

A sign over a fighter, such as the one who acts.

`/Game/Blueprints/UI/Battle/BtlUtilIcon/WB_BtlUtilIcon.WB_BtlUtilIcon_C`, a kind of `UserWidget`.

```lua
Show(type: E_BTL_UTIL_ICON_TYPE, life: number, playRate: number)
IsFinished() -> retValue: boolean
PlayIndicatorAnim(IconType: E_BTL_UTIL_ICON_TYPE, AnimIndex: integer, IsLoop: boolean, Rate: number)
SetIconType(IconType: E_BTL_UTIL_ICON_TYPE)
Hide()
```

### BattleNumberActor_C

The numbers of damage and healing.

`/Game/Blueprints/UI/Battle/Number/BattleNumberActor.BattleNumberActor_C`, a kind of `Actor`.

```lua
Show(HP Value: integer, MP Value: integer, hitType: E_BTL_UTIL_ICON_TYPE, level: integer, numEffectType: E_BTL_NUMEFF, socketLocation: Vector, PosOffset: Vector2D, ratio: integer, PlayRate: number, sizeRatio: number, PartyIndex: integer)
IsFinished() -> retValue: boolean
LocationAdjust()
SetWidgetVisibility(InVisibility: boolean)
CalcViewportPos() -> Vector2D
GetMainWork() -> BPI_BattleMain: BPI_BattleMain_C
GetPartySystem() -> PartySystem: BPI_BattleParty_C
Update(Delta: number)
```

### WB_BtlNumber_C

The numbers of damage and healing.

`/Game/Blueprints/UI/Battle/Number/WB_BtlNumber.WB_BtlNumber_C`, a kind of `UserWidget`.

```lua
Show(HP Value: integer, MP Value: integer, hitType: E_BTL_UTIL_ICON_TYPE, level: integer, numEffectType: E_BTL_NUMEFF, ratio: integer, PlayRate: number, sizeRatio: number)
IsFinished() -> retValue: boolean
UpdateAnim(pass: number)
OnDisappearFinished()
Hide()
```

### WB_BtlNumericalValue_C

The numbers of damage and healing.

`/Game/Blueprints/UI/Battle/Number/WB_BtlNumericalValue.WB_BtlNumericalValue_C`, a kind of `UserWidget`.

```lua
SetValue(Value: integer, NumEffect: E_BTL_NUMEFF)
GetValuePosition(Position: integer) -> image: Image, parent: SsPlayerWidget
GetValueSign() -> image: Image, parent: SsPlayerWidget
GetValueHPMP() -> image: SsPlayerWidget, parent: SsPlayerWidget
PlayNumAnim(Anim: SsPlayerWidget, Rate: number, AnimIndex: integer, IsLoop: boolean) -> Anim: SsPlayerWidget
SetColor(NumEff: E_BTL_NUMEFF)
RegisterValueImages()
RegisterValueParents()
PlayHPMP Anim(NumEff: E_BTL_NUMEFF, Rate: number)
CalcValidValuePosition(Value: integer) -> Position: integer
SetAllVisibility(Visibility: ESlateVisibility)
Initialize()
AdjustScale(Parent: SsPlayerWidget) -> Parent: SsPlayerWidget
SetAllWidgetTick(Enable: boolean)
```

### WB_PressIcon_C

The turn icons, and one of them. It also has the functions of [`UIBtlPressIconBase`](../classes/UIBtlPressIconBase.md).

`/Game/Blueprints/UI/Battle/PressIcon/WB_PressIcon.WB_PressIcon_C`, a kind of `UIBtlPressIconBase`.

```lua
EndOfSlideIn()
StartHalfIcon()
InitWidget()
Play IconNumber Anim(AnimIndex: integer, IsLoop: boolean)
Play IconPlate Anim(AnimIndex: integer, isLoop: boolean)
GetSide() -> E_BTL_SIDE
GetHalfIconWidget() -> PressIconParts: UIBtlPressIconPartsBase
ReserveHalfIconStart(Icon: UIBtlPressIconPartsBase)
ReserveEndOfSlideIn(Icon: UIBtlPressIconPartsBase)
CallStartHalfIcon()
ClearEventBinding()
IsHalfIconAddEffectPerforming() -> IsPerforming: boolean
IsWorking() -> IsWorking: boolean
IsDisappeared() -> IsDisappeared: boolean
Update Icons()
AreIconsPlaying() -> playing: boolean
ClearPressArray()
IsIconBreak(PressIcon: PressIcon, PressType: E_BTL_PRESS_TYPE) -> Break: boolean
AreAllIconsShown() -> Shown: boolean
AreAllIconsHide() -> Hide: boolean
```

### WB_PressIconParts_C

The turn icons, and one of them. It also has the functions of [`UIBtlPressIconPartsBase`](../classes/UIBtlPressIconPartsBase.md).

`/Game/Blueprints/UI/Battle/PressIcon/WB_PressIconParts.WB_PressIconParts_C`, a kind of `UIBtlPressIconPartsBase`.

```lua
Evt_PlayIconAnim_ShowFirstFrame(AnimPackName: name, AnimationName: name, LoopCount: integer)
NormalIconDrawStart(IsExtended: boolean)
NormalIconHideStart()
HalfIconDrawStart()
HalfIconHideStart()
DecidePressIcon()
PlayIconAnim(AnimationIndex: integer, IsLoop: boolean)
CheckEndHalfBlink()
HalfIconAddEffectStart()
IsPlaying() -> playing: boolean
IsChangable() -> playing: boolean
isIconShown() -> Shown: boolean
IsIconHide() -> Hide: boolean
```

### BPI_StatusSkillCtrl_C

Answered by `BP_StatusSkillCtrl`.

`/Game/Blueprints/UI/Battle/Skill/BPI_StatusSkillCtrl.BPI_StatusSkillCtrl_C`, a kind of `Interface`.

```lua
IStatusSkillRemove()
IStatusSkillCreatePartySkillList(InPrio: E_WIDGET_PRIO, InNkmIndex: integer, InCreate: boolean)
IStatusSkillDeletePartySkillList()
IStatusSkillUpdatePartySkillList(InPrio: E_WIDGET_PRIO, InNkmIndex: integer)
IStatusSkillIsWaitpartyEnd() -> OutFinished: boolean
IStatusSkillIsListAnimation() -> OutFinished: boolean
IStatusSkillCreatePartyMagatsuhiSkillList(InPrio: E_WIDGET_PRIO, InNkmIndex: integer, InCreate: boolean)
IStatusSkillUpdatePartyMagatsuhiSkillList(InPrio: E_WIDGET_PRIO, InNkmIndex: integer)
```

### BP_StatusSkillCtrl_C

The list of a demon's skills on its page. It also has the functions of [`StatusSkillCtrlBase`](../classes/StatusSkillCtrlBase.md).

`/Game/Blueprints/UI/Battle/Skill/BP_StatusSkillCtrl.BP_StatusSkillCtrl_C`, a kind of `StatusSkillCtrlBase`.

```lua
InitializeSkillListAnimation(InSelectCursorAnimation: boolean)
RemoveWindow()
```

### WB_StatusSkillList_C

The list of a demon's skills on its page.

`/Game/Blueprints/UI/Battle/Skill/WB_StatusSkillList.WB_StatusSkillList_C`, a kind of `UserWidget`.

```lua
SetSkillName(InSkillID: integer, InTekiseiParam: integer)
SetSkillCost(InSkillCost: integer)
SetSkillCursorAnimation(InType: integer, InAnimeType: integer)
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
IsAnimationEnd() -> OutParam: boolean
SetSkillPanelMagatsuhi(InSkillId: integer, InSkillCost: integer, InFaceIconId: integer, InUseSkill: integer, InTekiseiParam: integer, InUseType: integer, InDispOn: boolean)
SkillCostDispOff()
MagatsuhiDispOn(InCostOver: boolean)
MagatsuhiDispOff()
CalcMPDisp()
SetBlankPanel(InBlankType: integer, InFaceIconId: integer, InUseSkill: integer, InDispOn: boolean, InDispOnFaceId: boolean, InMagatsuhiDispOn: boolean)
SetBlankName(InBlankType: integer)
SetSkillPanelUnique(InSkillId: integer, InSkillCost: integer, InFaceIconId: integer, InUseSkill: integer, InTekiseiParam: integer, InUseType: integer, InDispOn: boolean)
```

### WB_StatusSkillWindow_C

The list of a demon's skills on its page.

`/Game/Blueprints/UI/Battle/Skill/WB_StatusSkillWindow.WB_StatusSkillWindow_C`, a kind of `UserWidget`.

```lua
CampSkillListOn()
CampSkillListOff()
SetPanelSkillName(InIndex: integer, InSkillId: integer)
GetCampSkillList(InIndex: integer) -> OutList: WB_StatusSkillList_C
SetPanelSkillCost(InIndex: integer, InCost: integer)
SetPanelSkillCursorAnimation(InIndex: integer, InType: integer, InAnimeType: integer)
SetPanelSkill(InIndex: integer, InSkillId: integer, InNkmIndex: integer, InCost: integer, InUseSkill: integer, InTekiseiParam: integer, InUseType: integer, InDispOn: boolean)
PanelSkillOn(InIndex: integer)
PanelSkillOff(InIndex: integer)
PanelSkillNoDataOn()
PanelSkillNoDataOff()
SetCampSkillListCursorAnimation(InAnimeType: integer)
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
TopMenuIn()
TopMenuOut()
SetFaceIconColor(InIndex: integer, InType: integer)
IsSkillListAnimationEnd() -> OutFinished: boolean
SetPanelMagatuhi(InIndex: integer, InSkillId: integer, InNkmIndex: integer, InCost: integer, InUseSkill: integer, InTekiseiParam: integer, InUseType: integer, InDispOn: boolean)
SetPanelBlank(InIndex: integer, InBlankType: integer, InFaceIconId: integer, InUseSkill: integer, InDispOn: boolean, InDispOnFaceIcon: boolean, InDispOnMagatsuhi: boolean)
SetPanelUnique(InIndex: integer, InSkillId: integer, InNkmIndex: integer, InCost: integer, InUseSkill: integer, InTekiseiParam: integer, InUseType: integer, InDispOn: boolean)
```

### WB_TurnChange_C

The words as a side's turn begins.

`/Game/Blueprints/UI/Battle/TurnChange/WB_TurnChange.WB_TurnChange_C`, a kind of `UserWidget`.

```lua
Play(IsPlayer: boolean, PlayRate: number)
IsPlaying() -> Playing: boolean
```
