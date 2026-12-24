# The result of a battle

`/Script/Project.ResultMainBase`, a kind of `Actor`.

Gives what a battle earned and notes what the screens show. How much it is, is in [the rules of battle](../rules/battle.md#macca-and-items). The Blueprint is `BP_ResultMain_C`.

| Function | What it does |
| --- | --- |
| [`AddItemAndMakka`](#additemandmakka) | Gives the player the Macca and the items. |
| [`CalcGodPoint`](#calcgodpoint) | Works out the Glory of level ups. |
| [`CalcParamPoint`](#calcparampoint) | Works out the points for stats of level ups: 1 for each level, 3 for each from level 100 on. |
| [`GetInterval_Top2ExpMove`](#getinterval_top2expmove) | Gives how long the first screen stands: 60 pictures. |
| [`GetItemData`](#getitemdata) | Lists the items. |
| [`GetMakkaData`](#getmakkadata) | Gives how much Macca it is. |
| [`Init`](#init) | Takes it over. |
| [`PopResultData`](#popresultdata) | Takes what the battle left for the result. |
| [`SaveResultTopAfterData`](#saveresulttopafterdata) | Notes them after. |
| [`SaveResultTopBeforeData`](#saveresulttopbeforedata) | Notes everybody's level and experience before. |

### AddItemAndMakka

Gives the player the Macca and the items.

```lua
AddItemAndMakka(getMakkaFlag: boolean, getItemFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `getMakkaFlag` | boolean | true for the Macca |
| `getItemFlag` | boolean | true for the items |

**Called by** 1 function of the game's Blueprints, in `BP_ResultMain`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcGodPoint

Works out the Glory of level ups.

```lua
CalcGodPoint(beforeLv: integer, afterLv: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `beforeLv` | integer | the level before |
| `afterLv` | integer | the level after |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcParamPoint

Works out the points for stats of level ups: 1 for each level, 3 for each from level 100 on.

```lua
CalcParamPoint(beforeLv: integer, afterLv: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `beforeLv` | integer | the level before |
| `afterLv` | integer | the level after |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetInterval_Top2ExpMove

Gives how long the first screen stands: 60 pictures.

```lua
GetInterval_Top2ExpMove() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetItemData

Lists the items.

```lua
GetItemData() -> ItemId: list of integer, itemCnt: list of integer
```

**Gives** their numbers, and how many of each

**Called by** no Blueprint of the game.

*Read in its code.*

### GetMakkaData

Gives how much Macca it is.

```lua
GetMakkaData() -> Makka: integer
```

**Gives** `Makka` (integer)

**Called by** no Blueprint of the game.

*Read in its code.*

### Init

Takes it over.

```lua
Init(ResultData: ResultData) -> Success: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ResultData` | [ResultData](../structs.md#resultdata) | what the battle left |

**Gives** whether it worked

**Called by** 1 function of the game's Blueprints, in `BP_ResultMain`.

*From the game's own Blueprints that use it.*

### PopResultData

Takes what the battle left for the result.

```lua
PopResultData() -> outResultData: ResultData
```

**Gives** `outResultData` ([ResultData](../structs.md#resultdata))

**Called by** 1 function of the game's Blueprints, in `BP_ResultMain`.

*Read in its code. From the game's own Blueprints that use it.*

### SaveResultTopAfterData

Notes them after.

```lua
SaveResultTopAfterData()
```

**Called by** 1 function of the game's Blueprints, in `BP_ResultMain`.

*Read in its code. From the game's own Blueprints that use it.*

### SaveResultTopBeforeData

Notes everybody's level and experience before.

```lua
SaveResultTopBeforeData(ResultData: ResultData)
```

| Takes | Type | |
| --- | --- | --- |
| `ResultData` | [ResultData](../structs.md#resultdata) | what the battle left |

**Called by** 1 function of the game's Blueprints, in `BP_ResultMain`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `pTopData` | ResultTopDataObj | what the screen shows | `BP_ResultMain` |
