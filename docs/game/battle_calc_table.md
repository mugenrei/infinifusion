# How the Magatsuhi gauge fills

`smtvv.battle_calc_table`, the game's `BPL_BattleCalcTable`.

The gauge goes from 0 to 100. What fills it, as the running game told it:

| What happens | Fills by |
| --- | --- |
| A turn ends | 15 |
| An attack is blocked, drained or repelled | 10 |
| An attack is resisted | 3 |
| Somebody guards | 2 |
| A weakness is hit | 1 |
| A critical hit | 1 |

At the end of a turn 0 to 10 more are drawn, each as likely.

A mod changes these numbers with [`battle_calc`](../assets/battle/BattleCalcTable.md).

| Function | What it does |
| --- | --- |
| [`BattleGetCommonMess`](#battlegetcommonmess) | Gives one of the battle's words and lines in the player's language, such as "Attack" for 4 and "Guard" for 5. |
| [`GetRandUpliftingType`](#getrandupliftingtype) | Tells how much more can be drawn by chance. |
| [`GetRateUpliftingType`](#getrateupliftingtype) | Tells by how much something fills the Magatsuhi gauge. |

### BattleGetCommonMess

Gives one of the battle's words and lines in the player's language, such as "Attack" for 4 and "Guard" for 5.

```lua
smtvv.battle_calc_table.BattleGetCommonMess(Index: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the line's number, 0 to 40 and more |

**Gives** text

**Called by** 1 function of the game's Blueprints, in `BattleCommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetRandUpliftingType

Tells how much more can be drawn by chance.

```lua
smtvv.battle_calc_table.GetRandUpliftingType(Type: E_BTL_UPLIFTING_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_BTL_UPLIFTING_TYPE](enums.md#e_btl_uplifting_type) | what, such as `"E_BTL_UPLIFTING_TYPE_TURNEND"` |

**Gives** integer

In the game: `GetRandUpliftingType("E_BTL_UPLIFTING_TYPE_RANDVALUE")` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetRateUpliftingType

Tells by how much something fills the Magatsuhi gauge.

```lua
smtvv.battle_calc_table.GetRateUpliftingType(Type: E_BTL_UPLIFTING_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_BTL_UPLIFTING_TYPE](enums.md#e_btl_uplifting_type) | what, such as `"E_BTL_UPLIFTING_TYPE_TURNEND"` |

**Gives** integer

```lua
infinifusion.log(smtvv.battle_calc_table.GetRateUpliftingType("E_BTL_UPLIFTING_TYPE_TURNEND"))
```

In the game: `GetRateUpliftingType("E_BTL_UPLIFTING_TYPE_RANDVALUE")` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*
