# The rules of negotiation

**Read in the code**; the price, what a demon asks for and what it does with your answer were compared with the running game (Windows, 2,000 talks with a level 65 demon). The names in capitals are the game's own, from its enum [`E_TALK_BALANCE_TABLE_TARGET`](../enums.md#e_talk_balance_table_target). The numbers are data that a mod can change: [`talk_base`](../../assets/battle/TalkBaseData.md). The number in brackets is the entry of its table `balance`.

## What a demon asks for

It draws one of these by their shares, but never the same twice in a row, and Life Stones only if you have some. The shares change once you have paid Macca. Demons below level 12 are easier: they have shares of their own.

| | Item | Macca | HP | MP | Life Stones |
| --- | ---: | ---: | ---: | ---: | ---: |
| Before you paid | 13 | 50 | 12 | 12 | 13 |
| After | 30 | 31 | 12 | 12 | 15 |
| Below level 12, before | 10 | 45 | 20 | 15 | 10 |
| Below level 12, after | 5 | 20 | 40 | 30 | 5 |

As its first wish it has a chance of 10 % (`MONEY_DEAL_PROBABILITY`, 11) to offer a deal, if you can pay it: twice the Macca (`MONEY_DEAL_MULTIPLY`, 12), and it is content at once.

## How much Macca

```text
table macca for its level × 80, 90, 100, 110 or 120 % by chance × difficulty × Miracles × mood
```

What is behind the decimal point is dropped after each step. The five are equally likely.

- Difficulty: Safety 30 %, Casual 80 %, Normal 100 %, Hard 120 % (14 to 17).
- Miracles: Frugal Soul I 85 %, II 70 % (85, 86); Timeless Alliance another 70 % for a demon in the Compendium (87).
- In a good mood: 80 % (`MOON_TEMPER_GOOD_WANT_MODIFY`, 0).

## How much HP, MP and Life Stones

**Read in the code**, not compared with the game.

```text
HP   your maximum × 30 to 200 % by chance × 45 % × difficulty × mood     (WANT_HP_BASE, 4)
MP   the same with 30 %                                                (WANT_MP_BASE, 5)
```

It never asks for your last HP or MP. The words it uses tell the size: below 15 %, below 33 %, below 50 %, or more (6 to 8).

Life Stones: 1 up to 3 + a fifteenth of its level, each number equally likely (2 and 3). In a good mood it asks for one.

One of your demons may step forward and make the wish smaller, with 50 % for each that has such a skill (`WANT_REDUCE_PROBABILITY_UNIQUE_SKILL`, 9). Macca is halved; an item becomes one of a lower rank, and only one of it; Life Stones become one; HP and MP get the next smaller of the four sizes.

## What it does with your answer

A "Very well" goes by which of its wishes it is, the first, the second and so on; the other answers go by how often you gave them. From its fifth wish on, each answer has its last row.

| Answer | No. | Content | Asks again | Ends | Leaves | Attacks |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| "Very well" | 1 | 0 | 95 | 0 | 5 | 0 |
| | 2 | 25 | 70 | 0 | 5 | 0 |
| | 3 | 70 | 30 | 0 | 0 | 0 |
| | 4 | 85 | 15 | 0 | 0 | 0 |
| | 5 | 100 | 0 | 0 | 0 | 0 |
| "Ask for something else" | 1 | 0 | 80 | 4 | 12 | 4 |
| | 2 | 0 | 60 | 8 | 24 | 8 |
| | 3 on | 0 | 0 | 20 | 60 | 20 |
| "I don't have that" | 1 | 0 | 90 | 5 | 5 | 0 |
| | 2 | 0 | 70 | 15 | 15 | 0 |
| | 3 on | 0 | 0 | 50 | 50 | 0 |

"That should be enough" makes it content with 10, 40, 70, 80 or 90 %, after you gave something 0, 1, 2, 3 or 4 times (from its fifth wish on with 90 %); else it leaves or attacks, one as likely as the other.

A demon in a good mood never leaves.

Below level 12 a "Very well" has 30 more for content and 30 less for asking again, and it never leaves (79, 80). Wrong answers to its questions fail with 30 % of their chance there (78).

## Its mood and the moon

