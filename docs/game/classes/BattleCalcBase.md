# Chance and rewards

`/Script/Project.BattleCalcBase`, a kind of `BattleActorComponentBase`.

The part `BattleCalc` of the battle draws its random numbers and works out the rewards. The formulas are in [The rules of battle](../rules/battle.md).

```lua
local calc = unreal.class("/Script/Project.BattleCalcBase")

-- Every enemy that falls gives 1,000 Macca more.
calc.GetExpMakkaItem.on("post", function(call)
    local won = call.ReturnValue
    won.m_Makka = won.m_Makka + 1000
    call.ReturnValue = won
end)
```

To multiply everything a battle gives, `SetExpRate` and `SetMakkaRate` of [the results](BattleResultActorComponentBase.md) are simpler.

| Function | What it does |
| --- | --- |
| [`BattleRand`](#battlerand) | Draws a whole number. |
| [`BattleRand2`](#battlerand2) | Draws a whole number between two others, both of them possible. |
| [`BattleRandF`](#battlerandf) | Draws a number from 0. |
| [`BattleRandF2`](#battlerandf2) | Draws a number between two. |
| [`GetExpMakkaItem`](#getexpmakkaitem) | Adds what one fallen enemy gives: [experience, Macca and items](../rules/battle.md#what-a-battle-gives). |
| [`GetExpMakkaItemForTalk`](#getexpmakkaitemfortalk) | The same for an enemy who left through a talk. |
| [`GetMagatsuhiDevilFirstDropItemIDandNum`](#getmagatsuhidevilfirstdropitemidandnum) | Tells which item a Magatsuhi demon drops first. |
| [`GetResultItemKindNum`](#getresultitemkindnum) | Counts the kinds of items won, without relics. |
| [`ResultItemGabage`](#resultitemgabage) | Puts an item among those won. |
| [`StanDamageCalc`](#standamagecalc) | Works out a strength from a skill's power and hits and the levels of two fighters: a tenth more for each level above 5, up to double; a twentieth less for each level below 5, down to half. Nothing in the game was found that uses it. |

### BattleRand

Draws a whole number.

```lua
BattleRand(Max: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Max` | integer | one more than the highest: `BattleRand(100)` gives 0 to 99 |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BattleRand2

Draws a whole number between two others, both of them possible.

```lua
BattleRand2(Min: integer, Max: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Min` | integer | the lowest |
| `Max` | integer | the highest |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BattleRandF

Draws a number from 0.

```lua
BattleRandF(Max: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Max` | number | the upper end |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BattleRandF2

Draws a number between two.

```lua
BattleRandF2(Min: number, Max: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Min` | number | the lowest |
| `Max` | number | the upper end |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetExpMakkaItem

Adds what one fallen enemy gives: [experience, Macca and items](../rules/battle.md#what-a-battle-gives).

```lua
GetExpMakkaItem(pResult: BtlResultData, pParty: BtlParty, isRenzoku: boolean) -> BtlResultData
```

| Takes | Type | |
| --- | --- | --- |
| `pResult` | [BtlResultData](../structs.md#btlresultdata) | what there is so far |
| `pParty` | [BtlParty](../structs.md#btlparty) | the enemy |
| `isRenzoku` | boolean | true in a battle that followed another at once |

**Gives** the new sum: `m_Makka` for all, `m_OneExp` with the experience of each enemy, the items

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetExpMakkaItemForTalk

The same for an enemy who left through a talk.

```lua
GetExpMakkaItemForTalk(pResult: BtlResultData, pParty: BtlParty) -> BtlResultData
```

| Takes | Type | |
| --- | --- | --- |
| `pResult` | [BtlResultData](../structs.md#btlresultdata) | what there is so far |
| `pParty` | [BtlParty](../structs.md#btlparty) | the enemy |

**Gives** [BtlResultData](../structs.md#btlresultdata)

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*From the game's own Blueprints that use it.*

### GetMagatsuhiDevilFirstDropItemIDandNum

Tells which item a Magatsuhi demon drops first.

```lua
GetMagatsuhiDevilFirstDropItemIDandNum(party: BtlParty, EnemyData: EnemyData, Log: boolean) -> outItemID: integer, outItemNum: integer
```

| Takes | Type | |
| --- | --- | --- |
| `party` | [BtlParty](../structs.md#btlparty) | the enemy |
| `EnemyData` | [EnemyData](../structs.md#enemydata) | the enemy's row, as `enemy_data` gives it |
| `Log` | boolean | true to note it in the makers' log |

**Gives** `outItemID` (integer), `outItemNum` (integer)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetResultItemKindNum

Counts the kinds of items won, without relics.

```lua
GetResultItemKindNum(pResult: BtlResultData) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pResult` | [BtlResultData](../structs.md#btlresultdata) | what was won |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### ResultItemGabage

Puts an item among those won.

```lua
ResultItemGabage(pResult: BtlResultData, getItem: integer) -> BtlResultData
```

| Takes | Type | |
| --- | --- | --- |
| `pResult` | [BtlResultData](../structs.md#btlresultdata) | what there is so far |
| `getItem` | integer | the item's number |

**Gives** [BtlResultData](../structs.md#btlresultdata)

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### StanDamageCalc

Works out a strength from a skill's power and hits and the levels of two fighters: a tenth more for each level above 5, up to double; a twentieth less for each level below 5, down to half. Nothing in the game was found that uses it.

```lua
StanDamageCalc(SkillId: integer, srcLv: integer, dstLv: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |
| `srcLv` | integer | the level of who acts |
| `dstLv` | integer | the level of whom it is aimed at |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*
