# Quest lines on the map

`smtvv.mission_info`, the game's `BPL_MissionInfo`, a Blueprint the game loads when it needs it.

A Blueprint.

| Function | What it does |
| --- | --- |
| [`ProcMissionInfo`](#procmissioninfo) | Shows what is new about the quests, such as "report back", at the edge of the screen. |
| [`ProcTimeAttackInfo`](#proctimeattackinfo) | Shows what is new about quests against the clock. |

### ProcMissionInfo

Shows what is new about the quests, such as "report back", at the edge of the screen.

```lua
smtvv.mission_info.ProcMissionInfo()
```

**Called by** 6 functions of the game's Blueprints, among them `MM_M060_EM2331`, `MM_M061_EM2221`, `MM_M064_EM2551`, `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### ProcTimeAttackInfo

Shows what is new about quests against the clock.

```lua
smtvv.mission_info.ProcTimeAttackInfo()
```

**Called by** 2 functions of the game's Blueprints, in `MapCommonCtrl`, `BP_MoonAgeCtrl`.

*From the game's own Blueprints that use it.*
