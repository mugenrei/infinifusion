# The quests in the menu, the older window

`/Script/Project.CampQuestCtrlBase`, a kind of `Actor`.

Left from an earlier version; no Blueprint of the game builds on it. The game uses [`CampQuestWindowCtrlBase`](CampQuestWindowCtrlBase.md).

| Function | What it does |
| --- | --- |
| [`loadMission`](#loadmission) | Reads the lists. |
| [`padCheck`](#padcheck) | Looks at the buttons. |

### loadMission

Reads the lists.

```lua
loadMission()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### padCheck

Looks at the buttons.

```lua
padCheck()
```

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_padButtonIndex` | integer | the button that is pressed, and the direction |  |
| `m_padCrsorIndex` | integer | the button that is pressed, and the direction |  |
| `m_currentSelectMissionMajorType` | [E_MISSION_MAJOR_TYPE](../enums.md#e_mission_major_type) | whether it shows the main quests or the others |  |
| `m_mainMissionData` | list of [MissionData](../structs.md#missiondata) | these quests |  |
| `m_subMissionData` | list of [MissionData](../structs.md#missiondata) | these quests |  |
| `m_selectIndex` | integer | the line that is chosen now, and before |  |
| `m_oldIndex` | integer | the line that is chosen now, and before |  |
