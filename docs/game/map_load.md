# Loading maps early

`smtvv.map_load`, the game's `BPL_MapLoad`.

| Function | What it does |
| --- | --- |
| [`PreloadMap`](#preloadmap) | Loads a map before the player goes there. |
| [`UnLoadLevelInstance`](#unloadlevelinstance) | Lets a level go that was loaded into the map. |

### PreloadMap

Loads a map before the player goes there.

```lua
smtvv.map_load.PreloadMap(mapId: integer, AreaId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `AreaId` | integer | the area's number on that map, from 0 |

**Called by** no Blueprint of the game.

*Read in its code.*

### UnLoadLevelInstance

Lets a level go that was loaded into the map.

```lua
smtvv.map_load.UnLoadLevelInstance(StreamingLevel: LevelStreamingDynamic) -> bOutSuccess: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `StreamingLevel` | LevelStreamingDynamic | the level |

**Gives** `bOutSuccess` (boolean)

**Called by** 10 functions of the game's Blueprints, among them `BattleEventSystem`, `BP_LevelDebug_BossRushActor`, `EncountActor_New`, `BP_LoadBossRushField`.

*Read in its code. From the game's own Blueprints that use it.*
