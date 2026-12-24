# Quests

`smtvv.mission_data`, the game's `BPL_MissionData`.

The game's quests: their texts, conditions and rewards, whether the player took them on, how far they are and the timed ones. [The list](../ids/missions.md) has their numbers. The game's data calls them missions.

| Function | What it does |
| --- | --- |
| [`AddMissionGeneralCount`](#addmissiongeneralcount) | Adds to one of a quest's counters. |
| [`AddMissionHuntCount`](#addmissionhuntcount) | Counts beaten demons for every running quest that asks for that kind. |
| [`ChangeMissionNewIcon`](#changemissionnewicon) | Gives a quest its "new" sign or takes it away. |
| [`CheckMissionComplete`](#checkmissioncomplete) | Tells whether the player finished a quest. |
| [`CheckMissionCompleteCond`](#checkmissioncompletecond) | Tells whether everything a quest asks for is done, so that it can be reported. |
| [`CheckMissionEntry`](#checkmissionentry) | Tells whether the player has a quest right now: taken on and not finished. |
| [`CheckMissionEntryCond`](#checkmissionentrycond) | Tells whether a quest can be taken on: what has to happen first has happened. |
| [`CheckMissionNewIcon`](#checkmissionnewicon) | Tells whether a quest has a "new" sign. |
| [`CheckTimeAttackReportable`](#checktimeattackreportable) | Tells whether a timed quest is over and can be reported. |
| [`CheckViewMissionCompleteInfo`](#checkviewmissioncompleteinfo) | Tells whether "can be reported" still has to be shown for a quest. |
| [`CompleteMission`](#completemission) | Marks a quest as finished and sets the flags it sets at its end. |
| [`EntryMission`](#entrymission) | Lets the player take on a quest, with its message and its marks on the map. |
| [`FinishTimeAttackMission_CPP`](#finishtimeattackmission_cpp) | Ends a timed quest's time and forgets its count. |
| [`GetCenterOfVisibleTargetIcons`](#getcenterofvisibletargeticons) | Tells the middle between a quest's marks, and how far to zoom to see them all. |
| [`GetCreationModeExp`](#getcreationmodeexp) | Tells the experience a quest gives. In a Godborn game it follows a table of its own. |
| [`GetIconLocationForReport`](#geticonlocationforreport) | Tells where on the map a quest is reported. |
| [`GetMissionClientName`](#getmissionclientname) | Gives the name of who asks for a quest in the player's language. |
| [`GetMissionClientNameMsg`](#getmissionclientnamemsg) | Gives the name of who asks for a quest as a message. |
| [`GetMissionData`](#getmissiondata) | Gives everything about a quest: its flags, conditions, rewards, experience, marks on the map. |
| [`GetMissionDataMax`](#getmissiondatamax) | Tells how many quests the game's table has: 224. |
| [`GetMissionExplainMsg`](#getmissionexplainmsg) | Gives a quest's description as a message. |
| [`GetMissionExplainText`](#getmissionexplaintext) | Gives a quest's description in the player's language. |
| [`GetMissionGeneralCount`](#getmissiongeneralcount) | Tells one of a quest's counters: how many of something were found or done. |
| [`GetMissionHelpMessage`](#getmissionhelpmessage) | Gives the line that tells what to do next in a quest, with the texts to put into it. |
| [`GetMissionHuntCount`](#getmissionhuntcount) | Tells how many of a kind of demon were beaten for a quest. |
| [`GetMissionIdMax`](#getmissionidmax) | Tells how many quests there is room for in the save: 256. |
| [`GetMissionInfoTagMessage`](#getmissioninfotagmessage) | Gives one of a quest's texts as a message. |
| [`GetMissionMajorTypeText`](#getmissionmajortypetext) | Gives the makers' word for main and side quests, in Japanese. |
| [`GetMissionNakamaDevilId`](#getmissionnakamadevilid) | Tells the kind of demon a quest wants to be shown, or -1. |
| [`GetMissionName`](#getmissionname) | Gives a quest's name in the player's language. |
| [`GetMissionNameMsg`](#getmissionnamemsg) | Gives a quest's name as a message, the form the game's windows take. |
| [`GetMissionRewardMsg`](#getmissionrewardmsg) | Gives a quest's reward as a message, with the numbers of what is in it. |
| [`GetMissionState`](#getmissionstate) | Tells where a quest stands: not open yet, can be taken on, running, can be reported or finished. |
| [`GetMissionTargetIcon`](#getmissiontargeticon) | Gives one of a quest's marks on the map: its map, area and which object. |
| [`GetMissionTargetIconAll`](#getmissiontargeticonall) | Lists a quest's marks on the map. |
| [`GetMissionTypeText`](#getmissiontypetext) | Gives the makers' word for a type of quest, in Japanese. |
| [`GetMissionVisibleTargetIconNum`](#getmissionvisibletargeticonnum) | Counts a quest's marks that the map shows now. |
| [`GetTimeAttackEnemyGroupList`](#gettimeattackenemygrouplist) | Lists the races the running timed quests ask for. |
| [`GetTimeAttackEnemyList`](#gettimeattackenemylist) | Lists the kinds of demon the running timed quests ask for. |
| [`GetTimeAttackState`](#gettimeattackstate) | Tells where a timed quest stands: no time running, running, over, reached. |
| [`InitMissionData`](#initmissiondata) | The game calls it as it starts, but it does nothing in the retail game. |
| [`IsInOtherTimeAttack`](#isinothertimeattack) | Tells whether another timed quest's time is running. |
| [`IsInTimeAttack`](#isintimeattack) | Tells whether a timed quest's time is running. |
| [`IsLogUpdated`](#islogupdated) | Tells whether a quest's text in the log is marked as changed. |
| [`IsRyuketsuWarpLockedByMission`](#isryuketsuwarplockedbymission) | Tells whether a running quest forbids to warp from a Leyline Fount. |
| [`MakeReportableList`](#makereportablelist) | Lists the quests that can be reported and for which that still has to be shown. |
| [`MakeTimeAttackInfoList`](#maketimeattackinfolist) | Lists the running timed quests with what is left to do and the time. |
| [`MakeUpdateInfoList`](#makeupdateinfolist) | Lists what is new in the quests and still has to be shown. |
| [`OnMovedToOtherMapInTimeAttack`](#onmovedtoothermapintimeattack) | Ends a timed quest because the player left its map. |
| [`RegisterRadarToTargetIconAll`](#registerradartotargeticonall) | Lets a quest's marks on the map send out rings, as when it is chosen in the log. |
| [`RemoveRadarFromTargetIconAll`](#removeradarfromtargeticonall) | Ends the rings around a quest's marks on the map. |
| [`SetIsLogUpdated`](#setislogupdated) | Marks a quest's text in the log as changed, or takes the mark away. |
| [`SetMissionCompleteInfo`](#setmissioncompleteinfo) | Notes that "can be reported" was shown for a quest. |
| [`SetMissionGeneralCount`](#setmissiongeneralcount) | Sets one of a quest's counters. |
| [`ShowMissionTargetIcon`](#showmissiontargeticon) | Shows one of a quest's marks on the map. |
| [`ShowMissionTargetIconAll`](#showmissiontargeticonall) | Shows all of a quest's marks on the map. |
| [`StartTimeAttackMission_CPP`](#starttimeattackmission_cpp) | Starts a timed quest's time. |
| [`TimeAttackMissionUpdateMoonAge`](#timeattackmissionupdatemoonage) | Lets time pass for the timed quests: the moon's age is their clock. |
| [`TimeAttackReachedGoal`](#timeattackreachedgoal) | Notes that a timed quest's goal was reached. |
| [`UpdateCompleteFlags`](#updatecompleteflags) | Sets the flag of each of a quest's conditions that is done. |

### AddMissionGeneralCount

Adds to one of a quest's counters.

```lua
smtvv.mission_data.AddMissionGeneralCount(MissionId: integer, countIndex: integer, Add: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |
| `countIndex` | integer | which condition, 0 to 3 |
| `Add` | integer | how many; negative takes away |

**Called by** 16 functions of the game's Blueprints, among them `MM_M062_EM003x_EM0121`, `MM_M062_EM0041`, `MM_M062_EM0052`, `MM_M062_EM0053`.

*Read in its code. From the game's own Blueprints that use it.*

### AddMissionHuntCount

Counts beaten demons for every running quest that asks for that kind.

```lua
smtvv.mission_data.AddMissionHuntCount(DevilID: integer, Add: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `Add` | integer | how many |

**Called by** 2 functions of the game's Blueprints, in `BP_MissionDebug_Func`, `MM_M060_EM1460`.

*From the game's own Blueprints that use it.*

### ChangeMissionNewIcon

Gives a quest its "new" sign or takes it away.

```lua
smtvv.mission_data.ChangeMissionNewIcon(MissionId: integer, isView: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |
| `isView` | boolean | true for seen, so without the sign |

**Called by** no Blueprint of the game.

*Read in its code.*

### CheckMissionComplete

Tells whether the player finished a quest.

```lua
smtvv.mission_data.CheckMissionComplete(MissionId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** boolean

In the game: `CheckMissionComplete(1)` gave `false` on the map and in a battle

**Called by** 162 functions of the game's Blueprints, among them `MM_M062_EM0125`, `MM_M062_EM0126`, `MM_M062_E2298_Direct`, `MM_M062_E2331_Direct`.

*From the game's own Blueprints that use it. Seen in the running game.*

### CheckMissionCompleteCond

Tells whether everything a quest asks for is done, so that it can be reported.

```lua
smtvv.mission_data.CheckMissionCompleteCond(MissionId: integer, checkEntryComplete: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |
| `checkEntryComplete` | boolean | true also asks that the player has it and did not finish it, as the game does |

**Gives** boolean

In the game: `CheckMissionCompleteCond(1, false)` gave `false` on the map and in a battle

**Called by** 147 functions of the game's Blueprints, among them `MM_M062_EM0126`, `MM_M082_EN0155`, `MM_EM2350`, `MM_M016_EM1450`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckMissionEntry

Tells whether the player has a quest right now: taken on and not finished.

```lua
smtvv.mission_data.CheckMissionEntry(MissionId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** boolean

In the game: `CheckMissionEntry(1)` gave `false` on the map and in a battle

**Called by** 163 functions of the game's Blueprints, among them `MM_M062_EM0125`, `MM_M062_EM0126`, `MM_M062_E2298_Direct`, `MM_M062_E2331_Direct`.

**See** [`CheckMissionComplete`](#checkmissioncomplete), [`GetMissionState`](#getmissionstate)

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckMissionEntryCond

Tells whether a quest can be taken on: what has to happen first has happened.

```lua
smtvv.mission_data.CheckMissionEntryCond(MissionId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** boolean

In the game: `CheckMissionEntryCond(1)` gave `true` on the map and in a battle

**Called by** 147 functions of the game's Blueprints, among them `MM_M062_EM0126`, `MM_M082_EN0155`, `MM_EM2350`, `MM_M016_EM1450`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckMissionNewIcon

Tells whether a quest has a "new" sign.

```lua
smtvv.mission_data.CheckMissionNewIcon(MissionId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** boolean

In the game: `CheckMissionNewIcon(1)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckTimeAttackReportable

Tells whether a timed quest is over and can be reported.

```lua
smtvv.mission_data.CheckTimeAttackReportable(MissionId: integer) -> boolean, outSuccess: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** whether it is over, and whether it was won

In the game: `CheckTimeAttackReportable(1)` gave `false, false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckViewMissionCompleteInfo

Tells whether "can be reported" still has to be shown for a quest.

```lua
smtvv.mission_data.CheckViewMissionCompleteInfo(MissionId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** boolean

In the game: `CheckViewMissionCompleteInfo(1)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CompleteMission

Marks a quest as finished and sets the flags it sets at its end.

```lua
smtvv.mission_data.CompleteMission(MissionId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

> [!WARNING]
> The rewards are not given by it; the quest's own Blueprint does that.

**Called by** 175 functions of the game's Blueprints, among them `BP_DebugGameSetUp_SQ039`, `BP_DebugGameSetUp_SQ040`, `BP_DebugGameSetUp_SQ042`, `BP_DebugGameSetUp_SQ044`.

*Read in its code. From the game's own Blueprints that use it.*

### EntryMission

Lets the player take on a quest, with its message and its marks on the map.

```lua
smtvv.mission_data.EntryMission(MissionId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

```lua
if smtvv.mission_data.CheckMissionEntryCond(44) then smtvv.mission_data.EntryMission(44) end
```

**Called by** 161 functions of the game's Blueprints, among them `BP_MissionDebug_Func`, `BP_EventScript`, `MM_M016_E0890_Direct`, `MM_M016_E3321_Direct`.

*From the game's own Blueprints that use it.*

### FinishTimeAttackMission_CPP

Ends a timed quest's time and forgets its count.

```lua
smtvv.mission_data.FinishTimeAttackMission_CPP(MissionId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Called by** 1 function of the game's Blueprints, in `BPL_EventScript`.

**See** [`smtvv.event_script.FinishTimeAttackMission`](event_script.md#finishtimeattackmission)

*Read in its code. From the game's own Blueprints that use it.*

### GetCenterOfVisibleTargetIcons

Tells the middle between a quest's marks, and how far to zoom to see them all.

```lua
smtvv.mission_data.GetCenterOfVisibleTargetIcons(MissionId: integer, isMessageWindow: boolean) -> OutNum: integer, OutMapId: integer, OutAreaId: integer, OutLocation: Vector, outZoom: number
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |
| `isMessageWindow` | boolean | true leaves room for the message window |

**Gives** `OutNum` (integer), `OutMapId` (integer), `OutAreaId` (integer), `OutLocation` ([Vector](engine/values.md#vector)), `outZoom` (number)

In the game: `GetCenterOfVisibleTargetIcons(1, false)` gave `0, -1, -1, {X = 0, Y = 0, Z = 0}, 1` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetCreationModeExp

Tells the experience a quest gives. In a Godborn game it follows a table of its own.

```lua
smtvv.mission_data.GetCreationModeExp(MissionId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** integer

In the game: `GetCreationModeExp(1)` gave `4000` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_MissionComplete`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetIconLocationForReport

Tells where on the map a quest is reported.

```lua
smtvv.mission_data.GetIconLocationForReport(MissionId: integer) -> boolean, OutMapId: integer, OutAreaId: integer, OutLocation: Vector, outZoom: number
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** whether there is such a place, its map, area, position and how far to zoom

In the game: `GetIconLocationForReport(1)` gave `false, 0, 0, {X = 0, Y = 0, Z = 0}, 0` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_CampQuestCtrl2`, `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMissionClientName

Gives the name of who asks for a quest in the player's language.

```lua
smtvv.mission_data.GetMissionClientName(MissionId: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** text

> [!WARNING]
> It has signs such as `<enemy 038>` in it, which the game's windows replace.

In the game: `GetMissionClientName(1)` gave `"NOT USED:mis_info_0001_client"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMissionClientNameMsg

Gives the name of who asks for a quest as a message.

```lua
smtvv.mission_data.GetMissionClientNameMsg(MissionId: integer) -> ScriptMessage
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** [ScriptMessage](structs.md#scriptmessage)

In the game: `GetMissionClientNameMsg(1)` gave `{MessageID = 11, MessageIconData = {}, MessageLabel = "NotUsed_mis_info_0001_client", …` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_Quest2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMissionData

Gives everything about a quest: its flags, conditions, rewards, experience, marks on the map.

```lua
smtvv.mission_data.GetMissionData(ID: integer) -> MissionData
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** [MissionData](structs.md#missiondata)

In the game: `GetMissionData(1)` gave `{AllCompleteOnFlag = 0, CompleteConds = {{CompleteOnFlag = 0, ID = 173, Num = 3, …` on the map and in a battle

**Called by** 44 functions of the game's Blueprints, among them `BP_MissionDebug_Func`, `MM_M060_EM1310`, `MM_M060_EM1320`, `MM_M060_EM1390`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMissionDataMax

Tells how many quests the game's table has: 224.

```lua
smtvv.mission_data.GetMissionDataMax() -> integer
```

**Gives** integer

In the game: `GetMissionDataMax()` gave `224` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_MissionAllComplete`, `BP_MissionAllEntry`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMissionExplainMsg

Gives a quest's description as a message.

```lua
smtvv.mission_data.GetMissionExplainMsg(MissionId: integer) -> ScriptMessage
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** [ScriptMessage](structs.md#scriptmessage)

In the game: `GetMissionExplainMsg(1)` gave `{MessageID = 13, MessageIconData = {}, MessageLabel = "NotUsed_mis_info_0001_explain", …` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_Quest2`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetMissionExplainText

Gives a quest's description in the player's language.

```lua
smtvv.mission_data.GetMissionExplainText(MissionId: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** text

In the game: `GetMissionExplainText(1)` gave `"NOT USED:mis_info_0001_explain"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMissionGeneralCount

Tells one of a quest's counters: how many of something were found or done.

```lua
smtvv.mission_data.GetMissionGeneralCount(MissionId: integer, countIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |
| `countIndex` | integer | which condition, 0 to 3 |

**Gives** integer

In the game: `GetMissionGeneralCount(1, 1)` gave `0` on the map and in a battle

**Called by** 20 functions of the game's Blueprints, among them `MM_M062_EM003x_EM0121`, `MM_M062_E228x`, `MM_M060_EM2480`, `MM_M060_EM2330`.

**See** [`AddMissionGeneralCount`](#addmissiongeneralcount)

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMissionHelpMessage

Gives the line that tells what to do next in a quest, with the texts to put into it.

```lua
smtvv.mission_data.GetMissionHelpMessage(MissionId: integer) -> ScriptMessage, outPlaceText1: text, outPlaceText2: text, outPlaceText3: text
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** [ScriptMessage](structs.md#scriptmessage), `outPlaceText1` (text), `outPlaceText2` (text), `outPlaceText3` (text)

In the game: `GetMissionHelpMessage(1)` gave `{MessageID = 14, MessageIconData = {}, MessageLabel = "NotUsed_mis_info_0001_help", …` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_CampQuestCtrl2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMissionHuntCount

Tells how many of a kind of demon were beaten for a quest.

```lua
smtvv.mission_data.GetMissionHuntCount(MissionId: integer, DevilID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** integer

In the game: `GetMissionHuntCount(1, 31)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMissionIdMax

Tells how many quests there is room for in the save: 256.

```lua
smtvv.mission_data.GetMissionIdMax() -> integer
```

**Gives** integer

In the game: `GetMissionIdMax()` gave `256` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_MapDebugManualWarpActor`, `BPL_MissionDebug`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMissionInfoTagMessage

Gives one of a quest's texts as a message.

```lua
smtvv.mission_data.GetMissionInfoTagMessage(MissionId: integer, infoText: E_MISSION_INFO_TEXT) -> ScriptMessage
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |
| `infoText` | [E_MISSION_INFO_TEXT](enums.md#e_mission_info_text) | which text: name, client, reward, description, help |

**Gives** [ScriptMessage](structs.md#scriptmessage)

In the game: `GetMissionInfoTagMessage(1, "E_MISSION_INFO_TEXT_NAME")` gave `{MessageID = 10, MessageIconData = {}, MessageLabel = "NotUsed_mis_info_0001_name", …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMissionMajorTypeText

Gives the makers' word for main and side quests, in Japanese.

```lua
smtvv.mission_data.GetMissionMajorTypeText(Type: E_MISSION_MAJOR_TYPE) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_MISSION_MAJOR_TYPE](enums.md#e_mission_major_type) |  |

**Gives** text

In the game: `GetMissionMajorTypeText("E_MISSION_MAJOR_MAIN")` gave `"メインミッション"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_MissionAnn`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetMissionNakamaDevilId

Tells the kind of demon a quest wants to be shown, or -1.

```lua
smtvv.mission_data.GetMissionNakamaDevilId(MissionId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** integer

In the game: `GetMissionNakamaDevilId(1)` gave `-1` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMissionName

Gives a quest's name in the player's language.

```lua
smtvv.mission_data.GetMissionName(MissionId: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** text

In the game: `GetMissionName(1)` gave `"NOT USED:mis_info_0001_name"` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_ManualWarp_Event`, `BP_MissionEventBase`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetMissionNameMsg

Gives a quest's name as a message, the form the game's windows take.

```lua
smtvv.mission_data.GetMissionNameMsg(MissionId: integer) -> ScriptMessage
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** [ScriptMessage](structs.md#scriptmessage)

In the game: `GetMissionNameMsg(1)` gave `{MessageID = 10, MessageIconData = {}, MessageLabel = "NotUsed_mis_info_0001_name", …` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_QuestSlotList2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMissionRewardMsg

Gives a quest's reward as a message, with the numbers of what is in it.

```lua
smtvv.mission_data.GetMissionRewardMsg(MissionId: integer) -> ScriptMessage, outTag1: integer, outTag2: integer
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** [ScriptMessage](structs.md#scriptmessage), `outTag1` (integer), `outTag2` (integer)

In the game: `GetMissionRewardMsg(1)` gave `{MessageID = 12, MessageIconData = {}, MessageLabel = "NotUsed_mis_info_0001_reward", …` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_Quest2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMissionState

Tells where a quest stands: not open yet, can be taken on, running, can be reported or finished.

```lua
smtvv.mission_data.GetMissionState(MissionId: integer) -> E_MISSION_STATE
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** [E_MISSION_STATE](enums.md#e_mission_state)

In the game: `GetMissionState(1)` gave `"E_MISSION_STATE_CAN_ENTRY"` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `WB_ManualWarp_Event`, `BP_CampQuestCtrl2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMissionTargetIcon

Gives one of a quest's marks on the map: its map, area and which object.

```lua
smtvv.mission_data.GetMissionTargetIcon(MissionId: integer, iconIndex: integer) -> MissionTargetIcon
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |
| `iconIndex` | integer | which mark, from 0 |

**Gives** [MissionTargetIcon](structs.md#missiontargeticon)

In the game: `GetMissionTargetIcon(1, 1)` gave `{AreaId = 0, DataId = 0, POIType = "E_MINIMAP_POI_TYPE_NONE", mapId = 0}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `MM_M063_EM0070`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMissionTargetIconAll

Lists a quest's marks on the map.

```lua
smtvv.mission_data.GetMissionTargetIconAll(MissionId: integer) -> list of MissionTargetIcon
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** list of [MissionTargetIcon](structs.md#missiontargeticon)

In the game: `GetMissionTargetIconAll(1)` gave `{{AreaId = 0, DataId = 0, POIType = "E_MINIMAP_POI_TYPE_NONE", mapId = 0}, {AreaId = 0, DataId = 0, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMissionTypeText

Gives the makers' word for a type of quest, in Japanese.

```lua
smtvv.mission_data.GetMissionTypeText(Type: E_MISSION_TYPE) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_MISSION_TYPE](enums.md#e_mission_type) |  |

**Gives** text

In the game: `GetMissionTypeText("E_MISSION_TYPE_HUNT")` gave `"討伐"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMissionVisibleTargetIconNum

Counts a quest's marks that the map shows now.

```lua
smtvv.mission_data.GetMissionVisibleTargetIconNum(MissionId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** integer

In the game: `GetMissionVisibleTargetIconNum(1)` gave `0` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_CampQuestCtrl2`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetTimeAttackEnemyGroupList

Lists the races the running timed quests ask for.

```lua
smtvv.mission_data.GetTimeAttackEnemyGroupList() -> list of E_GROUP_ID
```

**Gives** list of [E_GROUP_ID](enums.md#e_group_id)

In the game: `GetTimeAttackEnemyGroupList()` gave `{}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `EncountActor_New`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetTimeAttackEnemyList

Lists the kinds of demon the running timed quests ask for.

```lua
smtvv.mission_data.GetTimeAttackEnemyList() -> list of integer
```

**Gives** list of integer

In the game: `GetTimeAttackEnemyList()` gave `{}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `EncountActor_New`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetTimeAttackState

Tells where a timed quest stands: no time running, running, over, reached.

```lua
smtvv.mission_data.GetTimeAttackState(MissionId: integer) -> E_TIME_ATTACK_MISSION_STATE
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** [E_TIME_ATTACK_MISSION_STATE](enums.md#e_time_attack_mission_state)

In the game: `GetTimeAttackState(1)` gave `"E_NONE"` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, among them `MM_M060_EM2330`, `MM_M061_EM2220`, `MM_M063_EM2560`, `MM_M064_EM2130`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### InitMissionData

The game calls it as it starts, but it does nothing in the retail game.

```lua
smtvv.mission_data.InitMissionData()
```

**Called by** 1 function of the game's Blueprints, in `ProjectGameMode`.

*Read in its code. From the game's own Blueprints that use it.*

### IsInOtherTimeAttack

Tells whether another timed quest's time is running.

```lua
smtvv.mission_data.IsInOtherTimeAttack(myMissionId: integer) -> boolean, outOtherMissionId: integer
```

| Takes | Type | |
| --- | --- | --- |
| `myMissionId` | integer | the quest that asks, or -1 |

**Gives** whether there is one, and its number

In the game: `IsInOtherTimeAttack(1)` gave `false, 0` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, among them `MM_M060_EM2330`, `MM_M061_EM2220`, `MM_M063_EM2560`, `MM_M064_EM2130`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsInTimeAttack

Tells whether a timed quest's time is running.

```lua
smtvv.mission_data.IsInTimeAttack(MissionId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** boolean

In the game: `IsInTimeAttack(1)` gave `false` on the map and in a battle

**Called by** 8 functions of the game's Blueprints, among them `MM_M060_EM2330`, `MM_M061_EM2220`, `MM_M063_EM2560`, `MM_M064_EM2130`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsLogUpdated

Tells whether a quest's text in the log is marked as changed.

```lua
smtvv.mission_data.IsLogUpdated(MissionId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** boolean

In the game: `IsLogUpdated(1)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsRyuketsuWarpLockedByMission

Tells whether a running quest forbids to warp from a Leyline Fount.

```lua
smtvv.mission_data.IsRyuketsuWarpLockedByMission() -> boolean
```

**Gives** boolean

In the game: `IsRyuketsuWarpLockedByMission()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_Ryuketsu`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MakeReportableList

Lists the quests that can be reported and for which that still has to be shown.

```lua
smtvv.mission_data.MakeReportableList() -> list of integer
```

**Gives** list of integer

**Called by** 1 function of the game's Blueprints, in `BPL_MissionInfo`.

*From the game's own Blueprints that use it.*

### MakeTimeAttackInfoList

Lists the running timed quests with what is left to do and the time.

```lua
smtvv.mission_data.MakeTimeAttackInfoList() -> list of MissionTimeAttackInfo
```

**Gives** list of [MissionTimeAttackInfo](structs.md#missiontimeattackinfo)

**Called by** 1 function of the game's Blueprints, in `BPL_MissionInfo`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpdateInfoList

Lists what is new in the quests and still has to be shown.

```lua
smtvv.mission_data.MakeUpdateInfoList() -> list of MissionUpdateInfo
```

**Gives** list of [MissionUpdateInfo](structs.md#missionupdateinfo)

**Called by** 1 function of the game's Blueprints, in `BPL_MissionInfo`.

*Read in its code. From the game's own Blueprints that use it.*

### OnMovedToOtherMapInTimeAttack

Ends a timed quest because the player left its map.

```lua
smtvv.mission_data.OnMovedToOtherMapInTimeAttack(MissionId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Called by** 1 function of the game's Blueprints, in `BPL_MissionInfo`.

*Read in its code. From the game's own Blueprints that use it.*

### RegisterRadarToTargetIconAll

Lets a quest's marks on the map send out rings, as when it is chosen in the log.

```lua
smtvv.mission_data.RegisterRadarToTargetIconAll(MissionId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### RemoveRadarFromTargetIconAll

Ends the rings around a quest's marks on the map.

```lua
smtvv.mission_data.RemoveRadarFromTargetIconAll(MissionId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Called by** 2 functions of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### SetIsLogUpdated

Marks a quest's text in the log as changed, or takes the mark away.

```lua
smtvv.mission_data.SetIsLogUpdated(MissionId: integer, IsLogUpdated: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |
| `IsLogUpdated` | boolean | true marks it |

**Called by** 84 functions of the game's Blueprints, among them `MM_M060_E0778`, `MM_M060_E0790`, `MM_M060_E0810`, `MM_M062_EM0051`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMissionCompleteInfo

Notes that "can be reported" was shown for a quest.

```lua
smtvv.mission_data.SetMissionCompleteInfo(MissionId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetMissionGeneralCount

Sets one of a quest's counters.

```lua
smtvv.mission_data.SetMissionGeneralCount(MissionId: integer, countIndex: integer, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |
| `countIndex` | integer | which condition, 0 to 3 |
| `Value` | integer |  |

**Called by** 4 functions of the game's Blueprints, in `MM_M062_EM2210`, `MM_M062_EM2212`, `MM_M064_EM2450`, `MM_M064_EM2451`.

*Read in its code. From the game's own Blueprints that use it.*

### ShowMissionTargetIcon

Shows one of a quest's marks on the map.

```lua
smtvv.mission_data.ShowMissionTargetIcon(MissionId: integer, iconIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |
| `iconIndex` | integer | which mark, from 0 |

**Called by** 35 functions of the game's Blueprints, among them `MM_M062_E0380`, `MM_M062_E0386`, `MM_M062_E0390`, `MM_M062_EM003x_EM0121`.

*Read in its code. From the game's own Blueprints that use it.*

### ShowMissionTargetIconAll

Shows all of a quest's marks on the map.

```lua
smtvv.mission_data.ShowMissionTargetIconAll(MissionId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Called by** 55 functions of the game's Blueprints, among them `MM_M062_E2271_Direct`, `MM_M061_EM0027`, `MM_EM2330`, `MM_EM2350`.

*Read in its code. From the game's own Blueprints that use it.*

### StartTimeAttackMission_CPP

Starts a timed quest's time.

```lua
smtvv.mission_data.StartTimeAttackMission_CPP(MissionId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Called by** 1 function of the game's Blueprints, in `BPL_EventScript`.

**See** [`smtvv.event_script.StartTimeAttackMission`](event_script.md#starttimeattackmission)

*Read in its code. From the game's own Blueprints that use it.*

### TimeAttackMissionUpdateMoonAge

Lets time pass for the timed quests: the moon's age is their clock.

```lua
smtvv.mission_data.TimeAttackMissionUpdateMoonAge(Add: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Add` | integer | by how many ages the moon changed |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_MoonAgeCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### TimeAttackReachedGoal

Notes that a timed quest's goal was reached.

```lua
smtvv.mission_data.TimeAttackReachedGoal(MissionId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Called by** 1 function of the game's Blueprints, in `MM_M063_EM2561`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateCompleteFlags

Sets the flag of each of a quest's conditions that is done.

```lua
smtvv.mission_data.UpdateCompleteFlags(MissionId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Called by** no Blueprint of the game.

*Read in its code.*
