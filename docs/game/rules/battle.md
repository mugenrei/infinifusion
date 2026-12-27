# The rules of battle

No function of the game gives these: they are inside its code. This page says what they are, how we know, and what a mod can change. [Negotiation](negotiation.md) has its own page.

How sure each rule is:

- **Checked in battles**: the formula was read in the game's code and its results compared with what the running game calculated.
- **Read in the code**: not compared with the game yet.

The checks ran on Windows in a Godborn game, level 150, difficulty Hard. The code is the same on Switch. "Level" is the fighter's level, "roll" a whole number from 0 to 99 the game draws; a chance of 40 means that a roll below 40 succeeds. Miracles are named as in [the list](../../ids/miracles.md).

## Damage

**Checked in battles**: about 480 attacks, physical, magic, level-based, draining and those that grow with the user's HP, every one equal to the point.

**1. The base.** S is the attacker's strength for a physical attack, magic for a magic one.

```text
L = level + 10                      up to level 150, then 160 + 0.1 × (level - 150)
A = L + S                           if S is not above L
A = 2 × L + ((S - L) + √(S - L)) / 2    if it is
D = A - the target's vitality
```

Between half of A and three quarters of A, D is the base. Vitality does less and less beyond that:

```text
D above 0.75 × A:   0.75 × A + ((D - 0.75 × A) + √(D - 0.75 × A)) / 3
D below 0.5 × A:    A - (0.5 × A + ((vitality - 0.5 × A) + √(vitality - 0.5 × A)) / 3)     at least 1
```

An attack that is repelled, or that a confused fighter turns on their own side, is measured against the attacker's own vitality.

**2. What it is multiplied with**, then rounded down, at least 1:

