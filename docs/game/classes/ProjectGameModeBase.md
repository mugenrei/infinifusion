# Can the menu be opened?

`/Script/Project.ProjectGameModeBase`, a kind of `GameMode`.

The base of the game's running world. A mod can keep the player from opening the menu with it; the game does so itself while the hero swings the sword, is in the air, or is hurt. Each reason counts for itself.

```lua
local modes = unreal.class("/Script/Project.ProjectGameModeBase")

infinifusion.tick.on(function()
    if modes.ProjectIsMenuDisabled() then infinifusion.log("no menu now") end
end)
```

| Function | What it does |
| --- | --- |
| [`CallAutoPause_ForConsumer`](#callautopause_forconsumer) | The Blueprint stops the game when a console's player leaves it. |
| [`CallReactivatedApp_ForConsumer`](#callreactivatedapp_forconsumer) | The Blueprint does what follows when a console's player comes back to the game. |
| [`GetGazeTargetHolder`](#getgazetargetholder) | Gives the list of what characters look at. |
| [`IsSpawnDebugMenu`](#isspawndebugmenu) | Always false in the retail game. |
| [`PreloadMap`](#preloadmap) | The Blueprint loads a map ahead. |
| [`ProjectDisableMenu`](#projectdisablemenu) | Keeps the menu shut for a reason. |
| [`ProjectEnableMenu`](#projectenablemenu) | Ends that reason. |
| [`ProjectEnableMenuAll`](#projectenablemenuall) | Ends all reasons. |
| [`ProjectIsMenuDisabled`](#projectismenudisabled) | Tells whether any reason keeps it shut. |
| [`ProjectIsMenuDisabledByReason`](#projectismenudisabledbyreason) | Tells whether this one does. |
| [`TestCrash`](#testcrash) | Does nothing in the retail game. |

### CallAutoPause_ForConsumer

The Blueprint stops the game when a console's player leaves it.

```lua
CallAutoPause_ForConsumer()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### CallReactivatedApp_ForConsumer

The Blueprint does what follows when a console's player comes back to the game.

```lua
CallReactivatedApp_ForConsumer()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetGazeTargetHolder

Gives the list of what characters look at.

```lua
GetGazeTargetHolder() -> GazeTargetHolder
```

**Gives** GazeTargetHolder

**Called by** 409 functions of the game's Blueprints, among them `BP_TalkCtrl`, `CharaBaseLight`, `DevilBase`, `DevilBaseLight`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsSpawnDebugMenu

Always false in the retail game.

```lua
IsSpawnDebugMenu() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `ProjectGameMode`.

*Read in its code. From the game's own Blueprints that use it.*

### PreloadMap

The Blueprint loads a map ahead.

```lua
PreloadMap(mapId: integer, AreaId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |

**Called by** no Blueprint of the game.

*Read in its code.*

### ProjectDisableMenu

Keeps the menu shut for a reason.

```lua
ProjectDisableMenu(DisableMenuReason: EDisableMenuReason)
```

| Takes | Type | |
| --- | --- | --- |
| `DisableMenuReason` | [EDisableMenuReason](../enums.md#edisablemenureason) | the reason |

**Called by** 3 functions of the game's Blueprints, in `PlayerBase`, `Pla603`, `BP_DG_ShooterManager`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ProjectEnableMenu

Ends that reason.

```lua
ProjectEnableMenu(DisableMenuReason: EDisableMenuReason)
```

| Takes | Type | |
| --- | --- | --- |
| `DisableMenuReason` | [EDisableMenuReason](../enums.md#edisablemenureason) | the reason |

**Called by** 2 functions of the game's Blueprints, in `PlayerBase`, `BP_DG_ShooterManager`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ProjectEnableMenuAll

Ends all reasons.

```lua
ProjectEnableMenuAll()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ProjectIsMenuDisabled

Tells whether any reason keeps it shut.

```lua
ProjectIsMenuDisabled() -> boolean
```

**Gives** boolean

**Called by** 6 functions of the game's Blueprints, among them `BP_MapDebug_AutoHeal`, `MapCommonCtrl`, `MapEventHit_Type_AAction`, `BP_MapUICtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ProjectIsMenuDisabledByReason

Tells whether this one does.

```lua
ProjectIsMenuDisabledByReason(DisableMenuReason: EDisableMenuReason) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DisableMenuReason` | [EDisableMenuReason](../enums.md#edisablemenureason) | the reason |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `ProjectGameMode`, `MapCommonCtrl`, `BP_MapUICtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### TestCrash

Does nothing in the retail game.

```lua
TestCrash()
```

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `MapEventManager` | MapEventManager | the events of the map | `LV_E0185`, `LV_m017_AreaChangeDebug`, `MapCommonCtrl`, `MEH_AreaMove` |
| `IsEditorNoDebugMenu` | boolean | for the makers' editor |  |
| `GazeTargetHolderClass` | class of GazeTargetHolder | what the player looks at, and its class |  |
| `GazeTargetHolder` | GazeTargetHolder | what the player looks at, and its class |  |
| `DisableMenuArray` | list of boolean | for each reason in [EDisableMenuReason](../enums.md#edisablemenureason), whether it keeps the menu closed |  |
| `EDisableMenuReason_EnumPtr` | Enum | the list of these reasons |  |
