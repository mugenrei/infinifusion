# Achievements

`smtvv.achievement`, the game's `BPL_Achievement`.

Tells the platform (Steam) what the player achieved.

| Function | What it does |
| --- | --- |
| [`AchievementIntervalChange_Normal`](#achievementintervalchange_normal) | Sets how long the game waits between two achievements. |
| [`AchievementIntervalChange_Priority`](#achievementintervalchange_priority) | Sets how long the game waits between two achievements that go before others. |
| [`InstallAchievement`](#installachievement) | Reads the platform's list of achievements when the game starts. |
| [`LockAllAchievements`](#lockallachievements) | Takes all achievements away again. The makers' menu uses it. |
| [`OutputLogConvertTrophyData`](#outputlogconverttrophydata) | A help for the makers; it does nothing in the retail game but read the save. |
| [`OutputLogSaveTrophyData`](#outputlogsavetrophydata) | A help for the makers; it does nothing in the retail game but read the save. |
| [`RestoreAchievementFromDemoData`](#restoreachievementfromdemodata) | Unlocks the achievements a loaded save has earned already. |
| [`UnlockAchievement`](#unlockachievement) | Unlocks an achievement. |
| [`UnlockAchievement_Delay`](#unlockachievement_delay) | Unlocks an achievement after a while. |
| [`UpdateLatestConvertTrophyData`](#updatelatestconverttrophydata) | A help for the makers; it does nothing in the retail game. |

### AchievementIntervalChange_Normal

Sets how long the game waits between two achievements.

```lua
smtvv.achievement.AchievementIntervalChange_Normal(_interval: number)
```

| Takes | Type | |
| --- | --- | --- |
| `_interval` | number | the seconds |

**Called by** 1 function of the game's Blueprints, in `BP_PlatformDebug_AchievementFunc`.

*From the game's own Blueprints that use it.*

### AchievementIntervalChange_Priority

Sets how long the game waits between two achievements that go before others.

```lua
smtvv.achievement.AchievementIntervalChange_Priority(_interval: number)
```

| Takes | Type | |
| --- | --- | --- |
| `_interval` | number | the seconds |

**Called by** 1 function of the game's Blueprints, in `BP_PlatformDebug_AchievementFunc`.

*From the game's own Blueprints that use it.*

### InstallAchievement

Reads the platform's list of achievements when the game starts.

```lua
smtvv.achievement.InstallAchievement()
```

**Called by** 2 functions of the game's Blueprints, in `BP_PlatformDebug_AchievementFunc`, `BP_BootCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### LockAllAchievements

Takes all achievements away again. The makers' menu uses it.

```lua
smtvv.achievement.LockAllAchievements()
```

> [!WARNING]
> This changes the player's Steam account.

**Called by** 1 function of the game's Blueprints, in `BP_PlatformDebug_AchievementFunc`.

*From the game's own Blueprints that use it.*

### OutputLogConvertTrophyData

A help for the makers; it does nothing in the retail game but read the save.

```lua
smtvv.achievement.OutputLogConvertTrophyData()
```

**Called by** 1 function of the game's Blueprints, in `BP_PlatformDebug_TrophyConvert`.

*Read in its code.*

### OutputLogSaveTrophyData

A help for the makers; it does nothing in the retail game but read the save.

```lua
smtvv.achievement.OutputLogSaveTrophyData()
```

**Called by** 1 function of the game's Blueprints, in `BP_PlatformDebug_TrophyConvert`.

*Read in its code.*

### RestoreAchievementFromDemoData

Unlocks the achievements a loaded save has earned already.

```lua
smtvv.achievement.RestoreAchievementFromDemoData()
```

**Called by** 2 functions of the game's Blueprints, in `BP_PlatformDebug_AchievementEventFlag`, `BP_SaveLoadCtrl_2`.

*From the game's own Blueprints that use it.*

### UnlockAchievement

Unlocks an achievement.

```lua
smtvv.achievement.UnlockAchievement(_flag: EAchievementFlag, _priority: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `_flag` | [EAchievementFlag](enums.md#eachievementflag) | its number |
| `_priority` | boolean | true before others that wait |

> [!WARNING]
> This is for good, on the player's Steam account.

**Called by** 25 functions of the game's Blueprints, among them `BattleActionTask`, `BattleMain`, `BP_PlatformDebug_AchievementEventFlag`, `BP_PlatformDebug_AchievementUnlock`.

*Read in its code. From the game's own Blueprints that use it.*

### UnlockAchievement_Delay

Unlocks an achievement after a while.

```lua
smtvv.achievement.UnlockAchievement_Delay(_flag: EAchievementFlag, _priority: boolean, _delay: number)
```

| Takes | Type | |
| --- | --- | --- |
| `_flag` | [EAchievementFlag](enums.md#eachievementflag) | its number |
| `_priority` | boolean | true before others that wait |
| `_delay` | number | the seconds |

> [!WARNING]
> This is for good, on the player's Steam account.

**Called by** 10 functions of the game's Blueprints, among them `BP_PlatformDebug_AchievementUnlock`, `BP_JakyoEvent`, `MM_M060_EM1420`, `MM_M062_EM1401`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateLatestConvertTrophyData

A help for the makers; it does nothing in the retail game.

```lua
smtvv.achievement.UpdateLatestConvertTrophyData()
```

**Called by** 1 function of the game's Blueprints, in `BP_PlatformDebug_TrophyConvert`.

*Read in its code.*
