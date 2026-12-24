# Blueprints: UI / Facility

The shop.

How to call or watch them is under [the game's classes](../classes.md).

### BP_ShopCtrl2_C

Runs it, and draws it.

`/Game/Blueprints/UI/Facility/Shop2/BP_ShopCtrl2.BP_ShopCtrl2_C`, a kind of `BP_ShopCtrlBase_C`.

```lua
PlaySoundAfterDelay(Duration: number, Sound: SoundAtomCue)
GetMsgAutoWaitTime()
SystemLoad_Exit()
SystemLoad_Enter()
SetMainState(InState: E_ShopCtrlState2)
Tick_Base()
Tick_Enter()
SetupBuying()
UpdateDelayCnt() -> IsFinishedCnt: boolean
OpenMsgAndSetLabel(InScriptMsg: ScriptMessageAsset, InLabel: name, IsExecutionText: boolean, IsNextPageIcon: boolean, IsBuildText: boolean) -> InScriptMsg: ScriptMessageAsset
UpdateMsgWindow(IsPlayFinishedSE: boolean) -> IsVisibleMW: boolean, IsFinishedDisp: boolean
UpdateSelectWindow() -> InputType: integer, MovedCursor: boolean
PlayMotion(Animation: AnimSequenceBase, bStatic: boolean, bLoop: boolean, BlendTime: number, StartOffsetTime: number) -> bOk: boolean
PlayMotionAutoReturn(Animation: AnimSequenceBase, BlendTime: number, StartOffsetTime: number)
RequestMotion(InMotion: E_ShopMotionType)
UpdateMotion()
Tick_RecieveRewards()
Tick_TopMenu()
SetupSelling()
SetupAndOpenItemList(InListType: E_ShopItemListType, InTabChange: boolean)
StartChangeTab_ByDir(InChangeDir: E_CATEGORY_CURSOR_MOVE_DIRECTION)
StartChangeTab_ByIdx(InCategoryIdx: integer)
ApplySortItemList(InListType: E_ShopItemListType, IsUpdateListParam: boolean)
UpdateInputInfo()
ConvInputInfo(InActionMapping: E_ACTION_MAPPING_TYPE) -> ShopUseKey: E_ShopUI_UseKey
GetTopMenuInfo() -> NpcMsgLabel: list of name, MenuMaxIdx: integer, InitialCursor: integer, SlotNameLabel: list of name, SlotNewIcon: list of boolean
GetAvailableRewardIdx() -> index: integer
SetFacilityMsgTag(InTagInfo: list of FacilityMsgTagInfo) -> InTagInfo: list of FacilityMsgTagInfo
GetMsgWindowCtrl() -> OutActor: Actor
GetHelpWindowCtrl() -> OutActor: BPI_CommonHelpWindowCtrl_C
Tick_Buying()
Tick_Selling()
Tick_ChangeGlory()
Tick_RewardsList()
Tick_Exit()
GetAmuletTutorialType(InItemID: integer) -> IsValidEnum: boolean, AmuletType: E_AmuletTutorial_MsgType
DecideShopping(IsSellAllRelic: boolean)
UpdateTotalMakka(InItemID: integer, InItemNum: integer)
UpdateItemHelp(InItemID: integer, InChangeAnim: boolean, IsOpenCheck: boolean)
UpdateUtsusemiHelp(InChangeAnim: boolean, IsOpenCheck: boolean)
UpdateUtsusemiInfo() -> IsSelectCancel: boolean
UpdateBtnHelp(InItemListType: E_ShopItemListType)
UpdateScrollBarRate()
UpdateCurrentNewIcon()
MoveCursor_Base()
MoveCursor_Up()
MoveCursor_Down()
MoveCursor_Left()
MoveCursor_Right()
MoveCursor_ByMouseWheel(InWheelVal: number) -> IsScrolled: boolean
MoveItemuNumSelecter()
IsAbleBuyingItem(InItemID: integer) -> IsAbleBuying: boolean
GetItemDataList(InItemListType: E_ShopItemListType) -> ItemList: list of ShopItemData
GetSelectItemData(InItemListType: E_ShopItemListType) -> ItemInfo: ShopItemData
GetScrollOffsetMax(InItemListType: E_ShopItemListType) -> MaxOffset: integer
GetListIndexAndOffset(InItemListType: E_ShopItemListType) -> ListIndex: integer, ScrollOffset: integer
GetTradeMotionType(InTradeMakka: integer) -> Motion: E_ShopMotionType
GetSelectItemPrice(InItemListType: E_ShopItemListType) -> ItemPrice: integer
GetItemNumSelecterVal() -> Number: integer
GetAllRelicPrice() -> Price: integer
BindMouseInputEvent()
UnbindMouseInputEvent()
OnHoveredItemSlot_ByMouse(InSlotIdx: integer)
OnClickedItemSlot_ByMouse(InSlotIdx: integer)
OnDraggedScrollBar_ByMouse(InScrollRate: number)
OnHoveredUtsusemiSlot_ByMouse(InSlotIdx: integer)
OnSortWIndowMouseEvent_Buying(InMouseEventType: E_SORTWINDOW_MOUSE_EVENT_TYPE, InSelectListIdx: integer, InSelectSlotIdx: integer, InListDrawOffset: integer)
OnSortWIndowMouseEvent_Selling(InMouseEventType: E_SORTWINDOW_MOUSE_EVENT_TYPE, InSelectListIdx: integer, InSelectSlotIdx: integer, InListDrawOffset: integer)
OnCategoryWIndouMouseEvent(InMouseEventType: E_CATEGORYWINDOW_MOUSE_EVENT_TYPE, InSelectCategoryIcon: integer)
OnClickedItemNumSelector_ByMouse(IsUpArrow: boolean)
IsClickedItemListArea() -> IsClicked: boolean
SetShopCamera(InShopCameraType: integer)
```

### WB_Shop2_C

Runs it, and draws it.

`/Game/Blueprints/UI/Facility/Shop2/WB_Shop2.WB_Shop2_C`, a kind of `UserWidget`.

```lua
SetSlotListInfo(InItemListInfo: list of ShopItemData, InScrollOffset: integer, IsBuyingItem: boolean, IsUpdateSlotAnim: boolean) -> InItemListInfo: list of ShopItemData
SetMainAnimState(InAnimState: E_ShopItemSlotListState, IsTabChange: boolean, IsBuyingAnim: boolean)
SetCursorIdx(InIdx: integer)
SetDecideState(IsDecideCursor: boolean, IsSkipAnim: boolean)
SetNewIconState(InSlotIdx: integer, IsVisibleIcon: boolean)
SetButtonPartsVisibility(IsVisible: boolean)
MoveSlotCursor_Up()
MoveSlotCursor_Down()
UpdateInfoByShopping()
CheckCursorAndSkipListIn()
GetAnimState() -> AnimState: E_ShopItemSlotListState, IsTabChange: boolean
GetCursorIdx() -> OnCursorSlot: integer
GetDispSlotNum() -> SlotNum: integer
GetDispSlotMax() -> SlotMax: integer
Init()
UpdateSsParts()
BindMouseInputEvent()
UnbindMouseInputEvent()
OnHoveredSlot_ByMouse(InSlotIdx: integer)
OnClickedSlot_ByMouse(InSlotIdx: integer)
OnDraggedScrollBar_ByMouse(InScrollRate: number)
Tick_ListIn()
Tick_ListOut()
GetCategoryPos() -> pos: Vector2D
GetWidget_ScrollBar() -> OutWidget: WB_ScrollBar_C
GetWidget_ItemNumSelector() -> OutWidget: WB_ShopItemNumSelector_C
GetWidget_UtsusemiInfo() -> OutWidget: WB_ShopUtsusemiInfo_C
IsMouseWheelPossibleArea() -> IsPossibleWheel: boolean
OnClickedItemNumSelector_ByMouse(IsUpArrow: boolean)
```

### WB_ShopItemNumSelector_C

How many, for how much.

`/Game/Blueprints/UI/Facility/Shop2/WB_ShopItemNumSelector.WB_ShopItemNumSelector_C`, a kind of `UserWidget`.

```lua
SetNumImgParam(InImg: Image, InNum: integer) -> InImg: Image
SetNumber(InNum: integer)
PlayAnim_Main(InAnimState: E_ShopItemSlotListState, IsBuying: boolean)
PlayAnim_Up(IsBuying: boolean)
PlayAnim_Down(IsBuying: boolean)
GetNumber() -> Number: integer
```

### WB_ShopItemSlot2_C

The list of goods, and one line.

`/Game/Blueprints/UI/Facility/Shop2/WB_ShopItemSlot2.WB_ShopItemSlot2_C`, a kind of `UserWidget`.

```lua
SetSlotInfo(InItemID: integer, IsNewIcon: boolean, IsBuyingItem: boolean, IsUpdateSlotAnim: boolean)
SetCursorState(OnCursor: boolean)
SetDecideState(IsDecide: boolean)
SetDarkMaskState(OnMask: boolean, IsSkipAnim: boolean)
SetNewIconState(IsVisibleIcon: boolean)
SetButtonPartsVisibility(IsVisible: boolean)
PlayAnim_Setup()
PlayAnim_In()
PlayAnim_loop()
PlayAnim_Out()
UpdateInfoByShopping()
GetSlotBaseAnim() -> AssignAnimName: name, IsPlaying: boolean
GetCursorState() -> OnCursor: boolean
GetDecideState() -> IsDecided: boolean
GetDarkMaskState() -> OnDarkMask: boolean
GetItemPrice() -> Ptice: integer
IsSelectablePrice() -> IsSelectable: boolean
IsSelectableNum() -> IsSelectable: boolean
Init()
UpdateSlotBase()
UpdateCursor()
UpdateText()
UpdateTextColor()
UpdatePrice()
UpdateItemNum()
UpdateTypeIcon()
UpdateNewIcon()
UpdateNewIconBlinkFrame()
GetSlotAnimType() -> SelectType: E_SHOP_ITEM_SELECT_TYPE
```

### WB_ShopItemSlotList2_C

The list of goods, and one line.

`/Game/Blueprints/UI/Facility/Shop2/WB_ShopItemSlotList2.WB_ShopItemSlotList2_C`, a kind of `UserWidget`.

```lua
SetSlotListInfo(InItemListInfo: list of ShopItemData, InScrollOffset: integer, IsBuyingItem: boolean, IsUpdateSlotAnim: boolean) -> InItemListInfo: list of ShopItemData
SetAnimState(InAnimState: E_ShopItemSlotListState)
SetCursorIdx(InIdx: integer)
SetDecideState(IsDecideCursor: boolean)
SetDarkMask(OnDarkMask: boolean, IsSkipAnim: boolean, IsExcludeCursor: boolean)
SetNewIconState(InSlotIdx: integer, IsVisibleIcon: boolean)
SetButtonPartsVisibility(IsVisible: boolean)
MoveCursor_Up()
MoveCursor_Down()
UpdateInfoByShopping()
CheckCursorAndSkipListIn()
GetAnimState() -> AnimState: E_ShopItemSlotListState
GetCursorIdx() -> OnCursorIdx: integer
GetDispSlotNum() -> SlotNum: integer
GetDispSlotMax() -> SlotMax: integer
Init()
Tick_ListIn()
Tick_ListOut()
BindMouseInputEvent()
UnbindMouseInputEvent()
OnHoveredSlot_ByMouse(InSlotIdx: integer)
OnClickedSlot_ByMouse(InSlotIdx: integer)
```

### WB_ShopItemNum_C

How many, for how much.

`/Game/Blueprints/UI/Facility/ShopBase/WB_ShopItemNum.WB_ShopItemNum_C`, a kind of `UserWidget`.

```lua
SetNumber(num: integer, max: integer)
SetNumberBase(image: Image, num: integer, bDispZero: boolean) -> image: Image
SetNumberColor(InColor: LinearColor)
```

### WB_ShopItemPrice_C

How many, for how much.

`/Game/Blueprints/UI/Facility/ShopBase/WB_ShopItemPrice.WB_ShopItemPrice_C`, a kind of `UserWidget`.

```lua
SetNumber(Num: integer)
SetNumberColor(InColor: LinearColor)
```

### WB_ShopUtsusemiInfo_C

What an Essence holds: skills, resistances, ailments.

`/Game/Blueprints/UI/Facility/ShopUtsusemiInfo/WB_ShopUtsusemiInfo.WB_ShopUtsusemiInfo_C`, a kind of `UserWidget`.

```lua
SetInfo(InDevilID: integer)
SetAnimState(AnimState: E_ShopUtsusemiInfoAnimState)
GetAnimState() -> AnimState: E_ShopUtsusemiInfoAnimState
SetCursorIdx(InIdx: integer)
GetCursorIdx() -> CursorIdx: integer
MoveCursor_Up()
MoveCursor_Down()
MoveCursor_Top()
MoveCursor_Bottom()
GetSlotNum() -> DispNum: integer, MaxNum: integer
GetSelectSkill() -> SkillID: integer
OnHoveredSlot_ByMouse(InSlotIdx: integer)
```

### WB_ShopUtsusemiInfo_BadStatus_C

What an Essence holds: skills, resistances, ailments.

`/Game/Blueprints/UI/Facility/ShopUtsusemiInfo/WB_ShopUtsusemiInfo_BadStatus.WB_ShopUtsusemiInfo_BadStatus_C`, a kind of `UserWidget`.

```lua
Init()
SetInfo(InDevilID: integer)
ResetDispInfo()
UpdateText()
UpdateIconVisibllity()
UpdatePartsPos()
GetTextWidth(InText: TextBlock) -> Width: number
SetAnimState(AnimState: E_ShopUtsusemiInfoAnimState)
GetAnimState() -> AnimState: E_ShopUtsusemiInfoAnimState
```

### WB_ShopUtsusemiInfo_Resistances_C

What an Essence holds: skills, resistances, ailments.

`/Game/Blueprints/UI/Facility/ShopUtsusemiInfo/WB_ShopUtsusemiInfo_Resistances.WB_ShopUtsusemiInfo_Resistances_C`, a kind of `UserWidget`.

```lua
Init()
SetInfo(InDevilID: integer)
SetAnimState(AnimState: E_ShopUtsusemiInfoAnimState)
GetAnimState() -> AnimState: E_ShopUtsusemiInfoAnimState
```

### WB_ShopUtsusemiInfo_SkillSlot_C

What an Essence holds: skills, resistances, ailments.

`/Game/Blueprints/UI/Facility/ShopUtsusemiInfo/WB_ShopUtsusemiInfo_SkillSlot.WB_ShopUtsusemiInfo_SkillSlot_C`, a kind of `UserWidget`.

```lua
Init()
PlayAnim_Setup()
PlayAnim_In()
PlayAnim_Loop()
PlayAnim_Out()
SetSlotInfo(InSkillID: integer)
SetActiveState(IsActive: boolean)
SetCursorState(OnCursor: boolean)
GetSlotAssignAnim() -> AnimationName: name, IsPlaying: boolean
UpdateColor()
UpdateCursorAnim()
GetCursorState() -> OnCursor: boolean
```

### WB_ShopUtsusemiInfo_SkillSlotList_C

What an Essence holds: skills, resistances, ailments.

`/Game/Blueprints/UI/Facility/ShopUtsusemiInfo/WB_ShopUtsusemiInfo_SkillSlotList.WB_ShopUtsusemiInfo_SkillSlotList_C`, a kind of `UserWidget`.

```lua
Init()
SetSlotInfo(InIdx: integer, InSkillID: integer, IsActive: boolean)
Tick_UpdateAnim()
SetListInfo(InDevilID: integer)
SetAnimState(InState: E_ShopUtsusemiInfoAnimState)
GetAnimState() -> AnimState: E_ShopUtsusemiInfoAnimState
GetSlotNum() -> DispNum: integer, MaxNum: integer
GetCursorIdx() -> CursorIdx: integer
SetCursorIdx(InIdx: integer)
MoveCursor_Up()
MoveCursor_Down()
MoveCursor_Top()
MoveCursor_Bottom()
BindMouseEvent()
UnbindMouseEvent()
OnHoveredSlot_ByMouse(OnHoveredSlot: integer)
GetSelectSkill() -> SkillID: integer
```

### WB_FacilityListBase_C

What the lists of shop and map have in common.

`/Game/Blueprints/UI/Facility/WB_FacilityListBase.WB_FacilityListBase_C`, a kind of `UserWidget`.

```lua
InitScrollCrtl(InDispNum: integer, InDataNum: integer, InDataIndex: integer)
ScrollUp() -> NewSelect: integer
ScrollDown() -> NewSelect: integer
ScrollPageUp() -> NewSelect: integer
ScrollPageDown() -> NewSelect: integer
SetDispCursor(DispIndex: integer) -> NewSelect: integer
SetDataIndex(index: integer) -> NewSelect: integer
SetDispTop(DataIndex: integer) -> DispTop: integer
SetScrollRate(InScrollRate: number)
GetSelectDataIndex() -> DataIndex: integer
GetDispDataIndex() -> top: integer, Bottom: integer
GetDispNum() -> Num: integer
GetDataNum() -> Num: integer
GetDispCursor() -> Num: integer
GetScrollRate() -> rate: number
SetDataIndexTop(index: integer) -> NewSelect: integer
SetDataIndexBottom(index: integer) -> NewSelect: integer
IsSelectTop() -> bTop: boolean
IsSelectBottom() -> bBottom: boolean
SetSelectDataIndex(index: integer)
```