**Checked in the game** in 49 battles on Hard, at 10 phases of the moon, with 41 kinds of demons: at the opposite moon none of 21 would talk; at the favourite one 11 of 28 were in a good mood and 7 would attack.

Each kind of demon likes the new moon or the full moon. The [list of demons](../../ids/demons.md) says which. When a battle begins, the game draws a mood for each enemy:

| Phases from its favourite moon | Safety | Casual | Normal | Hard |
| --- | ---: | ---: | ---: | ---: |
| 0, a good mood | 70 % | 55 % | 50 % | 40 % |
| 0, it attacks when you talk to it | 5 % | 5 % | 10 % | 20 % |
| 1, a good mood | 20 % | 20 % | 20 % | 20 % |
| 2 | 10 % | 10 % | 10 % | 10 % |
| 3 | 5 % | 5 % | 5 % | 5 % |
| 8, the opposite moon | does not talk | | | |

Farther away it is in its usual mood. The moon has 16 phases. In a good mood a demon asks for less and never leaves; what else changes stands above.

It comes from the demon's `talk_type` (table `demons` of `nkm_base`): its voice. New moon: 3, 5, 6, 7, 10, 11, 15, 18 and 19; full moon: the others.

## What saves a talk

**Read in the code**, not compared with the game.

When a talk goes wrong, the game asks these in turn. Each works a number of times in one talk:

| | Chance | Times |
| --- | ---: | ---: |
| The Magatsuhi skill Omagatoki: Sincerity is active | 100 % (67) | 2 (69) |
| One of your demons steps forward with its skill | 50 % for each (71) | once for each |
| The Miracle Timeless Alliance, for a demon in the Compendium | 100 % | 1 (70) |
| The Miracle Pacification | 50 % (66) | 1 (68) |

## The guessing game

**Read in the code**, not compared with the game.

Some talks begin with a picture and "Who am I?". The chance grows with each talk since the last one:

```text
(talks - 2) × 3 %,   at most 25 %
```

(`QUIZ_PROBABILITY_SUBTRACT` 88 to `QUIZ_PROBABILITY_MIN` 91.) The picture shows a demon you know. The flag `sflag0108_QuizTalkLock` turns the game off.

## Other rules

- A demon above the protagonist's level joins only with the Miracle Divine Eminence.
- Divine Persuasion: it joins without a word with 20 % + 5 % for each level you are above it, at least 20 and at most 50 % (72 to 75).
- A confused or charmed protagonist fails to speak with 50 % (76, 77).
- A demon you have in your party gives you an item 10 %, Macca 25 %, both 5 % (58 to 60).

## When a demon speaks first

**Checked in the game** with 400 questions for each case: how often they speak. What they want and give is read in the code.

**When the enemies go first**, one of them may offer to let you go for something before it acts (`CheckMercyTalk` of `BattleMain`):

```text
15 + 30 + 5 for each level it is above the protagonist, or - 3 for each level below,   at most 50 %
```

(`MERCY_BASE_RATE` 22 to `MERCY_RATE_MAX` 28.) You need some Macca, and there are no Magatsuhi demons or Abscesses in the battle. The enemy with the highest level speaks. The 30 were meant to be less the more HP the protagonist has, 20 above a quarter and 10 above a half; but the game compares the share, a number up to 1, with 25, 50 and 75, so it is always 30 (`MERCY_HP_25_RATE`), and the other two do nothing.

**The last enemy begs for its life** (`CheckInochigoi`), if

- the Miracle Deathly Aura I is active,
- it has a quarter of its HP or less (`BEGLIFE_HP_RATE`, 41) and was hurt in this battle, in your turn,
- neither it nor the protagonist is asleep, confused or charmed, and it is not frozen,
- three battles have passed since the last one begged (`BEGLIFE_BATTLE_INTERVAL`, 40),
- it is no Magatsuhi demon, no Abscess and no battle of the story, and its kind can talk.

The game asks once in a battle, at the first moment all this is true:

```text
10 + the protagonist's level - its level,   between 0 and 20 %,   + 5 at new moon and the phases next to it
```

(`BEGLIFE_BASE_RATE` 42 to `BEGLIFE_2_MOON_ADD` 47.)

