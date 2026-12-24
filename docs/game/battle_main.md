# Who endured and who was beaten

`smtvv.battle_main`, the game's `BPL_BattleMain`.

Lists the battle keeps. "Kuishibari" is enduring a deadly hit with 1 HP; it works once for each skill that does it.

| Function | What it does |
| --- | --- |
| [`BattleMainCheckKuishibariUsedList`](#battlemaincheckkuishibariusedlist) | Tells whether somebody has already endured with a skill of a strength. |
| [`BattleMainDeleteKuishibariUsedList`](#battlemaindeletekuishibariusedlist) | Takes one side off the list, so that it can endure again. |
| [`BattleMainSetKillEnemy`](#battlemainsetkillenemy) | Adds an enemy that was beaten. |
| [`BattleMainSetKuishibariUsedList`](#battlemainsetkuishibariusedlist) | Adds that somebody endured. |

### BattleMainCheckKuishibariUsedList

Tells whether somebody has already endured with a skill of a strength.

```lua
smtvv.battle_main.BattleMainCheckKuishibariUsedList(list: list of BtlKuishibariData, src: BtlParty, Level: E_KUISHIBARI_LEVEL) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `list` | list of [BtlKuishibariData](structs.md#btlkuishibaridata) | the list |
| `src` | [BtlParty](structs.md#btlparty) | who |
| `Level` | [E_KUISHIBARI_LEVEL](enums.md#e_kuishibari_level) | the strength |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### BattleMainDeleteKuishibariUsedList

Takes one side off the list, so that it can endure again.

```lua
smtvv.battle_main.BattleMainDeleteKuishibariUsedList(list: list of BtlKuishibariData, isPlayer: boolean) -> list of BtlKuishibariData
```

| Takes | Type | |
| --- | --- | --- |
| `list` | list of [BtlKuishibariData](structs.md#btlkuishibaridata) | the list |
| `isPlayer` | boolean | true for the player's side |

**Gives** the new list

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### BattleMainSetKillEnemy

Adds an enemy that was beaten.

```lua
smtvv.battle_main.BattleMainSetKillEnemy(list: list of BtlKillData, enemyID: integer) -> list of BtlKillData
```

| Takes | Type | |
| --- | --- | --- |
| `list` | list of [BtlKillData](structs.md#btlkilldata) | the list |
| `enemyID` | integer | the kind of demon, by its number |

**Gives** the new list

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*From the game's own Blueprints that use it.*

### BattleMainSetKuishibariUsedList

Adds that somebody endured.

```lua
smtvv.battle_main.BattleMainSetKuishibariUsedList(list: list of BtlKuishibariData, src: BtlParty, Level: E_KUISHIBARI_LEVEL) -> list of BtlKuishibariData
```

| Takes | Type | |
| --- | --- | --- |
| `list` | list of [BtlKuishibariData](structs.md#btlkuishibaridata) | the list |
| `src` | [BtlParty](structs.md#btlparty) | who |
| `Level` | [E_KUISHIBARI_LEVEL](enums.md#e_kuishibari_level) | the strength |

**Gives** the new list

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*From the game's own Blueprints that use it.*
