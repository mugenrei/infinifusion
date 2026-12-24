# Blueprints: SystemMenu / Actor

One page each of that menu.

How to call or watch them is under [the game's classes](../classes.md).

### SysMenu_CompornentBase_C

What the pages have in common.

`/Game/Blueprints/SystemMenu/Actor/SysMenu_CompornentBase.SysMenu_CompornentBase_C`, a kind of `ActorComponent`.

```lua
Init(BPI_SystemMenu: BPI_SystemMenu_C)
UnInit()
CtrlKey() -> IsEnd: boolean
```

### SysMenu_DeleteCtrl_C

Deleting.

`/Game/Blueprints/SystemMenu/Actor/SysMenu_DeleteCtrl.SysMenu_DeleteCtrl_C`, a kind of `SysMenu_CompornentBase_C`.

```lua
CreateWidget()
DeleteWidget()
CallMove() -> IsMove: boolean
CallAction() -> IsAction: boolean
CallCancel() -> IsEnd: boolean
IsIdle() -> Result: boolean
```

### SysMenu_LoadCtrl_C

Loading.

`/Game/Blueprints/SystemMenu/Actor/SysMenu_LoadCtrl.SysMenu_LoadCtrl_C`, a kind of `SysMenu_CompornentBase_C`.

```lua
CreateWidget()
DeleteWidget()
CallMove() -> IsMove: boolean
CallAction() -> IsAction: boolean
CallCancel() -> IsEnd: boolean
IsIdle() -> Result: boolean
```

### SysMenu_OptionCtrl_C

Options.

`/Game/Blueprints/SystemMenu/Actor/SysMenu_OptionCtrl.SysMenu_OptionCtrl_C`, a kind of `SysMenu_CompornentBase_C`.

```lua
LockDispatcher\event(Lock: boolean)
CallAction() -> IsMove: boolean
CallCancel() -> IsCancel: boolean
CallMove() -> IsMove: boolean
CreateWidget()
DeleteWidget()
```

### SysMenu_SaveCtrl_C

Saving.

`/Game/Blueprints/SystemMenu/Actor/SysMenu_SaveCtrl.SysMenu_SaveCtrl_C`, a kind of `SysMenu_CompornentBase_C`.

```lua
CreateWidget()
DeleteWidget()
CallMove() -> IsMove: boolean
CallAction() -> IsAction: boolean
CallCancel() -> IsEnd: boolean
IsIdle() -> Result: boolean
```

### SysMenu_Top_Ctrl_C

The first page.

`/Game/Blueprints/SystemMenu/Actor/SysMenu_Top_Ctrl.SysMenu_Top_Ctrl_C`, a kind of `SysMenu_CompornentBase_C`.

```lua
CreateWidget()
DeleteWidget()
CallMove() -> IsMove: boolean
CallAction() -> IsAction: boolean
GetNextStepFromMenuType(Type: E_SYSTEM_MENU_TYPE) -> NextStep: E_SYSMENU_STEP
CallCancel() -> IsEnd: boolean
```
