# Freeing memory

`/Script/Project.ProjectGCManager`, a kind of `Object`.

Runs the engine's clean-up of what nobody uses, and holds what must stay loaded.

| Function | What it does |
| --- | --- |
| [`AsyncLoadResidentAssets`](#asyncloadresidentassets) | Loads what must always be there, in the background. |
| [`Collect`](#collect) | Cleans up. |
| [`Get`](#get) | Gives it. |
| [`IsCompletedLoadResidentAssets`](#iscompletedloadresidentassets) | Tells whether that is done. |
| [`ReleaseAndCollectResidentAssets`](#releaseandcollectresidentassets) | Lets that go and cleans up, such as when the language of the voices changes. |

### AsyncLoadResidentAssets

Loads what must always be there, in the background.

```lua
AsyncLoadResidentAssets()
```

**Called by** 3 functions of the game's Blueprints, in `BP_OptionCtrl_2`, `LV_Logo`, `LV_ActivityTitle`.

*Read in its code. From the game's own Blueprints that use it.*

### Collect

Cleans up.

```lua
Collect(LogKeyword: string, Priority: EGCPriority)
```

| Takes | Type | |
| --- | --- | --- |
| `LogKeyword` | string | a word for the log |
| `Priority` | [EGCPriority](../enums.md#egcpriority) | as usual, only when memory is short, or everything at once |

**Called by** 43 functions of the game's Blueprints, among them `EB_GameOver`, `BattleActionTask`, `BattleMain`, `BP_CampCotrol_2`.

*From the game's own Blueprints that use it.*

### Get

Gives it.

```lua
Get() -> ProjectGCManager
```

**Gives** ProjectGCManager

**Called by** 46 functions of the game's Blueprints, among them `EB_GameOver`, `BattleActionTask`, `BattleMain`, `BP_CampCotrol_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsCompletedLoadResidentAssets

Tells whether that is done.

```lua
IsCompletedLoadResidentAssets() -> boolean
```

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_LogoGameMode`, `BP_OptionCtrl_2`, `LV_ActivityTitle`.

*Read in its code. From the game's own Blueprints that use it.*

### ReleaseAndCollectResidentAssets

Lets that go and cleans up, such as when the language of the voices changes.

```lua
ReleaseAndCollectResidentAssets(OnReleased: function)
```

| Takes | Type | |
| --- | --- | --- |
| `OnReleased` | function | runs when it is done |

**Called by** 1 function of the game's Blueprints, in `BP_OptionCtrl_2`.

*From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `CollectObjectCount` | integer | how many new objects there may be before the memory is cleaned up |  |
| `DisregardForGCClasses` | list of class of Object | classes that are never looked at |  |
| `ResidentClasses` | list of class of Object | classes that stay loaded |  |
| `DisregardForGCClassObjects` | list of class of Object | these classes, loaded |  |
| `ResidentClassObjects` | list of Object | these classes, loaded |  |
| `OnPostGC` | function | called after a clean-up |  |
