# Blueprints: UI / Common

How to call or watch them is under [the game's classes](../classes.md).

### WB_GameOver_C

The words after a lost battle, and where to go on.

`/Game/Blueprints/UI/Common/GameOver/WB_GameOver.WB_GameOver_C`, a kind of `UserWidget`.

```lua
OnAnimationFinished_イベント_0()
GetColorAndOpacity_0() -> SlateColor
GetColorAndOpacity_1() -> SlateColor
IsFinished() -> retValue: boolean
GetResult() -> retValue: E_GAMEOVER_RESULT
GetTargetSlot() -> retValue: integer
IsDebugFinish() -> retValue: boolean
```

### WB_MultiLineRichText_C

A long text to scroll.

`/Game/Blueprints/UI/Common/MultiLineRichText/WB_MultiLineRichText.WB_MultiLineRichText_C`, a kind of `UserWidget`.

```lua
Init()
PrintDebugText()
SetNewMsg_byID(MsgAsset: ScriptMessageAsset, MsgID: integer)
SetNewMsg_byLabel(MsgAsset: ScriptMessageAsset, MsgLabel: name)
SetQuestSummaryMsg_byID(MsgAsset: ScriptMessageAsset, MsgID: integer)
SetQuestSummaryMsg_byLabel(MsgAsset: ScriptMessageAsset, MsgLabel: name)
SetDispMsgPos(MsgTopLine: integer)
AddMsgLine(NewLineMsg: string)
ClearMsg()
CreateLineString(InString: string) -> returnString: list of string
ScrollUp()
ScrollDown()
PageUp()
PageDown()
MoveTop()
MoveBottom()
ReloadText()
IsRequiredScroll() -> RequiredScroll: boolean
GetScrollPosRate() -> number
ApplyGrayOutLine(LineIdx: integer, IsGrayOut: boolean)
SetGrayOutLine(GrayOutLine: list of integer) -> GrayOutLine: list of integer
SetTextJustification(InputPin: ETextJustify)
GetMaxScrollOffset() -> MaxOffset: integer
GetScrollOffset() -> ScrollOffset: integer
```

### WB_ScrollBar_C

The bar beside a list.

`/Game/Blueprints/UI/Common/ScrollBar/WB_ScrollBar.WB_ScrollBar_C`, a kind of `UserWidget`.

```lua
InitScrollBar()
setBarPosition(inRate: number)
GetPressedMouseScrollRate(InScrollBarPosition: Vector2D) -> ScrollBarPosRate: number
GetScrollBoxFocusState() -> IsHovered: boolean, IsPressed: boolean
GetScrollBarFocusState() -> IsHovered: boolean, IsPressed: boolean
BarPositionToTopIndex(BarPosition: number, ListDataNum: integer, ListSlotNum: integer) -> OutTopIndex: integer
IsMouseOveredToScrollBar() -> boolean
SetListNum(ListDataNum: integer, ListSlotNum: integer)
```

### WB_ScrollBox_C

The bar beside a list.

`/Game/Blueprints/UI/Common/ScrollBox/WB_ScrollBox.WB_ScrollBox_C`, a kind of `UserWidget`.

```lua
Setting(UIData: UIData_ScrollBox)
Setting_Bg(Size: Vector2D)
Setting_BarBg(Offset: Margin, size: Vector2D)
Move_Bar(Index: integer, Max: integer, TopIndex: integer, DispNum: integer)
GetBarOffset(BoxSize: Vector2D, BarSize: Vector2D) -> Output_Get: Margin
Setting_BarColor(Color_Bg: LinearColor, Color_BarBg: LinearColor, Color_Bar: LinearColor)
GetPreviewData() -> PreviewData: UIData_ScrollBox
```
