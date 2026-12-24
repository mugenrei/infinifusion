# What a battle brought

`smtvv.result_data`, the game's `BPL_ResultData`.

Collects experience, items and Macca of a battle until the result screen shows them.

| Function | What it does |
| --- | --- |
| [`CreateInitializedJoinData`](#createinitializedjoindata) | Makes a list for all 30 demons that tells who gets experience. |
| [`ExistPushedResultMainActor`](#existpushedresultmainactor) | Tells whether an object that shows the result is remembered. |
| [`GetBattleResultEnable`](#getbattleresultenable) | Tells whether a result waits to be shown. |
| [`OverrideBtlCntInResultData`](#overridebtlcntinresultdata) | Sets how many battles in a row the result counts. |
| [`PopResultMainActor`](#popresultmainactor) | Gives the object that shows the result, and forgets it. |
| [`PushResultMainActor`](#pushresultmainactor) | Remembers the object that shows the result. |
| [`ResultDataClear`](#resultdataclear) | Empties the result. |
| [`SetBattleResultEnable`](#setbattleresultenable) | Sets whether a result waits to be shown. |
| [`StackResultData`](#stackresultdata) | Adds experience, items and Macca to the result. |
| [`TestFuncAddEnemyExpData`](#testfuncaddenemyexpdata) | Adds the experience of an enemy to the result. The makers' test uses it. |
| [`TestFuncDropItemRandomGet`](#testfuncdropitemrandomget) | Adds items by chance to the result. The makers' test uses it. |

### CreateInitializedJoinData

Makes a list for all 30 demons that tells who gets experience.

```lua
smtvv.result_data.CreateInitializedJoinData(joinData: RESULT_JOINDATA) -> list of RESULT_JOINDATA
```

| Takes | Type | |
| --- | --- | --- |
| `joinData` | [RESULT_JOINDATA](enums.md#result_joindata) | the same value for all |

**Gives** list of [RESULT_JOINDATA](enums.md#result_joindata)

In the game: `CreateInitializedJoinData("RESULT_JOINDATA_JOIN")` gave `{"RESULT_JOINDATA_JOIN", "RESULT_JOINDATA_JOIN", "RESULT_JOINDATA_JOIN", "RESULT_JOINDATA_JOIN", …` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_DebugResultSpawner`, `BP_EventStatueLvUp`, `BP_MissionComplete`, `BP_ResultMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ExistPushedResultMainActor

Tells whether an object that shows the result is remembered.

```lua
smtvv.result_data.ExistPushedResultMainActor() -> boolean
```

**Gives** boolean

In the game: `ExistPushedResultMainActor()` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BattleMain`, `EncountActor_New`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetBattleResultEnable

Tells whether a result waits to be shown.

```lua
smtvv.result_data.GetBattleResultEnable() -> boolean
```

**Gives** boolean

In the game: `GetBattleResultEnable()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### OverrideBtlCntInResultData

Sets how many battles in a row the result counts.

```lua
smtvv.result_data.OverrideBtlCntInResultData(newBtlCnt: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `newBtlCnt` | integer | how many |

**Called by** 1 function of the game's Blueprints, in `BP_DebugResultSpawner`.

*Read in its code. From the game's own Blueprints that use it.*

### PopResultMainActor

Gives the object that shows the result, and forgets it.

```lua
smtvv.result_data.PopResultMainActor() -> Actor
```

**Gives** Actor

**Called by** 2 functions of the game's Blueprints, in `BattleMain`, `EncountActor_New`.

*Read in its code. From the game's own Blueprints that use it.*

### PushResultMainActor

Remembers the object that shows the result.

```lua
smtvv.result_data.PushResultMainActor(Actor: Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor | the object |

**Called by** 2 functions of the game's Blueprints, in `BattleMain`, `BattleResult`.

*Read in its code. From the game's own Blueprints that use it.*

### ResultDataClear

Empties the result.

```lua
smtvv.result_data.ResultDataClear()
```

**Called by** 78 functions of the game's Blueprints, among them `BattleMain`, `BP_DebugGameSetUp_SQ001`, `BP_DebugGameSetUp_SQ002`, `BP_DebugGameSetUp_SQ003`.

*From the game's own Blueprints that use it.*

### SetBattleResultEnable

Sets whether a result waits to be shown.

```lua
smtvv.result_data.SetBattleResultEnable(Enable: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Enable` | boolean | true for yes |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### StackResultData

Adds experience, items and Macca to the result.

```lua
smtvv.result_data.StackResultData(inResultData: ResultData) -> inResultData: ResultData, Success: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `inResultData` | [ResultData](structs.md#resultdata) | what is added |

**Gives** what was added, and whether it could

**Called by** 4 functions of the game's Blueprints, in `BattleResult`, `BP_DebugResultSpawner`, `BP_EventStatueLvUp`, `BP_MissionComplete`.

*From the game's own Blueprints that use it.*

### TestFuncAddEnemyExpData

Adds the experience of an enemy to the result. The makers' test uses it.

```lua
smtvv.result_data.TestFuncAddEnemyExpData(enemyLv: integer, Exp: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `enemyLv` | integer | the enemy's level |
| `Exp` | integer | its experience |

**Called by** 1 function of the game's Blueprints, in `BP_ResultDebug_AddEnemyExp`.

*Read in its code. From the game's own Blueprints that use it.*

### TestFuncDropItemRandomGet

Adds items by chance to the result. The makers' test uses it.

```lua
smtvv.result_data.TestFuncDropItemRandomGet(getNum: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `getNum` | integer | how many |

**Called by** 1 function of the game's Blueprints, in `BP_DebugResultSpawner`.

*Read in its code. From the game's own Blueprints that use it.*
