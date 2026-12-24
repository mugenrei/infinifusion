# The rules of the Demon Haunt

What makes a demon want to talk there, and what the talk gives. **Read in the code** (Switch) and in the game's table `GardenSystemTable`; what each deed adds, the three gifts and the talk after five deeds were tried in the running game (Windows) and agreed. In the game's code the place is called [`Garden`](../words.md).

## Two numbers for each demon

| | Field | Goes up to |
| --- | --- | ---: |
| **Trust** | `m_TrustPoint` | 1500 |
| **The wish to talk** | `m_TalkDesirePoint` | no limit |

```lua
infinifusion.tick.on(function()
    local haunt = smtvv.party_data.GetNkmData(0).m_GardenDevilData -- the first demon of the party
    infinifusion.log("trust", haunt.m_TrustPoint, "wish to talk", haunt.m_TalkDesirePoint)
end)
```

## What adds to them

Every demon of the party gets it, not only those that fight.

| Deed | Wish to talk | Trust |
| --- | ---: | ---: |
| A battle | 10 | 20 for a fighter, 10 for the others |
| A Magatsuka destroyed | 10 for the battle, 30 for the deed | 40, others 10 |
| A battle with a demon that has Magatsuhi | 10 | 30, others 10 |
| A big battle of the story (`m_GardenPointType` 2 of its row) | 50 | 60, others 10 |
| A Leyline Fount found | 30; 80 for a demon below the level of the place | |
| One of the eight big maps reached (flags `map_reach_35_n`, `36`, `38` and `60` to `64`) | 100 | |
| A quest done | 20 | |
| A petrified demon that gives its power | 20 | |
| A Miman found | 10 | |
| Simple Demon Box | 200 | 40 |
| Lavish Demon Box | 1000 | 200 |

A battle's trust grows if the strongest enemy is above the demon's level: 10 % for each level, at most twice as much from ten levels on. A dead demon gets nothing from a battle, and one that is dead starts no talk.

## When a talk is waiting

- **Trust**: once, when trust reaches 1500.
- **It grows stronger**: the party has a counter from 0 to 10. A battle, a quest and a statue add 1 to it. At 5, one of the demons whose wish to talk is 1000 or more is drawn; it wants to talk, and that costs it 1000 and the counter 5. A demon that got a box does not wait for the counter.
- **It has something for you**: if the counter reaches 10 because no demon has 1000, one demon is drawn by chance; that costs the counter 10.

## What a talk gives

| Talk | It gives |
| --- | --- |
| Trust | One skill potential 1 higher, one stat 4 higher, and a new skill, 5 ranks above those for its level. If no potential can rise, or no skill fits, another stat rises by 4 instead. |
| It grows stronger | 70 %: one stat, by 2 (80 %) or 3 (20 %). 30 %: a new skill, 2 ranks above those for its level, or a stat if none fits. |
| It has something for you | An item, see below. |
| The Nahobino's own talks | 3 points to spend. |

