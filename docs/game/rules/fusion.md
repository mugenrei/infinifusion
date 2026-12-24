# The rules of fusion

**Read in the game's code; the accidents, the price, the bonus stats and the experience were checked in the running game** (Windows): over 100,000 draws, and the price of all 23 demons of a party to the Macca.

What the World of Shadows does step by step is in [`smtvv.unite_ctrl_data`](../unite_ctrl_data.md).

## What two demons become

The game does not work it out: a table has the answer for every pair (`UniteCombineTable`; `GetUniteDoubleResult` looks it up). 0 is the answer when

- one of the two cannot be used: a guest, Tao, Yoko, a demon that cannot be summoned from the Compendium (`m_BibleFromSummonCanNot`), or Fionn mac Cumhaill in a part of his quest; or
- the result is not open yet (its flag `m_EventLimit`), or comes only from a special fusion (`m_UniteLimit`).

You can fuse a demon up to the Nahobino's level; with the Miracle Rank Violation, any.

**Special fusions** have their own table: [special fusion recipes](../../ids/special-fusions.md).

**Hare of Inaba, Kinmamon and Amabie** come from no pair and no special fusion, only from an accident.

## Accidents

A fusion of two can go wrong. The chance:

| When | Usual | With the Miracle Mutative Element |
| --- | ---: | ---: |
| Full moon | 1 in 16 | 1 in 2 |
| New moon, both demons are dead | 1 in 8 | always |
| New moon, one of them is dead | 1 in 16 | 1 in 2 |
| Else | 1 in 128 | 1 in 8 |

Only your own demons count as dead, not those from the Compendium. Close to a full or new moon the chance is the usual one, whatever the game's help says.

### Which demon comes out

`L` is the level at which the demon you wanted joins.

1. The game draws how many levels to add to `L`: mostly few (0: 18 %, 1: 18 %, 2: 16 %, 3: 14 %, 4: 11 %, 5: 8 %, 6: 6 %, 7: 4 %, 8 or more: 5 %; never more than 20). That is `W`.
2. In 8 of 100 cases (15 with Mutative Element) it is a **Slime**. If you have one, or wanted one, it is one of the demons with the lowest level.
3. Else in 25 of 100 cases it is **Hare of Inaba, Kinmamon or Amabie**, if you do not have it, it is not in your Compendium, and its level is at most `W` + 5 and `L` + 20.
4. Else it is a demon of level `W`. If there is none, the closest above, up to `W` + 5, else the closest below, down to `L`.

Of several demons each has the same chance. What cannot come: a demon you have, the one you wanted, one that is not open yet, and those of the special fusions (`m_AccidentLimit`).

### Which skills it has

First its own. The free slots are filled from the skills of the demons you fused and those the wanted demon starts with, as far as it can inherit them, the best first. "Best" is the skill's rank, with

- its potential for it, from -29 at -9 to +29 at +9,

| Potential | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Up or down | 6 | 9 | 12 | 15 | 18 | 21 | 24 | 27 | 29 |

- 3 more for a healing skill, unless its potential is below 0,
- 6 less if another of these skills is of the same sort and 4 or more ranks better.

This part is only read, not checked.

## The bonus to its stats

With the Miracle Warrior's Conception. For each stat but HP and MP:

```text
gain  = what the fused demons have above the stats they join with, added up
base  = the average level they join at
level = their average level now

bonus = ((base + 34) x (1 - 2^(-gain / 60)) x 0.17 + 0.8), without what is after the point,
        at most the Nahobino's level / 5 + 1
bonus x (1 + (level / 150)^4), again without what is after the point
```

A gain of 60 in all gives half of what is possible, 120 three quarters. Without any gain there is no bonus. A demon that is not in your party counts as it is in the Compendium. All 253 pairs and threes of a party gave what this says; only the limit by the Nahobino's level never came up.

## The experience it gets

- **Unforgotten Memories:** all the experience the fused demons have gained since they joined, added up, divided by their number + 1. The more of it, the less it counts: with `r` = the experience of its first five levels / all of its experience, a demon with five levels or more gives `1 - (1 - r)²` of it, and never less than about 5 %.
- **Recalled Divinity:** on top of that, what the new demon needs to reach the average level of those fused.

## The price

What a demon costs from the Compendium:

```text
stats       = Strength + Vitality + Magic + Agility + Luck;  above 500 only a fifth counts
A           = (HP² + MP²) x 0.01 + stats² x 0.04
B           = r² x level
C           = the prices of the skills it starts with, added up
D           = the price of its best other skill
potentials  = all of them added up;  below 1 they do not count

price = (8 A + 3 B + 20 C + 20 D) x (1 + 0.035 x root of potentials) x m_DicParam / 100
```

- `r` adds up its resistances: repels or drains 5, blocks 3, resists 1, weak -1. Below 0, `B` is 0.
- `m_DicParam` is a number of each kind of demon, in most 100.
- The price of a skill comes from its rank, 0 to 31: 0, 1, 4, 10, 18, 29, 43, 59, 78, 100, 125, 153, 184, 218, 255, 294, 337, 383, 432, 484, 539, 597, 659, 723, 791, 862, 936, 1013, 1094, 1177, 1264, 1354.
- Summoner's Hospitality takes off 10, 30 or 50 %.

## What a mod can do

The numbers are in `UniteTable`. The game reads it each time the World of Shadows opens, so a change counts from the next visit, also while the game runs. This makes one fusion in four an accident at any phase but the full and the new moon (**checked in the game**):

```json
{ "smtvv.tbcr": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Unite/UniteTable", "table": 5, "entry": 0, "record_size": 16,
      "raw": [ { "offset": 0, "type": "u16", "value": 4 } ] } ] }
```

| Table | Records | What it is |
| ---: | --- | --- |
| 0 | 1 × 8 bytes | `i16` at 2: the demon of step 2, 173 for Slime; at 4: how far above `W` step 3 goes, 5; at 6: how far below, -999 |
| 4 | 62 × 12 | [The special fusions](../../ids/special-fusions.md) |
| 5 | 2 × 16 | The accidents: entry 0 without Mutative Element, 1 with it. `u16`: at 0 the usual chance, 1 in so many; at 2 full moon; at 4 new moon; at 6 new moon with one dead; at 8 with two; at 10 the percent of step 2; at 12 of step 3 |
| 6 | 3 × 4 | `i32`: the demons of step 3 |
| 7 | 21 × 4 | Levels above `L`: `u8` how many, then the share of 10,000 in the three bytes after it |
| 8 | 32 × 4 | `i32`: the price of a skill, by rank |
| 9 | 5 × 4 | `i32`: the 8, 3, 20, 20 and 100 of the price |
| 10 | 19 × 4 | `i16`: a potential, then what it adds to a skill's rank |

The Lua functions answer 0 or `false` until the World of Shadows has read that table once.