| Factor | Value |
| --- | --- |
| The skill's power | `power` ÷ 100 |
| Skill potential | (100 + [the potential's percent](#skill-potential)) ÷ 100 |
| Rank of the attacker's attack, -2 to +2 | 0.7, 0.8, 1, 1.2, 1.4 |
| Rank of the target's defence, +2 to -2 | 0.7, 0.8, 1, 1.2, 1.4 |
| Affinity | Its percent ÷ 100, the highest of the skill's elements. A critical hit adds 0.5. A guarding target takes 0.8, or 0.8 of its resistance, and no more from a weakness. A piercing attack counts resistance as 100 |
| Level | See below |
| Charge and similar | [`extra_effects`](../../assets/skills/SkillData.md#table-extra_effects) |
| Passive skills and Innate Skills | Their percent |
| Difficulty | Dealt by the player's side: Safety 10, Casual 1.2, Normal 1, Hard 0.7. Taken: 0.1, 0.8, 1, 1.3 |
| Attacks that grow with the user's HP | 1 + the share of HP the user has left, as with Beatdown and Power Punch |
| Several hits | The share of each hit |

**3. The end.** A shield takes its percent away (the counter `E_BTL_CNT_DAMAGE_CUT` 30 %, `E_BTL_CNT_DAMAGE_CUT_90` 90 %, both seen in the game), then a random part below a tenth of the damage and 0 to 3 are added. No hit is above 99,999. An attack that drains gives the user `hp_drain_rate` and `mp_drain_rate` percent of the damage; one that drains MP does its damage to MP. An enemy's own MP never change: its skills cost it nothing, and a drain takes and gives it none. How many HP a unit can have is another limit: [`smtvv.unit_cap`](../../UNIT-CAP-SERVICES.md).

**The level factor.** s is the sum of both levels, d the difference.

```text
k = 0 if s is below 30, else (s - 30) × 0.0012, at most 0.12     attacker higher
k = 0 if s is below 30, else (s - 30) × 0.001,  at most 0.10     attacker lower
attacker higher by more than 2:   1 + √(d ÷ attacker's level) × k × (d - 2)    at most 1.5
attacker lower by more than 2:    1 - √(d ÷ attacker's level) × k × (d - 2)    at least 0.5
```

It is 1 as soon as one enemy on the field cannot be recruited. That is why levels count for little against bosses.

**Level-based attacks** use A = 2 × (level + 10) and multiply the power with 0.01 + level × 0.0002.

## Hitting

**Checked in battles**: every attack of the battles above, and 56 pairs of levels.

```text
r = (3 × agility + luck + 20) of the attacker ÷ the same of the target
r below 1:   1 - (√((1 - r) × 100) ÷ 300 + (1 - r) ÷ 12)
else:        1 + (√((r - 1) × 100) + (r - 1) × 100) ÷ 150
```

times the skill's `accuracy` (255 always hits), and

- the attacker's level, only for the player's side and only if it is higher: 1 + 0.2 × ((a + 10) ÷ (b + 10) - 1) + 0.005 × (a - b), at most 1.2;
- difficulty: the player's side 1.5, 1.1, 1, 0.95; enemies 0.8, 0.9, 1, 1.1 (Safety, Casual, Normal, Hard);
- the ranks: the attacker's accuracy +2 to -2 gives 1.2, 1.1, 1, 0.9, 0.85; the target's evasion +2 to -2 gives 0.85, 0.9, 1, 1.1, 1.2.

Above 99 the chance hardly grows: 99 + (x - 99) ÷ 30, from 114 on 99.5 + (x - 114) ÷ 70, from 149 on 100. Mirage halves it.

## Critical hits

**Checked in battles.**

```text
((a + 10) ÷ (b + 10) + min((luck + 10) ÷ (target's luck + 10), 4)²) × 3 + the skill's critical_rate
```

a and b are the levels. Times the level factor (d = a - b: above 10: 1.25 + √(d - 10) ÷ 60 + (d - 10) ÷ 120; 1 to 10: 1 + 0.025 × d; else 1 - (√(-d) ÷ 60 + (-d) ÷ 120); between 0.5 and 1.5) and, for the player's side only, difficulty (1.5, 1.2, 1, 1). Against a fighter that resists or guards there are none.

An enemy's own bonus is `critical_bonus` in [`nkm_base`](../../assets/demons/NKMBaseTable.md); only Satan (10) and Matador (100) have one.

## Ailments

**Checked in battles**, but for the last line.

```text
ailment_chance × potential × f(luck ÷ target's luck) × affinity × passives × difficulty
f(r) = r between 0.5 and 1.5;  √r + 0.275 above;  0.5 - (√((0.5 - r) × 100) + (0.5 - r) × 100) × 0.005 below
```

At most 100. The potential is [the one for the skill](#skill-potential). Difficulty: on the player's side 0.05, 0.7, 1, 1.3; on enemies 2, 1.3, 1, 0.7. An enemy's skill on the whole party has 0.9 of the chance. Instant death also depends on the target's own percent, which is 0 for most bosses; difficulty there 0.01, 0.7, 1, 1.3 and 2, 1.2, 1, 0.7.

## Healing

**Checked in battles**: Dia, Diarama and Diarahan with potentials from -3 to +9, equal to the point. Passives are read in the code.

```text
(recovery_value + the target's maximum HP × recovery_rate %) × potential × recovery passives
```

A random part below a tenth of it and 0 to 3 are added, as with damage. More than +5 in [the potential for HP recovery](#skill-potential) changes nothing. A skill that heals fully skips all this.

The Miracle Magatsuhi Wellspring gives each ally 6 % of the maximum HP at the start of your turn while the Magatsuhi gauge is full (seen in the game: 60 of 999).

## Skill potential

**Read in the code and in the game's table; healing was checked in battles** from -3 to +9.

What the skill does counts this much more, and it costs this much less MP, in percent:

| Potential | +1 | +2 | +3 | +4 | +5 | +6 | +7 | +8 | +9 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Damage | 10 | 15 | 20 | 25 | 35 | 39 | 43 | 47 | 55 |
| Chance of an ailment | 10 | 15 | 20 | 25 | 35 | 40 | 45 | 50 | 60 |
| Healing | 10 | 15 | 20 | 25 | 40 | 40 | 40 | 40 | 40 |
| MP of attacks and ailment skills | 10 | 13 | 16 | 19 | 25 | 28 | 31 | 34 | 40 |
| MP of healing and support | 15 | 20 | 25 | 30 | 40 | 40 | 40 | 40 | 40 |

Below 0, damage, ailments and healing lose the same numbers. MP then cost this much more:

| Potential | -1 | -2 | -3 | -4 | -5 | -6 | -7 | -8 | -9 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| MP of attacks and ailment skills | 10 | 15 | 20 | 25 | 35 | 40 | 45 | 50 | 60 |
| MP of healing and support | 20 | 30 | 40 | 50 | 60 | 60 | 60 | 60 | 60 |

If two potentials can count for a skill, the higher one does. Level-based attacks have none.

The numbers are in [`potential_bonuses`](../../assets/skills/SkillData.md#table-potential_bonuses). This makes +1 worth 20 % more damage (not tried in the game):

```json
{ "smtvv.tbcr": [
    { "asset": "skill_data", "table": "potential_bonuses", "entry": 1, "set": { "plus_1": 20 } } ] }
```

## Press Turn icons

**Checked in the game**: 280 of 280 cases, 28 results from ten starting positions each.

| What happened | What it costs |
| --- | --- |
| An ordinary action, a debuff that fails, a talk that ends well | 1 icon, a blinking one first |
| A weakness or critical hit, passing, a summon | Half an icon: a solid one starts to blink; if all blink already, one goes |
| A miss, a blocked attack | 2 icons, blinking ones first |
| An attack that is drained or repelled, a failed flight, the end of the turn | All |

A skill can have a [special effect](../../assets/skills/SkillData.md#fields) that changes this: with 19 it costs nothing (no skill of the game has it, it works), with 38 it takes all, as Babylon Curse does.

A side starts its turn with one icon for each fighter; an enemy brings `turn_icons` of them (bosses 2 to 8). There are never more than 8. The Miracle Articulate Discourse makes a good talk cost half.

A mod can change what a side's next turn starts with (seen in the game): `BI_SetPressIconAddNum` adds icons and `BI_SetPressIconDel` halves them, for one turn. They are functions of [the battle](../classes/BPI_MainInterface.md).

`smtvv.battle_calc_statics.CalcPressIcon` does nothing in the retail game. The rule is `BI_CalcAndApplyPressIcon` of `BattleMain`.

## Who goes first

**Checked in the game**: 2,500 rolls against five groups of enemies, all within what chance allows (rule 42 %, seen 39.6; rule 52 %, seen 51.2 to 54.6).

```text
strength = (agility + level) ÷ 2 + 0.2 × luck + 10
chance = your strength ÷ the enemy's × level factor × 60 × difficulty      between 25 and 100
```

It counts the first fighter of each side. The level factor is (a + 10) ÷ (b + 10) + 0.025 × (a - b) if you are higher, else (a + 10) ÷ (b + 10) - 0.05 × (b - a), and at most 2. Difficulty: 2, 1.2, 1, 0.7.

Three things decide it without a roll: the encounter's own setting, who touched whom on the map (hit a demon with your sword and you go first; let it run into you from behind and it does; with the Miracle Panoptes the roll decides then), and an event.

## Escaping

**Checked in the game**: 416 of 416 questions. The chance is in `BI_GetEscapeRate` of `BattleMain`.

```text
(50 × ((agility + luck ÷ 2 + 10) of your side ÷ the same of theirs) + 10 for each attempt before) × difficulty × level factor
```

Averages of each side; between 1 and 100. Difficulty: 5, 1.5, 1, 0.5. The level factor is 1, or if you are higher min((a + 10) ÷ (b + 10) + 0.025 × (a - b), 2).

## What a battle gives

### Experience

**Checked in the game** against the result screen: 31,145 for each of eight demons.

For each fighter, the sum over the defeated enemies of the enemy's experience × the percent below, × the fighter's share × passives × the bonus for battles in a row.

| Enemy's level - own level | -10 | -9 | -8 | -7 | -6 | -5 | -4 | -3 | -2 | -1 | 0 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Percent | 38 | 40 | 42 | 44 | 47 | 50 | 57 | 66 | 76 | 87 | 100 |

| Enemy's level - own level | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Percent | 115 | 132 | 152 | 175 | 201 | 213 | 225 | 238 | 252 | 266 |

Fighting: 100 %. In the stock: 25 %, with the Miracle Demonic Discipline 50 %. Passives that raise experience count only while the demon's level is below the protagonist's. What the experience brings is in [the rules of a level-up](level-up.md).

### Macca and items

**Checked in the game**: Macca of seven kinds of enemies; items in 21 tests of 100 rolls. The rest is read in the code.

Macca is the enemy's own. Each of its three items is rolled for itself: if the item's event flag is set (or it has none), it drops with its chance × the bonus for battles in a row (below), and in a Godborn game × `item_drop_rate` (200 %) unless Challenge Mode is on. You get nothing of an item you already carry the most of. The Magatsuhi skill Omagatoki: Bounty adds 100 to every chance for its turn. In Boss Rush no enemy drops anything.

An enemy also fills the Magatsuhi gauge by 10 in half of the cases.

Battles in a row raise all of it. The result screen multiplies the sum of all the battles with the number for the last one; the chance of an item uses the number of the battle in which the enemy falls:

| Battles in a row | 1 | 2 | 3 | 4 | 5 |
| --- | --- | --- | --- | --- | --- |
| Experience, chance of items | 1 | 1.5 | 2 | 2.5 | 3 |
| Macca | 1 | 3 | 4 | 5 | 6 |

Checked in the game with five battles in a row: 12,384 Macca became 74,304.

### Another battle at once

**Read in the code and the map's Blueprints; the battles in a row were seen in the game.** When the last enemy falls, demons that had noticed you nearby may join in, up to four times in a row:

```text
(base + 10 for each demon close by + 2 for each turn, at most 20 + 40 under Riberama - 20 unless you struck the demon on the map)
  × (100 - 22 for each battle that already followed) %
```

The base belongs to [the group of demons on the map](map-demons.md) (`m_ChainEncountRate`). Each battle in a row [raises what you get](#macca-and-items). Battles of the story have what follows in their data instead. The numbers 40 and 22 are the table `/Game/Blueprints/Battle/FrameWork/Actors/FRenzokuEncountCalcDataTable`.

A mod can decide it (seen in the game). `CheckRenzokuEncount` gives the number of the encounter that follows, or -1 for none. [`GetEncountData`](../encount_data.md#getencountdata) shows which enemies a number stands for; 1225 is a group of Ara Mitama:

```lua
local battle = unreal.class("/Script/Project.BattleMainWorkBase")

battle.CheckRenzokuEncount.on("post", function(call)
    if unreal.object.get(call.self, "m_EncCnt") == 0 then
        call.ReturnValue = 1225
    end
end)
```

`m_EncCnt` counts the battles that already followed, so this adds one battle to every fight. With -1 nothing follows.

### Magatsuhi demons

The enemies in a cloud of Magatsuhi are their own kind with these rates:

| HP | Stats | Experience | Macca | Items |
| ---: | ---: | ---: | ---: | ---: |
| 250 % | 130 % | 500 % | 1,000 % | 2,500 % |

Their first item is not the one of their record but the incense for their best stat, 1 to 1 + (level + 50) ÷ 30 of them. To compare, Vitality and Luck count 1.05 times, Strength and Magic 0.9 times.

Who is one is drawn as you run into a demon in such a cloud. That demon is one for sure, and each of the others who join the battle is with 5 %. In 5 of 991 battles all of them are. Mitama are left out, and so are the battles of the story (`SetMagatsuhiDevils`, read in the code).

The rates are a data table: `/Game/Blueprints/Battle/FrameWork/Actors/FMagatsuhiDevilParamRateTable`.

### Change it

How much a battle gives in all is set on the battle itself. Twice the experience and three times the Macca (seen in the game with 3 and 5):

```lua
local battle = unreal.class("/Game/Blueprints/Battle/FrameWork/Actors/BattleMain.BattleMain_C")

battle.BP_StepFuncSetReady.on("pre", function(call)
    local results = unreal.object.get(call.self, "BattleResult")
    unreal.object.call(results, "SetExpRate", 2)
    unreal.object.call(results, "SetMakkaRate", 3)
end)
```

The numbers of each enemy are data: `exp`, `macca` and `item_drops` of table `enemy`, table `enemy_levels` and table `godborn` in [`nkm_base`](../../assets/demons/NKMBaseTable.md). Every enemy of a Godborn game drops its items:

```json
{ "smtvv.tbcr": [
    { "asset": "nkm_base", "table": "godborn", "entry": 0, "set": { "item_drop_rate": 10000 } } ] }
```

## The moments of a battle

**Checked in the game**, on Windows. Infinifusion tells a script each moment of a battle: [`smtvv.battle`](../../REFERENCE.md#battles)
has `start`, `turn`, `unit_turn`, `enemy_ai`, `action`, `hit`, `fall`, `place` and `finish`, with who acts, what they chose and what it did. Every enemy that
falls gives the Nahobino some MP back:

```lua
smtvv.battle.fall.on(function(fall)
    if fall.unit.side ~= "E_BTL_SIDE_ENEMY" then return end
    local hero = smtvv.unit.get("E_PLAYER_NAHOBINO")
    local battle = unreal.object.get(unreal.gameplay_statics.GetGameInstance(), "m_BattleMain")
    local party = unreal.object.get(battle, "BattlePartySystem")
    unreal.object.call(party, "SetHPMP", hero.place, math.min(hero.max_mp, hero.mp + 20), false)
end)
```

**What the game itself runs**, for what the moments do not have. A battle goes from step to step, and each step has a function of the
Blueprint `BattleMain` that runs once as it begins:

| Step | Function of `BattleMain` | |
| --- | --- | --- |
| The battle begins | `SetStepStartEventFunc` | `m_NowActorPartyIndex` is still -1 |
| A side's turn begins | `SetStepTurnStartEventFunc` | `m_NowActorPartyIndex` is still who acted last |
| Somebody is about to act | `SetStepActionPreFunc` | The game puts their action in the queue here. It runs again after every extra action |
| An action begins | `SetStepActionFunc` | |
| An action is over | `SetStepActionAfterFunc` | Also after an extra action |
| A side's turn ends | `SetStepTurnEndEventFunc`, `SetStepTurnEndFunc` | |
| The battle is won | `SetStepResultFunc` | |

Who acts is `m_NowActorPartyIndex` of `BattlePartySystem`.

**One action** is an actor of the Blueprint `BattleCharAction`. All its hits are worked out in one call, `SetSkillFuncNew`: in `pre` everybody has the HP from before, in `post` the damage is done. The scene comes afterwards and only shows it.

For the skill itself and what a hit does beside its damage, look at [its record](../../assets/skills/SkillData.md) first: that needs no script.

### An extra action

`smtvv.battle.act` lets any fighter do a whole action, with its scene and its cost, that takes no turn and no Press Turn icon. The first demon strikes with Zio (31) at whoever the Nahobino hits at a weakness:

```lua
smtvv.battle.action.on("post", function(action)
    if action.unit.place ~= 0 or action.ordered_by then return end
    local demon = smtvv.unit.get { place = 1 }
    for _, hit in ipairs(action.results) do
        if demon and hit.weak and not hit.fell then
            smtvv.battle.act { unit = demon, skill = 31, targets = hit }
        end
    end
end)
```

At the beginning of its turn the enemies' first fighter heals its side, before the turn's own action (100 is Media):

```lua
smtvv.battle.turn.on("pre", function(turn)
    if turn.side ~= "E_BTL_SIDE_ENEMY" then return end
    for _, unit in ipairs(turn.units) do
        if unit.side == turn.side then return smtvv.battle.act { unit = unit, skill = 100 } end
    end
end)
```

- **Ask `ordered_by`** before you answer an action with another one, or one extra action brings the next, without end.
- What it takes, when it happens and what is refused: [the reference](../../REFERENCE.md#battles).
- For a skill that always brings another one, [`follow_up_skill`](../../assets/skills/SkillData.md#a-skill-that-follows) needs no script.

### Only for one action, a turn, a battle

[`smtvv.unit`](../../REFERENCE.md#smtvvunit) changes a fighter's affinities and counters for as long as you say and gives back what was there, also when the script stops. The Nahobino's fire skills pierce:

```lua
smtvv.battle.action.on("pre", function(action)
    if action.unit.place ~= 0 or not action.skill then return end
    if smtvv.skill_data.GetSkillBaseData(action.skill).m_AtkAttr[1] ~= 1 then return end
    smtvv.unit { unit = action.unit, set = { counters = { E_BTL_CNT_KANTUU = 1 } }, lasts = "action" }
end)
```

An enemy that resists took 80 before and 161 with it; one that blocks took nothing before and 171 with it.

- An ailment can stop an action, and then it has no `"post"`. A change with `lasts = "action"` ends there too.
- For what `smtvv.unit` has no field for, set it in `"pre"` with the game's functions and take it back in `"post"` and in `unit_turn` `"post"`.

### The numbers of a hit

**Checked in the game**, on Windows and on the Switch. Every hit asks [`smtvv.battle.hit`](../../REFERENCE.md#the-numbers-of-a-hit) twice: before the game draws, and when it is worked out. The game shows the number a mod sets, and whoever has no HP left falls. Every hit does 20 % more, for both sides:

```lua
smtvv.battle.hit.on("post", function(hit) hit.damage = hit.damage * 1.2 end)
```

The Nahobino's physical attacks always hit and are critical more often:

```lua
smtvv.battle.hit.on("pre", function(hit)
    if hit.unit.place ~= 0 or hit.element ~= "physical" then return end
    hit.accuracy = 255
    hit.critical_rate = hit.critical_rate + 30
end)
```

A shield takes the first 500 HP that the first demon would lose in a battle:

```lua
local shield = {}                                -- HP it still takes, by place.
smtvv.battle.start.on(function() shield = { [1] = 500 } end)

smtvv.battle.hit.on("post", function(hit)
    local left = shield[hit.target.place] or 0
    local taken = math.min(left, hit.damage)
    shield[hit.target.place] = left - taken
    hit.damage = hit.damage - taken
end)
```

| You want | Write |
| --- | --- |
| Nobody falls by this hit | `hit.damage = math.min(hit.damage, hit.hp - 1)` |
| Twice the healing | `hit.healing = hit.healing * 2` |
| Attacks heal | `if hit.damage > 0 then hit.healing = hit.damage end` |
| Healing hurts | `if hit.healing > 0 and hit.result == "E_BTL_REFLECT_RES_HIT" then hit.damage = hit.healing end` |
| Attacks also take MP | `if hit.damage > 0 then hit.mp_damage = 20 end` |
| Only what comes back at its sender | `if hit.reflected then ... end` |
| Always critical, a physical attack | `hit.critical_rate = 255` in `"pre"` |
| Never critical | `hit.critical_rate = -1000` in `"pre"` |

- **What a critical hit needs**: `critical_rate` is one part of [the formula](#critical-hits). Level and luck add to it, and the level factor comes after it, so 0 is not never and 100 is not always. Counted with 50: 98 of 160 for a fighter of its target's level, 75 of 320 for demons far below it, all 80 for one 92 levels above; the formula says 58, 25 and 100 %. With 255 all are, with -1000 none, whatever the levels. Some never depend on it: under Omagatoki: Critical every hit is one.
- **An ailment** on an enemy with a neutral affinity: with an `ailment_chance` of 0 it never came in 7 tries, with 255 in all 7.
- Poison and what other ailments take is not a hit; for that use `SetHPMP` in a [moment](#the-moments-of-a-battle).

### Losing a turn

Somebody who is asleep when their turn comes is passed over, the player's own fighters without their menu. To make somebody lose exactly one turn, put them to sleep when it begins and wake them when it ends:

```lua
local party, skipped
smtvv.battle.start.on(function()
    local battle = unreal.object.get(unreal.gameplay_statics.GetGameInstance(), "m_BattleMain")
    party = unreal.object.get(battle, "BattlePartySystem")
    skipped = nil
end)

smtvv.battle.unit_turn.on("pre", function(turn)
    if turn.unit.ailments.sleep or not loses_turn(turn.unit) then return end    -- Your rule.
    skipped = turn.unit.place
    unreal.object.call(party, "SetBadStatusOne", skipped, "E_BAD_STATUS_SLEEP", true)
end)
smtvv.battle.unit_turn.on("post", function()
    if skipped then unreal.object.call(party, "SetBadStatusOne", skipped, "E_BAD_STATUS_SLEEP", false) end
    skipped = nil
end)
```

### An affinity during a battle

**Checked in the game**, on Windows and on the Switch. `smtvv.unit { unit = enemy, set = { affinities = { electric = 0 } }, lasts = "turn" }` makes an enemy block electricity until the turn is over. The same Zio against one that is weak to it: 508 as it is; 0 at 0 (blocked); at 999 it came back and did 356 to the one who cast it; at 1000 it healed 416; with `E_BTL_CNT_KANTUU` the attacker did 430 through the block.

- **A hit goes by two things**: the number, and a mark for "blocks", "repels" or "drains" beside it (`m_PassiveBlock` and its two neighbours of [`BtlParty`](../structs.md#btlparty)). `smtvv.unit` sets both. The game's `DebugSetAishou(place, element, percent)` sets only the number, and 0, 999 and 1000 do nothing without the mark.
- What the player is shown follows.
- A blocked hit has the damage 0, one that missed -1.

### How long a raised value lasts

**Checked in the game.** Beside each raised or lowered value stands how many turns it has left: `E_BTL_CNT_BATK` and `E_BTL_CNT_BATK_COUNT`, and so for `MATK`, `ESC`, `DEF` and `HIT`. A skill sets it to 3. `UpdateAid` takes one away at the end of a turn, and whoever has none left loses the value. So a value set alone is gone after the turn.

## The level of an enemy

**Checked in the game**: 19 of 19 kinds, HP, MP and all five stats.

Outside a Godborn game an enemy has the values of its record in table `enemy`. In a Godborn game its level becomes `lowest_level` + (`highest_level` - `lowest_level`) × own level ÷ 100, which is 150 for all with the game's numbers. In Challenge Mode it is 200, 300 and so on, at most 999.

HP, stats, experience and Macca then keep their share of what a level is worth: own value × `enemy_levels` at the new level ÷ `enemy_levels` at the own level. Stats stop at 999, MP stay. Enemies that can be recruited use the first half of that table, all others the second.

## What an enemy does

**Checked in the game**: orders given from Lua, 14 of 14 carried out.

Every enemy has an AI number (`ai` in table `enemy` of [`nkm_base`](../../assets/demons/NKMBaseTable.md)). For AI 55 the Blueprint `BtlAI_e055` decides, for AI 17 `BtlAI_e017`, and so on. 474 kinds of common demons share AI 55; most others belong to one boss. Each time the enemy's turn comes, the game calls the Blueprint's `Seq_Nomal` (the makers' spelling), which looks at the battle and then gives an order through `BattleMain`'s `BattleAICommand`.

### An AI of your own

A mod lets the game decide and then says what it wants different, at [`smtvv.battle.enemy_ai`](../../REFERENCE.md#what-an-enemy-does). Common demons cast Maziodyne:

```lua
smtvv.battle.enemy_ai.on(function(ai) ai.skill = 41 end)
```

A boss with three phases. It strikes everybody; at 70 % of its HP it calls two others, once, and then goes for whoever its skill hurts most; at 40 % it lets one action pass and finishes the wounded:

```lua
local memory = {}
smtvv.battle.start.on(function() memory = {} end)

smtvv.battle.enemy_ai.on(function(ai)
    if ai.unit.demon ~= 118 then return end             -- The others think as before.
    local share = ai.unit.hp / ai.unit.max_hp
    if share > 0.7 then
        ai.skill = 41                                   -- Maziodyne
    elseif share > 0.4 then
        if not memory.called then
            memory.called = true
            ai.summon = { 31, 59 }
        else
            ai.skill = 222                              -- Raging Hellfire, another demon's own skill.
            ai.targets = "E_BTL_AI_TAR_WEAK"
        end
    elseif not memory.waited then
        memory.waited = true
        ai.command = "E_BTL_COMM_WAIT"
    elseif math.random() < 0.8 then                     -- Else what the game decided.
        ai.skill = 845                                  -- Formless Arrows
        ai.targets = { aim = "E_BTL_AI_TAR_HPRATE", value = 50 }
    end
end)
```

What an AI often asks, and where it is here:

| Question | |
| --- | --- |
| Its HP, its first action, an ailment it has | `ai.unit.hp / ai.unit.max_hp`, `ai.unit.actions == 0`, `ai.unit.ailments.poison` |
| How many icons and enemies are left, which turn it is | `ai.icons.solid`, `ai.units`, `ai.turn` |
| Somebody of the party has an ailment, or a shield against it | `ai.units`, each with `side`, `ailments`, `affinities` |
| What it is about to do | `ai.command`, `ai.skill`, `ai.targets` |
| What was used in this battle | Note it in `smtvv.battle.action.on("post", fn)`: `memory[action.skill] = action.turn` |

Which skills a common demon draws from is data: `skills` in table `enemy`. No script is needed for that.

### The game's own words

Some orders and questions of `BattleAICommand` (it has about 170):

| Name | What it does |
| --- | --- |
| `BI_ActSkill(id)`, `BI_ActAttack()` | Use a skill, or attack |
| `BI_ActSummon(id, id, id, id, skill)` | Call other demons, with the skill it is shown as |
| `BI_TarAI()`, `BI_TarHero()`, `BI_TarHPMin()`, `BI_TarID(id)` | Aim: let the game choose, the protagonist, the one with the fewest HP, one demon |
| `BI_ChkMyHPPerc(percent)`, `BI_ChkPLBst(ailment)` | Ask about its own HP, or an ailment in the party |
| `BI_GetPress()` | How many icons are left |
| `BI_SetTempValue`, `BI_GetTempValue`, `BI_TempFlagOn`, `BI_TempFlagCheck` | Remember something until the end of the battle |

All are in [the list of the battle's Blueprint classes](../blueprints/Battle-FrameWork.md).

### How a common demon decides

**Read in the Blueprint, and checked in the game**: demons with chosen skills were asked 300 times each in 24 situations, and drew as below.

AI 55 goes through this list from the top. The first line that applies and wins its draw decides; if none does, the demon attacks.

| | When | Chance |
| --- | --- | --- |
| 1 | It is charged, and has an attack the charge is for | Always |
| 2 | Its side has at most one icon left, and it has a skill that charges somebody | 80 %; 50 % if its side used that skill this turn or the last |
| 3 | It is a Magatsuhi demon that has none of these effects on it, and its side did not use Magatsuhi Harvest in the last 5 turns | See below |
| 4 | It has a support skill that helps somebody, and more than 40 % of its HP | 80 %, in its first action 50 % |
| 5 | It has a healing skill its side did not use in the last 2 turns, and somebody has 80 % of their HP or less | Always, for the one who needs it most |
| 6 | It has a skill that only brings an ailment, and somebody lacks the ailment | 80 % for one target, 50 % for all; 30 less if somebody has it already |
| 7 | It has an attack on all, and did not use one in its last action | 50 %; 30 less if the enemies went first |
| 8 | It has an attack on one | 70 %; 30 less if the enemies went first |

In lines 4 and 6 to 8, 30 are taken off if its side used the skill this turn, and in lines 4 and 6 another 30 if the demon itself used it in its last action. Of several skills of a kind it draws one, and leaves out those its side just used.

For line 3 at most one icon may be left. The chance goes by the icons its side had when the turn began: none with 0 or 1, 40 % with 2, 50 % with 3, 60 % with more. If the enemies went first it is 60 % with 2 or more.

**The aim** (`BI_TarAI`), checked with 400 draws for each number of targets:

- Somebody who provokes is taken with 100 % at full HP, falling to 50 % with none left.
- Else, of two targets, the one with more HP is taken with 60 %, the other with 40 %.
- Of more than two: the one with the most HP 35 %, the second 35 %, the third 30 %. The others are left alone.
- An attack on one first tries for a weakness: if somebody is weak to it, 30 % go to them. The same holds for a skill that gains from an ailment.

## Not checked, or not found

- Recovery passives: read in the code, not compared.
- What the mood of a demon at the start of a battle depends on beyond the moon.
- The formulas for damage, hitting and critical hits stay the game's. What goes into them and what comes out can be changed: [the numbers of a hit](#the-numbers-of-a-hit).
