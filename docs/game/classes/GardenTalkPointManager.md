# The demons' trust

`/Script/Project.GardenTalkPointManager`, a kind of `Object`.

Keeps how much each demon trusts the player and how much it wants to talk in the Demon Haunt. What each deed adds and what a talk gives is in [the rules of the Demon Haunt](../rules/demon-haunt.md).

There is one for the whole game, `unreal.object.find { class = "/Script/Project.GardenTalkPointManager" }[1]`.

| Function | What it does |
| --- | --- |
| [`AddGardenTrophyCounter`](#addgardentrophycounter) | Adds 1 to it. |
| [`AddPointMagatsukaDestroyGardenPoints`](#addpointmagatsukadestroygardenpoints) | Adds what a destroyed Magatsuka is worth. |
| [`AddPointMimanGardenPoints`](#addpointmimangardenpoints) | Adds what a Miman is worth. |
| [`AddPointNewWaypointGardenPoints`](#addpointnewwaypointgardenpoints) | Adds what a new Leyline Fount is worth. |
| [`AddPointQuestGardenPoints`](#addpointquestgardenpoints) | Adds what a finished quest is worth. |
| [`AddPointResultBattle`](#addpointresultbattle) | Adds what was set aside. |
| [`AddPointStatueGardenPoints`](#addpointstatuegardenpoints) | Adds what a petrified demon is worth. |
| [`AddPointTributeGardenPoints`](#addpointtributegardenpoints) | Adds what a box is worth. If the demon wants to talk now, it does not wait for the counter. |
| [`AddTempPointBattle`](#addtemppointbattle) | Sets aside what a battle is worth. |
| [`CheckAddPointNewMapGardenPoints`](#checkaddpointnewmapgardenpoints) | Adds what a new map is worth, if it is new and one that counts. |
| [`CheckGardenPlayerTalkFlags`](#checkgardenplayertalkflags) | Lists the talks of the Nahobino that wait and were not announced yet. |
| [`CheckGardenTalkFlag_All`](#checkgardentalkflag_all) | Lists all that want to talk, with their icons. |
| [`CheckGardenTalkFlag_Any`](#checkgardentalkflag_any) | Tells whether anybody wants to talk, or the Nahobino has a talk of their own. |
| [`CheckGardenTalkFlag_ByNkmIndex`](#checkgardentalkflag_bynkmindex) | Tells whether a demon wants to talk. |
| [`CheckGardenTalkInfoFlag_All`](#checkgardentalkinfoflag_all) | Lists the demons that want to talk and were not announced yet. |
| [`CheckPowerUpMessageStep`](#checkpowerupmessagestep) | Tells how near a demon is to the next talk, for what it says. |
| [`ClearTempPointBattle`](#cleartemppointbattle) | Forgets what was set aside, as after a lost battle. |
| [`Debug_GetGardenItemList`](#debug_getgardenitemlist) | Always gives false in the retail game. |
| [`Debug_OutputDevilGardenSettings_ByNkmIndex`](#debug_outputdevilgardensettings_bynkmindex) | Always gives false in the retail game. |
| [`Debug_OutputPartyGardenSettings`](#debug_outputpartygardensettings) | Always gives false in the retail game. |
| [`Debug_SetDevilGardenSettings_ByNkmIndex`](#debug_setdevilgardensettings_bynkmindex) | Always gives false in the retail game. |
| [`Debug_SetPartyGardenSettings`](#debug_setpartygardensettings) | Always gives false in the retail game. |
| [`Debug_ToggleItemTalkFlag_ByNkmIndex`](#debug_toggleitemtalkflag_bynkmindex) | Always gives false in the retail game. |
| [`Debug_TogglePowerUpTalkFlag_ByNkmIndex`](#debug_togglepoweruptalkflag_bynkmindex) | Always gives false in the retail game. |
| [`Debug_ToggleQuestTalkFlag_ByNkmIndex`](#debug_togglequesttalkflag_bynkmindex) | Always gives false in the retail game. |
| [`Debug_ToggleTrustTalkFlag_ByNkmIndex`](#debug_toggletrusttalkflag_bynkmindex) | Always gives false in the retail game. |
| [`EnableQuestFlag_ByNkmIndex`](#enablequestflag_bynkmindex) | Lets a demon want to talk about its quest. |
| [`FindMissionIDWithDevilID`](#findmissionidwithdevilid) | Finds the quest a demon has in the Demon Haunt. |
| [`GetGardenTalkPointManager`](#getgardentalkpointmanager) | Gives it. |
| [`GetGardenTrophyCounter`](#getgardentrophycounter) | Counts for the achievements: the boxes given or the demons that trust the player. |
| [`ResetGardenTalkFlag`](#resetgardentalkflag) | Notes that a talk took place. |
| [`SetGardenTalkInfoFlag_Done`](#setgardentalkinfoflag_done) | Notes that a demon was announced. |
| [`ShouldDisplayGardenPlayerTalkIcon`](#shoulddisplaygardenplayertalkicon) | Tells whether the Nahobino has a talk of their own that waits. |

### AddGardenTrophyCounter

Adds 1 to it.

```lua
AddGardenTrophyCounter(GardenTrophyCounter: E_GARDEN_TROPHY_COUNTER_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `GardenTrophyCounter` | [E_GARDEN_TROPHY_COUNTER_TYPE](../enums.md#e_garden_trophy_counter_type) | which of the two |

**Gives** the new number

**Called by** 1 function of the game's Blueprints, in `BP_GardenTalk`.

*Read in its code. From the game's own Blueprints that use it.*

### AddPointMagatsukaDestroyGardenPoints

Adds what a destroyed Magatsuka is worth.

```lua
AddPointMagatsukaDestroyGardenPoints()
```

**Called by** 1 function of the game's Blueprints, in `MapDaathEnemyBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### AddPointMimanGardenPoints

Adds what a Miman is worth.

```lua
AddPointMimanGardenPoints()
```

**Called by** 1 function of the game's Blueprints, in `BP_EventMiman`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### AddPointNewWaypointGardenPoints

Adds what a new Leyline Fount is worth.

```lua
AddPointNewWaypointGardenPoints(ExpectedDevilLevel: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ExpectedDevilLevel` | integer | the level of the place; demons below it get more |

**Called by** 1 function of the game's Blueprints, in `MEC_Ryuketsu`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### AddPointQuestGardenPoints

Adds what a finished quest is worth.

```lua
AddPointQuestGardenPoints()
```

**Called by** 1 function of the game's Blueprints, in `BP_MissionComplete`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### AddPointResultBattle

Adds what was set aside.

```lua
AddPointResultBattle()
```

**Called by** 1 function of the game's Blueprints, in `BP_ResultMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### AddPointStatueGardenPoints

Adds what a petrified demon is worth.

```lua
AddPointStatueGardenPoints()
```

**Called by** 1 function of the game's Blueprints, in `BP_StatueLvUp`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### AddPointTributeGardenPoints

Adds what a box is worth. If the demon wants to talk now, it does not wait for the counter.

```lua
AddPointTributeGardenPoints(DevilID: integer, IsRare: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | who gets it |
| `IsRare` | boolean | true for a Lavish Demon Box |

**Called by** 1 function of the game's Blueprints, in `BP_GardenTalk`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### AddTempPointBattle

Sets aside what a battle is worth.

```lua
AddTempPointBattle(pBtlGardenPointData: BtlGardenPointData)
```

| Takes | Type | |
| --- | --- | --- |
| `pBtlGardenPointData` | [BtlGardenPointData](../structs.md#btlgardenpointdata) | `{ m_EvtID = 0, m_IsMagatsuka = false, m_IsMagatsuhiDevil = false, m_HighestEnemyLevel = 50 }`: the battle of the story or 0, whether it was a Magatsuka, whether a demon had Magatsuhi, the strongest enemy's level |

**Called by** 1 function of the game's Blueprints, in `BattleResult`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckAddPointNewMapGardenPoints

Adds what a new map is worth, if it is new and one that counts.

```lua
CheckAddPointNewMapGardenPoints(MapReachFlag: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MapReachFlag` | integer | the number of the flag `map_reach_…` |

**Called by** no Blueprint of the game.

*Read in its code.*

### CheckGardenPlayerTalkFlags

Lists the talks of the Nahobino that wait and were not announced yet.

```lua
CheckGardenPlayerTalkFlags() -> boolean, outFlaggedPlayerTalkInfoFlagList: list of integer
```

**Gives** whether there are any, and which

**Called by** 1 function of the game's Blueprints, in `BPL_GardenInfo`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckGardenTalkFlag_All

Lists all that want to talk, with their icons.

```lua
CheckGardenTalkFlag_All() -> boolean, outFlaggedNkmIndexAndIconMap: map of integer to E_MINIMAP_POI_ICON
```

**Gives** whether anybody wants to, and who with which icon

**Called by** no Blueprint of the game.

*Read in its code.*

### CheckGardenTalkFlag_Any

Tells whether anybody wants to talk, or the Nahobino has a talk of their own.

```lua
CheckGardenTalkFlag_Any() -> boolean, DisplayIconType: E_MINIMAP_POI_ICON
```

**Gives** whether, and the icon

**Called by** 1 function of the game's Blueprints, in `WB_MsgSelect`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckGardenTalkFlag_ByNkmIndex

Tells whether a demon wants to talk.

```lua
CheckGardenTalkFlag_ByNkmIndex(NkmIndex: integer) -> boolean, DisplayIconType: E_MINIMAP_POI_ICON
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's number in the party |

**Gives** whether, and the icon: a quest or another talk

**Called by** 1 function of the game's Blueprints, in `WB_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckGardenTalkInfoFlag_All

Lists the demons that want to talk and were not announced yet.

```lua
CheckGardenTalkInfoFlag_All() -> boolean, outFlaggedNkmIndexList: list of integer
```

**Gives** whether there are any, and which

**Called by** 1 function of the game's Blueprints, in `BPL_GardenInfo`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckPowerUpMessageStep

Tells how near a demon is to the next talk, for what it says.

```lua
CheckPowerUpMessageStep(NkmIndex: integer) -> MessageStep: integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's number in the party |

**Gives** 5: one waits; 1: one Simple Demon Box is enough; 2: two; 3: three; 4: more

**Called by** 1 function of the game's Blueprints, in `BP_GardenTalk`.

*Read in its code. From the game's own Blueprints that use it.*

### ClearTempPointBattle

Forgets what was set aside, as after a lost battle.

```lua
ClearTempPointBattle()
```

**Called by** 2 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### Debug_GetGardenItemList

Always gives false in the retail game.

```lua
Debug_GetGardenItemList() -> boolean, OutGardenItemTable: list of TalkRequestItemTable, OutGardenItemRankTable: list of TalkRequestItemRankTable
```

**Gives** boolean, `OutGardenItemTable` (list of [TalkRequestItemTable](../structs.md#talkrequestitemtable)), `OutGardenItemRankTable` (list of [TalkRequestItemRankTable](../structs.md#talkrequestitemranktable))

**Called by** no Blueprint of the game.

*Read in its code.*

### Debug_OutputDevilGardenSettings_ByNkmIndex

Always gives false in the retail game.

```lua
Debug_OutputDevilGardenSettings_ByNkmIndex(NkmIndex: integer) -> boolean, OutGardenDevilData: GardenDevilData, OutPartyTalkPoint: integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** boolean, `OutGardenDevilData` ([GardenDevilData](../structs.md#gardendevildata)), `OutPartyTalkPoint` (integer)

**Called by** 3 functions of the game's Blueprints, in `BPL_Garden`, `BP_MapDebug_Garden_CheckDevilGardenParameters`, `BP_MapDebug_Garden_SetParty`.

*Read in its code.*

### Debug_OutputPartyGardenSettings

Always gives false in the retail game.

```lua
Debug_OutputPartyGardenSettings() -> boolean, OutPartyTalkPoint: integer
```

**Gives** boolean, `OutPartyTalkPoint` (integer)

**Called by** 1 function of the game's Blueprints, in `BPL_Garden`.

*Read in its code.*

### Debug_SetDevilGardenSettings_ByNkmIndex

Always gives false in the retail game.

```lua
Debug_SetDevilGardenSettings_ByNkmIndex(NkmIndex: integer, InGardenDevilData: GardenDevilData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `InGardenDevilData` | [GardenDevilData](../structs.md#gardendevildata) |  |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_Garden_SetDevilGardenParams`.

*Read in its code.*

### Debug_SetPartyGardenSettings

Always gives false in the retail game.

```lua
Debug_SetPartyGardenSettings(InPartyTalkPoint: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InPartyTalkPoint` | integer |  |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_Garden_SetPartyGardenParam`.

*Read in its code.*

### Debug_ToggleItemTalkFlag_ByNkmIndex

Always gives false in the retail game.

```lua
Debug_ToggleItemTalkFlag_ByNkmIndex(NkmIndex: integer, Enable: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Enable` | boolean |  |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_Garden_ToggleTalkFlags`.

*Read in its code.*

### Debug_TogglePowerUpTalkFlag_ByNkmIndex

Always gives false in the retail game.

```lua
Debug_TogglePowerUpTalkFlag_ByNkmIndex(NkmIndex: integer, Enable: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Enable` | boolean |  |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_Garden_ToggleTalkFlags`.

*Read in its code.*

### Debug_ToggleQuestTalkFlag_ByNkmIndex

Always gives false in the retail game.

```lua
Debug_ToggleQuestTalkFlag_ByNkmIndex(NkmIndex: integer, Enable: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Enable` | boolean |  |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_Garden_ToggleTalkFlags`.

*Read in its code.*

### Debug_ToggleTrustTalkFlag_ByNkmIndex

Always gives false in the retail game.

```lua
Debug_ToggleTrustTalkFlag_ByNkmIndex(NkmIndex: integer, Enable: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Enable` | boolean |  |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_Garden_ToggleTalkFlags`.

*Read in its code.*

### EnableQuestFlag_ByNkmIndex

Lets a demon want to talk about its quest.

```lua
EnableQuestFlag_ByNkmIndex(NkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's number in the party |

**Gives** false if it has none

**Called by** no Blueprint of the game.

*Read in its code.*

### FindMissionIDWithDevilID

Finds the quest a demon has in the Demon Haunt.

```lua
FindMissionIDWithDevilID(DevilID: integer) -> boolean, MissionId: integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon |

**Gives** whether there is one, and which

**Called by** no Blueprint of the game.

*Read in its code.*

### GetGardenTalkPointManager

Gives it.

```lua
GetGardenTalkPointManager() -> GardenTalkPointManager
```

**Gives** GardenTalkPointManager

**Called by** 24 functions of the game's Blueprints, among them `BattleMain`, `BattleResult`, `BPL_Garden`, `BP_MapDebug_Garden_CheckDevilGardenParameters`.

*Read in its code. From the game's own Blueprints that use it.*

### GetGardenTrophyCounter

Counts for the achievements: the boxes given or the demons that trust the player.

```lua
GetGardenTrophyCounter(GardenTrophyCounter: E_GARDEN_TROPHY_COUNTER_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `GardenTrophyCounter` | [E_GARDEN_TROPHY_COUNTER_TYPE](../enums.md#e_garden_trophy_counter_type) | which of the two |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `WB_AchievementCounterLog`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetGardenTalkFlag

Notes that a talk took place.

```lua
ResetGardenTalkFlag(NkmIndex: integer, FlagType: E_GARDEN_TALK_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's number in the party |
| `FlagType` | [E_GARDEN_TALK_TYPE](../enums.md#e_garden_talk_type) | which kind of talk |

**Gives** false if there is no such demon

**Called by** 2 functions of the game's Blueprints, in `BP_GardenTalk`, `BP_GardenEventMissionBase`.

*Read in its code. From the game's own Blueprints that use it.*

### SetGardenTalkInfoFlag_Done

Notes that a demon was announced.

```lua
SetGardenTalkInfoFlag_Done(NkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's number in the party |

**Gives** false if there is no such demon

**Called by** 1 function of the game's Blueprints, in `BPL_GardenInfo`.

*Read in its code. From the game's own Blueprints that use it.*

### ShouldDisplayGardenPlayerTalkIcon

Tells whether the Nahobino has a talk of their own that waits.

```lua
ShouldDisplayGardenPlayerTalkIcon() -> boolean, DisplayIconType: E_MINIMAP_POI_ICON
```

**Gives** whether, and the icon

**Called by** 1 function of the game's Blueprints, in `WB_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*
