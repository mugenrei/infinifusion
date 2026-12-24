# The battle's arithmetic, for its parts

`/Script/Project.BPI_CalcInterface`, a kind of `Interface`.

Every function here can be called on the battle itself: `unreal.object.call(battle, "BI_BattleRand2", 1, 6)`.

| Function | What it does |
| --- | --- |
| [`BI_BattleRand`](#bi_battlerand) | Draws a whole number. |
| [`BI_BattleRand2`](#bi_battlerand2) | Draws a whole number between two others, both of them possible. |
| [`BI_BattleRandF`](#bi_battlerandf) | Draws a number from 0. |
| [`BI_BattleRandF2`](#bi_battlerandf2) | Draws a number between two. |
| [`BI_CheckOverwriteFormulaValue`](#bi_checkoverwriteformulavalue) | Tells whether a skill has a value of its own for a part of the battle's formulas. |
| [`BI_GetEscapeRate`](#bi_getescaperate) | Gives the chance to escape. See [Escaping](../rules/battle.md#escaping). |
| [`BI_GetMagatsuhiDevilFirstDropItemIDandNum`](#bi_getmagatsuhidevilfirstdropitemidandnum) | Tells which item a Magatsuhi demon drops first. |
| [`BI_GetOverwriteFormulaValue`](#bi_getoverwriteformulavalue) | Gives a skill's own value for a part of the battle's formulas. |
| [`BI_UniqueSkill_Kantuu`](#bi_uniqueskill_kantuu) | Tells whether an innate skill lets an attack pierce against this target. |
| [`BI_UniqueSkill_KantuuNormalAttack`](#bi_uniqueskill_kantuunormalattack) | Tells whether an innate skill lets a critical ordinary attack pierce. |

### BI_BattleRand

Draws a whole number.

```lua
BI_BattleRand(Max: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Max` | integer | one more than the highest: `BattleRand(100)` gives 0 to 99 |

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BattleCharAction`, `BattleMain`.

*Read in its code. Seen in the running game.*

### BI_BattleRand2

Draws a whole number between two others, both of them possible.

```lua
BI_BattleRand2(Min: integer, Max: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Min` | integer | the lowest |
| `Max` | integer | the highest |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. Seen in the running game.*

### BI_BattleRandF

Draws a number from 0.

```lua
BI_BattleRandF(Max: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Max` | number | the upper end |

**Gives** number

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. Seen in the running game.*

### BI_BattleRandF2

Draws a number between two.

```lua
BI_BattleRandF2(Min: number, Max: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Min` | number | the lowest |
| `Max` | number | the upper end |

**Gives** number

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. Seen in the running game.*

### BI_CheckOverwriteFormulaValue

Tells whether a skill has a value of its own for a part of the battle's formulas.

```lua
BI_CheckOverwriteFormulaValue(SkillData: SkillBaseData, formula: E_OVERWRITE_FORMULA) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `SkillData` | [SkillBaseData](../structs.md#skillbasedata) | the skill |
| `formula` | [E_OVERWRITE_FORMULA](../enums.md#e_overwrite_formula) | which part |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_GetEscapeRate

Gives the chance to escape. See [Escaping](../rules/battle.md#escaping).

```lua
BI_GetEscapeRate() -> integer
```

**Gives** in percent

**Called by** 2 functions of the game's Blueprints, in `BattleCharAction`, `BattleCommand`.

*Read in its code. Seen in the running game.*

### BI_GetMagatsuhiDevilFirstDropItemIDandNum

Tells which item a Magatsuhi demon drops first.

```lua
BI_GetMagatsuhiDevilFirstDropItemIDandNum(party: BtlParty, Log: boolean) -> outItemID: integer, outItemNum: integer
```

| Takes | Type | |
| --- | --- | --- |
| `party` | [BtlParty](../structs.md#btlparty) | the enemy |
| `Log` | boolean | the enemy's row, as `enemy_data` gives it |

**Gives** `outItemID` (integer), `outItemNum` (integer)

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_GetOverwriteFormulaValue

Gives a skill's own value for a part of the battle's formulas.

```lua
BI_GetOverwriteFormulaValue(SkillData: SkillBaseData, formula: E_OVERWRITE_FORMULA) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `SkillData` | [SkillBaseData](../structs.md#skillbasedata) | the skill |
| `formula` | [E_OVERWRITE_FORMULA](../enums.md#e_overwrite_formula) | which part |

**Gives** integer

**Called by** no Blueprint of the game.

**See** [`BI_CheckOverwriteFormulaValue`](#bi_checkoverwriteformulavalue)

*Read in its code.*

### BI_UniqueSkill_Kantuu

Tells whether an innate skill lets an attack pierce against this target.

```lua
BI_UniqueSkill_Kantuu(srcParty: BtlParty, dstParty: BtlParty, isForceNormalAttack: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `srcParty` | [BtlParty](../structs.md#btlparty) | who attacks |
| `dstParty` | [BtlParty](../structs.md#btlparty) | who is hit |
| `isForceNormalAttack` | boolean | count it as an ordinary attack |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_UniqueSkill_KantuuNormalAttack

Tells whether an innate skill lets a critical ordinary attack pierce.

```lua
BI_UniqueSkill_KantuuNormalAttack(srcIndex: integer, SkillId: integer, isSkill: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `srcIndex` | integer | who attacks |
| `SkillId` | integer | the skill's number, -1 for an ordinary attack |
| `isSkill` | boolean | whether a skill is used |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleCommand`.

*Read in its code.*
