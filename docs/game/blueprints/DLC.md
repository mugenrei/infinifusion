# Blueprints: DLC

How to call or watch them is under [the game's classes](../classes.md).

### BPI_DLCAnnouncer_C

Answered by `BP_DLCAnnouncer`.

`/Game/Blueprints/DLC/BPI_DLCAnnouncer.BPI_DLCAnnouncer_C`, a kind of `Interface`.

```lua
BPI_StartTask_DlcReflectAndAnnounce(IsBoot: boolean)
BPI_StartTask_OnlyDlcReflect(IsBoot: boolean)
BPI_StartTask_OnlyAnnounce()
BPI_IsActiveAnnounceTask() -> IsActiveTask: boolean
BPI_GetDelegateCheckActor() -> OutActor: BP_DLCAnnouncer_DelegateChecker_C
```

### BPI_DlcCheck_C

Answered by `ProjectGameInstance`.

`/Game/Blueprints/DLC/BPI_DlcCheck.BPI_DlcCheck_C`, a kind of `Interface`.

```lua
BPI_GetDlcCheck() -> DlcTableData: DlcTableData
```

### BP_DLCAnnouncer_C

Tells the player which bought extras are there, at the title and in the game.

`/Game/Blueprints/DLC/BP_DLCAnnouncer.BP_DLCAnnouncer_C`, a kind of `DLCAnnouncerBase`.

```lua
DLC_OnMountComplete()
DLC_AddEnableList(In_DLC_Name: name)
DLC_AddDisableList(In_DLC_Name: name)
DLC_ClearList()
ConvDLC_TagToName(InTagList: list of name) -> InTagList: list of name, DLC_NameList: list of name
ConvDLC_TagToTutorialEnum(InTagList: list of name) -> EnumList: list of E_TUTORIAL_WINDOW_MESSAGE_TYPE
RefrectDLC_SystemData()
ResetParam(ClearList: boolean)
```
