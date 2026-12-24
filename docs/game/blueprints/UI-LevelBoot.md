# Blueprints: UI / LevelBoot

How to call or watch them is under [the game's classes](../classes.md).

### WB_LevelBootPage_C

The makers' start screen, where they chose a map.

`/Game/Blueprints/UI/LevelBoot/WB_LevelBootPage.WB_LevelBootPage_C`, a kind of `UserWidget`.

```lua
EV_CallMouseClick(Index: integer, IsViewPlus: boolean)
EV_CallMouseHovered(Index: integer)
AddItemEV(Index: integer, Name: text, PosType: E_UI_POS_TYPE, IsViewPlus: boolean)
AddItem(Name: text, IsViewPlus: boolean)
MoveCursor(add: integer, Set: integer)
ChangeItemAnim(NowIndex: integer, NewIndex: integer)
GetSelectData() -> Index: integer, BootData: UILevelBootItemData
UpDataCursor()
MoveCursor_Hovered(Add: integer, Set: integer)
```

### WB_LevelBootTop_C

The makers' start screen, where they chose a map.

`/Game/Blueprints/UI/LevelBoot/WB_LevelBootTop.WB_LevelBootTop_C`, a kind of `UserWidget`.

```lua
SettingMouseHoverd(ターゲット: WB_LevelBootPage_C)
EV_CallMouseHoverdArrow(Top: ESlateVisibility, Bottom: ESlateVisibility)
EV_CallMouseClick(IsCategory: boolean)
StopNowLoad()
SettingMouse(WB: WB_LevelBootPage_C)
StartNowLoad()
CallCancel()
CheckControll()
DeletePageWB()
CallEnter()
MoveCursor(Add: integer, Set: integer)
CreateCategoryWB()
OpneCategory(Index: integer) -> IsOpne: boolean
GetCategoryItemData(CategoryId: integer, ItemId: integer) -> Item: UILevelBootItemData
UpDataPageArray()
ChangePageArrayView(TopVisibility: ESlateVisibility, BottomVisibility: ESlateVisibility)
GetText_0() -> text
```
