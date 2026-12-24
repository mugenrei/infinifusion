# The Demon Haunt

`/Script/Project.GardenManager`, a kind of `Actor`.

Runs the place where the player rests with the demons of the party: who stands where and who has something to say. The Blueprint is `BP_GardenManager_C`. The talks themselves are kept by [`GardenTalkPointManager`](GardenTalkPointManager.md) and [`smtvv.garden_info`](../garden_info.md).

| Function | What it does |
| --- | --- |
| [`CheckGardenDevilIcon`](#checkgardendevilicon) | Gives that sign. |
| [`CheckGardenQuest`](#checkgardenquest) | Tells whether a demon has a quest in the haunt. |
| [`CheckGardenReady`](#checkgardenready) | The Blueprint looks whether everybody is there. |
| [`CheckManagerInitializationDone`](#checkmanagerinitializationdone) | The Blueprint answers whether that is done. |
| [`CheckWaterDevil`](#checkwaterdevil) | Tells whether a demon belongs into the water. |
| [`DestroyManager`](#destroymanager) | The Blueprint ends it. |
| [`FindDevilType`](#finddeviltype) | Always gives the empty kind here. |
| [`GardenQuestDespawn`](#gardenquestdespawn) | Takes a demon away because a quest needs it. |
| [`GardenQuestRespawn`](#gardenquestrespawn) | Puts it back. |
| [`GetActorOfClassFromLevel`](#getactorofclassfromlevel) | Finds an actor in one level. |
| [`GetGardenManager`](#getgardenmanager) | Gives it, while the player is there. |
| [`GetGardenSystemMessageLabel`](#getgardensystemmessagelabel) | Gives the name of a text of the haunt. |
| [`GetGardenTypeData`](#getgardentypedata) | Gives the settings of a kind of haunt. |
| [`GetPhaseData`](#getphasedata) | Gives the settings of a time of the story. |
| [`GetPhaseTableNum`](#getphasetablenum) | Counts them. |
| [`GetPlayerTalkPlayOnceTalkNum`](#getplayertalkplayoncetalknum) | Counts the talks with the protagonist that happen once. The two routes have their own. |
| [`GetPlayerTalkPowerUpTalkNum`](#getplayertalkpoweruptalknum) | Counts the talks that raise a value. |
| [`GetPlayerTalkRepeatableTalkNum`](#getplayertalkrepeatabletalknum) | Counts the talks that can come again. |
| [`GetSpeechTypeMsgData`](#getspeechtypemsgdata) | Gives what demons with a way of speaking say. |
| [`GetUniqueDevilMsgData`](#getuniquedevilmsgdata) | Gives what a demon with its own words says. |
| [`Initialize`](#initialize) | Reads the tables it needs. |
| [`InitializeManager`](#initializemanager) | The Blueprint starts it. |
| [`ResetRespawnFlags`](#resetrespawnflags) | Forgets who has to come back. |
| [`SetGardenChatMessageFlag`](#setgardenchatmessageflag) | Notes that a talk was heard. |
| [`SetGardenDevilIcon`](#setgardendevilicon) | Works out which sign floats over a demon: something new to say or not. |
| [`SetGardenManager`](#setgardenmanager) | Sets it. |
| [`SpawnDevilsDelayed`](#spawndevilsdelayed) | The Blueprint does the same a little later. |
| [`SpawnGardenDevil`](#spawngardendevil) | Always gives nothing here; the Blueprint does it. |
| [`SpawnGardenDevils`](#spawngardendevils) | Puts the demons of the party in their places. |
| [`SpawnTutorialGardenDevils`](#spawntutorialgardendevils) | The same for the first visit. |

### CheckGardenDevilIcon

Gives that sign.

```lua
CheckGardenDevilIcon(NkmIndex: integer) -> E_MINIMAP_POI_ICON
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's number in the party |

**Gives** [E_MINIMAP_POI_ICON](../enums.md#e_minimap_poi_icon)

**Called by** no Blueprint of the game.

*Read in its code.*

### CheckGardenQuest

Tells whether a demon has a quest in the haunt.

```lua
CheckGardenQuest(DevilID: integer) -> boolean, GardenQuestInfo: GardenQuestInfo
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon |

**Gives** whether, and which

**Called by** 2 functions of the game's Blueprints, in `BP_GardenManager`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckGardenReady

The Blueprint looks whether everybody is there.

```lua
CheckGardenReady()
```

**Called by** 1 function of the game's Blueprints, in `BP_GardenManager`.

*Only from its name and types: a guess.*

### CheckManagerInitializationDone

The Blueprint answers whether that is done.

```lua
CheckManagerInitializationDone() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `MapSubLevelManager`.

*Only from its name and types: a guess.*

### CheckWaterDevil

Tells whether a demon belongs into the water.

```lua
CheckWaterDevil(DevilID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_GardenManager`.

*Read in its code. From the game's own Blueprints that use it.*

### DestroyManager

The Blueprint ends it.

```lua
DestroyManager()
```

**Called by** 1 function of the game's Blueprints, in `MapSubLevelManager`.

*Only from its name and types: a guess.*

### FindDevilType

Always gives the empty kind here.

```lua
FindDevilType(GardenDevilID: integer) -> GardenDevilInfo
```

| Takes | Type | |
| --- | --- | --- |
| `GardenDevilID` | integer | the demon |

**Gives** [GardenDevilInfo](../structs.md#gardendevilinfo)

**Called by** 1 function of the game's Blueprints, in `BP_GardenManager`.

*Read in its code.*

### GardenQuestDespawn

Takes a demon away because a quest needs it.

```lua
GardenQuestDespawn(DevilID: integer, GardenDevilArray: list of GardenDevil)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon |
| `GardenDevilArray` | list of GardenDevil | the demons there |

**Called by** 2 functions of the game's Blueprints, in `BP_GardenManager`.

*Read in its code. From the game's own Blueprints that use it.*

### GardenQuestRespawn

Puts it back.

```lua
GardenQuestRespawn()
```

**Called by** 2 functions of the game's Blueprints, in `BP_GardenManager`.

*Read in its code. From the game's own Blueprints that use it.*

### GetActorOfClassFromLevel

Finds an actor in one level.

```lua
GetActorOfClassFromLevel(levelstr: LevelStreaming, ActorClass: class of Actor) -> Actor
```

| Takes | Type | |
| --- | --- | --- |
| `levelstr` | LevelStreaming | the level |
| `ActorClass` | class of Actor | the class |

**Gives** Actor

**Called by** 1 function of the game's Blueprints, in `BP_GardenManager`.

*Read in its code. From the game's own Blueprints that use it.*

### GetGardenManager

Gives it, while the player is there.

```lua
GetGardenManager() -> GardenManager
```

**Gives** GardenManager

**Called by** 18 functions of the game's Blueprints, among them `ProjectPlayerController`, `MapSubLevelManager`, `BPL_Garden`, `BP_MapDebug_GardenPlayerTalk_ChangeTalk`.

*Read in its code. From the game's own Blueprints that use it.*

### GetGardenSystemMessageLabel

Gives the name of a text of the haunt.

```lua
GetGardenSystemMessageLabel(SystemID: E_GARDEN_SYS_TEXT) -> name
```

| Takes | Type | |
| --- | --- | --- |
| `SystemID` | [E_GARDEN_SYS_TEXT](../enums.md#e_garden_sys_text) | which text |

**Gives** name

**Called by** no Blueprint of the game.

*Read in its code.*

### GetGardenTypeData

Gives the settings of a kind of haunt.

```lua
GetGardenTypeData(GardenType: E_RYUKETSU_GARDEN_TYPE) -> GardenTypeData
```

| Takes | Type | |
| --- | --- | --- |
| `GardenType` | [E_RYUKETSU_GARDEN_TYPE](../enums.md#e_ryuketsu_garden_type) | the kind |

**Gives** [GardenTypeData](../structs.md#gardentypedata)

**Called by** 1 function of the game's Blueprints, in `BP_GardenManager`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPhaseData

Gives the settings of a time of the story.

```lua
GetPhaseData(PhaseValue: integer) -> GardenPhaseData
```

| Takes | Type | |
| --- | --- | --- |
| `PhaseValue` | integer | which, from 0 |

**Gives** [GardenPhaseData](../structs.md#gardenphasedata)

**Called by** 1 function of the game's Blueprints, in `BP_GardenManager`.

*From the game's own Blueprints that use it.*

### GetPhaseTableNum

Counts them.

```lua
GetPhaseTableNum() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_GardenManager`.

*From the game's own Blueprints that use it.*

### GetPlayerTalkPlayOnceTalkNum

Counts the talks with the protagonist that happen once. The two routes have their own.

```lua
GetPlayerTalkPlayOnceTalkNum() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BPL_Garden`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPlayerTalkPowerUpTalkNum

Counts the talks that raise a value.

```lua
GetPlayerTalkPowerUpTalkNum() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BPL_Garden`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPlayerTalkRepeatableTalkNum

Counts the talks that can come again.

```lua
GetPlayerTalkRepeatableTalkNum() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BPL_Garden`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSpeechTypeMsgData

Gives what demons with a way of speaking say.

```lua
GetSpeechTypeMsgData(SpeechType: E_TALK_TONE_TYPE) -> GardenSpeechTypeMsgData
```

| Takes | Type | |
| --- | --- | --- |
| `SpeechType` | [E_TALK_TONE_TYPE](../enums.md#e_talk_tone_type) | its way of speaking |

**Gives** [GardenSpeechTypeMsgData](../structs.md#gardenspeechtypemsgdata)

**Called by** 1 function of the game's Blueprints, in `BP_GardenManager`.

*From the game's own Blueprints that use it.*

### GetUniqueDevilMsgData

Gives what a demon with its own words says.

```lua
GetUniqueDevilMsgData(DevilID: integer) -> GardenUniqueDevilMsgData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon |

**Gives** [GardenUniqueDevilMsgData](../structs.md#gardenuniquedevilmsgdata)

**Called by** 1 function of the game's Blueprints, in `BP_GardenManager`.

*From the game's own Blueprints that use it.*

### Initialize

Reads the tables it needs.

```lua
Initialize()
```

**Called by** 1 function of the game's Blueprints, in `BP_GardenManager`.

*Read in its code. From the game's own Blueprints that use it.*

### InitializeManager

The Blueprint starts it.

```lua
InitializeManager(FreeCameraDisableLevel: name)
```

| Takes | Type | |
| --- | --- | --- |
| `FreeCameraDisableLevel` | name | the level in which the free camera is off |

**Called by** 1 function of the game's Blueprints, in `MapSubLevelManager`.

*Only from its name and types: a guess.*

### ResetRespawnFlags

Forgets who has to come back.

```lua
ResetRespawnFlags()
```

**Called by** 1 function of the game's Blueprints, in `BP_GardenManager`.

*Read in its code. From the game's own Blueprints that use it.*

### SetGardenChatMessageFlag

Notes that a talk was heard.

```lua
SetGardenChatMessageFlag(SpeechType: E_TALK_TONE_TYPE, ChatMsgType: E_GARDEN_MSG_USE_TYPE, DevilID: integer, ChatMsgIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `SpeechType` | [E_TALK_TONE_TYPE](../enums.md#e_talk_tone_type) | its way of speaking |
| `ChatMsgType` | [E_GARDEN_MSG_USE_TYPE](../enums.md#e_garden_msg_use_type) | the kind of talk |
| `DevilID` | integer | the demon |
| `ChatMsgIndex` | integer | its number |

**Called by** 1 function of the game's Blueprints, in `BP_GardenManager`.

*Read in its code. From the game's own Blueprints that use it.*

### SetGardenDevilIcon

Works out which sign floats over a demon: something new to say or not.

```lua
SetGardenDevilIcon(NkmIndex: integer, SpeechType: E_TALK_TONE_TYPE, ChatMsgType: E_GARDEN_MSG_USE_TYPE, ChatMsgIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's number in the party |
| `SpeechType` | [E_TALK_TONE_TYPE](../enums.md#e_talk_tone_type) | its way of speaking |
| `ChatMsgType` | [E_GARDEN_MSG_USE_TYPE](../enums.md#e_garden_msg_use_type) | the kind of talk |
| `ChatMsgIndex` | integer | its number |

**Called by** 1 function of the game's Blueprints, in `BP_GardenDevil`.

*Read in its code. From the game's own Blueprints that use it.*

### SetGardenManager

Sets it.

```lua
SetGardenManager(NewGardenManager: GardenManager)
```

| Takes | Type | |
| --- | --- | --- |
| `NewGardenManager` | GardenManager | the manager |

**Called by** 2 functions of the game's Blueprints, in `MapSubLevelManager`, `BP_GardenManager`.

*Read in its code. From the game's own Blueprints that use it.*

### SpawnDevilsDelayed

The Blueprint does the same a little later.

```lua
SpawnDevilsDelayed()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SpawnGardenDevil

Always gives nothing here; the Blueprint does it.

```lua
SpawnGardenDevil(GardenDevilSpawnInfo: GardenDevilSpawnInfo, DevilID: integer) -> GardenDevil
```

| Takes | Type | |
| --- | --- | --- |
| `GardenDevilSpawnInfo` | [GardenDevilSpawnInfo](../structs.md#gardendevilspawninfo) | where and how |
| `DevilID` | integer | the demon |

**Gives** GardenDevil

**Called by** 1 function of the game's Blueprints, in `BP_GardenManager`.

*Read in its code.*

### SpawnGardenDevils

Puts the demons of the party in their places.

```lua
SpawnGardenDevils(MinimumDistance: number, DesiredDistance: number)
```

| Takes | Type | |
| --- | --- | --- |
| `MinimumDistance` | number | how far apart they must be |
| `DesiredDistance` | number | how far apart they should be |

**Called by** 1 function of the game's Blueprints, in `BP_GardenManager`.

*Read in its code. From the game's own Blueprints that use it.*

### SpawnTutorialGardenDevils

The same for the first visit.

```lua
SpawnTutorialGardenDevils(MinimumDistance: number, DesiredDistance: number, SmallGardenTutorialSpotSettings: GardenTutorialSpotSettings, BigGardenTutorialSpotSettings: GardenTutorialSpotSettings) -> UsedCameraSpots: list of E_GARDEN_SPAWN_SIZE
```

| Takes | Type | |
| --- | --- | --- |
| `MinimumDistance` | number | how far apart they must be |
| `DesiredDistance` | number | how far apart they should be |
| `SmallGardenTutorialSpotSettings` | [GardenTutorialSpotSettings](../structs.md#gardentutorialspotsettings) | who stands where in a small haunt |
| `BigGardenTutorialSpotSettings` | [GardenTutorialSpotSettings](../structs.md#gardentutorialspotsettings) | who stands where in a big haunt |

**Gives** which places are taken

**Called by** 1 function of the game's Blueprints, in `BP_GardenManager`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_DevilSpawnLocations` | map of integer to [GardenDevilSpawnInfo](../structs.md#gardendevilspawninfo) | the places where demons can be, by what they do there | `BP_GardenManager` |
| `m_GardenFCCollisionAdjustMap` | map of integer to [E_GARDEN_FC_DEVIL_COL_TYPE](../enums.md#e_garden_fc_devil_col_type) | for single demons, how much wider the free camera stays away | `BP_GardenManager` |
| `m_NeedRespawn` | boolean | whether the demons have to be placed again | `BP_GardenManager` |
| `m_RespawnChatMessages` | map of integer to [GardenRespawnChatInfo](../structs.md#gardenrespawnchatinfo) | which talks the demons keep when that happens |  |
