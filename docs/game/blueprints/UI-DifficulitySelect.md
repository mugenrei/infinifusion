# Blueprints: UI / DifficulitySelect

How to call or watch them is under [the game's classes](../classes.md).

### BPI_DifficulitySelectCtrl_C

Answered by `BP_DifficulitySelectCtrl_2`.

`/Game/Blueprints/UI/DifficulitySelect/BPI_DifficulitySelectCtrl.BPI_DifficulitySelectCtrl_C`, a kind of `Interface`.

```lua
startDifficultySelect(inType: E_DifficulitySelectPlace)
getDifficulitySelectEndType() -> outType: E_DifficulitySelectEndType
getSelectDifficulity() -> outType: E_GAME_DIFFICULTY
```

### BP_DifficulitySelectCtrl_2_C

Choosing the difficulty.

`/Game/Blueprints/UI/DifficulitySelect/BP_DifficulitySelectCtrl_2.BP_DifficulitySelectCtrl_2_C`, a kind of `Actor`.

```lua
private_DLCInitialize()
private_StartDlcAnnounce()
private_DlcAnnounceAfter()
private_DlcUpdateAfter()
OpenTutorialWindow(MessageAsset: ScriptMessageAsset, TitleLabel: name, TextLabel: name)
CloseTutorialWindow()
MW_UpdateAuto() -> IsAuto: boolean
MW_UpdateSkip() -> Skip: boolean
MW_ClampAutoTime(MsgCtrl: Object)
MW_CheckNextText(Select: boolean) -> NewParam: boolean
OpenMsgWindow(MsgAsset: ScriptMessageAsset, TextLabel: name)
OpenMsgChoices(MsgAsset: ScriptMessageAsset, InSelectItemName: list of name, SelectItemNew: list of boolean, InitCursorPos: integer)
SetMsgCursorPos(NewIndex: integer)
SetDifficultyHelpText(Index: integer)
GetSelectInput_Button() -> InputButton: integer
GetSelectInput_Cursor() -> InputNum: integer, IsTrigger: boolean
MoveSelectCursor() -> Moved: boolean
GetDifficultyText(Label: list of name, Index: integer) -> DifficultyString: string
CloseMsgChoices()
CloseMsgWindow()
Initialize(location: E_DifficulitySelectPlace)
Finalize()
SetTickEnable(Enable: boolean)
MainTick()
GetDifficultyEnum(Index: integer) -> m_SelectedDifficulty: E_GAME_DIFFICULTY
CheckDLC_Safety() -> Enable: boolean
```
