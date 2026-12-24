# Blueprints: SystemMenu

The save, load and options menu.

How to call or watch them is under [the game's classes](../classes.md).

### BPI_SystemMenu_C

Answered by `BP_SystemMenu_Base`.

`/Game/Blueprints/SystemMenu/BPI_SystemMenu.BPI_SystemMenu_C`, a kind of `Interface`.

```lua
ChangeMenuStep(NextStep: E_SYSMENU_STEP) -> ret: boolean
SetLoadSlot(slot: integer) -> ret: boolean
SetSaveSlot(Slot: integer) -> ret: boolean
```

### BP_SystemMenu_Base_C

What it can be opened for.

`/Game/Blueprints/SystemMenu/BP_SystemMenu_Base.BP_SystemMenu_Base_C`, a kind of `Actor`.

```lua
CheckActionLoad() -> IsActionLoad: boolean, SelSlotId: integer
CheckActionSave() -> IsActionSave: boolean, SetSaveSlot: integer
```

### BP_SystemMenu_Main_C

Runs it.

`/Game/Blueprints/SystemMenu/BP_SystemMenu_Main.BP_SystemMenu_Main_C`, a kind of `BP_SystemMenu_Base_C`.

```lua
Init()
SetPlayerLock(IsLock: boolean)
Evdis_EndBlurOut_イベント_0()
EndSystemMenu()
Evdis_EndLevelLoad_イベント_0()
EndBlurIn()
StartSystemMenu()
StartMenuStep(Step: E_SYSMENU_STEP)
EndMenuStep(Step: E_SYSMENU_STEP)
StartMenuStep_Top()
EndMenuStep_Top()
GetCompornent(Index: E_SYSMENU_STEP) -> ActCompornent: SysMenu_CompornentBase_C
```

### SystemMenu_Bg_C

The blur behind it.

`/Game/Blueprints/SystemMenu/SystemMenu_Bg.SystemMenu_Bg_C`, a kind of `ActorComponent`.

```lua
StartBlurOut()
StartBlurIn()
CreateBlurWidget()
DeleteBlurWidget()
```

### SystemMenu_LevelLoad_C

Loads its level.

`/Game/Blueprints/SystemMenu/SystemMenu_LevelLoad.SystemMenu_LevelLoad_C`, a kind of `ActorComponent`.

```lua
Load_Level(LevelName: list of string)
UnLoad()
```
