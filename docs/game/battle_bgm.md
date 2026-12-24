# Music of battles

`smtvv.battle_bgm`, the game's `BPL_BattleBGM`, a Blueprint the game loads when it needs it.

A Blueprint.

| Function | What it does |
| --- | --- |
| [`ChoiceBattleBGM`](#choicebattlebgm) | Gives the music for a battle as the game plays it, by the place and the story. |
| [`GetBattleBGM`](#getbattlebgm) | Gives a music from the table. |
| [`GetBattleBGMID`](#getbattlebgmid) | Tells the number of a battle's music; 0 for the usual one. |
| [`IsDungeonBattleBGM`](#isdungeonbattlebgm) | Tells whether a music is for dungeons. |

### ChoiceBattleBGM

Gives the music for a battle as the game plays it, by the place and the story.

```lua
smtvv.battle_bgm.ChoiceBattleBGM(BGMID: integer, BGM Type: BattleBGMType) -> Out: SoundAtomCue, valid: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `BGMID` | integer | the music's number, or 0 |
| `BGM Type` | [BattleBGMType](enums.md#battlebgmtype) | which part of it |

**Gives** the sound, and whether there is one

**Called by** 3 functions of the game's Blueprints, in `BattleSoundManager`, `BP_TalkCtrl`, `EncountActor_New`.

*From the game's own Blueprints that use it.*

### GetBattleBGM

Gives a music from the table.

```lua
smtvv.battle_bgm.GetBattleBGM(BGM ID: integer, BGM Type: BattleBGMType) -> Out: SoundAtomCue, Valid: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `BGM ID` | integer | its number |
| `BGM Type` | [BattleBGMType](enums.md#battlebgmtype) | which part of it |

**Gives** the sound, and whether there is one

In the game: `GetBattleBGM(1, "Intro")` gave `"/Game/Sound/CueSheet/BGM/BGM_B01_intro.BGM_B01_intro", true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_BattleBGM`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetBattleBGMID

Tells the number of a battle's music; 0 for the usual one.

```lua
smtvv.battle_bgm.GetBattleBGMID(EncountID: integer, isEvent: boolean) -> BGM ID: integer
```

| Takes | Type | |
| --- | --- | --- |
| `EncountID` | integer | the battle's number |
| `isEvent` | boolean | true for a battle of the story |

**Gives** `BGM ID` (integer)

In the game: `GetBattleBGMID(1, false)` gave `0` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, in `BattleCharAction`, `BattleMain`, `BP_TalkCtrl`, `EncountActor_New`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsDungeonBattleBGM

Tells whether a music is for dungeons.

```lua
smtvv.battle_bgm.IsDungeonBattleBGM(BGM ID: integer) -> ForDungeon: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `BGM ID` | integer | its number |

**Gives** `ForDungeon` (boolean)

In the game: `IsDungeonBattleBGM(1)` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*From the game's own Blueprints that use it. Seen in the running game.*
