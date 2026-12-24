# Difficulty and small battle rules

`smtvv.battle_calc_statics`, the game's `BPL_BattleCalcStatics`.

What the difficulty changes, the speed, and small questions of the battle.

What the game multiplies with on each difficulty, as the running game told it:

| | Safety | Casual | Normal | Hard |
| --- | --- | --- | --- | --- |
| Damage the player deals | 10 | 1.2 | 1 | 0.7 |
| Damage the player takes | 0.1 | 0.8 | 1 | 1.3 |
| The player's chance to hit | 1.5 | 1.1 | 1 | 0.95 |
| The enemies' chance to hit | 0.8 | 0.9 | 1 | 1.1 |
| The player's chance of a critical hit | 1.5 | 1.2 | 1 | 1 |
| An ailment works on the player | 0.05 | 0.7 | 1 | 1.3 |
| An ailment works on an enemy | 2 | 1.3 | 1 | 0.7 |
| An instant kill works on the player | 0.01 | 0.7 | 1 | 1.3 |
| An instant kill works on an enemy | 2 | 1.2 | 1 | 0.7 |
| The player flees | 5 | 1.5 | 1 | 0.5 |
| The player acts first | 2 | 1.2 | 1 | 0.7 |

| Function | What it does |
| --- | --- |
| [`ActSpeedCalc`](#actspeedcalc) | Works out how early a unit acts. |
| [`AddCount`](#addcount) | Adds to a counter. |
| [`ApplyPressIcon`](#applypressicon) | Adds press turn icons to others, and keeps each kind between 0 and 8. |
| [`CalcDrawPressIconNum`](#calcdrawpressiconnum) | Works out how many press turn icons are drawn whole and how many blink. |
| [`CalcPressIcon`](#calcpressicon) | Always gives no icons in the retail game. |
| [`CancelBst`](#cancelbst) | Cures somebody of what they have and gives what that was. |
| [`CheckAishouMinus`](#checkaishouminus) | Tells whether a resistance is a weakness: above 100. |
| [`CheckBstType`](#checkbsttype) | Tells what kind of ailment one is: one that comes with an element (burn, freeze, shock, laceration), a usual one or another. |
| [`CheckDamageAttackKind`](#checkdamageattackkind) | Tells whether a kind of skill deals damage. |
| [`CheckDamageAttackKindPhysical`](#checkdamageattackkindphysical) | Tells whether a kind of skill deals damage with strength. |
| [`CheckHighAisyo`](#checkhighaisyo) | Tells whether a resistance protects: below 100, 0 for blocking, 999 and 1,000 for repelling and draining. |
| [`GetDamageEnemyRate`](#getdamageenemyrate) | Tells what a difficulty multiplies the damage with that the player deals. |
| [`GetDamageTakeEnemyRate`](#getdamagetakeenemyrate) | Tells what a difficulty multiplies the damage with that the player takes. |
| [`GetDeathEnemyRate`](#getdeathenemyrate) | Tells what a difficulty multiplies the chance with that an instant kill works on an enemy. |
| [`GetDeathPlayerRate`](#getdeathplayerrate) | Tells what a difficulty multiplies the chance with that an instant kill works on the player. |
| [`GetDiffRate`](#getdiffrate) | Tells what the running game's difficulty multiplies with, for one of the rows above. |
| [`GetEnemyBstRate`](#getenemybstrate) | Tells what a difficulty multiplies the chance with that an ailment works on an enemy. |
| [`GetEscapeSuccessRate`](#getescapesuccessrate) | Tells what a difficulty multiplies the chance to flee with. |
| [`GetHitEnemyAttack`](#gethitenemyattack) | Tells what a difficulty multiplies the enemies' chance to hit with. |
| [`GetHitPlayerAttackRate`](#gethitplayerattackrate) | Tells what a difficulty multiplies the player's chance to hit with. |
| [`GetHitPlayerBstRate`](#gethitplayerbstrate) | Tells what a difficulty multiplies the chance with that an ailment works on the player. |
| [`GetPlayerCriticalRate`](#getplayercriticalrate) | Tells what a difficulty multiplies the player's chance of a critical hit with. |
| [`GetPlayerFirstRate`](#getplayerfirstrate) | Tells what a difficulty multiplies the chance with that the player's side acts first. |
| [`GetRandSkillAidCounter`](#getrandskillaidcounter) | Draws one of three counters: accuracy and evasion, defence or attack, for skills that raise something by chance. |

### ActSpeedCalc

Works out how early a unit acts.

```lua
smtvv.battle_calc_statics.ActSpeedCalc(baseSpd: number, baseLv: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `baseSpd` | number | its agility |
| `baseLv` | number | its level |

**Gives** ((√(4 · level) + 4 · level) · 0.85 + √agility · 25 − 20) · 10. Agility above 100 counts half, above 200 a quarter; levels above 99 count half.

In the game: `ActSpeedCalc(0.5, 0.5)` gave `5.79752` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### AddCount

Adds to a counter.

```lua
smtvv.battle_calc_statics.AddCount(originValue: integer, addValue: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `originValue` | integer | the counter |
| `addValue` | integer | what is added |

**Gives** integer

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### ApplyPressIcon

Adds press turn icons to others, and keeps each kind between 0 and 8.

```lua
smtvv.battle_calc_statics.ApplyPressIcon(current_press_icon: PressIcon, add_press_icon: PressIcon) -> PressIcon
```

| Takes | Type | |
| --- | --- | --- |
| `current_press_icon` | [PressIcon](structs.md#pressicon) | the icons there are: whole ones and blinking ones |
| `add_press_icon` | [PressIcon](structs.md#pressicon) | what is added; negative takes away |

**Gives** [PressIcon](structs.md#pressicon)

**Called by** no Blueprint of the game.

*Read in its code.*

### CalcDrawPressIconNum

Works out how many press turn icons are drawn whole and how many blink.

```lua
smtvv.battle_calc_statics.CalcDrawPressIconNum(current_press_icon: PressIcon) -> PressIcon
```

| Takes | Type | |
| --- | --- | --- |
| `current_press_icon` | [PressIcon](structs.md#pressicon) | the icons there are: whole ones and blinking ones |

**Gives** [PressIcon](structs.md#pressicon)

**Called by** 3 functions of the game's Blueprints, in `BattleAICommand`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcPressIcon

Always gives no icons in the retail game.

```lua
smtvv.battle_calc_statics.CalcPressIcon(press_type: E_BTL_PRESS_TYPE, current_press_icon: PressIcon) -> PressIcon
```

| Takes | Type | |
| --- | --- | --- |
| `press_type` | [E_BTL_PRESS_TYPE](enums.md#e_btl_press_type) |  |
| `current_press_icon` | [PressIcon](structs.md#pressicon) | the icons there are: whole ones and blinking ones |

**Gives** [PressIcon](structs.md#pressicon)

**Called by** no Blueprint of the game.

*Read in its code.*

### CancelBst

Cures somebody of what they have and gives what that was.

```lua
smtvv.battle_calc_statics.CancelBst() -> bst_bit: integer
```

**Gives** `bst_bit` (integer)

In the game: `CancelBst()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckAishouMinus

Tells whether a resistance is a weakness: above 100.

```lua
smtvv.battle_calc_statics.CheckAishouMinus(targetAishou: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `targetAishou` | integer | the resistance in percent |

**Gives** boolean

In the game: `CheckAishouMinus(1)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckBstType

Tells what kind of ailment one is: one that comes with an element (burn, freeze, shock, laceration), a usual one or another.

```lua
smtvv.battle_calc_statics.CheckBstType(bst: E_BAD_STATUS) -> E_BST_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `bst` | [E_BAD_STATUS](enums.md#e_bad_status) |  |

**Gives** [E_BST_TYPE](enums.md#e_bst_type)

In the game: `CheckBstType("E_BAD_STATUS_DEAD")` gave `"E_BST_TYPE_ETC"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckDamageAttackKind

Tells whether a kind of skill deals damage.

```lua
smtvv.battle_calc_statics.CheckDamageAttackKind(Kind: E_SKILL_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Kind` | [E_SKILL_TYPE](enums.md#e_skill_type) | the kind of skill |

**Gives** boolean

In the game: `CheckDamageAttackKind("E_SKILL_TYPE_PHYSICAL_ATK")` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckDamageAttackKindPhysical

Tells whether a kind of skill deals damage with strength.

```lua
smtvv.battle_calc_statics.CheckDamageAttackKindPhysical(Kind: E_SKILL_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Kind` | [E_SKILL_TYPE](enums.md#e_skill_type) | the kind of skill |

**Gives** boolean

In the game: `CheckDamageAttackKindPhysical("E_SKILL_TYPE_PHYSICAL_ATK")` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckHighAisyo

Tells whether a resistance protects: below 100, 0 for blocking, 999 and 1,000 for repelling and draining.

```lua
smtvv.battle_calc_statics.CheckHighAisyo(aisyo: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `aisyo` | integer | the resistance in percent |

**Gives** boolean

In the game: `CheckHighAisyo(1)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetDamageEnemyRate

Tells what a difficulty multiplies the damage with that the player deals.

```lua
smtvv.battle_calc_statics.GetDamageEnemyRate(diff: E_GAME_DIFFICULTY) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `diff` | [E_GAME_DIFFICULTY](enums.md#e_game_difficulty) | the difficulty, such as `"E_GAME_HARD"` for Normal |

**Gives** number

In the game: `GetDamageEnemyRate("E_GAME_EASY")` gave `10` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetDamageTakeEnemyRate

Tells what a difficulty multiplies the damage with that the player takes.

```lua
smtvv.battle_calc_statics.GetDamageTakeEnemyRate(diff: E_GAME_DIFFICULTY) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `diff` | [E_GAME_DIFFICULTY](enums.md#e_game_difficulty) | the difficulty, such as `"E_GAME_HARD"` for Normal |

**Gives** number

In the game: `GetDamageTakeEnemyRate("E_GAME_EASY")` gave `0.1` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetDeathEnemyRate

Tells what a difficulty multiplies the chance with that an instant kill works on an enemy.

```lua
smtvv.battle_calc_statics.GetDeathEnemyRate(diff: E_GAME_DIFFICULTY) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `diff` | [E_GAME_DIFFICULTY](enums.md#e_game_difficulty) | the difficulty, such as `"E_GAME_HARD"` for Normal |

**Gives** number

In the game: `GetDeathEnemyRate("E_GAME_EASY")` gave `2` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetDeathPlayerRate

Tells what a difficulty multiplies the chance with that an instant kill works on the player.

```lua
smtvv.battle_calc_statics.GetDeathPlayerRate(diff: E_GAME_DIFFICULTY) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `diff` | [E_GAME_DIFFICULTY](enums.md#e_game_difficulty) | the difficulty, such as `"E_GAME_HARD"` for Normal |

**Gives** number

In the game: `GetDeathPlayerRate("E_GAME_EASY")` gave `0.01` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetDiffRate

Tells what the running game's difficulty multiplies with, for one of the rows above.

```lua
smtvv.battle_calc_statics.GetDiffRate(diff: E_BTL_DIFF) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `diff` | [E_BTL_DIFF](enums.md#e_btl_diff) | the row, such as `"E_DAMAGE_ENEMY"` for the damage the player deals |

**Gives** number

> [!WARNING]
> The battle asks for it in its own code, so watching it shows nothing.

```lua
infinifusion.log(smtvv.battle_calc_statics.GetDiffRate("E_DAMAGE_ENEMY"))
```

In the game: `GetDiffRate("E_DAMAGE_ENEMY")` gave `0.7` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetEnemyBstRate

Tells what a difficulty multiplies the chance with that an ailment works on an enemy.

```lua
smtvv.battle_calc_statics.GetEnemyBstRate(diff: E_GAME_DIFFICULTY) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `diff` | [E_GAME_DIFFICULTY](enums.md#e_game_difficulty) | the difficulty, such as `"E_GAME_HARD"` for Normal |

**Gives** number

In the game: `GetEnemyBstRate("E_GAME_EASY")` gave `2` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetEscapeSuccessRate

Tells what a difficulty multiplies the chance to flee with.

```lua
smtvv.battle_calc_statics.GetEscapeSuccessRate(diff: E_GAME_DIFFICULTY) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `diff` | [E_GAME_DIFFICULTY](enums.md#e_game_difficulty) | the difficulty, such as `"E_GAME_HARD"` for Normal |

**Gives** number

In the game: `GetEscapeSuccessRate("E_GAME_EASY")` gave `5` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetHitEnemyAttack

Tells what a difficulty multiplies the enemies' chance to hit with.

```lua
smtvv.battle_calc_statics.GetHitEnemyAttack(diff: E_GAME_DIFFICULTY) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `diff` | [E_GAME_DIFFICULTY](enums.md#e_game_difficulty) | the difficulty, such as `"E_GAME_HARD"` for Normal |

**Gives** number

In the game: `GetHitEnemyAttack("E_GAME_EASY")` gave `0.8` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetHitPlayerAttackRate

Tells what a difficulty multiplies the player's chance to hit with.

```lua
smtvv.battle_calc_statics.GetHitPlayerAttackRate(diff: E_GAME_DIFFICULTY) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `diff` | [E_GAME_DIFFICULTY](enums.md#e_game_difficulty) | the difficulty, such as `"E_GAME_HARD"` for Normal |

**Gives** number

In the game: `GetHitPlayerAttackRate("E_GAME_EASY")` gave `1.5` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetHitPlayerBstRate

Tells what a difficulty multiplies the chance with that an ailment works on the player.

```lua
smtvv.battle_calc_statics.GetHitPlayerBstRate(diff: E_GAME_DIFFICULTY) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `diff` | [E_GAME_DIFFICULTY](enums.md#e_game_difficulty) | the difficulty, such as `"E_GAME_HARD"` for Normal |

**Gives** number

In the game: `GetHitPlayerBstRate("E_GAME_EASY")` gave `0.05` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerCriticalRate

Tells what a difficulty multiplies the player's chance of a critical hit with.

```lua
smtvv.battle_calc_statics.GetPlayerCriticalRate(diff: E_GAME_DIFFICULTY) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `diff` | [E_GAME_DIFFICULTY](enums.md#e_game_difficulty) | the difficulty, such as `"E_GAME_HARD"` for Normal |

**Gives** number

In the game: `GetPlayerCriticalRate("E_GAME_EASY")` gave `1.5` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerFirstRate

Tells what a difficulty multiplies the chance with that the player's side acts first.

```lua
smtvv.battle_calc_statics.GetPlayerFirstRate(diff: E_GAME_DIFFICULTY) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `diff` | [E_GAME_DIFFICULTY](enums.md#e_game_difficulty) | the difficulty, such as `"E_GAME_HARD"` for Normal |

**Gives** number

In the game: `GetPlayerFirstRate("E_GAME_EASY")` gave `2` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetRandSkillAidCounter

Draws one of three counters: accuracy and evasion, defence or attack, for skills that raise something by chance.

```lua
smtvv.battle_calc_statics.GetRandSkillAidCounter() -> E_BTL_CNT
```

**Gives** [E_BTL_CNT](enums.md#e_btl_cnt)

In the game: `GetRandSkillAidCounter()` gave `"E_BTL_CNT_BATK"` on the map; `GetRandSkillAidCounter()` gave `"E_BTL_CNT_DEF"` in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*
