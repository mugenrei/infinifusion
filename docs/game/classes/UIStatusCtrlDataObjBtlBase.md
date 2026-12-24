# The data of the status window in a battle

`/Script/Project.UIStatusCtrlDataObjBtlBase`, a kind of `UIStatusCtrlDataObjBase`.

It has what these have too: [`UIStatusCtrlDataObjBase`](UIStatusCtrlDataObjBase.md).

What the window shows of the enemies and of your party during a battle. It builds on [`UIStatusCtrlDataObjBase`](UIStatusCtrlDataObjBase.md).

| Function | What it does |
| --- | --- |
| [`CreateCharaList`](#createcharalist) | Copies the numbers above 0 of a list. |
| [`GetAnalyzeData`](#getanalyzedata) | Gives what the player knows of an enemy. |
| [`GetDedicatedDropData`](#getdedicateddropdata) | Gives those. |
| [`GetMagaSkillSupporters`](#getmagaskillsupporters) | Lists who must be there for a fighter's Magatsuhi Skill. |
| [`GetMagatsuhiSkillData`](#getmagatsuhiskilldata) | Lists a fighter's Magatsuhi Skills. |
| [`GetSatanAnalyzeData`](#getsatananalyzedata) | The same for Satan, with three facts the player always knows. |
| [`IsBossChallangeMode`](#isbosschallangemode) | The Blueprint answers whether this is a Virtual Battle. |
| [`RebuildCharaList`](#rebuildcharalist) | The Blueprint makes the lists new. |
| [`SetUIObjBtlCharaStatus`](#setuiobjbtlcharastatus) | Takes over a fighter. |
| [`UseDedicatedAnalyzeData`](#usededicatedanalyzedata) | Tells whether an enemy has knowledge of its own, as a boss with several forms. |
| [`UseDedicatedDropData`](#usededicateddropdata) | Tells whether an enemy has items of its own. |

### CreateCharaList

Copies the numbers above 0 of a list.

```lua
CreateCharaList(srcList: list of integer, dstList: list of integer) -> dstList: list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `srcList` | list of integer | from |
| `dstList` | list of integer | to |

**Gives** `dstList` (list of integer)

**Called by** 1 function of the game's Blueprints, in `UIStatusCtrlDataObjBtl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetAnalyzeData

Gives what the player knows of an enemy.

```lua
GetAnalyzeData(Index: integer) -> AnalyzeData: AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the line, from 0 |

**Gives** `AnalyzeData` ([AnalyzeData](../structs.md#analyzedata))

**Called by** 1 function of the game's Blueprints, in `UIStatusCtrlDataObjBtl`.

*From the game's own Blueprints that use it.*

### GetDedicatedDropData

Gives those.

```lua
GetDedicatedDropData(Index: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the line, from 0 |

**Gives** list of integer

**Called by** 1 function of the game's Blueprints, in `UIStatusCtrlDataObjBtl`.

*From the game's own Blueprints that use it.*

### GetMagaSkillSupporters

Lists who must be there for a fighter's Magatsuhi Skill.

```lua
GetMagaSkillSupporters(Index: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the line, from 0 |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetMagatsuhiSkillData

Lists a fighter's Magatsuhi Skills.

```lua
GetMagatsuhiSkillData(Index: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the line, from 0 |

**Gives** list of integer

**Called by** 1 function of the game's Blueprints, in `UIStatusCtrlDataObjBtl`.

*From the game's own Blueprints that use it.*

### GetSatanAnalyzeData

The same for Satan, with three facts the player always knows.

```lua
GetSatanAnalyzeData(DevilID: integer) -> Data: AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | his number |

**Gives** `Data` ([AnalyzeData](../structs.md#analyzedata))

**Called by** 1 function of the game's Blueprints, in `UIStatusCtrlDataObjBtl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsBossChallangeMode

The Blueprint answers whether this is a Virtual Battle.

```lua
IsBossChallangeMode() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### RebuildCharaList

The Blueprint makes the lists new.

```lua
RebuildCharaList(enemyList: list of integer, partyList: list of integer, stockList: list of integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `enemyList` | list of integer | the enemies |
| `partyList` | list of integer | those who fight |
| `stockList` | list of integer | those in reserve |

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SetUIObjBtlCharaStatus

Takes over a fighter.

```lua
SetUIObjBtlCharaStatus(in_btlParty: BtlParty, isEnemy: boolean) -> in_btlParty: BtlParty
```

| Takes | Type | |
| --- | --- | --- |
| `in_btlParty` | [BtlParty](../structs.md#btlparty) | the fighter |
| `isEnemy` | boolean | true for an enemy |

**Gives** `in_btlParty` ([BtlParty](../structs.md#btlparty))

**Called by** 1 function of the game's Blueprints, in `UIStatusCtrlDataObjBtl`.

*From the game's own Blueprints that use it.*

### UseDedicatedAnalyzeData

Tells whether an enemy has knowledge of its own, as a boss with several forms.

```lua
UseDedicatedAnalyzeData(Index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the line, from 0 |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `UIStatusCtrlDataObjBtl`.

*From the game's own Blueprints that use it.*

### UseDedicatedDropData

Tells whether an enemy has items of its own.

```lua
UseDedicatedDropData(Index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the line, from 0 |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `UIStatusCtrlDataObjBtl`.

*From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_CampLikeList` | list of integer | the same as the camp menu lists them |  |
