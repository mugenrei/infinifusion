# Blueprints: Result / BPI

What the result screens answer.

How to call or watch them is under [the game's classes](../classes.md).

### BPI_CampResult_C

Answered by `BP_CampResult`.

`/Game/Blueprints/Result/BPI/BPI_CampResult.BPI_CampResult_C`, a kind of `Interface`.

```lua
IsEndCampResult() -> IsEnd: boolean
StartCampResult(NkmIndex: integer, UpLv: integer) -> Success: boolean
StartHeroParamReassignment() -> Success: boolean
```

### BPI_GardenResult_C

Answered by `BP_GardenResult`.

`/Game/Blueprints/Result/BPI/BPI_GardenResult.BPI_GardenResult_C`, a kind of `Interface`.

```lua
StartGardenResult(GardenResultData: GardenResultData) -> Success: boolean
IsEndGardenResult() -> IsEnd: boolean
```

### BPI_LvUpEvent_C

Answered by `BP_LvUpEvent`.

`/Game/Blueprints/Result/BPI/BPI_LvUpEvent.BPI_LvUpEvent_C`, a kind of `Interface`.

```lua
LvUpEventStart() -> dummy: boolean
IsEndLvUpEvent() -> IsEnd: boolean
InitializeLvUpEvent(CharaChanger: Actor) -> Success: boolean
GrowUpFromResultData(ResultData: ResultData) -> ExistLvUpChara: boolean
StatusCameraStart(CharaChanger: Actor) -> Success: boolean
TryCreateLvUpEvent_ForUnite(resultNkmIndex: integer) -> HappenLvUpEvent: boolean
StatusCameraEnd() -> Success: boolean
CloseUI(Immediate: boolean) -> dummy: boolean
IsEndCloseUI() -> IsEnd: boolean
PreLoadModel() -> Dummy: boolean
```

### BPI_ResultFuncDisp_C

Answered by `BP_ResultMain`.

`/Game/Blueprints/Result/BPI/BPI_ResultFuncDisp.BPI_ResultFuncDisp_C`, a kind of `Interface`.

```lua
AfterScreenIsCovered() -> Dummy: boolean
```

### BPI_ResultTopCtrl_C

Answered by `BP_Result_TopCtrl`.

`/Game/Blueprints/Result/BPI/BPI_ResultTopCtrl.BPI_ResultTopCtrl_C`, a kind of `Interface`.

```lua
IsEndCtrl() -> IsEnd: boolean
SetTopDataObj(ResultTopDataObj: Object) -> Success: boolean
StartCtrl(FuncDispObj: Object) -> success: boolean
CloseUI(Immediate: boolean) -> dummy: boolean
IsEndCloseUI() -> IsEnd: boolean
IsInitialized() -> comp: boolean
ImmediateInit() -> dummy: boolean
ModelLoadReq() -> Return: boolean
IsEndVIewCover() -> IsEnd: boolean
StartTransitionOut(White: boolean) -> Dummy: boolean
IsEndTransitionOut() -> IsEnd: boolean
ReplaceFillScreen() -> success: boolean
SetInitMode(Battle: boolean, Field: boolean) -> Dummy: boolean
```
