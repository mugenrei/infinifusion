# Loading of levels

`smtvv.project_level`, the game's `BPL_ProjectLevel`.

How far the levels around the player are loaded.

| Function | What it does |
| --- | --- |
| [`EProjectStreamingStatusToString`](#eprojectstreamingstatustostring) | Gives the name of how far a level is loaded. |
| [`ProjectGetSubLevelStatusArray`](#projectgetsublevelstatusarray) | Lists the smaller levels of the map and how far each is loaded. |
| [`ProjectHideAllSubLevels`](#projecthideallsublevels) | Hides all smaller levels. |
| [`ProjectLevelFlushLevelStreaming`](#projectlevelflushlevelstreaming) | Loads everything that is wanted, and lets the game stand still until it is there. |
| [`ProjectLevelIsReady`](#projectlevelisready) | Tells whether all levels the map wants are there. |
| [`ProjectLevelStatusPrint`](#projectlevelstatusprint) | A help for the makers; it does nothing in the retail game. |
| [`ProjectLevelUseBridgeLevelForSameLevelChange`](#projectlevelusebridgelevelforsamelevelchange) | Always gives false in the retail game. |
| [`ProjectLevelWaitLightMapStream`](#projectlevelwaitlightmapstream) | A help for the makers; it does nothing in the retail game. |
| [`ProjectPrintLightmapInfo`](#projectprintlightmapinfo) | Writes what the stored light needs into the makers' log. |
| [`ProjectPropagateLightingScenarioChange`](#projectpropagatelightingscenariochange) | Puts the light of the level that counts now onto everything, as after a battle's place was loaded. |
| [`ProjectSetSubLevelStatus`](#projectsetsublevelstatus) | Loads, shows or hides smaller levels as a list says. |

### EProjectStreamingStatusToString

Gives the name of how far a level is loaded.

```lua
smtvv.project_level.EProjectStreamingStatusToString(status: EProjectStreamingStatus) -> string
```

| Takes | Type | |
| --- | --- | --- |
| `status` | [EProjectStreamingStatus](enums.md#eprojectstreamingstatus) | how far |

**Gives** string

**Called by** 5 functions of the game's Blueprints, in `BPL_LevelDebugMenu`, `BP_LevelDebugLoadExecute`, `BP_LevelDebugVolumetricLightmap`.

*Read in its code. From the game's own Blueprints that use it.*

### ProjectGetSubLevelStatusArray

Lists the smaller levels of the map and how far each is loaded.

```lua
smtvv.project_level.ProjectGetSubLevelStatusArray() -> list of ProjectSubLevelStatus
```

**Gives** list of [ProjectSubLevelStatus](structs.md#projectsublevelstatus)

**Called by** 2 functions of the game's Blueprints, in `BPL_LevelDebugMenu`.

*From the game's own Blueprints that use it.*

### ProjectHideAllSubLevels

Hides all smaller levels.

```lua
smtvv.project_level.ProjectHideAllSubLevels(isForceUpdate: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isForceUpdate` | boolean | true at once |

**Called by** no Blueprint of the game.

*Read in its code.*

### ProjectLevelFlushLevelStreaming

Loads everything that is wanted, and lets the game stand still until it is there.

```lua
smtvv.project_level.ProjectLevelFlushLevelStreaming(isVisibilityOnly: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isVisibilityOnly` | boolean | true only shows and hides what is loaded |

**Called by** 2 functions of the game's Blueprints, in `ProjectGameMode`, `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### ProjectLevelIsReady

Tells whether all levels the map wants are there.

```lua
smtvv.project_level.ProjectLevelIsReady(UpdateIfNotReady: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `UpdateIfNotReady` | boolean | true goes on loading if not |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `MapCommonCtrl`, `MEH_AreaMove`, `LV_E0185`, `LV_m017_AreaChangeDebug`.

*From the game's own Blueprints that use it.*

### ProjectLevelStatusPrint

A help for the makers; it does nothing in the retail game.

```lua
smtvv.project_level.ProjectLevelStatusPrint()
```

**Called by** 2 functions of the game's Blueprints, in `BP_LevelDebugStatusLog`, `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ProjectLevelUseBridgeLevelForSameLevelChange

Always gives false in the retail game.

```lua
smtvv.project_level.ProjectLevelUseBridgeLevelForSameLevelChange(PrevMapId: integer, PrevAreaId: integer, nextMapId: integer, nextAreaId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `PrevMapId` | integer |  |
| `PrevAreaId` | integer |  |
| `nextMapId` | integer |  |
| `nextAreaId` | integer |  |

**Gives** boolean

In the game: `ProjectLevelUseBridgeLevelForSameLevelChange(1, 1, 1, 1)` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `MapCommonCtrl`, `BP_CampTopCtrl`.

*Read in its code.*

### ProjectLevelWaitLightMapStream

A help for the makers; it does nothing in the retail game.

```lua
smtvv.project_level.ProjectLevelWaitLightMapStream()
```

**Called by** 2 functions of the game's Blueprints, in `ProjectGameMode`, `LV_E0185`.

*Read in its code.*

### ProjectPrintLightmapInfo

Writes what the stored light needs into the makers' log.

```lua
smtvv.project_level.ProjectPrintLightmapInfo()
```

**Called by** 1 function of the game's Blueprints, in `BP_LevelDebug_LightmapInfo`.

*From the game's own Blueprints that use it.*

### ProjectPropagateLightingScenarioChange

Puts the light of the level that counts now onto everything, as after a battle's place was loaded.

```lua
smtvv.project_level.ProjectPropagateLightingScenarioChange()
```

**Called by** 3 functions of the game's Blueprints, in `BeginRenzokuEncount`, `BP_LevelDebug_PropagateLightingScenario`, `EncountActor_New`.

*Read in its code. From the game's own Blueprints that use it.*

### ProjectSetSubLevelStatus

Loads, shows or hides smaller levels as a list says.

```lua
smtvv.project_level.ProjectSetSubLevelStatus(SubLevelStatusArray: list of ProjectSubLevelStatus, isForceUpdate: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `SubLevelStatusArray` | list of [ProjectSubLevelStatus](structs.md#projectsublevelstatus) | the list, in the form `ProjectGetSubLevelStatusArray` gives it |
| `isForceUpdate` | boolean | true at once |

**Called by** no Blueprint of the game.

*Read in its code.*
