# The game's own object

`/Script/Project.ProjectGameInstanceBase`, a kind of `GameInstance`.

There is one of it from the start to the end of the game. It holds the managers and the tables the game reads when it starts. The Blueprint is `ProjectGameInstance_C`; ask it for a manager with the functions below.

The `MakeUp…` functions each read one table, once, before the title. A table that is changed after that has to be read again; [`smtvv.tbcr`](../../TBCR-SERVICES.md) changes the numbers that were read, so a mod does not call them.

| Function | What it does |
| --- | --- |
| [`CreateDebugMenuData`](#createdebugmenudata) | A help for the makers; it does nothing in the retail game. |
| [`CreateGameData`](#creategamedata) | A help for the makers; it does nothing in the retail game. |
| [`GameFirstInitEvent`](#gamefirstinitevent) | The Blueprint does what is needed when the game starts. |
| [`GetAchievementManager`](#getachievementmanager) | Gives the achievements. |
| [`GetActionMappingNameDataTable`](#getactionmappingnamedatatable) | Gives the table with the buttons' names. |
| [`GetActivityManager`](#getactivitymanager) | Gives the activities of the PlayStation. |
| [`GetAxisMappingNameDataTable`](#getaxismappingnamedatatable) | Gives the table with the sticks' names. |
| [`GetBattleMain`](#getbattlemain) | The Blueprint gives the battle that runs. |
| [`GetDebugCameraManager`](#getdebugcameramanager) | Gives nothing in the retail game. |
| [`GetDefaultActionMappingDataTable`](#getdefaultactionmappingdatatable) | Gives the table with the buttons as the game made them. |
| [`GetDefaultAxisMappingDataTable`](#getdefaultaxismappingdatatable) | Gives the table with the sticks as the game made them. |
| [`GetDeviceNotifySoundAssets`](#getdevicenotifysoundassets) | The Blueprint gives how it sounds. |
| [`GetDeviceNotifyViewAssets`](#getdevicenotifyviewassets) | The Blueprint gives how a notice about the controller looks. |
| [`GetDifficultyMessage`](#getdifficultymessage) | The Blueprint gives the texts of the difficulties. |
| [`GetEventBase`](#geteventbase) | The Blueprint gives the event that runs. |
| [`GetFrameRateManager`](#getframeratemanager) | Gives the part that keeps the picture rate. |
| [`GetGardenManager`](#getgardenmanager) | Gives the Demon Haunt, while the player is there. |
| [`GetGardenTalkPointManager`](#getgardentalkpointmanager) | Gives the talks of the Demon Haunt. |
| [`GetGCManager`](#getgcmanager) | Gives the part that frees memory. |
| [`GetMinimapManager`](#getminimapmanager) | Gives the [map](MinimapManager.md). |
| [`GetProjectDebugManager`](#getprojectdebugmanager) | Gives nothing in the retail game. |
| [`GetSonySaveMessage`](#getsonysavemessage) | The Blueprint gives the PlayStation's texts for saving. |
| [`GetSoundManager`](#getsoundmanager) | Gives the [music and the volumes](ProjectSoundManager.md). |
| [`GetSystemMessage`](#getsystemmessage) | The Blueprint gives the texts of the system. |
| [`GetTalkBaseTable`](#gettalkbasetable) | Gives the numbers of the [negotiation](../rules/negotiation.md). |
| [`GetTextureBoostMapWarpPoint`](#gettextureboostmapwarppoint) | The Blueprint chooses the place whose pictures are loaded first. |
| [`GetUIManager`](#getuimanager) | Gives the part that opens the menus. |
| [`MakeUpAogamiDebrisDataTable`](#makeupaogamidebrisdatatable) | Reads the Aogami husks. |
| [`MakeUpAttrNameDataTable`](#makeupattrnamedatatable) | Reads the names of the elements. |
| [`MakeUpBattleDataTable`](#makeupbattledatatable) | Reads the numbers of the battle. |
| [`MakeUpBattleEventTable`](#makeupbattleeventtable) | Reads the events in battles. |
| [`MakeUpBossFlagTable`](#makeupbossflagtable) | Reads which flag a boss sets. |
| [`MakeUpButtonHelpTable`](#makeupbuttonhelptable) | Reads the help for the buttons. |
| [`MakeUpCameraSettingsTable`](#makeupcamerasettingstable) | Reads the camera's settings. |
| [`MakeUpCharaNameDataTable`](#makeupcharanamedatatable) | Reads the names of the people. |
| [`MakeUpCharGrowDataTable`](#makeupchargrowdatatable) | Reads how the protagonist and guests grow. |
| [`MakeUpCoasterDataTable`](#makeupcoasterdatatable) | Reads the rails. |
| [`MakeUpDBaseDataTable`](#makeupdbasedatatable) | Reads the demons' figures on the map. |
| [`MakeUpDevilDataTable`](#makeupdevildatatable) | Reads the demons. |
| [`MakeUpDevilUIGraphicsDataTable`](#makeupdeviluigraphicsdatatable) | Reads the demons' pictures for the menus. |
| [`MakeUpEncountDataTable`](#makeupencountdatatable) | Reads the encounters. |
| [`MakeUpEventEncountDataTable`](#makeupeventencountdatatable) | Reads the battles of the story. |
| [`MakeUpEventFlagDataTable`](#makeupeventflagdatatable) | Reads the story's flags. |
| [`MakeUpFacilityShopTable`](#makeupfacilityshoptable) | Reads the shop. |
| [`MakeUpGardenTable`](#makeupgardentable) | Reads the Demon Haunt. |
| [`MakeUpGodParameterDataTable`](#makeupgodparameterdatatable) | Reads the Miracles. |
| [`MakeUpGrowEventTable`](#makeupgroweventtable) | Reads what happens when a demon has learnt all its skills. |
| [`MakeUpItemDataTable`](#makeupitemdatatable) | Reads the items. |
| [`MakeUpMapAreaNameDataTable`](#makeupmapareanamedatatable) | Reads the areas' names. |
| [`MakeUpMapEventDataTable`](#makeupmapeventdatatable) | Reads the events on the maps. |
| [`MakeUpMimanDataTable`](#makeupmimandatatable) | Reads the Miman. |
| [`MakeUpMimanRewardSetNameDataTable`](#makeupmimanrewardsetnamedatatable) | Reads the names of Gustave's rewards for them. |
| [`MakeUpMissionDataTable`](#makeupmissiondatatable) | Reads the quests. |
| [`MakeUpNaviDevilDataTable`](#makeupnavidevildatatable) | Reads the demon navigators. |
| [`MakeUpOptionTable`](#makeupoptiontable) | Reads the options. |
| [`MakeUpPieceDataTable`](#makeuppiecedatatable) | Reads the small finds on the maps. |
| [`MakeUpPlatformTermsTable`](#makeupplatformtermstable) | Reads the words that differ between consoles. |
| [`MakeUpPurposeTable`](#makeuppurposetable) | Reads the goals of the story. |
| [`MakeUpRelicDataTable`](#makeuprelicdatatable) | Reads the relics. |
| [`MakeUpRyuketsuDataTable`](#makeupryuketsudatatable) | Reads the Leyline Founts. |
| [`MakeUpShinseiDataTable`](#makeupshinseidatatable) | Reads the Amalgams. |
| [`MakeUpSkillDataTable`](#makeupskilldatatable) | Reads the skills. |
| [`MakeUpSkillTargetNameDataTable`](#makeupskilltargetnamedatatable) | Reads the words for a skill's targets. |
| [`MakeUpSortWindowTable`](#makeupsortwindowtable) | Reads the windows for sorting. |
| [`MakeUpStaffRollTable`](#makeupstaffrolltable) | Reads the credits. |
| [`MakeUpTakaraDataTable`](#makeuptakaradatatable) | Reads the chests. |
| [`MakeUpTalkBaseTable`](#makeuptalkbasetable) | Reads the numbers of the negotiation. |
| [`MakeUpTutorialWindowTable`](#makeuptutorialwindowtable) | Reads the tutorials. |
| [`MakeUpUniqueSymbolDataTable`](#makeupuniquesymboldatatable) | Reads the strong enemies on the maps. |
| [`SetBoost`](#setboost) | Lets the console run faster while a map loads. |
| [`SetGardenManager`](#setgardenmanager) | Sets it. |

### CreateDebugMenuData

A help for the makers; it does nothing in the retail game.

```lua
CreateDebugMenuData(isOverWrite: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isOverWrite` | boolean | not used |

**Called by** 1 function of the game's Blueprints, in `BP_DebugMenuUI`.

*Read in its code.*

### CreateGameData

A help for the makers; it does nothing in the retail game.

```lua
CreateGameData()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### GameFirstInitEvent

The Blueprint does what is needed when the game starts.

```lua
GameFirstInitEvent()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetAchievementManager

Gives the achievements.

```lua
GetAchievementManager() -> AchievementManager
```

**Gives** AchievementManager

**Called by** no Blueprint of the game.

*Read in its code.*

### GetActionMappingNameDataTable

Gives the table with the buttons' names.

```lua
GetActionMappingNameDataTable() -> DataTable
```

**Gives** DataTable

**Called by** no Blueprint of the game.

*Read in its code.*

### GetActivityManager

Gives the activities of the PlayStation.

```lua
GetActivityManager() -> ActivityManager
```

**Gives** ActivityManager

**Called by** no Blueprint of the game.

*Read in its code.*

### GetAxisMappingNameDataTable

Gives the table with the sticks' names.

```lua
GetAxisMappingNameDataTable() -> DataTable
```

**Gives** DataTable

**Called by** no Blueprint of the game.

*Read in its code.*

### GetBattleMain

The Blueprint gives the battle that runs.

```lua
GetBattleMain() -> Actor
```

**Gives** Actor

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetDebugCameraManager

Gives nothing in the retail game.

```lua
GetDebugCameraManager() -> DebugCameraManager
```

**Gives** DebugCameraManager

**Called by** no Blueprint of the game.

*Read in its code.*

### GetDefaultActionMappingDataTable

Gives the table with the buttons as the game made them.

```lua
GetDefaultActionMappingDataTable() -> DataTable
```

**Gives** DataTable

**Called by** no Blueprint of the game.

*Read in its code.*

### GetDefaultAxisMappingDataTable

Gives the table with the sticks as the game made them.

```lua
GetDefaultAxisMappingDataTable() -> DataTable
```

**Gives** DataTable

**Called by** no Blueprint of the game.

*Read in its code.*

### GetDeviceNotifySoundAssets

The Blueprint gives how it sounds.

```lua
GetDeviceNotifySoundAssets() -> Cue: SoundAtomCue
```

**Gives** `Cue` (SoundAtomCue)

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetDeviceNotifyViewAssets

The Blueprint gives how a notice about the controller looks.

```lua
GetDeviceNotifyViewAssets() -> OutMaterial: MaterialInterface, OutFont: Font
```

**Gives** the material and the font

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetDifficultyMessage

The Blueprint gives the texts of the difficulties.

```lua
GetDifficultyMessage() -> ScriptMessageAsset
```

**Gives** ScriptMessageAsset

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetEventBase

The Blueprint gives the event that runs.

```lua
GetEventBase() -> EventBase
```

**Gives** EventBase

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetFrameRateManager

Gives the part that keeps the picture rate.

```lua
GetFrameRateManager() -> FrameRateManager
```

**Gives** FrameRateManager

**Called by** no Blueprint of the game.

*Read in its code.*

### GetGardenManager

Gives the Demon Haunt, while the player is there.

```lua
GetGardenManager() -> GardenManager
```

**Gives** GardenManager

**Called by** no Blueprint of the game.

*Read in its code.*

### GetGardenTalkPointManager

Gives the talks of the Demon Haunt.

```lua
GetGardenTalkPointManager() -> GardenTalkPointManager
```

**Gives** GardenTalkPointManager

**Called by** no Blueprint of the game.

*Read in its code.*

### GetGCManager

Gives the part that frees memory.

```lua
GetGCManager() -> ProjectGCManager
```

**Gives** ProjectGCManager

**Called by** 1 function of the game's Blueprints, in `LV_DebugNobody`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMinimapManager

Gives the [map](MinimapManager.md).

```lua
GetMinimapManager() -> MinimapManager
```

**Gives** MinimapManager

**Called by** 12 functions of the game's Blueprints, among them `MM_M030_EM1780`, `MM_M062_EM1806`, `MM_M062_EM1806_NewRoute`, `MM_M060_EM2700`.

*Read in its code. From the game's own Blueprints that use it.*

### GetProjectDebugManager

Gives nothing in the retail game.

```lua
GetProjectDebugManager() -> ProjectDebugManager
```

**Gives** ProjectDebugManager

**Called by** no Blueprint of the game.

*Read in its code.*

### GetSonySaveMessage

The Blueprint gives the PlayStation's texts for saving.

```lua
GetSonySaveMessage() -> ScriptMessageAsset
```

**Gives** ScriptMessageAsset

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetSoundManager

Gives the [music and the volumes](ProjectSoundManager.md).

```lua
GetSoundManager() -> ProjectSoundManager
```

**Gives** ProjectSoundManager

**Called by** no Blueprint of the game.

*Read in its code.*

### GetSystemMessage

The Blueprint gives the texts of the system.

```lua
GetSystemMessage() -> ScriptMessageAsset
```

**Gives** ScriptMessageAsset

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetTalkBaseTable

Gives the numbers of the [negotiation](../rules/negotiation.md).

```lua
GetTalkBaseTable() -> TalkBaseTable
```

**Gives** [TalkBaseTable](../structs.md#talkbasetable)

**Called by** 2 functions of the game's Blueprints, in `BPL_TalkDebug`.

*Read in its code. From the game's own Blueprints that use it.*

### GetTextureBoostMapWarpPoint

The Blueprint chooses the place whose pictures are loaded first.

```lua
GetTextureBoostMapWarpPoint(MapWarpPoints: list of MapWarpPoint) -> MapWarpPoint
```

| Takes | Type | |
| --- | --- | --- |
| `MapWarpPoints` | list of MapWarpPoint | the places |

**Gives** MapWarpPoint

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetUIManager

Gives the part that opens the menus.

```lua
GetUIManager() -> ProjectUIManager
```

**Gives** ProjectUIManager

**Called by** 3 functions of the game's Blueprints, in `ProjectGameInstance`, `ProjectGameMode`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpAogamiDebrisDataTable

Reads the Aogami husks.

```lua
MakeUpAogamiDebrisDataTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*From the game's own Blueprints that use it.*

### MakeUpAttrNameDataTable

Reads the names of the elements.

```lua
MakeUpAttrNameDataTable(pName: ScriptMessageAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pName` | ScriptMessageAsset | the names |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpBattleDataTable

Reads the numbers of the battle.

```lua
MakeUpBattleDataTable(pAsset: MMIAsset, pCommonMes: ScriptMessageAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |
| `pCommonMes` | ScriptMessageAsset | the battle's texts |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpBattleEventTable

Reads the events in battles.

```lua
MakeUpBattleEventTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpBossFlagTable

Reads which flag a boss sets.

```lua
MakeUpBossFlagTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*From the game's own Blueprints that use it.*

### MakeUpButtonHelpTable

Reads the help for the buttons.

```lua
MakeUpButtonHelpTable(pAsset: MMIAsset, pText: ScriptMessageAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |
| `pText` | ScriptMessageAsset | the texts |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpCameraSettingsTable

Reads the camera's settings.

```lua
MakeUpCameraSettingsTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpCharaNameDataTable

Reads the names of the people.

```lua
MakeUpCharaNameDataTable(pName: ScriptMessageAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pName` | ScriptMessageAsset | the names |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpCharGrowDataTable

Reads how the protagonist and guests grow.

```lua
MakeUpCharGrowDataTable(pAsset: MMIAsset, pPartnerAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |
| `pPartnerAsset` | MMIAsset | the guests' table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpCoasterDataTable

Reads the rails.

```lua
MakeUpCoasterDataTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpDBaseDataTable

Reads the demons' figures on the map.

```lua
MakeUpDBaseDataTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpDevilDataTable

Reads the demons.

```lua
MakeUpDevilDataTable(pAsset: MMIAsset, pDevilName: ScriptMessageAsset, pRaceName: ScriptMessageAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |
| `pDevilName` | ScriptMessageAsset | their names |
| `pRaceName` | ScriptMessageAsset | the races' names |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpDevilUIGraphicsDataTable

Reads the demons' pictures for the menus.

```lua
MakeUpDevilUIGraphicsDataTable(pAsset: MMIAsset, LocalizedNameSortIdTable: DataTable)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |
| `LocalizedNameSortIdTable` | DataTable | the order of the names in each language |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpEncountDataTable

Reads the encounters.

```lua
MakeUpEncountDataTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpEventEncountDataTable

Reads the battles of the story.

```lua
MakeUpEventEncountDataTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpEventFlagDataTable

Reads the story's flags.

```lua
MakeUpEventFlagDataTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpFacilityShopTable

Reads the shop.

```lua
MakeUpFacilityShopTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpGardenTable

Reads the Demon Haunt.

```lua
MakeUpGardenTable(pGardenMessageTable: MMIAsset, pGardenSystemTable: MMIAsset, pGardenItemTable: MMIAsset, pGardenPlayerTalkTable: MMIAsset, pText: ScriptMessageAsset, GardenQuestDevilTable: DataTable)
```

| Takes | Type | |
| --- | --- | --- |
| `pGardenMessageTable` | MMIAsset | what the demons say |
| `pGardenSystemTable` | MMIAsset | its settings |
| `pGardenItemTable` | MMIAsset | the gifts |
| `pGardenPlayerTalkTable` | MMIAsset | what the player answers |
| `pText` | ScriptMessageAsset | the texts |
| `GardenQuestDevilTable` | DataTable | the demons of quests |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpGodParameterDataTable

Reads the Miracles.

```lua
MakeUpGodParameterDataTable(pAsset: MMIAsset, pName: ScriptMessageAsset, pHelp: ScriptMessageAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |
| `pName` | ScriptMessageAsset | the names |
| `pHelp` | ScriptMessageAsset | their explanations |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*From the game's own Blueprints that use it.*

### MakeUpGrowEventTable

Reads what happens when a demon has learnt all its skills.

```lua
MakeUpGrowEventTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpItemDataTable

Reads the items.

```lua
MakeUpItemDataTable(pAsset: MMIAsset, pItemName: ScriptMessageAsset, pHelpMess: ScriptMessageAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |
| `pItemName` | ScriptMessageAsset | their names |
| `pHelpMess` | ScriptMessageAsset | their explanations |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpMapAreaNameDataTable

Reads the areas' names.

```lua
MakeUpMapAreaNameDataTable(pName: ScriptMessageAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pName` | ScriptMessageAsset | the names |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*From the game's own Blueprints that use it.*

### MakeUpMapEventDataTable

Reads the events on the maps.

```lua
MakeUpMapEventDataTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpMimanDataTable

Reads the Miman.

```lua
MakeUpMimanDataTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpMimanRewardSetNameDataTable

Reads the names of Gustave's rewards for them.

```lua
MakeUpMimanRewardSetNameDataTable(pName: ScriptMessageAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pName` | ScriptMessageAsset | the names |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*From the game's own Blueprints that use it.*

### MakeUpMissionDataTable

Reads the quests.

```lua
MakeUpMissionDataTable(pAsset: MMIAsset, pName: ScriptMessageAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |
| `pName` | ScriptMessageAsset | the names |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpNaviDevilDataTable

Reads the demon navigators.

```lua
MakeUpNaviDevilDataTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpOptionTable

Reads the options.

```lua
MakeUpOptionTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpPieceDataTable

Reads the small finds on the maps.

```lua
MakeUpPieceDataTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpPlatformTermsTable

Reads the words that differ between consoles.

```lua
MakeUpPlatformTermsTable(pName: ScriptMessageAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pName` | ScriptMessageAsset | the names |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpPurposeTable

Reads the goals of the story.

```lua
MakeUpPurposeTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpRelicDataTable

Reads the relics.

```lua
MakeUpRelicDataTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpRyuketsuDataTable

Reads the Leyline Founts.

```lua
MakeUpRyuketsuDataTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpShinseiDataTable

Reads the Amalgams.

```lua
MakeUpShinseiDataTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpSkillDataTable

Reads the skills.

```lua
MakeUpSkillDataTable(pAsset: MMIAsset, pSkillName: ScriptMessageAsset, pSkillHelp: ScriptMessageAsset, pSkillMasterHelp: ScriptMessageAsset, pInfoMesAsset: MMIAsset, pInfoMes: ScriptMessageAsset, pMasterInfoMes: ScriptMessageAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |
| `pSkillName` | ScriptMessageAsset | their names |
| `pSkillHelp` | ScriptMessageAsset | their explanations |
| `pSkillMasterHelp` | ScriptMessageAsset | the explanations once they are mastered |
| `pInfoMesAsset` | MMIAsset | the lines in battle |
| `pInfoMes` | ScriptMessageAsset | the texts of those lines |
| `pMasterInfoMes` | ScriptMessageAsset | the texts once they are mastered |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpSkillTargetNameDataTable

Reads the words for a skill's targets.

```lua
MakeUpSkillTargetNameDataTable(pName: ScriptMessageAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pName` | ScriptMessageAsset | the names |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpSortWindowTable

Reads the windows for sorting.

```lua
MakeUpSortWindowTable(pAsset: MMIAsset, pText: ScriptMessageAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |
| `pText` | ScriptMessageAsset | the texts |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpStaffRollTable

Reads the credits.

```lua
MakeUpStaffRollTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpTakaraDataTable

Reads the chests.

```lua
MakeUpTakaraDataTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpTalkBaseTable

Reads the numbers of the negotiation.

```lua
MakeUpTalkBaseTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpTutorialWindowTable

Reads the tutorials.

```lua
MakeUpTutorialWindowTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpUniqueSymbolDataTable

Reads the strong enemies on the maps.

```lua
MakeUpUniqueSymbolDataTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*From the game's own Blueprints that use it.*

### SetBoost

Lets the console run faster while a map loads.

```lua
SetBoost(bEnabled: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bEnabled` | boolean | true for faster |

**Called by** 8 functions of the game's Blueprints, among them `BPL_MapCommon`, `ProjectGameMode`, `MapCommonCtrl`, `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*

### SetGardenManager

Sets it.

```lua
SetGardenManager(NewGardenManager: GardenManager)
```

| Takes | Type | |
| --- | --- | --- |
| `NewGardenManager` | GardenManager | the Demon Haunt |

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `OnEventDispather_UpdateButtonIcon` | function | called when the pictures of the buttons change, as from a keyboard to a controller | `BP_TutorialWindowCtrl2`, `WB_BtnIcon2` |
| `GCManager` | ProjectGCManager | the parts of the game there is one of: the clean-up of memory, sound, menus, achievements, activities of a console, the map, the frame rate, the trust in the Demon Haunt, and the Demon Haunt itself, only while you are there |  |
| `GCManagerClass` | class of ProjectGCManager | the classes they are made of |  |
| `SoundManager` | ProjectSoundManager | the parts of the game there is one of: the clean-up of memory, sound, menus, achievements, activities of a console, the map, the frame rate, the trust in the Demon Haunt, and the Demon Haunt itself, only while you are there |  |
| `GardenTalkPointManager` | GardenTalkPointManager | the parts of the game there is one of: the clean-up of memory, sound, menus, achievements, activities of a console, the map, the frame rate, the trust in the Demon Haunt, and the Demon Haunt itself, only while you are there |  |
| `GardenManager` | GardenManager | the parts of the game there is one of: the clean-up of memory, sound, menus, achievements, activities of a console, the map, the frame rate, the trust in the Demon Haunt, and the Demon Haunt itself, only while you are there |  |
| `SoundManagerClass` | class of ProjectSoundManager | the classes they are made of |  |
| `UIManager` | ProjectUIManager | the parts of the game there is one of: the clean-up of memory, sound, menus, achievements, activities of a console, the map, the frame rate, the trust in the Demon Haunt, and the Demon Haunt itself, only while you are there |  |
| `UIManagerClass` | class of ProjectUIManager | the classes they are made of |  |
| `AchievementManager` | AchievementManager | the parts of the game there is one of: the clean-up of memory, sound, menus, achievements, activities of a console, the map, the frame rate, the trust in the Demon Haunt, and the Demon Haunt itself, only while you are there |  |
| `ActivityManager` | ActivityManager | the parts of the game there is one of: the clean-up of memory, sound, menus, achievements, activities of a console, the map, the frame rate, the trust in the Demon Haunt, and the Demon Haunt itself, only while you are there |  |
| `MinimapManager` | MinimapManager | the parts of the game there is one of: the clean-up of memory, sound, menus, achievements, activities of a console, the map, the frame rate, the trust in the Demon Haunt, and the Demon Haunt itself, only while you are there |  |
| `FrameRateManager` | FrameRateManager | the parts of the game there is one of: the clean-up of memory, sound, menus, achievements, activities of a console, the map, the frame rate, the trust in the Demon Haunt, and the Demon Haunt itself, only while you are there |  |
| `ActionMappingNameDataTable` | DataTable | the names of the buttons and sticks |  |
| `AxisMappingNameDataTable` | DataTable | the names of the buttons and sticks |  |
| `DefaultActionMappingDataTable` | DataTable | which key does what at first |  |
| `DefaultAxisMappingDataTable` | DataTable | which key does what at first |  |
| `m_pDebugMenuDataInst` | DebugMenuData | the makers' test tools; empty |  |
| `ProjectDebugManager` | ProjectDebugManager | the makers' test tools; empty |  |
| `DebugCameraManager` | DebugCameraManager | the makers' test tools; empty |  |
