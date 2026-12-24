# The rules of a level-up

What somebody gets with a new level. No function gives these rules: they are inside the game's code and tables.

How sure each rule is stands with it. "Natural level" is the level a kind of demon has by itself, `m_Lv` of [its data](../devil_data.md#getdevilbasedata). Miracles are named as in [the list](../../ids/miracles.md).

The highest level is 99, or 150 with the Miracle Moral Transcendence. [`GetLevelMax`](../party_data.md#getlevelmax) says which.

## What a level costs

**Seen in the game**, for every level from 1 to 149.

`m_Exp` is what somebody has collected since the last level; a new level takes its price away. [`GetPlayerNextExp_Level`](../party_data.md#getplayernextexp_level) gives the price for the Nahobino. A demon pays a share of it, the more the further it is above its natural level:

| Levels above its natural level | 0 or less | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 or more |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Percent of the price | 150 | 200 | 257 | 323 | 396 | 477 | 566 | 663 | 767 | 880 | 1000 |

A guest pays the price itself.

## HP and MP

**Checked in the game**: equal for all 23 demons of a stock, level 28 to 127.

Both follow from the level alone. `hp`, `mp`, `hp_growth` and `mp_growth` are fields of the demon's record, table `base` in [`nkm_base`](../../assets/demons/NKMBaseTable.md):

```text
L = level;   above 99:  99 + 20 × (level - 99) ÷ 51  for HP,  99 + 50 × (level - 99) ÷ 51  for MP

maximum HP = hp + (3.1 + 0.03 × L) × hp_growth × 0.05 × (L - natural level)      rounded up
maximum MP = mp + (2 + 0.02 × L) × mp_growth × 0.05 × (L - natural level)        rounded up
```

What items added comes on top. A new level raises the HP and MP a demon has left by as much as the maximum; Empowering Cheer I adds half of the maximum if it is one level, and all of it if there are more; Empowering Cheer II always fills them up.

## A demon's stats

**Read in the code**; the sums fit the demons of the stock that never had another raise.

A level gives 3 points, one above 99 gives 10. Each point goes to one of the five stats, drawn by the shares `strength_growth` to `luck_growth` of the demon's record. A stat of 999 is left out.

The five Prayers (Strength, Vitality, Magic, Agility, Luck) add 1 to their stat for each level, up to 20 levels above the natural level. With Inspiring Covenant II a level that comes from Inspiring Covenant I brings 1 + 200 × (level ÷ 199)² more points.

## The Nahobino's stats

**Read in the code.** HP, MP and stats of each level are a table, `Common/PlayerGrow`, one for each form. The points to spend come on top.

## A new skill by itself

**Read in the code**, the same on Windows and Switch.

With the Miracle Skill Manifestation a demon can find a skill that it does not learn from its levels. It needs all of this:

- the demon is no guest and has learned every skill of its levels,
- it is at least 3 levels above its natural level,
- two levels have passed since the last time (`m_skillExIntervalCnt` counts them down).

Then each new level has this chance:

```text
10 + (battles it fought, at most 100, + 10 × levels above its natural level - 30, at most 100) ÷ 10  %
```

So it is 10 to 20 %. Which skill is drawn from all skills that

- have a rank for its level, see below,
- are no Innate Skill or another skill of one demon alone,
- it does not have yet,
- its body can do: a skill that needs a weapon, claws, teeth and so on needs a demon that has them,
- are of no kind in which it has a potential below 0.

Automatic skills are in the draw too. If the skill is one of those, or the demon has no potential above 0 for it, it is drawn once more, and then it stays.

| Level | 1 to 19 | 20 to 39 | 40 to 59 | 60 to 79 | 80 and more |
| --- | --- | --- | --- | --- | --- |
| Rank of the skill | 1 to 4 | 5 to 10 | 11 to 16 | 17 to 22 | 23 to 29 |

The [Demon Haunt](demon-haunt.md#what-a-talk-gives) uses the same draw with ranks that are 2 or 5 higher, at most 29.

## A gift

**Read in the code and the table**, the same on Windows and Switch.

A demon that is no guest may give you something. Each new level has this chance, 10 to 20 %; one gift is all you get at a time:

```text
10 + (battles it fought, at most 100, + 10 × levels above its natural level, at most 100) ÷ 10  %
```

**Its Essence** comes first: if it has learned every skill of its levels and never gave its Essence, the chance is 10 % for each level above its natural level, at most 80 %. If you already carry the most you can of it, you get nothing.

**Otherwise an item**, drawn from 24 of its group; each is as likely as the others. The group is `m_GiftType` of its data:

| Group | What sets it apart |
| ---: | --- |
| 1 to 6 | Shards, gems and the Sutra of fire, ice, electricity, force, light and dark, in this order; incense and balms for Strength, Vitality, Luck, Agility, HP and MP |
| 7 | Healing items, Healing Sutra, incense and balms for Magic |
| 8 | Dispel and Purge Charms, Attract Pipes, Aiding Sutra, incense and balms for Magic |
| 9 | Gems of ailments, Calamity Sutra, incense and balms for Strength, Vitality and Agility |
| 10 | Healing items, Battle Sutra, incense and balms for HP |
| 11 | Gems that drain HP and MP, Destruction Sutra, incense and balms for MP |

The demon's level chooses one of six lists in its group:

| Level | What most of them are |
| --- | --- |
| 1 to 10 | Life Stones (8 of 24), shards, Revival Beads |
| 11 to 25 | shards and gems, Revival Beads, Chakra Drops, Soma Drops |
| 26 to 50 | the same, and one each of Charge, Concentrate and Critical Gem, a Small Glory Crystal, a balm |
| 51 to 70 | gems, a Grimoire, mirrors, a balm, one Sutra |
| 71 to 88 | the same with three incense |
| 89 and more | the best: 3 incense, 2 balms, 2 Grimoires, up to 2 Small Glory Crystals, one Sutra |

## Change it

- HP, MP, growth and the natural level: table `base` of [`nkm_base`](../../assets/demons/NKMBaseTable.md).
- The gifts and the ranks: `Result/GrowEventTable`, a table without names. Table 0 has 66 records of 100 bytes: the group, the number of the list, the highest level of the list, one byte that is 0, then 24 item numbers of 4 bytes. Table 1 has 5 records of 2 bytes: below which level, and the highest rank.

This puts a Grimoire in the first place of the first list of group 1:

```json
{ "smtvv.tbcr": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Result/GrowEventTable", "table": 0, "entry": 0,
      "record_size": 100, "raw": [ { "offset": 4, "type": "i32", "value": 83 } ] } ] }
```

The game copies the table once, before the title: a change needs a new start of the game.

## Not checked, or not found

- How often each case happens in play: the chances are read, not counted.
