# Counters for achievements

`smtvv.achievement_counter`, the game's `BPL_AchievementCounter`.

What the game counts for its achievements. The counters are in the save.

| Function | What it does |
| --- | --- |
| [`AddUtsusemiUnionCounter`](#addutsusemiunioncounter) | Counts an Essence more. |
| [`CountUpUtsusemiUnionCount`](#countuputsusemiunioncount) | Counts an Essence more. |
| [`GetCurrentBattleCounter`](#getcurrentbattlecounter) | Tells four counters of the battle: demons beaten with the skill's help the makers call "bunrei", hits on a weakness, attacks that missed, were blocked, repelled or drained, and Magatsuhi skills used. |
| [`GetCurrentTalkCounter`](#getcurrenttalkcounter) | Tells how many demons joined by talking and how much Macca was paid to demons. |
| [`GetDevilStatueFlagCount`](#getdevilstatueflagcount) | Tells how many petrified demons gave their power to the player's demons. |
| [`GetLearningGodParameterCounter`](#getlearninggodparametercounter) | Tells how many Miracles are learned. |
| [`GetSubQuestClearCounter`](#getsubquestclearcounter) | Tells how many side quests are done. |
| [`GetUtsusemiUnionCounter`](#getutsusemiunioncounter) | Tells how often an Essence was used. |
| [`SetBunreiKillCounter`](#setbunreikillcounter) | Sets a counter; see `GetCurrentBattleCounter`. |
| [`SetMissEtcCounter`](#setmissetccounter) | Sets the counter of attacks that missed, were blocked, repelled or drained. |
| [`SetPaidMoneyCounter`](#setpaidmoneycounter) | Sets the counter of Macca paid to demons. |
| [`SetScoutSuccessCounter`](#setscoutsuccesscounter) | Sets the counter of demons that joined by talking. |
| [`SetUseMagatsuhiCounter`](#setusemagatsuhicounter) | Sets the counter of Magatsuhi skills used. |
| [`SetWeakCounter`](#setweakcounter) | Sets the counter of hits on a weakness. |

### AddUtsusemiUnionCounter

Counts an Essence more.

```lua
smtvv.achievement_counter.AddUtsusemiUnionCounter() -> _utsusemiCounter: integer
```

**Gives** how many it are now

**Called by** 2 functions of the game's Blueprints, in `BP_UniteTaskSkillInherit`.

*Read in its code. From the game's own Blueprints that use it.*

### CountUpUtsusemiUnionCount

Counts an Essence more.

```lua
smtvv.achievement_counter.CountUpUtsusemiUnionCount()
```

**Called by** 1 function of the game's Blueprints, in `BP_PlatformDebug_AchievementCounterChange`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCurrentBattleCounter

Tells four counters of the battle: demons beaten with the skill's help the makers call "bunrei", hits on a weakness, attacks that missed, were blocked, repelled or drained, and Magatsuhi skills used.

```lua
smtvv.achievement_counter.GetCurrentBattleCounter() -> _bunreiKill: integer, _weak: integer, _missBlockRefAbs: integer, _useMagatsuhi: integer
```

**Gives** `_bunreiKill` (integer), `_weak` (integer), `_missBlockRefAbs` (integer), `_useMagatsuhi` (integer)

In the game: `GetCurrentBattleCounter()` gave `0, 0, 0, 0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_AchievementCounterLog`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetCurrentTalkCounter

Tells how many demons joined by talking and how much Macca was paid to demons.

```lua
smtvv.achievement_counter.GetCurrentTalkCounter() -> _ScoutSuccess: integer, _PaidMoney: integer
```

**Gives** `_ScoutSuccess` (integer), `_PaidMoney` (integer)

In the game: `GetCurrentTalkCounter()` gave `54, 158755` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_AchievementCounterLog`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetDevilStatueFlagCount

Tells how many petrified demons gave their power to the player's demons.

```lua
smtvv.achievement_counter.GetDevilStatueFlagCount() -> integer
```

**Gives** integer

In the game: `GetDevilStatueFlagCount()` gave `0` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_AchievementCounterLog`, `BP_StatueLvUp`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetLearningGodParameterCounter

Tells how many Miracles are learned.

```lua
smtvv.achievement_counter.GetLearningGodParameterCounter() -> integer
```

**Gives** integer

In the game: `GetLearningGodParameterCounter()` gave `64` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_AchievementCounterLog`, `BP_KamuiWindowCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetSubQuestClearCounter

Tells how many side quests are done.

```lua
smtvv.achievement_counter.GetSubQuestClearCounter() -> integer
```

**Gives** integer

In the game: `GetSubQuestClearCounter()` gave `0` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_AchievementCounterLog`, `BP_MissionComplete`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetUtsusemiUnionCounter

Tells how often an Essence was used.

```lua
smtvv.achievement_counter.GetUtsusemiUnionCounter() -> integer
```

**Gives** integer

In the game: `GetUtsusemiUnionCounter()` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_AchievementCounterLog`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### SetBunreiKillCounter

Sets a counter; see `GetCurrentBattleCounter`.

```lua
smtvv.achievement_counter.SetBunreiKillCounter(_killCount: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `_killCount` | integer | the new value |

**Called by** 1 function of the game's Blueprints, in `BP_PlatformDebug_AchievementCounterChange`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMissEtcCounter

Sets the counter of attacks that missed, were blocked, repelled or drained.

```lua
smtvv.achievement_counter.SetMissEtcCounter(_missEtcCount: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `_missEtcCount` | integer | the new value |

**Called by** 1 function of the game's Blueprints, in `BP_PlatformDebug_AchievementCounterChange`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPaidMoneyCounter

Sets the counter of Macca paid to demons.

```lua
smtvv.achievement_counter.SetPaidMoneyCounter(_paidMoneyCount: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `_paidMoneyCount` | integer | the new value |

**Called by** 1 function of the game's Blueprints, in `BP_PlatformDebug_AchievementCounterChange`.

*Read in its code. From the game's own Blueprints that use it.*

### SetScoutSuccessCounter

Sets the counter of demons that joined by talking.

```lua
smtvv.achievement_counter.SetScoutSuccessCounter(_scoutSuccessCount: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `_scoutSuccessCount` | integer | the new value |

**Called by** 1 function of the game's Blueprints, in `BP_PlatformDebug_AchievementCounterChange`.

*Read in its code. From the game's own Blueprints that use it.*

### SetUseMagatsuhiCounter

Sets the counter of Magatsuhi skills used.

```lua
smtvv.achievement_counter.SetUseMagatsuhiCounter(_useMagatsuhiCount: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `_useMagatsuhiCount` | integer | the new value |

**Called by** 1 function of the game's Blueprints, in `BP_PlatformDebug_AchievementCounterChange`.

*Read in its code. From the game's own Blueprints that use it.*

### SetWeakCounter

Sets the counter of hits on a weakness.

```lua
smtvv.achievement_counter.SetWeakCounter(_weakCount: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `_weakCount` | integer | the new value |

**Called by** 1 function of the game's Blueprints, in `BP_PlatformDebug_AchievementCounterChange`.

*Read in its code. From the game's own Blueprints that use it.*
