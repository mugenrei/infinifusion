# The makers' tools

`smtvv.debug_utils`, the game's `BPL_DebugUtils`.

What is left of the makers' tools for levels, pictures and cameras.

| Function | What it does |
| --- | --- |
| [`ClipboardCopy`](#clipboardcopy) | A help for the makers; it does nothing in the retail game. |
| [`ClipboardPaste`](#clipboardpaste) | A help for the makers; it does nothing in the retail game. |
| [`DebugFirstInit`](#debugfirstinit) | Always gives false in the retail game. |
| [`DisableProjectDebugCamera`](#disableprojectdebugcamera) | A help for the makers; it does nothing in the retail game. |
| [`eDebugFlag_FromString`](#edebugflag_fromstring) | Always gives 0 in the retail game. |
| [`EnableProjectDebugCamera`](#enableprojectdebugcamera) | A help for the makers; it does nothing in the retail game. |
| [`GetCollisionProfileNames`](#getcollisionprofilenames) | Lists the names of the ways things can touch, such as "Ragdoll" and "InvisibleWall". |
| [`ProjectConsoleCommand`](#projectconsolecommand) | Runs a command of Unreal's console. |
| [`ProjectDebugCameraGet`](#projectdebugcameraget) | Always gives 0 in the retail game. |
| [`ProjectDebugCameraGetTransform`](#projectdebugcameragettransform) | Gives the place of the makers' camera, which does not move in the retail game. |
| [`ProjectDebugCameraIsEnabled`](#projectdebugcameraisenabled) | Always gives false in the retail game. |
| [`ProjectDebugCameraSetDisplay`](#projectdebugcamerasetdisplay) | A help for the makers; it does nothing in the retail game. |
| [`ProjectDebugFlagGet`](#projectdebugflagget) | Always gives false in the retail game. |
| [`ProjectDebugFlagSet`](#projectdebugflagset) | Always gives false in the retail game. |
| [`ProjectDebugFlagToggle`](#projectdebugflagtoggle) | Always gives false in the retail game. |
| [`ProjectDebugGetLevelStatus`](#projectdebuggetlevelstatus) | Tells how far a level is loaded. The makers' menu asked it. |
| [`ProjectDebugToggleLevelLoad`](#projectdebugtogglelevelload) | Loads a level or lets it go. The makers' menu used it. |
| [`ProjectDebugToggleVolumetricLightmap`](#projectdebugtogglevolumetriclightmap) | Turns a level's stored light in the air on or off. The makers' menu used it. |
| [`SaveStatsInfo`](#savestatsinfo) | A help for the makers; it does nothing in the retail game. |
| [`ScreenCapture`](#screencapture) | Always gives false in the retail game. |
| [`Screenshot`](#screenshot) | A help for the makers; it does nothing in the retail game. |

### ClipboardCopy

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_utils.ClipboardCopy(Str: string)
```

| Takes | Type | |
| --- | --- | --- |
| `Str` | string |  |

**Called by** 5 functions of the game's Blueprints, in `BP_TalkDebug_FreeCameraActor_Quiz`, `BP_TalkDebug_FreeCameraActor_Unique`, `BP_TalkDebug_UniqueSkillDevilTransform`.

*Read in its code.*

### ClipboardPaste

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_utils.ClipboardPaste() -> Dest: string
```

**Gives** `Dest` (string)

**Called by** 1 function of the game's Blueprints, in `WB_DebugMenu_WriteText`.

*Read in its code.*

### DebugFirstInit

Always gives false in the retail game.

```lua
smtvv.debug_utils.DebugFirstInit() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `Lv_LevelBoot`.

*Read in its code.*

### DisableProjectDebugCamera

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_utils.DisableProjectDebugCamera()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### eDebugFlag_FromString

Always gives 0 in the retail game.

```lua
smtvv.debug_utils.eDebugFlag_FromString(enumString: string) -> eDebugFlag
```

| Takes | Type | |
| --- | --- | --- |
| `enumString` | string |  |

**Gives** [eDebugFlag](enums.md#edebugflag)

In the game: `eDebugFlag_FromString("test")` gave `"None"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_Console_DebugFlag`.

*Read in its code.*

### EnableProjectDebugCamera

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_utils.EnableProjectDebugCamera(Location: Vector, Rotation: Rotator, Transform: Transform)
```

| Takes | Type | |
| --- | --- | --- |
| `Location` | [Vector](engine/values.md#vector) |  |
| `Rotation` | [Rotator](engine/values.md#rotator) |  |
| `Transform` | [Transform](engine/values.md#transform) |  |

**Called by** 3 functions of the game's Blueprints, in `BP_TalkDebug_FreeCameraActor_Quiz`, `BP_TalkDebug_FreeCameraActor_Unique`, `BP_Console_DebugCameraActor`.

*Read in its code.*

### GetCollisionProfileNames

Lists the names of the ways things can touch, such as "Ragdoll" and "InvisibleWall".

```lua
smtvv.debug_utils.GetCollisionProfileNames() -> CollisionProfileNames: list of string
```

**Gives** `CollisionProfileNames` (list of string)

In the game: `GetCollisionProfileNames()` gave `{"IgnoreOnlyPawn", "InvisibleWall", "InvisibleWallDynamic", "Ragdoll", "Vehicle", "OverlapOnlyPawn", …` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### ProjectConsoleCommand

Runs a command of Unreal's console.

```lua
smtvv.debug_utils.ProjectConsoleCommand(ConsoleCommand: string)
```

| Takes | Type | |
| --- | --- | --- |
| `ConsoleCommand` | string | the command, such as "viewmode lit" |

> [!WARNING]
> Not tried in the retail game. For a setting use `unreal.console_variable`.

**Called by** 30 functions of the game's Blueprints, among them `BP_Console_Automation_EventPerfCapture1`, `BP_Console_Automation_LoadAllMaps`, `BP_Console_Automation_MapPerfCapture`, `BP_Console_Collition_o`.

*Read in its code. From the game's own Blueprints that use it.*

### ProjectDebugCameraGet

Always gives 0 in the retail game.

```lua
smtvv.debug_utils.ProjectDebugCameraGet() -> ProjectDebugCameraController
```

**Gives** ProjectDebugCameraController

In the game: `ProjectDebugCameraGet()` gave `nil` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_TalkDebug_FreeCameraActor_Quiz`, `BP_TalkDebug_FreeCameraActor_Unique`.

*Read in its code.*

### ProjectDebugCameraGetTransform

Gives the place of the makers' camera, which does not move in the retail game.

```lua
smtvv.debug_utils.ProjectDebugCameraGetTransform() -> Transform
```

**Gives** [Transform](engine/values.md#transform)

In the game: `ProjectDebugCameraGetTransform()` gave `{Rotation = {W = 1, X = 0, Y = 0, Z = 0}, Scale3D = {X = 1, Y = 1, Z = 1}, Translation = {X = 0, Y = 0, …` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, in `BP_TalkDebug_FreeCameraActor_Quiz`, `BP_TalkDebug_FreeCameraActor_Unique`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ProjectDebugCameraIsEnabled

Always gives false in the retail game.

```lua
smtvv.debug_utils.ProjectDebugCameraIsEnabled() -> boolean
```

**Gives** boolean

In the game: `ProjectDebugCameraIsEnabled()` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_TalkDebug_FreeCameraActor_Quiz`, `BP_TalkDebug_FreeCameraActor_Unique`.

*Read in its code.*

### ProjectDebugCameraSetDisplay

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_utils.ProjectDebugCameraSetDisplay(bEnabled: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bEnabled` | boolean |  |

**Called by** 2 functions of the game's Blueprints, in `BP_TalkDebug_FreeCameraActor_Quiz`, `BP_TalkDebug_FreeCameraActor_Unique`.

*Read in its code.*

### ProjectDebugFlagGet

Always gives false in the retail game.

```lua
smtvv.debug_utils.ProjectDebugFlagGet(debugFlag: eDebugFlag) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `debugFlag` | [eDebugFlag](enums.md#edebugflag) |  |

**Gives** boolean

In the game: `ProjectDebugFlagGet("DebugDraw")` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BPL_MapDebug`, `MapEventHit_Core`.

*Read in its code.*

### ProjectDebugFlagSet

Always gives false in the retail game.

```lua
smtvv.debug_utils.ProjectDebugFlagSet(debugFlag: eDebugFlag, Value: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `debugFlag` | [eDebugFlag](enums.md#edebugflag) |  |
| `Value` | boolean |  |

**Gives** boolean

**Called by** 5 functions of the game's Blueprints, among them `BP_Console_DebugFlag`, `BP_LevelDebugStatusLog`, `BP_MapDebug_EncountHitDisable`, `BP_MapDebug_HitDisable`.

*Read in its code.*

### ProjectDebugFlagToggle

Always gives false in the retail game.

```lua
smtvv.debug_utils.ProjectDebugFlagToggle(debugFlag: eDebugFlag) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `debugFlag` | [eDebugFlag](enums.md#edebugflag) |  |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_Console_DebugDraw`.

*Read in its code.*

### ProjectDebugGetLevelStatus

Tells how far a level is loaded. The makers' menu asked it.

```lua
smtvv.debug_utils.ProjectDebugGetLevelStatus(DebugMenuPath: name) -> ProjectSubLevelStatus
```

| Takes | Type | |
| --- | --- | --- |
| `DebugMenuPath` | name | the level's line in the makers' menu |

**Gives** [ProjectSubLevelStatus](structs.md#projectsublevelstatus)

**Called by** 2 functions of the game's Blueprints, in `BP_LevelDebugLoadExecute`, `BP_LevelDebugVolumetricLightmap`.

*From the game's own Blueprints that use it.*

### ProjectDebugToggleLevelLoad

Loads a level or lets it go. The makers' menu used it.

```lua
smtvv.debug_utils.ProjectDebugToggleLevelLoad(DebugMenuPath: name) -> ProjectSubLevelStatus
```

| Takes | Type | |
| --- | --- | --- |
| `DebugMenuPath` | name | the level's line in the makers' menu |

**Gives** [ProjectSubLevelStatus](structs.md#projectsublevelstatus)

**Called by** 1 function of the game's Blueprints, in `BP_LevelDebugLoadExecute`.

*From the game's own Blueprints that use it.*

### ProjectDebugToggleVolumetricLightmap

Turns a level's stored light in the air on or off. The makers' menu used it.

```lua
smtvv.debug_utils.ProjectDebugToggleVolumetricLightmap(DebugMenuPath: name) -> ProjectSubLevelStatus
```

| Takes | Type | |
| --- | --- | --- |
| `DebugMenuPath` | name | the level's line in the makers' menu |

**Gives** [ProjectSubLevelStatus](structs.md#projectsublevelstatus)

**Called by** 1 function of the game's Blueprints, in `BP_LevelDebugVolumetricLightmap`.

*From the game's own Blueprints that use it.*

### SaveStatsInfo

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_utils.SaveStatsInfo(DirectoryPath: string, StatsGroupName: string)
```

| Takes | Type | |
| --- | --- | --- |
| `DirectoryPath` | string |  |
| `StatsGroupName` | string |  |

**Called by** 1 function of the game's Blueprints, in `BP_Console_ProfileCore`.

*Read in its code.*

### ScreenCapture

Always gives false in the retail game.

```lua
smtvv.debug_utils.ScreenCapture(ScreenWidth: integer, ScreenHeight: integer, Filename: string, bAddDateTime: boolean, bNotFileCompress: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ScreenWidth` | integer |  |
| `ScreenHeight` | integer |  |
| `Filename` | string |  |
| `bAddDateTime` | boolean |  |
| `bNotFileCompress` | boolean |  |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### Screenshot

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_utils.Screenshot(DirectoryPath: string, Filename: string, bAddDateTimeToFileName: boolean, bShowUI: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `DirectoryPath` | string |  |
| `Filename` | string |  |
| `bAddDateTimeToFileName` | boolean |  |
| `bShowUI` | boolean |  |

**Called by** 2 functions of the game's Blueprints, in `BP_Console_ProfileCore`, `BP_Console_ScreenShot`.

*Read in its code.*