What the enemies want for letting you go is a part of what demons of their levels ask for, all enemies together:

| | First | Second | Third |
| --- | ---: | ---: | ---: |
| Part | 40 to 50 % | 20 to 25 % | 15 to 20 % |

(29 to 34.) The fewer HP the protagonist has, the more: 160 % with a quarter or less, 140 % with a half or less, 120 % with three quarters or less (35 to 37). After the first and after the second payment they ask again with 30 % (38, 39). If you have less, they want all of it.

A demon that begs hands over Macca as often as you demand it, up to three times:

```text
table macca for its level × 80, 90, 100, 110 or 120 % by chance × difficulty × 100, 150 or 200 % for the first, second and third time
```

Here an easier game gives more: Safety 330 %, Casual 130 %, Normal 100 %, Hard 80 % (18 to 21; 48 to 50). Each demand can make it angry, and the third makes it run.

## All the numbers

The column `balance` of [`smtvv.tbcr`](../../TBCR-SERVICES.md)'s `talk_base`, with the game's names. Numbers above in brackets are these.

| No. | Name | Value | No. | Name | Value |
| ---: | --- | ---: | ---: | --- | ---: |
| 0 | `MOON_TEMPER_GOOD_WANT_MODIFY` | 80 | 47 | `BEGLIFE_2_MOON_ADD` | 0 |
| 1 | `GIFT_MONEY_RATE` | 10 | 48 | `BEGLIFE_MONEY_RATE_1` | 100 |
| 2 | `WANT_MASEKI_NUM_BASE` | 3 | 49 | `BEGLIFE_MONEY_RATE_2` | 150 |
| 3 | `WANT_MASEKI_DIV_LEVEL` | 15 | 50 | `BEGLIFE_MONEY_RATE_3` | 200 |
| 4 | `WANT_HP_BASE` | 45 | 51 | `BEGLIFE_BALM_RATE` | 10 |
| 5 | `WANT_MP_BASE` | 30 | 52 | `BEGLIFE_INSENCE_HP_RATE` | 25 |
| 6 | `WANT_HPMP_RANK1` | 15 | 53 | `BEGLIFE_INSENCE_MP_RATE` | 25 |
| 7 | `WANT_HPMP_RANK2` | 33 | 54 | `BEGLIFE_INSENCE_OTHER_RATE` | 190 |
| 8 | `WANT_HPMP_RANK3` | 50 | 55 | `BEGLIFE_INSENCE_NUM_RATE_DIV_LEVEL` | 2 |
| 9 | `WANT_REDUCE_PROBABILITY_UNIQUE_SKILL` | 50 | 56 | `BEGLIFE_INSENCE_NUM_RATE_MAX` | 85 |
| 10 | `WANT_REDUCE_ITEM_RANK` | 3 | 57 | `BEGLIFE_INSENCE_NUM_MAX` | 9 |
| 11 | `MONEY_DEAL_PROBABILITY` | 10 | 58 | `FRIEND_ITEM_PROBABILITY` | 10 |
| 12 | `MONEY_DEAL_MULTIPLY` | 200 | 59 | `FRIEND_MONEY_PROBABILITY` | 25 |
| 13 | `UPLIFTING_ADD_RATE` | 50 | 60 | `FRIEND_ITEM_AND_MONEY_PROBABILITY` | 5 |
| 14 | `DIFFICULTY_EASY_RATE` | 30 | 61 | `FRIEND_MONEY_MIN` | 1 |
| 15 | `DIFFICULTY_NORMAL_RATE` | 80 | 62 | `FRIEND_MONEY_MAX` | 5 |
| 16 | `DIFFICULTY_HARD_RATE` | 100 | 63 | `FRIEND_HEAL_PROBABILITY_BASE` | 25 |
| 17 | `DIFFICULTY_VERY_HARD_RATE` | 120 | 64 | `FRIEND_HEAL_HP_DIVIDE` | 10 |
| 18 | `DIFFICULTY_EASY_RATE_REV` | 330 | 65 | `FRIEND_HEAL_MP_DIVIDE` | 2 |
| 19 | `DIFFICULTY_NORMAL_RATE_REV` | 130 | 66 | `SAFETY_PROBABILITY_GOD` | 50 |
| 20 | `DIFFICULTY_HARD_RATE_REV` | 100 | 67 | `SAFETY_PROBABILITY_MAGATSUHI` | 100 |
| 21 | `DIFFICULTY_VERY_HARD_RATE_REV` | 80 | 68 | `SAFETY_MAX_COUNT_GOD` | 1 |
| 22 | `MERCY_BASE_RATE` | 15 | 69 | `SAFETY_MAX_COUNT_MAGATSUHI` | 2 |
| 23 | `MERCY_ENEMY_LEVEL_HIGH_RATE` | 5 | 70 | `SAFETY_MAX_COUNT_BIBLE_DEVIL` | 1 |
| 24 | `MERCY_ENEMY_LEVEL_LOW_RATE` | 3 | 71 | `SAFETY_PROBABILITY_UNIQUE_SKILL` | 50 |
| 25 | `MERCY_HP_25_RATE` | 30 | 72 | `NKM_UNCONDITIONAL_BASE` | 20 |
| 26 | `MERCY_HP_50_RATE` | 20 | 73 | `NKM_UNCONDITIONAL_LEVEL` | 5 |
| 27 | `MERCY_HP_75_RATE` | 10 | 74 | `NKM_UNCONDITIONAL_MIN` | 20 |
| 28 | `MERCY_RATE_MAX` | 50 | 75 | `NKM_UNCONDITIONAL_MAX` | 50 |
| 29 | `MERCY_MONEY_1_MIN` | 40 | 76 | `HERO_BST_CONFUSE_PROBABILITY` | 50 |
| 30 | `MERCY_MONEY_1_MAX` | 50 | 77 | `HERO_BST_CHARM_PROBABILITY` | 50 |
| 31 | `MERCY_MONEY_2_MIN` | 20 | 78 | `EASY_MODE_TOPIC_FAIL_RATE` | 30 |
| 32 | `MERCY_MONEY_2_MAX` | 25 | 79 | `EASY_MODE_WANT_SUCCESS_ADD` | 30 |
| 33 | `MERCY_MONEY_3_MIN` | 15 | 80 | `EASY_MODE_WANT_FAIL_SUBTRACT` | 30 |
| 34 | `MERCY_MONEY_3_MAX` | 20 | 81 | `NORMAL_MODE_TOPIC_FAIL_RATE` | 100 |
| 35 | `MERCY_MONEY_HP_25` | 160 | 82 | `NORMAL_MODE_WANT_SUCCESS_ADD` | 0 |
| 36 | `MERCY_MONEY_HP_50` | 140 | 83 | `NORMAL_MODE_WANT_FAIL_SUBTRACT` | 0 |
| 37 | `MERCY_MONEY_HP_75` | 120 | 84 | `APOLOGY_SUCCESS_PROBABILITY` | 80 |
| 38 | `MERCY_MONEY_REPEAT_1` | 30 | 85 | `GOD_PARAM_WANT_MONEY_RATE_1` | 85 |
| 39 | `MERCY_MONEY_REPEAT_2` | 30 | 86 | `GOD_PARAM_WANT_MONEY_RATE_2` | 70 |
| 40 | `BEGLIFE_BATTLE_INTERVAL` | 3 | 87 | `BIBLE_DEVIL_WANT_MONEY_RATE` | 70 |
| 41 | `BEGLIFE_HP_RATE` | 25 | 88 | `QUIZ_PROBABILITY_SUBTRACT` | 2 |
| 42 | `BEGLIFE_BASE_RATE` | 10 | 89 | `QUIZ_PROBABILITY_MULTIPLY` | 3 |
| 43 | `BEGLIFE_MAX_RATE_STOCK_3` | 20 | 90 | `QUIZ_PROBABILITY_MAX` | 25 |
| 44 | `BEGLIFE_MAX_RATE` | 20 | 91 | `QUIZ_PROBABILITY_MIN` | 0 |
| 45 | `BEGLIFE_0_MOON_ADD` | 5 | 92 | `QUIZ_REROLL_RATE` | 70 |
| 46 | `BEGLIFE_1_MOON_ADD` | 5 | 93 | `UNIQUE_SKILL_MODIFY_SKILL_RATE` | 130 |
