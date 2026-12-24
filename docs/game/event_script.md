# Timed quests and the virtual trainer

`smtvv.event_script`, the game's `BPL_EventScript`, a Blueprint the game loads when it needs it.

A Blueprint the scenes of the map use. It starts and ends timed quests with their music and flag, and counts what was won in the virtual trainer.

| Function | What it does |
| --- | --- |
| [`BPL_CheckRemoteDevil`](#bpl_checkremotedevil) | Tells whether the player walks as a demon now, as in some quests. |
| [`BPL_CountClearedBossRush_ChallengeMode`](#bpl_countclearedbossrush_challengemode) | Counts the battles of the virtual trainer that were won in Challenge Mode. |
| [`BPL_CountClearedBossRush_OriginalMode`](#bpl_countclearedbossrush_originalmode) | Counts the battles of the virtual trainer that were won in the standard mode. |
| [`BPL_IsAllBossRushClear_ChallengeMode`](#bpl_isallbossrushclear_challengemode) | Tells whether every battle of the virtual trainer was won in Challenge Mode. |
| [`BPL_IsAllBossRushClear_OriginalMode`](#bpl_isallbossrushclear_originalmode) | Tells whether every battle of the virtual trainer was won in the standard mode. |
| [`EventTextSetTag`](#eventtextsettag) | Sets a number the messages of the scene can show. |
| [`FinishTimeAttackMission`](#finishtimeattackmission) | Ends a timed quest: its time, its flag and its music. |
| [`SpeakingFunction`](#speakingfunction) | Lets a character's mouth move, or stops it. |
| [`StartTimeAttackMission`](#starttimeattackmission) | Starts a timed quest: its time, its flag and its music. |

### BPL_CheckRemoteDevil

Tells whether the player walks as a demon now, as in some quests.

```lua
smtvv.event_script.BPL_CheckRemoteDevil() -> isPlaying: boolean
```

**Gives** `isPlaying` (boolean)

In the game: `BPL_CheckRemoteDevil()` gave `false` on the map and in a battle

**Called by** 13 functions of the game's Blueprints, among them `MM_M060_EM2480`, `MM_M061_EM2380`, `MM_M062_EM2430`, `MM_M062_EM2440`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_CountClearedBossRush_ChallengeMode

Counts the battles of the virtual trainer that were won in Challenge Mode.

```lua
smtvv.event_script.BPL_CountClearedBossRush_ChallengeMode() -> clearedCount: integer
```

**Gives** `clearedCount` (integer)

In the game: `BPL_CountClearedBossRush_ChallengeMode()` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_AchievementCounterLog`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_CountClearedBossRush_OriginalMode

Counts the battles of the virtual trainer that were won in the standard mode.

```lua
smtvv.event_script.BPL_CountClearedBossRush_OriginalMode() -> clearedCount: integer
```

**Gives** `clearedCount` (integer)

In the game: `BPL_CountClearedBossRush_OriginalMode()` gave `1` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_AchievementCounterLog`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_IsAllBossRushClear_ChallengeMode

Tells whether every battle of the virtual trainer was won in Challenge Mode.

```lua
smtvv.event_script.BPL_IsAllBossRushClear_ChallengeMode() -> isClear: boolean
```

**Gives** `isClear` (boolean)

In the game: `BPL_IsAllBossRushClear_ChallengeMode()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `MM_M030_EM2180`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_IsAllBossRushClear_OriginalMode

Tells whether every battle of the virtual trainer was won in the standard mode.

```lua
smtvv.event_script.BPL_IsAllBossRushClear_OriginalMode() -> isClear: boolean
```

**Gives** `isClear` (boolean)

In the game: `BPL_IsAllBossRushClear_OriginalMode()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `MM_M030_EM2180`.

*From the game's own Blueprints that use it. Seen in the running game.*

### EventTextSetTag

Sets a number the messages of the scene can show.

```lua
smtvv.event_script.EventTextSetTag(TagIndex: integer, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `TagIndex` | integer | which of the numbers, from 0 |
| `Value` | integer | the number |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### FinishTimeAttackMission

Ends a timed quest: its time, its flag and its music.

```lua
smtvv.event_script.FinishTimeAttackMission(MissionId: integer) -> dummy: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** `dummy` (boolean)

**Called by** 5 functions of the game's Blueprints, among them `MM_M060_EM2330`, `MM_M061_EM2220`, `MM_M063_EM2560`, `MM_M064_EM2130`.

*From the game's own Blueprints that use it.*

### SpeakingFunction

Lets a character's mouth move, or stops it.

```lua
smtvv.event_script.SpeakingFunction(Actor: Actor, Enable: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor | the character |
| `Enable` | boolean | true lets it move |

**Called by** 5 functions of the game's Blueprints, in `BP_EventScript`, `MM_M062_EM2120`, `BP_FacilityMsgCtrlBase`, `BP_MsgCtrl`.

*From the game's own Blueprints that use it.*

### StartTimeAttackMission

Starts a timed quest: its time, its flag and its music.

```lua
smtvv.event_script.StartTimeAttackMission(MissionId: integer) -> dummy: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number, as in [the list](../ids/missions.md) |

**Gives** `dummy` (boolean)

**Called by** 5 functions of the game's Blueprints, among them `MM_M060_EM2330`, `MM_M061_EM2220`, `MM_M063_EM2560`, `MM_M064_EM2130`.

*From the game's own Blueprints that use it.*
