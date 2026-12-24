# Blueprints: UI

How to call or watch them is under [the game's classes](../classes.md).

### BPI_UIActor_C

Answered by `BP_BtnHelpCtrl2`, `BP_LocationWinCtrl`, `BP_MagatsuhiGaugeCtrl`, `BP_MakkaWindowCtrl2`, `BP_MiitsuWindowCtrl`, `BP_MoonAgeCtrl`, `BP_ScreenTransitionCtrl`, `BP_SkillSearchSortCtrl`, `BP_SortWindowCtrl2`, `BP_TransportListCtrl2`.

`/Game/Blueprints/UI/BPI_UIActor.BPI_UIActor_C`, a kind of `Interface`.

```lua
AddToScreenWidget()
```

### BPI_UIManager_C

Answered by `BP_UIManager`, `ProjectGameInstance`.

`/Game/Blueprints/UI/BPI_UIManager.BPI_UIManager_C`, a kind of `Interface`.

```lua
BPI_GetScreenFadeWidget() -> Obj: Object
BPI_GetUIManager() -> UIManager: ProjectUIManager
BPI_LocationWindowCtrl() -> OutActor: Actor
BPI_GetCommonWindowCtrl() -> OutActor: BPI_CommonWindowCtrl_C, Success: boolean
BPI_GetMsgCtrl() -> OutActor: Actor
BPI_GetCommonHelpWindowCtrl() -> OutActor: BPI_CommonHelpWindowCtrl_C
BPI_GetDialogWindowCtrl() -> OutActor: BPI_DialogCtrl_C
BPI_GetInfoWindowCtrl() -> OutActor: BPI_InfoWindowCtrl_C
BPI_SetMapCharaPanelCtrlUI(InActor: Actor)
BPI_GetMapCharaPanelCtrlUI() -> OutActor: BPI_MapCharaPanelCtrl_C, IsValid: boolean
BPI_GetButtonHelpCtrl2() -> outActor: Actor
BPI_GetItemWindowCtrl() -> OutActor: BPI_ItemWindowCtrl_C
BPI_GetTutorialWIndowCtrl2() -> outActor: Actor
BPI_GetMakkaWindowCtrl2() -> outActor: Actor
BPI_MoonAgeCtrl() -> outActor: Actor
BPI_GetSortWindowCtrl2() -> outActor: Actor
BPI_GetSkillSearchWindowCtrl() -> outActor: Actor
BPI_CategoryWindowCtrl() -> outActor: Actor
BPI_ScreeTransitionCtrl() -> outActor: Actor
BPI_GetMiitsuWindowCtrl() -> outActor: Actor
BPI_GetMagatsuhiGaugeCtrl() -> outActor: Actor
BPI_GetDLCAnnouncer() -> outActor: Actor
BPI_GetCommonUI_EventCtrl() -> outActor: Actor
BPI_IsSpawnedUiCtrlActors() -> Complete: boolean
```

### BP_UIManager_C

The way to all windows of the game. A library with the same functions is [`smtvv.ui_manager`](../ui_manager.md). It also has the functions of [`ProjectUIManager`](../classes/ProjectUIManager.md).

`/Game/Blueprints/UI/BP_UIManager.BP_UIManager_C`, a kind of `ProjectUIManager`.

```lua
AddToScreenMessageWidget()
AddToScreenBtnHelpCtrl2()
AddToScreenScreenFadeWidget()
AddToScreenMoonAgeCtrl()
AddToScreenMakkaWindowCtrl2()
DestroyCommonUI_EventCtrl()
CreateCommonUI_EventCtrl()
DestroyDLCAnnouncer()
CreateDLCAnnouncer()
DestroyTutorialWindowCtrl2()
CreateTutorialWindowCtrl2()
DestroyItemWindowUI()
CreateItemWindowCtrlUI()
AddToScreenSkillSearchSortWindowCtrl2()
AddToScreenSortWindowCtrl2()
AddToScreenScreenTransitionCtrl()
AddToScreenLocationWindowCtrl()
AddToScreenMiitsuWindowCtrl()
ClearAllVNumber()
AddToScreenMagatsuhiGaugeCtrl()
GetInfoCtrl() -> Actor
```

### WB_CampItemMouseMask_C

Catches the mouse beside the list of items.

`/Game/Blueprints/UI/WB_CampItemMouseMask.WB_CampItemMouseMask_C`, a kind of `UserWidget`.

```lua
MouseMaskOn()
MouseMaskOff()
```
