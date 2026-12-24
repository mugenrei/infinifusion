# BattleCalcTable

What fills the Magatsuhi gauge. It is a [binary table](../../concepts/tbcr-records.md), so the service is `smtvv.tbcr`.

`"asset": "battle_calc"`, `"table": "magatsuhi_gauge"` (the full path is `/Game/Blueprints/Gamedata/BinTable/Battle/BattleCalcTable`)

A weakness or a critical hit fills the gauge by 5 instead of 1:

```json
{ "smtvv.tbcr": [
    { "asset": "battle_calc", "table": "magatsuhi_gauge", "entry": 1, "set": { "amount": 5 } },
    { "asset": "battle_calc", "table": "magatsuhi_gauge", "entry": 3, "set": { "amount": 5 } } ] }
```

## Fields

The gauge goes from 0 to 100. A record has 8 bytes. `amount` (i32, 0) is what is added, `random` (i32, 4) the most that chance adds to it. With
an `amount` of 0 nothing is added at all.

| Entry | When | `amount` | `random` |
| ---: | --- | ---: | ---: |
| 1 | A weakness is hit | 1 | 0 |
| 3 | A critical hit | 1 | 0 |
| 5, 6, 7 | An attack is blocked, drained or repelled | 10 | 0 |
| 9 | An attack is resisted | 3 | 0 |
| 11 | A turn ends | 15 | 10 |
| 13 | Somebody guards | 2 | 0 |

Entries 0, 2, 4, 8, 10 and 12 are 0: the makers' words for them are a random value,
a combo, a miss, an attack on the map, a defence and the start of a battle. Whether the game
asks for them when you give them an `amount` was not checked.

The rest of what a battle works out is in [the rules of battle](../../game/rules/battle.md).
