# The quests in the menu

`/Script/Project.CampQuestWindowCtrlBase`, a kind of `Actor`.

The lists behind the menu's quest page. The Blueprint is `BP_CampQuestCtrl2_C`. What a quest is and gives is in [`smtvv.mission_data`](../mission_data.md).

| Function | What it does |
| --- | --- |
| [`GetDataList`](#getdatalist) | Gives a list: the story's or the side quests. |
| [`GetDataList_InRange`](#getdatalist_inrange) | Gives some lines of it. |
| [`IsExistNewQuest`](#isexistnewquest) | Tells whether a quest is new. |
| [`LoadQuestList`](#loadquestlist) | Reads both lists. |
| [`SetNewIconState`](#setnewiconstate) | Shows or hides the "new" sign of a line. |
| [`SetUpdateIconState`](#setupdateiconstate) | Shows or hides the sign for news of a line. |
| [`UpdateInputInfo`](#updateinputinfo) | Works out for the buttons what the player can do now. |

### GetDataList

Gives a list: the story's or the side quests.

```lua
GetDataList(InQuestCategory: E_MISSION_MAJOR_TYPE) -> list of CampQuestListData
```

| Takes | Type | |
| --- | --- | --- |
| `InQuestCategory` | [E_MISSION_MAJOR_TYPE](../enums.md#e_mission_major_type) | the story or the side quests |

**Gives** list of [CampQuestListData](../structs.md#campquestlistdata)

**Called by** 11 functions of the game's Blueprints, in `BP_CampQuestCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDataList_InRange

Gives some lines of it.

```lua
GetDataList_InRange(InQuestCategory: E_MISSION_MAJOR_TYPE, StartIdx: integer, EndIdx: integer) -> list of CampQuestListData
```

| Takes | Type | |
| --- | --- | --- |
| `InQuestCategory` | [E_MISSION_MAJOR_TYPE](../enums.md#e_mission_major_type) | the story or the side quests |
| `StartIdx` | integer | the first line |
| `EndIdx` | integer | the last line |

**Gives** list of [CampQuestListData](../structs.md#campquestlistdata)

**Called by** 1 function of the game's Blueprints, in `BP_CampQuestCtrl2`.

*From the game's own Blueprints that use it.*

### IsExistNewQuest

Tells whether a quest is new.

```lua
IsExistNewQuest() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampQuestCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*

### LoadQuestList

Reads both lists.

```lua
LoadQuestList()
```

**Called by** 1 function of the game's Blueprints, in `BP_CampQuestCtrl2`.

*From the game's own Blueprints that use it.*

### SetNewIconState

Shows or hides the "new" sign of a line.

```lua
SetNewIconState(InQuestCategory: E_MISSION_MAJOR_TYPE, InListIdx: integer, IsVisibleIcon: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InQuestCategory` | [E_MISSION_MAJOR_TYPE](../enums.md#e_mission_major_type) | the story or the side quests |
| `InListIdx` | integer | the line |
| `IsVisibleIcon` | boolean | true to show it |

**Called by** 1 function of the game's Blueprints, in `BP_CampQuestCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*

### SetUpdateIconState

Shows or hides the sign for news of a line.

```lua
SetUpdateIconState(InQuestCategory: E_MISSION_MAJOR_TYPE, InListIdx: integer, IsVisibleIcon: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InQuestCategory` | [E_MISSION_MAJOR_TYPE](../enums.md#e_mission_major_type) | the story or the side quests |
| `InListIdx` | integer | the line |
| `IsVisibleIcon` | boolean | true to show it |

**Called by** 1 function of the game's Blueprints, in `BP_CampQuestCtrl2`.

*From the game's own Blueprints that use it.*

### UpdateInputInfo

Works out for the buttons what the player can do now.

```lua
UpdateInputInfo()
```

**Called by** 5 functions of the game's Blueprints, in `BP_CampQuestCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_CampQuestInputType` | [E_CAMP_QUEST_INPUT_TYPE](../enums.md#e_camp_quest_input_type) | what the player pressed last, and how | `BP_CampQuestCtrl2` |
| `m_CampQuestInputKey` | [E_CAMP_QUEST_USE_KEY](../enums.md#e_camp_quest_use_key) | what the player pressed last, and how | `BP_CampQuestCtrl2` |
