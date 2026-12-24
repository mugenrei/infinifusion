# Blueprints: UI / SystemMenu

Pictures of the save, load and options menu.

How to call or watch them is under [the game's classes](../classes.md).

### WB_SystemMenu_Bg_C

What is behind it.

`/Game/Blueprints/UI/SystemMenu/SystemMenu_Bg/WB_SystemMenu_Bg.WB_SystemMenu_Bg_C`, a kind of `UserWidget`.

```lua
PlayBlurOut()
SetBlurMax()
SetBlurNone()
PlayBlurIn()
Setting_Visiblity(InVisibility: ESlateVisibility)
ChangeState(NextState: E_SYS_MENU_BG_STATE)
StartBlurIn()
GetState() -> State: E_SYS_MENU_BG_STATE
IsEndBlurIn() -> IsEnd: boolean
IsEndBlurOut() -> IsEnd: boolean
StartBlurOut()
```

### WB_Option_C

The options.

`/Game/Blueprints/UI/SystemMenu/SystemMenu_Option/WB_Option.WB_Option_C`, a kind of `UserWidget`.

```lua
LockDispatcherEvent(Lock: boolean)
CallAction()
CallSlide(IsLeft: boolean, IsRight: boolean, IsLimitStop: boolean)
CallSelectItem(Up: boolean, Down: boolean)
```

### WB_OptionDifficulty_C

The options.

`/Game/Blueprints/UI/SystemMenu/SystemMenu_Option/WB_OptionDifficulty.WB_OptionDifficulty_C`, a kind of `WB_Option_ItemBase_C`.

```lua
AllCanvasDiffOFF()
```

### WB_Option_GamePlay_C

The options.

`/Game/Blueprints/UI/SystemMenu/SystemMenu_Option/WB_Option_GamePlay.WB_Option_GamePlay_C`, a kind of `UserWidget`.

```lua
SavingUnLockDispatcherEvent()
Init()
CallAction()
CallSlide(IsLeft: boolean, IsRight: boolean, IsLimitStop: boolean)
CallSelectItem(Up: boolean, Down: boolean)
InitDummyData()
Init_ControllerVibration(IsCuraor: boolean)
ChangeParam_ControllerVibration()
CallSetCursor()
CheckCurrentCursor(OptionItem: WB_Option_ItemBase_C, CursorName: string)
Init_CameraReverseLR(IsCursor: boolean)
ChangeParam_CameraReverseLR()
Init_CameraReverseUD(IsCursor: boolean)
ChangeParam_CameraReverseUD()
Init_CameraAutoCentering(IsCuraor: boolean)
ChangeParam_CameraAutoCentering()
ChangeParam_MasterVolume(Left: boolean, Right: boolean)
Init_MasterVolume(IsCuraor: boolean)
CalcSliderValue(Left: boolean, Right: boolean, InValue: number) -> OutValue: number
ChangeParam_BGMVolume(Left: boolean, Right: boolean)
Init_BGMVolume(IsCuraor: boolean)
ChangeParam_SEVolume(Left: boolean, Right: boolean)
Init_SEVolume(IsCuraor: boolean)
ChangeParam_VoiceVolume(Left: boolean, Right: boolean)
Init_VoiceVolume(IsCuraor: boolean)
ChangeParam_EnvVolume(Left: boolean, Right: boolean)
Init_EnvVolume(IsCuraor: boolean)
ChangeParam_CameraSpeed(Left: boolean, Right: boolean)
Init_CameraSpeed(IsCuraor: boolean)
ChangeParam_Difficulty(Left: boolean, Right: boolean)
CalcDifficulty(Left: boolean, Right: boolean, InValue: integer) -> OutValue: integer
Init_Difficulty(IsCuraor: boolean)
Init_Saving(IsCuraor: boolean)
ChangeParam_Saving()
Init_FontSize(IsCursor: boolean)
ChangeParam_FontSize(Left: boolean, Right: boolean)
```

### WB_Option_ItemBase_C

The options.

`/Game/Blueprints/UI/SystemMenu/SystemMenu_Option/WB_Option_ItemBase.WB_Option_ItemBase_C`, a kind of `UserWidget`.

```lua
ChangeCursor(IsView: boolean)
ChangeParam(Param: integer)
ChangeParamFloat(Param: number)
```

### WB_SampleSaveItem_C

The saves.

`/Game/Blueprints/UI/SystemMenu/SystemMenu_SaveLoad/Sample/WB_SampleSaveItem.WB_SampleSaveItem_C`, a kind of `UserWidget`.

```lua
Get_PlayerName_Text_0() -> text
Get_SaveType_Text_0() -> text
Get_SaveSlotIndex_Text_0() -> text
Get_SaveDebugValue_Text_0() -> text
Get_SaveTime_Text_0() -> text
Get_BG_ColorAndOpacity_0() -> LinearColor
```

### WB_SampleSaveList_C

The saves.

`/Game/Blueprints/UI/SystemMenu/SystemMenu_SaveLoad/Sample/WB_SampleSaveList.WB_SampleSaveList_C`, a kind of `UserWidget`.

```lua
InitUI()
InitCursor()
InitArray()
Init()
MoveCursor(Up: boolean, Down: boolean)
UpdateCursor()
UpCursor()
DownCursor()
UpdateScrollBox()
```

### WB_SysMenu_SaveLoad_ListOne_C

The saves.

`/Game/Blueprints/UI/SystemMenu/SystemMenu_SaveLoad/SaveLoadList/WB_SysMenu_SaveLoad_ListOne.WB_SysMenu_SaveLoad_ListOne_C`, a kind of `UserWidget`.

```lua
Init(SlotId: integer)
```

### WB_SystemMenu_SaveLoad_C

The saves.

`/Game/Blueprints/UI/SystemMenu/SystemMenu_SaveLoad/WB_SystemMenu_SaveLoad.WB_SystemMenu_SaveLoad_C`, a kind of `UserWidget`.

```lua
Init(IsSave: boolean)
Setting_Title(IsSave: boolean)
```

### WB_SystemMenu_SaveLoadList_C

The saves.

`/Game/Blueprints/UI/SystemMenu/SystemMenu_SaveLoad/WB_SystemMenu_SaveLoadList.WB_SystemMenu_SaveLoadList_C`, a kind of `UserWidget`.

```lua
Init()
```

### WB_SystemMenu_Top_C

The first page.

`/Game/Blueprints/UI/SystemMenu/SystemMenu_Top/WB_SystemMenu_Top.WB_SystemMenu_Top_C`, a kind of `UserWidget`.

```lua
Init(StartCursor: integer)
StartView()
GetSelListData() -> Type: E_SYSTEM_MENU_TYPE, Index: integer
CallMove(IsUp: boolean, isDown: boolean, IsLimitLock: boolean) -> IsMove: boolean
```

### WB_SystemMenu_TopList_One_C

The first page.

`/Game/Blueprints/UI/SystemMenu/SystemMenu_Top/WB_SystemMenu_TopList_One.WB_SystemMenu_TopList_One_C`, a kind of `UserWidget`.

```lua
ChangeCursor(IsView: boolean)
Setting_TitleName(Type: E_SYSTEM_MENU_TYPE)
GetTitleName(Type: E_SYSTEM_MENU_TYPE) -> Name: text
GetData() -> m_Type: E_SYSTEM_MENU_TYPE
```

### WB_SystemMenu_Top_List_C

The first page.

`/Game/Blueprints/UI/SystemMenu/SystemMenu_Top/WB_SystemMenu_Top_List.WB_SystemMenu_Top_List_C`, a kind of `UserWidget`.

```lua
Init(StartCursor: integer)
StartView()
GetWidget_Index(Index: integer) -> Widget: WB_SystemMenu_TopList_One_C
InitCursor(StartCursor: integer)
MoveCursor(Add: integer, isLimitStop: boolean) -> IsMove: boolean
ChangeCursor(BackCursor: integer, NowCursor: integer)
GetCursorNowSelData() -> Type: E_SYSTEM_MENU_TYPE, Index: integer
CallMove(IsUp: boolean, IsDown: boolean, IsLimitLock: boolean) -> IsMove: boolean
```
