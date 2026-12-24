# Blueprints: UI / Title

How to call or watch them is under [the game's classes](../classes.md).

### WB_TitleBack_C

What is behind the title.

`/Game/Blueprints/UI/Title/WB_TitleBack.WB_TitleBack_C`, a kind of `UserWidget`.

```lua
ChangeBG(MenuBG: boolean, ItemBG: boolean)
```

### WB_TitleMainMenu_2_C

The title's menu.

`/Game/Blueprints/UI/Title/WB_TitleMainMenu_2.WB_TitleMainMenu_2_C`, a kind of `UserWidget`.

```lua
InitPartsPos(InPartsName: name, Widget: Widget)
InitTitleMenuPos(SlotMax: integer)
GetNewGameText() -> Text: text
GetContinueText() -> Text: text
GetOptionText() -> Text: text
GetCopyrightText() -> Text: text
GetEndText() -> Text: text
GetConvertText() -> Text: text
SetBigTextColor(Text: TextBlock, isSelectable: boolean)
ShowStart(Selection: list of E_TITLE_TOP_SELECTION, EnableContinue: boolean, CurrentNum: integer) -> Selection: list of E_TITLE_TOP_SELECTION
UpdateCursor(InputPin: integer)
CloseCommonWindow()
GetVersionText() -> Text: text
GetHelpWindow() -> m_HelpWindow: BPI_CommonHelpWindowCtrl_C
SetSmallTextColor(Text: TextBlock, isSelectable: boolean)
Get Title Menu Pos(SlotMax: integer, Index: integer) -> OutputPin: number, Output_Get: number
GetSelectionText(Selection: list of E_TITLE_TOP_SELECTION, Index: integer) -> text, Selection: list of E_TITLE_TOP_SELECTION
GetHelpLabel(Selection: list of E_TITLE_TOP_SELECTION, Index: integer) -> name, Selection: list of E_TITLE_TOP_SELECTION
SetContinueTextColor(IsSelectable: boolean)
```
