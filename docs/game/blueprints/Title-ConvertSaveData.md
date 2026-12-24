# Blueprints: Title / ConvertSaveData

How to call or watch them is under [the game's classes](../classes.md).

### BPI_ConvertSaveData_C

Answered by `BP_ConvertSaveData`.

`/Game/Blueprints/Title/ConvertSaveData/BPI_ConvertSaveData.BPI_ConvertSaveData_C`, a kind of `Interface`.

```lua
StartCtrl()
IsEnd() -> IsEnd: boolean
GetResult() -> Success: boolean
```

### BP_ConvertSaveData_C

Takes a save of the console before over.

`/Game/Blueprints/Title/ConvertSaveData/BP_ConvertSaveData.BP_ConvertSaveData_C`, a kind of `Actor`.

```lua
private_ConvertEnd(result: boolean)
private_Convert()
OpenTutorialWindow(MessageAsset: ScriptMessageAsset, TitleLabel: name, TextLabel: name)
CloseTutorialWindow()
OpenDialogYesNo(InScriptMessageAsset: ScriptMessageAsset, DialogTextLabel: name, InitCursorPosition: integer)
OpenDIalogAnnounce(TextMsgAsset: ScriptMessageAsset, DialogTextLabel: name)
GetDialogInput() -> ButtonInputNum: integer, CursorInputNum: integer
CloseDialogWindow()
RunningDialog()
BindFunc_ConvertSaveData(result: SaveDataConvertResult)
```