- **Which stat** is drawn by the same shares with which this demon's stats grow at a level up. A stat of 999 is left out.
- **Which potential**: one the demon has by nature, which was raised no more than 1 above its natural value and at most 5 times. For support and healing: not above the natural value, at most 3 times.
- **Which skill**: drawn as [at a level-up](level-up.md#a-new-skill-by-itself), and only if the demon has nothing left to learn from its levels.

## Which item

First the rank is drawn, by the demon's level:

| Level up to | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 20 | 50 | 20 | | | | | | | | |
| 30 | 40 | 40 | 20 | | | | | | | |
| 40 | 30 | 40 | 30 | 10 | | | | | | |
| 50 | 20 | 30 | 30 | 20 | 10 | | | | | |
| 60 | 10 | 30 | 30 | 30 | 20 | 10 | | | | |
| 70 | 10 | 20 | 40 | 40 | 20 | 20 | 10 | | | |
| 99 | 5 | 10 | 30 | 40 | 30 | 30 | 20 | 10 | 10 | 5 |
| 150 | 5 | 5 | 25 | 30 | 40 | 30 | 20 | 15 | 10 | 5 |

The numbers are shares, not percent: below level 21 rank 1 comes 50 times out of 70. Then every item of the rank is equally likely; one of which you hold as many as you can is left out. How many you get is drawn from 1 to the number behind it.

| Rank | Items |
| ---: | --- |
| 1 | Luck Incense, Agility Incense, Charge Gem 2, Bead, Chakra Drop 2, Life Stone Chain 3 |
| 2 | Vitality Incense, Concentrate Gem 2, Bead, Chakra Drop 2, Phys Dampener, Purge Charm, Grimoire |
| 3 | Strength Incense, Magic Incense, Critical Gem 2, Soma Drop, Dispel Charm 2, Attack Mirror, Small Glory Crystal 3, Gold Card |
| 4 | Luck Incense 3, Agility Incense 3, Charge Gem 3, Amrita Shower 2, Soma Drop 2, Magic Mirror, Grimoire |
| 5 | Vitality Incense 3, Concentrate Gem 3, Amrita Shower 2, Soma Drop 2, Phys Dampener, Purge Charm 2, Small Glory Crystal 5 |
| 6 | Strength Incense 3, Magic Incense 3, Critical Gem 3, Chakra Drop, Attack Mirror 2, Dispel Charm 3, Grimoire 2, Gold Card |
| 7 | Luck Incense 5, Agility Incense 5, Luck Balm 2, Agility Balm 2, Chakra Drop 2, Amrita Shower 3, Small Glory Crystal 7 |
| 8 | Vitality Incense 5, Vitality Balm 2, Chakra Drop 3, Amrita Shower 5, Soma, Balm of Life, Grimoire 3 |
| 9 | Strength Incense 5, Magic Incense 5, Strength Balm 2, Magic Balm 2, Soma, Balm of Life, Bead Chain, Small Glory Crystal 9 |
| 10 | Health Incense 2, Stamina Incense 2, Large Glory Crystal 2, Grimoire 5, Whittled Goat |

## What a mod can do

Watch a deed, or do one yourself, on the object that keeps the numbers:

```lua
infinifusion.tick.on(function()
    if done then return end
    done = true
    local talks = unreal.object.find { class = "/Script/Project.GardenTalkPointManager" }[1]
    unreal.object.call(talks, "AddPointQuestGardenPoints") -- as if a quest was done
end)
```

[Everything it can do](../classes/GardenTalkPointManager.md).

Or change the numbers. This makes a quest worth 77 instead of 20 (**checked in the game**):

```json
{ "smtvv.tbcr": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Garden/GardenSystemTable", "table": 0, "entry": 8, "record_size": 4,
      "raw": [ { "offset": 0, "type": "i32", "value": 77 } ] } ] }
```

The game reads this table once, when it starts: a change made later counts from the next start.

### All the numbers

`GardenSystemTable`, table 0; `entry` is the number in the first column.

| Entry | Value | What it is |
| ---: | ---: | --- |
| 0 | 10 | Wish to talk: a battle |
| 1 | 50 | a big battle of the story |
| 2 | 10 | a Miman |
| 3 | 20 | a petrified demon |
| 4 | 30 | a Magatsuka |
| 5, 6 | 30, 80 | a Leyline Fount, for a demon of the place's level or above, and below it |
| 7 | 100 | a big map |
| 8 | 20 | a quest |
| 9, 10 | 200, 1000 | a Simple and a Lavish Demon Box |
| 11 to 14 | 20, 40, 60, 30 | Trust: a battle, one with a Magatsuka, a big one of the story, one with Magatsuhi |
| 15 | 10 | a battle, for demons that did not fight |
| 16, 17 | 40, 200 | a Simple and a Lavish Demon Box |
| 18 | 1 | What a deed adds to the party's counter |
| 19, 20 | 5, 10 | What a talk to grow stronger and a gift cost of it |
| 21 | 10 | The counter's limit |
| 22 | 1000 | The wish to talk that a talk needs and costs |
| 23 | 1500 | The trust that its talk needs; the limit |
| 30 to 39 | 110 to 200 | Percent of trust if the enemy is 1 to 10 levels higher |
| 44, 45 | 80, 20 | Shares of a stat rising by 2 and by 3 |
| 46, 47 | 70, 30 | Shares of a stat and a skill, when it grows stronger |
| 51 | 4 | How much a stat rises after the talk of trust |
| 52, 53 | 2, 5 | Ranks above those for its level that the new skill has, when it grows stronger and after the talk of trust |
| 56 | 3 | Points of the Nahobino's own talks |

The others (24 to 29, 40 to 43, 48 to 50, 54, 55) belong to who stands where and to what is said; we have not looked into them.

The gifts are in `GardenItemTable`: table 0 has item, rank and the most you get (12 bytes), table 1 the shares of the ranks by level (44 bytes).
