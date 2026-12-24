# Blueprints: Title

From the start of the game to the title's menu.

How to call or watch them is under [the game's classes](../classes.md).

### BPI_BenefitSelectCtrl_C

Answered by `BP_BenefitSelectCtrl`.

`/Game/Blueprints/Title/BPI_BenefitSelectCtrl.BPI_BenefitSelectCtrl_C`, a kind of `Interface`.

```lua
LoadBenefitData()
IsEndBenefitDataLoad() -> IsEnd: boolean
StartCtrl()
IsEndBenefitSelectCtrl() -> IsEnd: boolean
GetBenefitData() -> Data: BenefitData
IsExistBenefitData() -> IsExist: boolean
```

### BPI_TitleCtrl_C

Answered by `BP_TitleCtrl`.

`/Game/Blueprints/Title/BPI_TitleCtrl.BPI_TitleCtrl_C`, a kind of `Interface`.

```lua
IsEndTitleCtrl() -> IsEnd: boolean
GetEndType() -> Type: E_TitleEndType
GetSaveDataIndex() -> ID: integer
GetNewgameType() -> Type: E_NewGameType
StartCtrl()
GetDifficulty() -> Difficulty: E_GAME_DIFFICULTY
GetBenefitData() -> Data: BenefitData
```

### BPI_TitleMovieCtrl_C

Answered by `BP_TitleMovieCtrl2`.

`/Game/Blueprints/Title/BPI_TitleMovieCtrl.BPI_TitleMovieCtrl_C`, a kind of `Interface`.

```lua
StartTitleMovieCtrl(IsFirstMovie: boolean)
IsEndTitleMovieCtrl() -> IsEnd: boolean
```

### BP_BenefitSelectCtrl_C

Choosing what a new game gets for a save of an older one.

`/Game/Blueprints/Title/BP_BenefitSelectCtrl.BP_BenefitSelectCtrl_C`, a kind of `Actor`.

```lua
private_CompletedDataLoad()
BP_DataRecieve(Data: BenefitData)
```

### BP_BootCtrl_C

What the game says before the title.

`/Game/Blueprints/Title/BP_BootCtrl.BP_BootCtrl_C`, a kind of `Actor`.

```lua
private_AnnounceEndAfter()
StartBootCtrl()
SetEnableAnyKeyboardKeyPush(Enable: boolean)
```

### BP_TitleCtrl_C

The title's menu.

`/Game/Blueprints/Title/BP_TitleCtrl.BP_TitleCtrl_C`, a kind of `Actor`.

```lua
private_LoadHeader()
private_Initialize()
TickFunc_TitleTop(DeltaSeconds: number)
DestroyCreatedObj()
UpdateTopInput() -> ButtonNum: integer, CursorNum: integer, TriggerNum: boolean
TickFunc_Initializing()
TickStartTitleTop()
TickStartContinue()
TickStartOption()
TickFunc_Continue()
TickFunc_Option()
EndCtrl(in_EndType: E_TitleEndType, in_NewGameType: E_NewGameType, in_SaveDataID: integer)
SpawnOptionCtrl()
SpawnDifficultySelectCtrl()
TickStartDifficultySelect()
TickFunc_DifficultySelect()
SpawnBenefitSelectCtrl()
SpawnCopyrightCtrl()
SpawnConvertCtrl()
HelpWindowExecutionClose()
DispFunc_OnHoveredMouse(Index: integer)
DispFunc_OnClickedMouse(Index: integer)
DecideTopSelection(Index: integer)
ChangeTopCursor(add: integer, set: integer, isLimitStop: boolean)
TickFunc_Copyright()
TickFunc_SelectEnd()
TickFunc_Convert()
TickStartOption_Copyright()
TickStartOption_SelectEnd()
TickStartOption_Convert()
OpenDialogYesNo(InScriptMessageAsset: ScriptMessageAsset, DialogTextLabel: name, InitCursorPosition: integer)
DialogCtrlInput() -> InputButtonNum: integer, InputCursorNum: integer, IsTriggerInput: boolean
DialogCtrlUpdate() -> SelectedYes: boolean, SelectedNo: boolean
SpawnItemMovieCtrl()
```

### BP_TitleMovieCtrl2_C

The film that plays when nobody presses a button. It also has the functions of [`EventBase`](../classes/EventBase.md).

`/Game/Blueprints/Title/BP_TitleMovieCtrl2.BP_TitleMovieCtrl2_C`, a kind of `EventBase`.

```lua
private_SeekCompleteNext(FrameNumber: integer, ManaComponent: ManaComponent)
SetMyPause(m_IsPause: boolean)
SetMyMouseVisibility(Show: boolean)
```
