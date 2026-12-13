# Skill IDs

Here are all the skill IDs with the names the game shows. I read them from the game data, so they match the retail build.

Search with Ctrl+F for a name or an ID. Mods refer to a skill by its number (`skills`, `skills_801`, learned skills in `nkm_base`), and the English name comes from `SkillName`, whose label is `SKILL_NAME_SKILL_ID_NNN` for skill NNN.

## Where each range lives

| IDs | `skill_data` table | Notes |
| --- | --- | --- |
| 1-400 | `skills` | Active skills and some leftovers. 369 have a name. |
| 401-800 | not in a named table | Passive (auto) skills, in SkillData table 1 (108-byte records). Only the name and description are listed, I did not decode the other fields. 263 have a name. |
| 801-950 | `skills_801` | Enemy and boss skills. 133 have a name. |

`SkillName` and `SkillHelpMess` have 950 entries, so a skill above 950 has no text slot yet. The unused gaps (names the game marks `NOT USED`) are at the bottom.

## How to read the columns

- Element is the skill icon code (SkillData byte at offset 60). 0-7 are the damage elements, 8-11 are the other categories. [Element codes](elements.md).
- Type is `skill_type`, MP is `mp_cost`, both as stored in SkillData. The Type names come from the game's own `E_SKILL_TYPE` order.
- Target is `target`. 0-6 use the game's `SkillTarget` text. 7 and 8 have no text in `SkillTarget`, so I print the enum name.
- Description is `SkillHelpMess` with the tags filled in from the skill's own data: `<skill_tgt>` is the target, `<skill_elm 0>` the element, `<skill_minhit>` / `<skill_maxhit>` the hit counts and `<skill_bst N>` the ailments (the game builds the text the same way at run time).

## Skills 1-400 (`skills`)

| ID | Name | Element | Type | MP | Target | Description |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | Agi | Fire | Magic attack | 10 | 1 foe | Weak Fire attack to 1 foe. |
| 3 | Agilao | Fire | Magic attack | 20 | 1 foe | Medium Fire attack to 1 foe. |
| 5 | Agidyne | Fire | Magic attack | 35 | 1 foe | Heavy Fire attack to 1 foe. |
| 7 | Agibarion | Fire | Magic attack | 50 | 1 foe | Severe Fire attack to 1 foe. |
| 8 | Trisagion | Fire | Magic attack | 65 | 1 foe | Heavy Fire attack to 1 foe. Ignores affinity resistance and Pierces through. |
| 9 | Maragi | Fire | Magic attack | 15 | all foes | Weak Fire attack to all foes. |
| 10 | Maragion | Fire | Magic attack | 30 | all foes | Medium Fire attack to all foes. |
| 11 | Maragidyne | Fire | Magic attack | 50 | all foes | Heavy Fire attack to all foes. |
| 12 | Maragibarion | Fire | Magic attack | 75 | all foes | Severe Fire attack to all foes. |
| 13 | Ragnarok | Fire | Magic attack | 60 | random foes | 2~5 medium Fire attacks to random foes. |
| 14 | Fire Breath | Fire | Magic attack | 25 | random foes | 2~5 weak Fire attacks to random foes. |
| 16 | Bufu | Ice | Magic attack | 10 | 1 foe | Weak Ice attack to 1 foe. |
| 18 | Bufula | Ice | Magic attack | 20 | 1 foe | Medium Ice attack to 1 foe. |
| 20 | Bufudyne | Ice | Magic attack | 35 | 1 foe | Heavy Ice attack to 1 foe. |
| 22 | Bufubarion | Ice | Magic attack | 50 | 1 foe | Severe Ice attack to 1 foe. |
| 23 | Ice Age | Ice | Magic attack | 65 | 1 foe | Heavy Ice attack to 1 foe. Ignores affinity resistance and Pierces through. |
| 24 | Mabufu | Ice | Magic attack | 15 | all foes | Weak Ice attack to all foes. |
| 25 | Mabufula | Ice | Magic attack | 30 | all foes | Medium Ice attack to all foes. |
| 26 | Mabufudyne | Ice | Magic attack | 50 | all foes | Heavy Ice attack to all foes. |
| 27 | Mabufubarion | Ice | Magic attack | 75 | all foes | Severe Ice attack to all foes. |
| 28 | Glacial Blast | Ice | Magic attack | 60 | random foes | 2~5 medium Ice attacks to random foes. |
| 29 | Ice Breath | Ice | Magic attack | 25 | random foes | 2~5 weak Ice attacks to random foes. |
| 31 | Zio | Electric | Magic attack | 10 | 1 foe | Weak Electric attack to 1 foe. |
| 33 | Zionga | Electric | Magic attack | 20 | 1 foe | Medium Electric attack to 1 foe. |
| 35 | Ziodyne | Electric | Magic attack | 35 | 1 foe | Heavy Electric attack to 1 foe. |
| 37 | Ziobarion | Electric | Magic attack | 50 | 1 foe | Severe Electric attack to 1 foe. |
| 38 | Narukami | Electric | Magic attack | 65 | 1 foe | Heavy Electric attack to 1 foe. Ignores affinity resistance and Pierces through. |
| 39 | Mazio | Electric | Magic attack | 15 | all foes | Weak Electric attack to all foes. |
| 40 | Mazionga | Electric | Magic attack | 30 | all foes | Medium Electric attack to all foes. |
| 41 | Maziodyne | Electric | Magic attack | 50 | all foes | Heavy Electric attack to all foes. |
| 42 | Maziobarion | Electric | Magic attack | 75 | all foes | Severe Electric attack to all foes. |
| 43 | Thunder Reign | Electric | Magic attack | 60 | random foes | 2~5 medium Electric attacks to random foes. |
| 44 | Shockbound | Electric | Magic attack | 25 | random foes | 2~5 weak Electric attacks to random foes. |
| 46 | Zan | Force | Magic attack | 10 | 1 foe | Weak Force attack to 1 foe. |
| 48 | Zanma | Force | Magic attack | 20 | 1 foe | Medium Force attack to 1 foe. |
| 50 | Zandyne | Force | Magic attack | 35 | 1 foe | Heavy Force attack to 1 foe. |
| 52 | Zanbarion | Force | Magic attack | 50 | 1 foe | Severe Force attack to 1 foe. |
| 53 | Killing Wind | Force | Magic attack | 65 | 1 foe | Heavy Force attack to 1 foe. Ignores affinity resistance and Pierces through. |
| 54 | Mazan | Force | Magic attack | 15 | all foes | Weak Force attack to all foes. |
| 55 | Mazanma | Force | Magic attack | 30 | all foes | Medium Force attack to all foes. |
| 56 | Mazandyne | Force | Magic attack | 50 | all foes | Heavy Force attack to all foes. |
| 57 | Mazanbarion | Force | Magic attack | 75 | all foes | Severe Force attack to all foes. |
| 58 | Floral Gust | Force | Magic attack | 60 | random foes | 2~5 medium Force attacks to random foes. |
| 59 | Wind Breath | Force | Magic attack | 25 | random foes | 2~5 weak Force attacks to random foes. |
| 60 | Omagatoki: Critical | Support | Support | 0 | all allies | All attacks, including Magic attacks, will become Critical hits for all allies for 1 turn. |
| 61 | Mudo | Dark | Magic attack | 15 | 1 foe | Weak Dark attack to 1 foe. Chance of instakill when striking weakness. |
| 62 | Mudoon | Dark | Magic attack | 25 | 1 foe | Heavy Dark attack to 1 foe. Chance of instakill when striking weakness. |
| 63 | Mudobarion | Dark | Magic attack | 55 | 1 foe | Severe Dark attack to 1 foe. Chance of instakill when striking weakness. |
| 64 | Mamudo | Dark | Magic attack | 25 | all foes | Weak Dark attack to all foes. Chance of instakill when striking weakness. |
| 65 | Mamudoon | Dark | Magic attack | 40 | all foes | Heavy Dark attack to all foes. Chance of instakill when striking weakness. |
| 66 | Mamudobarion | Dark | Magic attack | 80 | all foes | Severe Dark attack to all foes. Chance of instakill when striking weakness. |
| 67 | Hama | Light | Magic attack | 15 | 1 foe | Weak Light attack to 1 foe. Chance of instakill when striking weakness. |
| 68 | Hamaon | Light | Magic attack | 25 | 1 foe | Heavy Light attack to 1 foe. Chance of instakill when striking weakness. |
| 69 | Hamabarion | Light | Magic attack | 55 | 1 foe | Severe Light attack to 1 foe. Chance of instakill when striking weakness. |
| 70 | Mahama | Light | Magic attack | 25 | all foes | Weak Light attack to all foes. Chance of instakill when striking weakness. |
| 71 | Mahamaon | Light | Magic attack | 40 | all foes | Heavy Light attack to all foes. Chance of instakill when striking weakness. |
| 72 | Mahamabarion | Light | Magic attack | 80 | all foes | Severe Light attack to all foes. Chance of instakill when striking weakness. |
| 73 | Megido | Almighty | Magic attack | 40 | all foes | Medium Almighty attack to all foes. |
| 74 | Megidola | Almighty | Magic attack | 70 | all foes | Heavy Almighty attack to all foes. |
| 75 | Megidolaon | Almighty | Magic attack | 120 | all foes | Severe Almighty attack to all foes. |
| 76 | Big Bang | Almighty | Extra attack | 0 | all foes | Severe level-based Almighty attack to all foes. |
| 77 | Freikugel | Almighty | Physical attack | 60 | 1 foe | Severe Strength-based Almighty attack to 1 foe. High chance of landing Critical hits. |
| 78 | Freikugel EX | Almighty | Extra attack | 0 | 1 foe | Severe level-based Almighty attack to 1 foe. |
| 79 | Life Drain | Almighty | Magic attack | 10 | 1 foe | Weak Almighty HP drain attack to 1 foe. |
| 80 | Spirit Drain | Almighty | Magic attack | 5 | 1 foe | Weak Almighty MP drain attack to 1 foe. |
| 81 | Energy Drain | Almighty | Magic attack | 15 | 1 foe | Weak Almighty HP/MP drain attack to 1 foe. |
| 82 | Slumber Vortex | Ailment | Ailment attack | 35 | all foes | Chance of inflicting Sleep and Mirage to all foes. |
| 83 | Dormina | Ailment | Ailment attack | 10 | 1 foe | Chance of inflicting Sleep to 1 foe. |
| 84 | Lullaby | Ailment | Ailment attack | 25 | all foes | Chance of inflicting Sleep to all foes. |
| 85 | Poisma | Ailment | Ailment attack | 10 | 1 foe | Chance of inflicting Poison to 1 foe. |
| 86 | Toxic Cloud | Ailment | Ailment attack | 25 | all foes | Chance of inflicting Poison to all foes. |
| 87 | Soul Drain | Almighty | Extra attack | 0 | 1 foe | Heavy level-based Almighty HP/MP drain attack to 1 foe. |
| 88 | Lightning Pulse | Electric | Magic attack | 25 | all foes |  |
| 89 | Pulinpa | Ailment | Ailment attack | 10 | 1 foe | Chance of inflicting Confusion to 1 foe. |
| 90 | Tentarafoo | Ailment | Ailment attack | 25 | all foes | Chance of inflicting Confusion to all foes. |
| 91 | Marin Karin | Ailment | Ailment attack | 10 | 1 foe | Chance of inflicting Charm to 1 foe. |
| 92 | Sexy Dance | Ailment | Ailment attack | 25 | all foes | Chance of inflicting Charm to all foes. |
| 93 | Makajama | Ailment | Ailment attack | 10 | 1 foe | Chance of inflicting Seal to 1 foe. |
| 94 | Makajamaon | Ailment | Ailment attack | 25 | all foes | Chance of inflicting Seal to all foes. |
| 95 | Dustoma | Ailment | Ailment attack | 10 | 1 foe | Chance of inflicting Mirage to 1 foe. |
| 96 | Fogna | Ailment | Ailment attack | 25 | all foes | Chance of inflicting Mirage to all foes. |
| 97 | Dia | Healing | Recovery | 8 | 1 ally | Slight HP recovery to 1 ally. |
| 98 | Diarama | Healing | Recovery | 15 | 1 ally | Moderate HP recovery to 1 ally. |
| 99 | Diarahan | Healing | Recovery | 35 | 1 ally | Full HP recovery to 1 ally. |
| 100 | Media | Healing | Recovery | 30 | all allies | Slight HP recovery to all allies. |
| 101 | Mediarama | Healing | Recovery | 60 | all allies | Moderate HP recovery to all allies. |
| 102 | Mediarahan | Healing | Recovery | 150 | all allies | Full HP recovery to all allies. |
| 103 | Dia | Healing | Recovery | 8 | 1 ally | Slight HP recovery to 1 ally. |
| 104 | Diarama | Healing | Recovery | 15 | 1 ally | Moderate HP recovery to 1 ally. |
| 105 | Media | Healing | Recovery | 30 | all allies | Slight HP recovery to all allies. |
| 106 | Mediarama | Healing | Recovery | 60 | all allies | Moderate HP recovery to all allies. |
| 107 | Patra | Healing | Recovery | 8 | 1 ally | Cures status ailments for 1 ally. |
| 108 | Me Patra | Healing | Recovery | 30 | all allies | Cures status ailments for all allies. |
| 109 | Twilight Wave | Physical | Physical attack | 0 | all foes | Heavy Physical attack to all foes. Chance of inflicting Sleep. |
| 110 | Eternal Prayer | Healing | Recovery | 0 | SELF_SIDE_CMP_ALL | Full HP recovery, and recovery from ailments and incapacitation for all allies (stock included). |
| 111 | Sea of Stars | Healing | Recovery | 0 | all allies | Moderate MP recovery to all allies. |
| 112 | Waters of Youth | Healing | Recovery | 0 | self | Full HP and MP recovery to self. |
| 113 | Accursed Poison | Ailment | Ailment attack | 0 | all foes | High chance of inflicting an ailment to all foes and lowers all stats by 1 rank for 3 turns. |
| 114 | Rasetsu Feast | Support | Support | 0 | all foes | Lowers all stats to the minimum for all foes for 3 turns. |
| 115 | Recarm | Healing | Recovery | 20 | SELF_SIDE_CMP_ONE | Revive one ally with half HP. |
| 116 | Samarecarm | Healing | Recovery | 60 | SELF_SIDE_CMP_ONE | Revive one ally with full HP. |
| 117 | Heavenly Counter | Dark | Magic attack | 0 | 1 foe |  |
| 118 | Tarukaja | Support | Support | 8 | 1 ally | Raises Attack of 1 ally by 1 rank for 3 turns. |
| 119 | Matarukaja | Support | Support | 30 | all allies | Raises Attack of all allies by 1 rank for for 3 turns. |
| 120 | Fairy Banquet | Support | Support | 0 | all allies | Raises all stats of all allies to the max for 3 turns. |
| 121 | Expand: Critical Aura | Support | Support | 0 | all allies | Next Strength-based attack from all allies will be 100% accurate and guaranteed Critical. |
| 122 | Sukukaja | Support | Support | 8 | 1 ally | Raises Accuracy/Evasion of 1 ally by 1 rank for 3 turns. |
| 123 | Masukukaja | Support | Support | 30 | all allies | Raises Accuracy/Evasion of all allies by 1 rank for 3 turns. |
| 124 | Rakukaja | Support | Support | 8 | 1 ally | Raises Defense of 1 ally by 1 rank for 3 turns. |
| 125 | Marakukaja | Support | Support | 30 | all allies | Raises Defense of all allies by 1 rank for 3 turns. |
| 126 | Luster Candy | Support | Support | 150 | all allies | Raises all stats of all allies by 1 rank for 3 turns. |
| 127 | Dekaja | Support | Support | 40 | all foes | Removes stat buff effects on all foes. |
| 128 | Tarunda | Support | Support | 8 | 1 foe | Lowers Attack of 1 foe by 1 rank for 3 turns. |
| 129 | Matarunda | Support | Support | 30 | all foes | Lowers Attack of all foes by 1 rank for 3 turns. |
| 130 | Expand: Piercing Aura | Support | Support | 0 | all allies | Increases the damage of the next attack for all allies and adds Pierce effect. |
| 131 | Shield of God | Support | Support | 0 | all allies | Greatly decreases damage to all allies until the next turn. |
| 132 | Sukunda | Support | Support | 8 | 1 foe | Lowers Accuracy/Evasion of 1 foe by 1 rank for 3 turns. |
| 133 | Masukunda | Support | Support | 30 | all foes | Lowers Accuracy/Evasion of all foes by 1 rank for 3 turns. |
| 134 | Rakunda | Support | Support | 8 | 1 foe | Lowers Defense of 1 foe by 1 rank for 3 turns. |
| 135 | Marakunda | Support | Support | 30 | all foes | Lowers Defense of all foes by 1 rank for 3 turns. |
| 136 | Debilitate | Support | Support | 150 | all foes | Lowers all stats of all foes by 1 rank for 3 turns. |
| 137 | Dekunda | Support | Support | 40 | all allies | Removes stat debuff effects on all allies. |
| 138 | Impaler's Glory | Support | Support | 0 | self | Greatly increases the damage of the next attack of self and adds Pierce effect. |
| 139 | Tetrakarn | Support | Support | 50 | 1 ally | Reflects a Physical attack once for 1 ally for 1 turn. |
| 140 | Makarakarn | Support | Support | 50 | 1 ally | Reflects a Magic attack once for 1 ally for 1 turn. |
| 142 | Charge | Support | Support | 10 | self | Greatly increases the damage of the next Strength-based attack from self. |
| 143 | Concentrate | Support | Support | 10 | self | Greatly increases the damage of the next Magic-based attack from self. |
| 144 | Critical Aura | Support | Support | 25 | self | Next Strength-based attack from self will be 100% accurate and guaranteed Critical. |
| 145 | Dekajaon | Support | Support | 0 | all foes | Removes all stat buff effects on all foes, and returns ailment resistances to their original states. |
| 146 | Omagatoki: Pierce | Support | Support | 0 | all allies | All attacks from all allies will ignore affinity resistances and Pierce through for 1 turn. |
| 147 | Omagatoki: Hit | Support | Support | 0 | all allies | Greatly raises Accuracy and ailment efficacy of all allies for 1 turn. |
| 148 | Impaler's Animus | Support | Support | 50 | self | Increases the damage of the next attack for self and adds Pierce effect. |
| 149 | Bowl of Hygieia | Support | Support | 20 | self | Greatly increases the effect of the next healing skill cast by self and allows it to heal above MAX HP. |
| 150 | Diamrita | Healing | Recovery | 30 | 1 ally | Moderate HP recovery and cures ailments for 1 ally. |
| 151 | Do nothing | Special | Special attack | 0 | self |  |
| 152 | Called an ally | Special | Call | 0 | self |  |
| 153 | Wait and see | Special | Special attack | 0 | self |  |
| 154 | Trafuri | Special | Special attack | 6 | all allies | Guarantees escape from escapable battles. |
| 155 | Estoma | Support | Special attack | 35 | all allies | Prevents any enemy encounters until next new moon. |
| 156 | Escape | Special | Special attack | 0 | self | Escape from this battle. |
| 157 | Lunge | Physical | Physical attack | 5 | 1 foe | Weak Physical attack to 1 foe. |
| 158 | Berserker God | Physical | Physical attack | 15 | 1 foe | Medium Physical attack to 1 foe. |
| 159 | Mortal Jihad | Physical | Physical attack | 30 | 1 foe | Heavy Physical attack to 1 foe. |
| 160 | Akashic Arts | Physical | Physical attack | 50 | 1 foe | Severe Physical attack to 1 foe. Greater effect if Critical. |
| 161 | Heat Wave | Physical | Physical attack | 15 | all foes | Weak Physical attack to all foes. |
| 162 | Deathbound | Physical | Physical attack | 35 | all foes | Medium Physical attack to all foes. |
| 163 | Hades Blast | Physical | Physical attack | 60 | all foes | Heavy Physical attack to all foes. |
| 164 | Brave Blade | Physical | Physical attack | 45 | 1 foe | Heavy Physical attack to 1 foe. High chance of landing Critical hits. |
| 165 | Heavy Blow | Physical | Physical attack | 15 | 1 foe | Medium Physical attack to 1 foe. Greater effect if Critical. |
| 166 | Hell Thrust | Physical | Physical attack | 45 | 1 foe | Heavy Physical attack to 1 foe. Ignores affinity resistance and Pierces through. |
| 167 | Critical Wave | Physical | Physical attack | 25 | all foes | Weak Physical attack to all foes. High chance of landing Critical hits. |
| 168 | Titanomachia | Physical | Physical attack | 60 | all foes | Medium Physical attack to all foes. High chance of landing Critical hits. |
| 169 | Beatdown | Physical | Physical rate attack | 15 | 1 foe | Weak to heavy Physical attack to 1 foe. The more remaining HP user has, the stronger the attack. |
| 170 | Power Punch | Physical | Physical rate attack | 40 | 1 foe | Medium to severe Physical attack to 1 foe. The more remaining HP user has, the stronger the attack. |
| 171 | Fang Breaker | Physical | Physical attack | 15 | 1 foe | Weak Physical attack to 1 foe. Lowers Attack by 1 rank for 3 turns. |
| 172 | Puncture Punch | Physical | Physical attack | 15 | 1 foe | Medium Physical attack to 1 foe. Ignores affinity resistance and Pierces through. |
| 173 | Pierce Armor | Physical | Physical attack | 15 | 1 foe | Weak Physical attack to 1 foe. Lowers Defense by 1 rank for 3 turns. |
| 174 | Blinding Strike | Physical | Physical attack | 15 | 1 foe | Weak Physical attack to 1 foe. Lowers Accuracy/Evasion by 1 rank for 3 turns. |
| 175 | Dream Fist | Physical | Physical attack | 20 | 1 foe | Weak Physical attack to 1 foe. Greater effect if the target is afflicted with Sleep. |
| 176 | Purple Smoke | Physical | Physical attack | 25 | 1 foe | 3 weak Physical attacks to 1 foe. Greater effect if the target is afflicted with Confusion. |
| 177 | Omagatoki: Adversity | Support | Support | 0 | all allies | The lower the HP of all allies, the more damage and HP recovered through skills for 1 turn. |
| 178 | Fire Dracostrike | Fire | Physical attack | 25 | 1 foe | Medium Strength-based Fire attack to 1 foe. |
| 179 | Ice Dracostrike | Ice | Physical attack | 25 | 1 foe | Medium Strength-based Ice attack to 1 foe. |
| 180 | Storm Dracostrike | Electric | Physical attack | 25 | 1 foe | Medium Strength-based Electric attack to 1 foe. |
| 181 | Wind Dracostrike | Force | Physical attack | 25 | 1 foe | Medium Strength-based Force attack to 1 foe. |
| 182 | Hysterical Slap | Physical | Physical attack | 20 | 1 foe | 2 weak Physical attacks to 1 foe. Greater effect if the target is afflicted with Charm. |
| 183 | Gram Slice | Physical | Physical attack | 10 | 1 foe | Weak Physical attack to 1 foe. High chance of landing Critical hits. |
| 184 | Fatal Sword | Physical | Physical attack | 25 | 1 foe | Medium Physical attack to 1 foe. High chance of landing Critical hits. |
| 185 | Myriad Slashes | Physical | Physical attack | 55 | 1 foe | 5 weak Physical attacks to 1 foe. Low accuracy. |
| 186 | Blight | Physical | Physical attack | 20 | random foes | 2~4 weak Physical attacks to random foes. Chance of inflicting Poison. |
| 187 | Omagatoki: Free | Support | Support | 0 | all allies | All skills of all allies will cost 1 MP for 1 turn. |
| 188 | Dark Sword | Physical | Physical attack | 25 | 1 foe | 2 medium Physical attacks to 1 foe. Chance of inflicting Seal. |
| 189 | Mist Rush | Physical | Physical attack | 35 | random foes | 2~4 medium Physical attacks to random foes. Chance of inflicting Mirage. |
| 190 | Counter | Physical | Physical attack | 0 | 1 foe |  |
| 191 | Retaliate | Physical | Physical attack | 0 | 1 foe |  |
| 192 | Catastrophe | Physical | Physical attack | 75 | 1 foe | Severe Physical attack to 1 foe. |
| 193 | Omagatoki: Doubler | Support | Support | 0 | all allies | Makes buffs and debuffs twice as effective for all allies for 1 turn. |
| 194 | Figment Slash | Physical | Physical attack | 50 | 1 foe | Severe Physical attack to 1 foe. Low accuracy, but always lands Critical hits. |
| 195 | Bouncing Claw | Physical | Physical attack | 12 | 1 foe | 2~3 weak Physical attacks to 1 foe. |
| 196 | Damascus Claw | Physical | Physical attack | 24 | 1 foe | 2~3 medium Physical attacks to 1 foe. |
| 197 | Nihil Claw | Physical | Physical attack | 36 | 1 foe | 2~3 heavy Physical attacks to 1 foe. |
| 198 | Scratch Dance | Physical | Physical attack | 12 | random foes | 2~4 weak Physical attacks to random foes. |
| 199 | Axel Claw | Physical | Physical attack | 24 | random foes | 2~4 medium Physical attacks to random foes. |
| 200 | Madness Nails | Physical | Physical attack | 36 | random foes | 2~4 heavy Physical attacks to random foes. |
| 201 | Omagatoki: Dance | Support | Support | 0 | all allies | All multi-hit moves of all allies will deal the max amount of hits for 1 turn. |
| 202 | Venom Chaser | Physical | Physical attack | 15 | 1 foe | Weak Physical attack to 1 foe. Greater effect if the target is afflicted with Poison. |
| 203 | Bestial Bite | Physical | Physical attack | 5 | 1 foe | Weak Physical attack to 1 foe. Greater effect if Critical. |
| 204 | Severing Bite | Physical | Physical attack | 25 | 1 foe | Heavy Physical attack to 1 foe. Greater effect if Critical. |
| 205 | Frenzied Chomp | Physical | Physical attack | 25 | 1 foe | Medium Physical attack to 1 foe. Chance of inflicting Poison/Confusion/Charm. |
| 206 | Eat Whole | Physical | Physical attack | 20 | 1 foe | Medium Physical HP drain attack to 1 foe. |
| 207 | Dream Needle | Physical | Physical attack | 10 | 1 foe | Weak Physical attack to 1 foe. Chance of inflicting Sleep. |
| 208 | Toxic Sting | Physical | Physical attack | 10 | 1 foe | Weak Physical attack to 1 foe. Chance of inflicting Poison. |
| 209 | Needle Spray | Physical | Physical attack | 15 | 1 foe | 1~4 weak Physical attacks to 1 foe. High chance of landing Critical hits. |
| 210 | Madness Needle | Physical | Physical attack | 10 | 1 foe | Weak Physical attack to 1 foe. Chance of inflicting Confusion. |
| 211 | Yabusame Shot | Physical | Physical attack | 50 | all foes | Weak Physical attack to all foes. Ignores resistance, Pierces, and always lands Critical hits. |
| 212 | Steel Needle | Physical | Physical attack | 25 | 1 foe | 1~4 medium Physical attacks to 1 foe. High chance of landing Critical hits. |
| 213 | Crusher Onslaught | Physical | Physical attack | 20 | all foes | Medium Physical attack to all foes. Low accuracy. |
| 214 | Megaton Press | Physical | Physical attack | 50 | all foes | Heavy Physical attack to all foes. Low accuracy. |
| 215 | Omagatoki: Sincerity | Support | Support | 0 | all allies | Forgives up to 2 failures in a demon negotiation for 1 turn. |
| 216 | Rampage | Physical | Physical attack | 35 | random foes | 2~5 medium Physical attacks to random foes. Low accuracy. |
| 217 | Die For Me! | Dark | Magic attack | 35 | random foes | (Unique) 2~6 medium Dark attacks to random foes. Chance of instakill when striking weakness. |
| 218 | King Bufula | Ice | Magic attack | 35 | all foes | (Unique) Medium Ice attack to all foes. Lowers Defense by 1 rank for 3 turns. |
| 219 | Eternal Blizzard | Ice | Magic attack | 50 | random foes | (Unique) 3~6 weak Ice attacks to random foes. |
| 220 | Jack Bufula | Ice | Magic attack | 20 | 1 foe | (Unique) Medium Ice attack to 1 foe. Lowers Defense by 1 rank for 3 turns. |
| 221 | Hellish Brand | Fire | Magic attack | 70 | all foes | (Unique) Heavy Fire attack to all foes. Removes stat buff effects. |
| 222 | Raging Hellfire | Fire | Magic attack | 40 | 1 foe | (Unique) Severe Fire attack to 1 foe. |
| 223 | Raging Blizzard | Ice | Magic attack | 40 | 1 foe | (Unique) Severe Ice attack to 1 foe. |
| 224 | Raging Lightning | Electric | Magic attack | 40 | 1 foe | (Unique) Severe Electric attack to 1 foe. |
| 225 | Raging Tempest | Force | Magic attack | 40 | 1 foe | (Unique) Severe Force attack to 1 foe. |
| 226 | Fire of Sinai | Almighty | Magic attack | 80 | random foes | (Unique) 3~7 medium Almighty attacks to random foes. |
| 227 | Mac an Luin | Physical | Physical attack | 50 | 1 foe | (Unique) Severe Physical attack to 1 foe. Greater effect if Critical. |
| 228 | Babylon Goblet | Almighty | Magic attack | 110 | all foes | (Unique) Severe Almighty attack to all foes. Chance of inflicting Confusion. |
| 229 | Frolic | Ailment | Ailment attack | 180 | all foes | (Unique) Chance of inflicting Charm to all foes. Lowers Attack/Defense by 2 ranks for 3 turns. |
| 230 | Cautious Cheer | Support | Support | 50 | all allies | (Unique) Raises Defense/Accuracy/Evasion of all allies by 1 rank for 3 turns. |
| 231 | Ghastfire Rain | Fire | Magic attack | 30 | all foes | (Unique) Medium Fire attack to all foes. |
| 232 | Gungnir | Physical | Physical attack | 50 | 1 foe | (Unique) Severe Physical attack to 1 foe. Ignores affinity resistance and Pierces through. |
| 233 | Hassou Tobi | Physical | Physical attack | 60 | random foes | (Unique) 8 weak Physical attacks to random foes. Always lands Critical hits. |
| 234 | Andalucia | Physical | Physical attack | 20 | random foes | (Unique) 3~6 weak Physical attacks to random foes. |
| 235 | Terrorblade | Physical | Physical attack | 60 | random foes | (Unique) 1~3 heavy Physical attacks with Pierce effect to random foes. Chance of inflicting Confusion. |
| 236 | Pestilence | Physical | Physical attack | 50 | all foes | (Unique) Heavy Physical attack to all foes. Greater effect if target has an ailment. |
| 237 | God's Bow | Light | Magic attack | 60 | 1 foe | (Unique) Weak Light attack to 1 foe. Chance of instakill. |
| 238 | Soul Divide | Almighty | Magic attack | 50 | all foes | (Unique) Severe Almighty attack to all foes. Chance of inflicting Seal. Low Accuracy. |
| 239 | Evil Melody | Ailment | Ailment attack | 100 | 1 foe | (Unique) Chance of instakill to 1 foe. |
| 240 | Mesektet's Path | Special | Special attack | 45 | self | Counters all attacks with a weak Almighty attack for 1 turn. Counterattack also inflicts Shroud. |
| 242 | Critical Slash | Physical | Physical attack | 10 | 1 foe | Weak Physical attack to 1 foe. Low accuracy, but always lands Critical hits. |
| 243 | Mighty Cleave | Physical | Physical attack | 25 | 1 foe | Heavy Physical attack to 1 foe. Low accuracy, but always lands Critical hits. |
| 244 | Black Dracostrike | Dark | Physical attack | 30 | 1 foe | Medium Strength-based Dark attack to 1 foe. Chance of instakill when striking weakness. |
| 245 | White Dracostrike | Light | Physical attack | 30 | 1 foe | Medium Strength-based Light attack to 1 foe. Chance of instakill when striking weakness. |
| 246 | Donum Gladi | Support | Support | 40 | 1 ally | Greatly increases damage of the next Strength-based attack for 1 ally. |
| 247 | Donum Magici | Support | Support | 40 | 1 ally | Greatly increases damage of the next Magic-based attack for 1 ally. |
| 248 | Taunt | Support | Support | 10 | self | Draws enemy hostility for 3 turns. |
| 249 | Omagatoki: Savage | Support | Support | 0 | all allies | All skills of all allies will cost twice the MP but deal double the damage for 1 turn. |
| 250 | Toxic Spray | Ailment | Ailment attack | 15 | 1 foe | Chance of inflicting Poison to 1 foe and lowers Defense by 1 rank for 3 turns. |
| 251 | Souffle D'éclair | Electric | Magic attack | 55 | 1 foe | (Unique) Severe Electric attack to 1 foe. |
| 252 | Hellish Slash | Physical | Physical attack | 5 | 1 foe | (Unique) 4 weak Physical attacks to 1 foe. Low Accuracy. |
| 253 | Harvest Dance | Healing | Recovery | 30 | 1 ally | (Unique) Slight HP recovery to 1 ally and raises Defense by 2 ranks for 3 turns. |
| 254 | Mirage Shot | Fire | Magic attack | 15 | 1 foe | (Unique) Medium Fire attack to 1 foe. Chance of inflicting Mirage. |
| 255 | Moonlight Frost | Ice | Magic attack | 120 | all foes | Severe Ice attack to all foes. Ignores affinity resistance and Pierces through. |
| 256 | Stormcaller Song | Ice | Magic attack | 18 | random foes | (Unique) 3~6 weak Ice attacks to random foes. |
| 257 | Karnak | Physical | Physical attack | 50 | all foes | (Unique) Heavy Physical attack to all foes. High chance of landing Critical hits. |
| 258 | Acrobat Kick | Physical | Physical attack | 25 | 1 foe | Weak Physical attack to 1 foe. Always lands Critical hits. |
| 259 | Heliopolis Dawn | Fire | Magic attack | 180 | all foes | (Unique) Severe Fire attack to all foes. Ignores affinity resistance and Pierces through. |
| 260 | Fierce Roar | Support | Support | 30 | self | Draws enemy hostility, but raises user's Defense by 1 rank for 3 turns. |
| 261 | Tandava | Almighty | Magic attack | 160 | all foes | (Unique) Severe Almighty attack to all foes. Lowers Defense to the minimum for 3 turns. |
| 262 | Hellish Spurt | Ice | Magic attack | 25 | all foes | (Unique) Medium Ice attack to all foes. |
| 263 | Megido Flame | Fire | Magic attack | 130 | all foes | (Unique) Severe Fire attack to all foes. Ignores affinity resistance and Pierces through. |
| 264 | Walpurgisnacht | Dark | Magic attack | 40 | 1 foe | (Unique) Severe Dark attack to 1 foe. Chance of instakill when striking weakness. |
| 265 | Carnage Fang | Physical | Physical attack | 20 | 1 foe | (Unique) Heavy Physical attack to 1 foe. Greater effect if Critical. |
| 266 | Sun's Radiance | Healing | Recovery | 12 | 1 ally | (Unique) Moderate HP recovery and cures ailments for 1 ally. |
| 267 | Witness Me | Support | Support | 5 | self | (Unique) Draws enemy hostility, but raises user's Accuracy/Evasion by 2 ranks for 3 turns. |
| 268 | Hell Spin | Physical | Physical attack | 30 | all foes | (Unique) Heavy Physical attack to all foes. |
| 269 | Light's Descent | Light | Magic attack | 60 | all foes | (Unique) Severe Light attack to all foes. Chance of instakill when striking weakness. |
| 270 | Fallen Destroyer | Dark | Magic attack | 70 | all foes | (Unique) Severe Dark attack to all foes. Chance of instakill when striking weakness. |
| 271 | Sanguine Drain | Almighty | Magic attack | 15 | 1 foe | (Unique) Weak Almighty HP drain attack to 1 foe. Lowers Attack by 1 rank for 3 turns. |
| 272 | Dancing Strike | Physical | Physical attack | 25 | 1 foe | (Unique) 3 medium Physical attacks to 1 foe. High chance of landing Critical hits. |
| 273 | Sacrifice of Clay | Force | Magic attack | 50 | all foes | (Unique) Heavy Force attack to all foes. Lowers Attack/Defense by 1 rank for 3 turns. |
| 274 | Omagatoki: Luck | Support | Support | 0 | all allies | EXP and Macca earned greatly increased if the battle ends on this turn. |
| 275 | Preach | Ailment | Ailment attack | 35 | all foes | (Unique) Chance of inflicting Confusion/Charm/Sleep to all foes. |
| 276 | Golden Apple | Healing | Recovery | 180 | all allies | (Unique) Slight HP recovery to all allies and raises all stats by 1 rank for 3 turns. |
| 277 | Matriarch's Love | Healing | Recovery | 140 | all allies | (Unique) Moderate HP recovery and removes ailments and debuffs for all allies. |
| 278 | Red Capote | Support | Support | 8 | 1 ally | (Unique) Raises Accuracy/Evasion of 1 ally by 2 ranks for 3 turns. |
| 279 | Matriarch's Love | Healing | Recovery | 140 | all allies | (Unique) Moderate HP recovery and removes ailments and debuffs for all allies. |
| 280 | Humble Blessing | Healing | Recovery | 15 | all allies | (Unique) Slight HP recovery to all allies. |
| 281 | Eleusinian Harvest | Healing | Recovery | 150 | all allies | (Unique) Full HP recovery to all allies and heals above MAX HP. |
| 282 | Keraunos | Electric | Physical attack | 50 | 1 foe | (Unique) Severe Strength-based Electric attack to 1 foe. Ignores affinity resistance and Pierces through. |
| 283 | Frenzy | Physical | Physical attack | 30 | all foes | Medium Physical attack to all foes. |
| 284 | Galvanic Slash | Electric | Physical attack | 50 | 1 foe | Heavy Strength-based Electric attack to 1 foe. |
| 285 | Electrify | Special | Recovery | 30 | all allies | Greatly increases the damage of the next Rising Storm Dragon for all allies. |
| 286 | Rising Storm Dragon | Electric | Magic attack | 120 | all foes | Severe Electric attack to all foes. Ignores affinity resistance and Pierces through. |
| 287 | Attack | Physical | Physical attack | 0 | all foes |  |
| 288 | Charge | Support | Support | 20 | all allies | Greatly increases the damage of the next Strength-based attack for all allies. |
| 289 | Babylon Curse | Almighty | Magic attack | 40 | 1 foe | Weak Almighty attack to 1 foe. Chance of inflicting Mud. |
| 291 | Silt of Ruin | Almighty | Magic attack | 45 | all foes | (Unique) Medium Almighty attack to all foes. Lowers Accuracy/Evasion by 1 rank for 3 turns. |
| 292 | Sakanagi | Almighty | Physical attack | 20 | 1 foe | (Nahobino) Medium Strength-based Almighty attack to 1 foe. |
| 293 | Divine Arrowfall | Almighty | Magic attack | 35 | all foes | (Nahobino) Heavy Almighty attack to all foes. |
| 294 | Murakumo | Almighty | Physical attack | 50 | 1 foe | (Nahobino) Severe Strength-based Almighty attack to 1 foe. Greater effect if Critical. |
| 295 | Red Capote | Support | Support | 8 | 1 ally | (Unique) Raises Accuracy/Evasion of 1 ally by 2 ranks for 3 turns. |
| 296 | Meditation | Almighty | Magic attack | 5 | 1 foe | (Unique) Weak Almighty HP/MP drain attack to 1 foe. |
| 297 | Hell Burner | Fire | Physical attack | 40 | all foes | (Unique) Heavy Fire attack to all foes. |
| 298 | Aramasa | Physical | Physical attack | 10 | 1 foe | (Nahobino) 8 weak Physical attacks to 1 foe. |
| 299 | Wrath Tempest | Physical | Physical attack | 35 | random foes | (Nahobino) 8 weak Physical attacks to random foes. Greater effect if Critical. |
| 300 | Ruinous Thunder | Electric | Magic attack | 20 | 1 foe | (Nahobino) Heavy Electric attack to 1 foe. |
| 301 | Thalassic Calamity | Ice | Magic attack | 45 | random foes | (Nahobino) 3~7 weak Ice attacks to random foes. |
| 302 | Hell Exhaust | Force | Magic attack | 40 | all foes | (Unique) Medium Force attack to all foes. Removes stat buff effects. |
| 303 | Death Lust | Almighty | Magic attack | 90 | all foes | (Unique) Heavy Almighty attack to all foes. Chance of inflicting Charm. |
| 304 | Headcrush | Physical | Physical attack | 20 | 1 foe | (Unique) Medium Physical attack to 1 foe. Chance of inflicting Confusion. |
| 305 | Somersault | Physical | Physical attack | 45 | 1 foe | (Unique) Weak Physical attack to 1 foe. Lowers Defense by 2 ranks for 3 turns. |
| 306 | Kannabi Veil | Support | Support | 15 | all allies | (Nahobino) Decreases damage to all allies until the next turn. |
| 307 | Profaned Land | Dark | Magic attack | 35 | 1 foe | (Nahobino) Heavy Dark attack to 1 foe. Chance of inflicting Poison. |
| 308 | Stagnant Air | Ailment | Ailment attack | 50 | all foes | (Unique) Chance of inflicting Mirage to all foes and lowers Defense/Accuracy/Evasion by 1 rank for 3 turns. |
| 309 | Omagatoki: Potential | Support | Support | 0 | all allies | Increases all potentials to the max for all allies for 1 turn. |
| 310 | Miracle Water | Healing | Recovery | 20 | all allies | (Nahobino) Slight HP recovery to all allies. |
| 311 | Revival Chant | Healing | Summon | 100 | SELF_SIDE_CMP_ONE | (Nahobino) Summons 1 ally at full HP. Effective on incapacitated members as well. |
| 312 | Dreadful Gleam | Electric | Magic attack | 60 | all foes | Heavy Electric attack to all foes. Ignores affinity and Pierces through. Chance of inflicting Seal. |
| 313 | Dreadful Gleam | Electric | Special attack | 60 | self | Heavy Electric attack to all foes. Ignores affinity and Pierces through. Chance of inflicting Seal. |
| 314 | Harvest Dance | Healing | Recovery | 14 | 1 ally | (Unique) Slight HP recovery to 1 ally and raises Defense by 2 ranks for 3 turns. |
| 315 | Toxic Breath | Dark | Magic attack | 30 | all foes | (Unique) Medium Dark attack to all foes. Chance of inflicting Poison. |
| 316 | Call Angel | Special | Call | 66 | self | Summons a demon. |
| 317 | Call Soldiers | Special | Call | 66 | self | Summons a demon. |
| 318 | Call Souls | Special | Call | 66 | self | Summons a demon. |
| 319 | Call Evil | Special | Call | 66 | self | Summons a demon. |
| 320 | Purgatorium | Fire | Magic attack | 50 | all foes | Severe Fire attack to all foes. Ignores affinity resistance and Pierces through. |
| 321 | Impetus | Physical | Physical attack | 50 | all foes | Severe Physical attack to all foes. |
| 322 | Mesektet's Path | Almighty | Magic attack | 45 | 1 foe | Counters all attacks with a weak Almighty attack for 1 turn. Counterattack also inflicts Shroud. |
| 325 | Death Flies | Dark | Magic attack | 120 | all foes | (Unique) Severe Dark attack to all foes. Chance of instakill when striking weakness. |
| 326 | Light of Order | Healing | Recovery | 200 | all allies | (Unique) Slight HP recovery to all allies. Removes debuffs and raises all stats by 1 rank for 3 turns. |
| 327 | Primordial Chaos | Almighty | Magic attack | 150 | all foes | (Unique) Heavy Almighty attack to all foes. Removes buffs and lowers all stats by 1 rank for 3 turns. |
| 328 | Astral Saintstrike | Physical | Physical attack | 40 | random foes | (Unique) 15 weak Physical attacks to random foes. |
| 329 | Inferno of God | Fire | Magic attack | 90 | all foes | Severe Fire attack to all foes. |
| 330 | Hailstorm of God | Ice | Magic attack | 90 | all foes | Severe Ice attack to all foes. |
| 331 | Lightning of God | Electric | Magic attack | 90 | all foes | Severe Electric attack to all foes. |
| 332 | Tornado of God | Force | Magic attack | 90 | all foes | Severe Force attack to all foes. |
| 333 | Cold Dark Matter | Support | Support | 50 | self | Raises Defense to the max for 3 turns. |
| 334 | Hot Dark Matter | Support | Support | 50 | self | Raises Attack to the max for 3 turns. |
| 335 | Freikugel | Almighty | Physical attack | 80 | 1 foe | Severe Strength-based Almighty attack to 1 foe. High chance of landing Critical hits. |
| 336 | Gaea Rage | Physical | Physical attack | 170 | all foes | Severe Physical attack to all foes. |
| 337 | Magma Axis | Fire | Magic attack | 75 | random foes | 3~8 medium Fire attacks to random foes. Ignores affinity resistance and Pierces through. |
| 338 | Javelin Rain | Physical | Physical attack | 90 | all foes | Heavy Physical attack to all foes. Chance of inflicting Seal. |
| 339 | Xeros Beat | Physical | Physical attack | 90 | all foes | Heavy Physical attack to all foes. Chance of inflicting Mirage. |
| 340 | Deadly Fury | Physical | Physical attack | 50 | 1 foe | Severe Physical attack to 1 foe. |
| 341 | Wild Dance | Ailment | Ailment attack | 45 | all foes | Chance of inflicting Confusion to all foes. |
| 342 | Contempt of God | Special | Special attack | 250 | self | Adds 2 Press Turn Icons to user's next turn. |
| 343 | Holy Crucifixion | Support | Support | 80 | 1 foe | Lowers all stats of 1 foe to the minimum for 3 turns. |
| 345 | Omagatoki: Charge | Support | Support | 0 | all allies | All charge effects will remain for all allies until the next turn. |
| 347 | Falling Star | Fire | Magic attack | 150 | 1 foe | Severe Fire attack to 1 foe. Ignores affinity resistance and Pierces through. |
| 348 | Falling Star | Ice | Magic attack | 150 | 1 foe | Severe Ice attack to 1 foe. Ignores affinity resistance and Pierces through. |
| 349 | Morning Star | Almighty | Magic attack | 200 | all foes | Severe Almighty attack to all foes. |
| 350 | Attack | Physical | Physical attack | 0 | 1 foe |  |
| 352 | Dia | Healing | Recovery | 8 | 1 ally | Slight HP recovery to 1 ally. |
| 353 | Diarama | Healing | Recovery | 15 | 1 ally | Moderate HP recovery to 1 ally. |
| 354 | Media | Healing | Recovery | 30 | all allies | Slight HP recovery to all allies. |
| 355 | Mediarama | Healing | Recovery | 60 | all allies | Moderate HP recovery to all allies. |
| 356 | Electrify | Special | Recovery | 30 | 1 ally | Greatly increases the damage of the next Rising Storm Dragon for 1 ally. |
| 357 | True Replication | Special | Call | 30 | self | Creates a replica. |
| 358 | False Replication | Special | Call | 30 | self | Creates a replica. |
| 359 | Rising Storm Dragon | Electric | Magic attack | 120 | all foes |  |
| 360 | Rising Storm Dragon | Electric | Magic attack | 120 | all foes |  |
| 361 | Rising Storm Dragon | Electric | Magic attack | 120 | all foes |  |
| 362 | Rising Storm Dragon | Electric | Magic attack | 120 | all foes |  |
| 363 | Phys Block | Support | Support | 70 | all allies | Nullifies a Physical attack against all allies once for 1 turn. |
| 364 | Fire Block | Support | Support | 40 | all allies | Nullifies a Fire attack against all allies once for 1 turn. |
| 365 | Ice Block | Support | Support | 40 | all allies | Nullifies an Ice attack against all allies once for 1 turn. |
| 366 | Elec Block | Support | Support | 40 | all allies | Nullifies an Electric attack against all allies once for 1 turn. |
| 367 | Force Block | Support | Support | 40 | all allies | Nullifies a Force attack against all allies once for 1 turn. |
| 368 | Light Block | Support | Support | 40 | all allies | Nullifies a Light attack against all allies once for 1 turn. |
| 369 | Dark Block | Support | Support | 40 | all allies | Nullifies a Dark attack against all allies once for 1 turn. |
| 370 | Freikugel | Almighty | Physical attack | 80 | 1 foe | Severe Strength-based Almighty attack to 1 foe. High chance of landing Critical hits. |
| 371 | Gaea Rage | Physical | Physical attack | 170 | all foes | (Unique) Severe Physical attack to all foes. Ignores affinity resistance and Pierces through. |
| 372 | Javelin Rain | Physical | Physical attack | 90 | all foes | (Nahobino) Severe Physical attack to all foes. Chance of inflicting Seal. |
| 373 | Deadly Fury | Physical | Physical attack | 50 | 1 foe | (Nahobino) Medium Physical attack to 1 foe. Always lands Critical hits. |
| 374 | Chaotic Will | Ailment | Ailment attack | 150 | all foes | (Unique) Chance of instakill to all foes. Foe's Press Turn Icons will be halved next turn. |
| 378 | Madness Glint | Almighty | Magic attack | 90 | random foes | (Unique) 2~5 weak Almighty attacks to random foes. Chance of inflicting Seal or Confusion. |
| 379 | Panta Spane | Physical | Physical attack | 65 | all foes | (Unique) Medium Physical attack to all foes. Lowers Attack/Defense by 1 rank for 3 turns. |
| 380 | Magatsuhi Harvest | Special | Special attack | 0 | all allies |  |
| 381 | Dia | Healing | Recovery | 8 | 1 ally | Slight HP recovery to 1 ally. |
| 382 | Diarama | Healing | Recovery | 15 | 1 ally | Moderate HP recovery to 1 ally. |
| 383 | Media | Healing | Recovery | 30 | all allies | Slight HP recovery to all allies. |
| 384 | Mediarama | Healing | Recovery | 60 | all allies | Moderate HP recovery to all allies. |
| 385 | Dia | Healing | Recovery | 8 | 1 ally | Slight HP recovery to 1 ally. |
| 386 | Diarama | Healing | Recovery | 15 | 1 ally | Moderate HP recovery to 1 ally. |
| 388 | Violent Rage | Almighty | Magic attack | 80 | all foes | (Unique) Medium Almighty attack to all foes. Chance of inflicting Seal. |
| 389 | Pandemonic Crush | Physical | Physical attack | 70 | all foes | (Unique) Medium Physical attack to all foes. Lowers Defense by 1 rank for 3 turns. |
| 390 | Evil Gleam | Ailment | Ailment attack | 40 | all foes | Chance of inflicting Charm to all foes. |
| 392 | Sonic Boom | Force | Magic attack | 35 | all foes | Medium Force attack to all foes. |
| 394 | Gaea Rage | Physical | Physical attack | 170 | all foes | (Nahobino) Severe Physical attack to all foes. Ignores affinity resistance and Pierces through. |
| 395 | Chaotic Will | Ailment | Ailment attack | 150 | all foes | (Nahobino) Chance of instakill to all foes. Foe's Press Turn Icons will be halved next turn. |
| 397 | Javelin Rain | Physical | Physical attack | 90 | all foes | (Unique) Severe Physical attack to all foes. Chance of inflicting Seal. |
| 398 | Deadly Fury | Physical | Physical attack | 50 | 1 foe | (Unique) Medium Physical attack to 1 foe. Always lands Critical hits. |
| 399 | Great Lament | Almighty | Magic attack | 140 | all foes | (Unique) Severe Almighty attack to all foes. Greater effect if the target has an ailment. Chance of inflicting Poison or Mirage. |

## Passive skills 401-800

| ID | Name | Element | Type | MP | Target | Description |
| --- | --- | --- | --- | --- | --- | --- |
| 401 | Resist Phys | Passive | - | - | - | Strengthens resistance to Physical skills. |
| 402 | Null Phys | Passive | - | - | - | Nullifies Physical skills. |
| 403 | Drain Phys | Passive | - | - | - | Absorbs damage from Physical skills. |
| 404 | Repel Phys | Passive | - | - | - | Reflects Physical skills. |
| 405 | Resist Fire | Passive | - | - | - | Strengthens resistance to Fire skills. |
| 406 | Null Fire | Passive | - | - | - | Nullifies Fire skills. |
| 407 | Drain Fire | Passive | - | - | - | Absorbs damage from Fire skills. |
| 408 | Repel Fire | Passive | - | - | - | Reflects Fire skills. |
| 409 | Resist Ice | Passive | - | - | - | Strengthens resistance to Ice skills. |
| 410 | Null Ice | Passive | - | - | - | Nullifies Ice skills. |
| 411 | Drain Ice | Passive | - | - | - | Absorbs damage from Ice skills. |
| 412 | Repel Ice | Passive | - | - | - | Reflects Ice skills. |
| 413 | Resist Elec | Passive | - | - | - | Strengthens resistance to Electric skills. |
| 414 | Null Elec | Passive | - | - | - | Nullifies Electric skills. |
| 415 | Drain Elec | Passive | - | - | - | Absorbs damage from Electric skills. |
| 416 | Repel Elec | Passive | - | - | - | Reflects Electric skills. |
| 417 | Resist Force | Passive | - | - | - | Strengthens resistance to Force skills. |
| 418 | Null Force | Passive | - | - | - | Nullifies Force skills. |
| 419 | Drain Force | Passive | - | - | - | Absorbs damage from Force skills. |
| 420 | Repel Force | Passive | - | - | - | Reflects Force skills. |
| 421 | Resist Dark | Passive | - | - | - | Strengthens resistance to Dark skills. |
| 422 | Null Dark | Passive | - | - | - | Nullifies Dark skills. |
| 423 | Drain Dark | Passive | - | - | - | Absorbs damage from Dark skills. |
| 424 | Repel Dark | Passive | - | - | - | Reflects Dark skills. |
| 425 | Resist Light | Passive | - | - | - | Strengthens resistance to Light skills. |
| 426 | Null Light | Passive | - | - | - | Nullifies Light skills. |
| 427 | Drain Light | Passive | - | - | - | Absorbs damage from Light skills. |
| 428 | Repel Light | Passive | - | - | - | Reflects Light skills. |
| 429 | Light Life Aid | Passive | - | - | - | Recover a little HP after a battle. |
| 430 | Life Aid | Passive | - | - | - | Recover HP after a battle. |
| 431 | Light Mana Aid | Passive | - | - | - | Recover a little MP after a battle. |
| 432 | Mana Aid | Passive | - | - | - | Recover MP after a battle. |
| 434 | Counter | Passive | - | - | - | Chance to counter Strength-based attacks with a weak Physical attack. |
| 435 | Retaliate | Passive | - | - | - | Chance to counter Strength-based attacks with a medium Physical attack. Does not stack with Counter. |
| 436 | Heavenly Counter | Passive | - | - | - | (Unique) Chance to counter Strength-based attacks with a weak Dark attack. Lowers target's Attack 1 rank for 3 turns. |
| 437 | Life Spring | Passive | - | - | - | Increases MAX HP. |
| 438 | Great Life Spring | Passive | - | - | - | Greatly increases MAX HP. |
| 439 | Mana Spring | Passive | - | - | - | Increases MAX MP. |
| 440 | Great Mana Spring | Passive | - | - | - | Greatly increases MAX MP. |
| 441 | Curse Siphon | Passive | - | - | - | Slight MP recovery when inflicting status ailments. |
| 442 | Great Curse Siphon | Passive | - | - | - | MP recovery when inflicting status ailments. |
| 443 | Endure | Passive | - | - | - | Endures lethal attack with 1 HP once in battle. |
| 444 | Enduring Soul | Passive | - | - | - | Endures lethal attack and fully heals HP once in battle. |
| 447 | Critical Zealot | Passive | - | - | - | Increases Critical damage, but normal damage decreases. |
| 450 | Rooted Soul | Passive | - | - | - | (Nahobino) Increases MAX HP and MP by 30. |
| 451 | Elusive Eclipse | Passive | - | - | - | (Nahobino) Slightly raises evasion. After evading, severe Physical counterattack that ignores resistance and Pierces through. |
| 452 | Intercalation | Passive | - | - | - | (Nahobino) After evading an attack, adds 1 Press Turn Icon at the start of user's next turn. |
| 464 | Restore | Passive | - | - | - | Slight MP recovery when user strikes a foe's weakness or lands a Critical hit. |
| 465 | High Restore | Passive | - | - | - | MP recovery when user strikes a foe's weakness or lands a Critical hit. |
| 468 | Boon Boost | Passive | - | - | - | User's buff and debuff skills last 1 extra turn. |
| 469 | Boon Boost EX | Passive | - | - | - | User's buff and debuff skills last 2 extra turns. |
| 470 | Poison Adept | Passive | - | - | - | Increases effects of Poison. |
| 471 | Poison Master | Passive | - | - | - | Greatly increases effects of Poison. |
| 472 | Safeguard | Passive | - | - | - | Being Evaded/Nulled/Drained/Repelled doesn't consume additional Press Turn Icons. |
| 474 | Hellish Mask | Passive | - | - | - | Decreases chance of getting instakilled or afflicted with ailments. |
| 475 | Abyssal Mask | Passive | - | - | - | Greatly decreases chance of getting instakilled or afflicted with ailments. |
| 477 | Inspiring Leader | Passive | - | - | - | (Demon) EXP earned increases when the demon's Lv is lower than the Nahobino's. |
| 478 | Beast Eye | Passive | - | - | - | Raises Accuracy. |
| 479 | Dragon Eye | Passive | - | - | - | Greatly raises Accuracy. |
| 480 | Bloody Glee | Passive | - | - | - | Increases Critical Rate. |
| 481 | Murderous Glee | Passive | - | - | - | Greatly increases Critical Rate. |
| 489 | Phys Pleroma | Passive | - | - | - | Increases Physical attack damage. |
| 490 | High Phys Pleroma | Passive | - | - | - | Greatly increases Physical attack damage. |
| 491 | Fire Pleroma | Passive | - | - | - | Increases Fire attack damage. |
| 492 | High Fire Pleroma | Passive | - | - | - | Greatly increases Fire attack damage. |
| 493 | Ice Pleroma | Passive | - | - | - | Increases Ice attack damage. |
| 494 | High Ice Pleroma | Passive | - | - | - | Greatly increases Ice attack damage. |
| 495 | Elec Pleroma | Passive | - | - | - | Increases Electric attack damage. |
| 496 | High Elec Pleroma | Passive | - | - | - | Greatly increases Electric attack damage. |
| 497 | Force Pleroma | Passive | - | - | - | Increases Force attack damage. |
| 498 | High Force Pleroma | Passive | - | - | - | Greatly increases Force attack damage. |
| 499 | Heal Pleroma | Passive | - | - | - | Increases Healing magic effects. |
| 500 | High Heal Pleroma | Passive | - | - | - | Greatly increases Healing magic effects. |
| 501 | Dark Pleroma | Passive | - | - | - | Increases Dark attack damage. |
| 502 | High Dark Pleroma | Passive | - | - | - | Greatly increases Dark attack damage. |
| 503 | Light Pleroma | Passive | - | - | - | Increases Light attack damage. |
| 504 | High Light Pleroma | Passive | - | - | - | Greatly increases Light attack damage. |
| 505 | Almighty Pleroma | Passive | - | - | - | Increases Almighty attack damage. |
| 506 | High Almighty Pleroma | Passive | - | - | - | Greatly increases Almighty attack damage. |
| 510 | Impaler's Revenge | Passive | - | - | - | Chance of granting Impaler's Animus after user's attack has been Nulled/Drained/Repelled. |
| 511 | Lightning Pulse | Passive | - | - | - | Counter with a weak Electric attack when a Thunder Bit is defeated. |
| 531 | Magatsuhi Spring | Passive | - | - | - | Slight MP recovery for all allies in the active party when the Magatsuhi Gauge becomes full in battle. |
| 532 | Forager | Passive | - | - | - | While in the active party, the time before relics can be collected again will be shortened. |
| 533 | Demonic Mediation | Passive | - | - | - | While in the active party, if a demon's mood sours mid-negotiation, they may forgive you. |
| 534 | Allure | Passive | - | - | - | While in the active party, may step forward during demon negotiation and ensure lesser demands. |
| 535 | Mother of Ploys | Passive | - | - | - | When switching to a Deity demon, all buffs and support effects on self will be granted to the switched ally. |
| 536 | Monstrous Offering | Passive | - | - | - | When switching to a Fury demon, all buffs and support effects on self will be granted to the switched ally. |
| 537 | Skyward Withdrawal | Passive | - | - | - | When switching to a Genma demon, all buffs and support effects on self will be granted to the switched ally. |
| 538 | Four Horsemen | Passive | - | - | - | When switching to a demon with Four Horsemen, all buffs and support effects on self will be granted to the switched ally. |
| 539 | Curious Dance | Passive | - | - | - | When switching out, all buffs and debuffs on self will be granted to the switched ally. |
| 540 | Runes of Wisdom | Passive | - | - | - | When switching out, greatly increases damage of the next Strength-based attack for the switched ally. |
| 541 | Eye of Ra | Passive | - | - | - | When switching out, greatly increases damage of the next Magic-based attack for the switched ally. |
| 542 | Brewing Storm | Passive | - | - | - | When switching out, the switched ally's next Strength-based attack will be 100% accurate and guaranteed Critical. |
| 543 | Eye of Horus | Passive | - | - | - | When switching out, increases the damage of the next attack for the switched ally and adds Pierce effect. |
| 544 | Planck of Norn | Passive | - | - | - | When returning to the stock on your own turn, a Press Turn Icon will not be consumed. |
| 545 | Rallying Aid | Passive | - | - | - | When summoned from the stock, raises all stats of all allies by 1 rank for 3 turns. (Once per battle) |
| 546 | Fairy King's Melody | Passive | - | - | - | When summoned from the stock, removes stat debuffs from all allies. |
| 547 | Trumpets of Judgment | Passive | - | - | - | When summoned from the stock, removes stat buffs and debuffs from all allies and foes besides self. |
| 548 | Heavenly Reversal | Passive | - | - | - | When summoned from the stock, reverses stat buffs and debuffs for all allies besides self. |
| 549 | Wanton Rebel | Passive | - | - | - | When summoned from the stock, lowers Defense for all allies and foes besides self by 1 rank for 3 turns. |
| 550 | Power Menace | Passive | - | - | - | When summoned from the stock, lowers Attack for all allies and foes besides self by 1 rank for 3 turns. |
| 551 | Myopic Pressure | Passive | - | - | - | When summoned from the stock, lowers Accuracy/Evasion for all allies and foes besides self by 1 rank for 3 turns. |
| 552 | Nine-Day Restoration | Passive | - | - | - | Increases damage when striking a foe's weakness if the Magatsuhi Gauge is not full. |
| 553 | Dragon's Blood | Passive | - | - | - | Raises Accuracy and Critical Rate when a Drake, Dragon, or Snake demon is in the active party. |
| 554 | Biondetta | Passive | - | - | - | Debuff skills will lower stats by 2 ranks when no Herald, Megami, Femme, or Lady demons are in the active party. |
| 555 | Usurper's Ambition | Passive | - | - | - | Magic attacks may become Critical hits when a Tyrant or Snake demon is present on either side of the battle. |
| 556 | Purging Blade | Passive | - | - | - | Increases damage when striking a foe's weakness when a Herald demon is present on either side of the battle. |
| 557 | Thesmophoria | Passive | - | - | - | While in the active party, Magic attacks used by Lady, Megami, and Femme demon allies may become Critical hits. |
| 558 | Surrogate Guard Hound | Passive | - | - | - | While in the active party, Critical hits will deal more damage for user and Avatar, Holy, Beast, and Wilder demon allies. |
| 559 | Naga-Loka | Passive | - | - | - | While in the active party, increases damage when a Drake, Dragon, or Snake demon ally strikes a weakness. |
| 560 | Flame of 12,000 Angels | Passive | - | - | - | While in the active party, increases damage when a Fury, Divine, or Herald demon ally strikes a weakness. |
| 561 | Fire Star | Passive | - | - | - | While in the active party, ally Lucifer's affinity resistance becomes weak to Fire. |
| 562 | Ice Star | Passive | - | - | - | While in the active party, ally Lucifer's affinity resistance becomes weak to Ice. |
| 563 | Elemental Star | Passive | - | - | - | While in the active party, ally Lucifer's affinity resistance becomes weak to Fire/Ice/Electric/Force. |
| 564 | Paw-to-Paw Combat | Passive | - | - | - | Increases damage when another demon in the active party besides user has Paw-to-Paw Combat. |
| 565 | Auspicious Beast | Passive | - | - | - | Skill potentials improve among demons with Auspicious Beast based on how many of them are in the active party. |
| 566 | Four Oni | Passive | - | - | - | Charge effects and Critical hit damage increase based on how many demons with Four Oni are in the active party. |
| 567 | Four Heavenly Kings | Passive | - | - | - | Raises all user's stats by 2 ranks for 3 turns when a demon with Four Heavenly Kings is summoned from the stock. |
| 568 | Angelic Order | Passive | - | - | - | The Magatsuhi Gauge increases on user's action based on the number of demons with Angelic Order in the active party. |
| 569 | Best Friend | Passive | - | - | - | When an ally with Kept Waiting is in the active party, user's stat debuffs will lower stats by 2 ranks. |
| 570 | Kept Waiting | Passive | - | - | - | When an ally with Best Friend is in the active party, slight HP and MP recovery on user's action. |
| 571 | Okuninushi's Teachings | Passive | - | - | - | When user and a Kunitsu demon are in the active party, reduces MP costs for all allies' healing and support skills in battle. |
| 572 | Warrior Trainer | Passive | - | - | - | When an ally with Surrogate Guard Hound is in the active party, user's attacks with positive skill potential will not miss. |
| 573 | Moirae Measurer | Passive | - | - | - | When user, Clotho, and Atropos are in the active party, the time all allies' stat buffs and debuffs are in effect won't decrease. |
| 574 | Moirae Cutter | Passive | - | - | - | When user, Clotho, and Lachesis are in the active party, all allies' attacks that strike weaknesses have a chance to instakill. |
| 575 | Moirae Spinner | Passive | - | - | - | When user, Lachesis, and Atropos are in the active party, MP costs for all allies are reduced in battle. |
| 576 | Ironclad Defense | Passive | - | - | - | When user is in the active party, ally Lahmu cannot be targeted by attacks. |
| 577 | Alms of Uprising | Passive | - | - | - | When user is in the active party, incapacitated allies in the stock will be revived at the end of battle with 1 HP. |
| 578 | King of Conflagration | Passive | - | - | - | While in the active party, all allies' Fire attacks may become Critical hits. |
| 579 | Vina Raga | Passive | - | - | - | While in the active party, all allies' Ice attacks may become Critical hits. |
| 580 | Fair Weather Prayer | Passive | - | - | - | While in the active party, all allies' Electric attacks may become Critical hits. |
| 581 | Breath of Abundance | Passive | - | - | - | While in the active party, all allies' Force attacks may become Critical hits. |
| 582 | Scales of Dominion | Passive | - | - | - | While in the active party, all allies' Light attacks may become Critical hits. |
| 583 | Dark Star | Passive | - | - | - | While in the active party, all allies' Dark attacks may become Critical hits. |
| 584 | Glorious Invocation | Passive | - | - | - | While in the active party, all allies' Almighty attacks may become Critical hits. |
| 585 | Pernicious Venom | Passive | - | - | - | While in the active party, all allies' attacks, including Magic, may become Critical hits against foes that have ailments. |
| 586 | Divine Decree | Passive | - | - | - | While in the active party, all allies' attacks, including Magic, with positive skill potential may become Critical hits. |
| 587 | Deathly Affliction | Passive | - | - | - | While in the active party, raises all allies' Accuracy and Critical Rate against foes that have ailments. |
| 588 | Compounded Calamity | Passive | - | - | - | While in the active party, increases damage for all allies when striking weaknesses of foes that have ailments. |
| 589 | Burden of Talent | Passive | - | - | - | While in the active party, all allies that have ailments take increased damage, but chance of inflicting ailments increases. |
| 590 | Critical Melody | Passive | - | - | - | While in the active party, increases Critical damage of Physical attacks for all allies. |
| 591 | Fiery Melody | Passive | - | - | - | While in the active party, increases damage when striking a Fire weakness for all allies. |
| 592 | Frigid Melody | Passive | - | - | - | While in the active party, increases damage when striking an Ice weakness for all allies. |
| 593 | Thunderous Melody | Passive | - | - | - | While in the active party, increases damage when striking an Electric weakness for all allies. |
| 594 | Gusting Melody | Passive | - | - | - | While in the active party, increases damage when striking a Force weakness for all allies. |
| 595 | Blessed Melody | Passive | - | - | - | While in the active party, increases damage when striking a Light weakness for all allies. |
| 596 | Twilit Melody | Passive | - | - | - | While in the active party, increases damage when striking a Dark weakness for all allies. |
| 597 | Restorative Melody | Passive | - | - | - | While in the active party, reduces MP costs of healing skills for all allies in battle. |
| 598 | Divine Benevolence | Passive | - | - | - | While in the active party, reduces MP costs of support skills for all allies in battle. |
| 599 | Phys Enhancer | Passive | - | - | - | While in the active party, all allies with a lower Physical skill potential than user will have it raised to the same rank as user's. |
| 600 | Fire Enhancer | Passive | - | - | - | While in the active party, all allies with a lower Fire skill potential than user will have it raised to the same rank as user's. |
| 601 | Ice Enhancer | Passive | - | - | - | While in the active party, all allies with a lower Ice skill potential than user will have it raised to the same rank as user's. |
| 602 | Elec Enhancer | Passive | - | - | - | While in the active party, all allies with a lower Electric skill potential than user will have it raised to the same rank as user's. |
| 603 | Force Enhancer | Passive | - | - | - | While in the active party, all allies with a lower Force skill potential than user will have it raised to the same rank as user's. |
| 604 | Light Enhancer | Passive | - | - | - | While in the active party, all allies with a lower Light skill potential than user will have it raised to the same rank as user's. |
| 605 | Dark Enhancer | Passive | - | - | - | While in the active party, all allies with a lower Dark skill potential than user will have it raised to the same rank as user's. |
| 606 | Crime and Punishment | Passive | - | - | - | Adds flashing Press Turn Icons to next turn based on how many times user's weakness was struck/user took a Critical hit. |
| 607 | Tripura Samhara | Passive | - | - | - | While in the active party, reduces MP costs of skills for allies with an active Charge effect. |
| 608 | Megalomania | Passive | - | - | - | While in the active party, allies that attack with a Charge effect may retain the Charge effect. |
| 609 | Taboo | Passive | - | - | - | While in the active party, ailment efficacy and instakill chances will go up for all, and ailment recovery chances will go down. |
| 610 | Ward Off Evil | Passive | - | - | - | While in the active party, increases the chance of natural recovery from ailments for all allies. |
| 611 | Seven-Headed Beast | Passive | - | - | - | While in the active party, chance of slight MP recovery to all allies at the end of a turn where an ally was summoned. |
| 612 | Chanchala | Passive | - | - | - | While in the active party, if an ally's Attack is raised by 2 ranks, their attacks, including Magic, may become Critical hits. |
| 613 | Bountiful Earth | Passive | - | - | - | While in the active party, if an ally's Defense is raised by 2 ranks, attacks that don't strike their weakness will be weakened. |
| 614 | Divined Fortune | Passive | - | - | - | While in the active party, if an ally's Accuracy/Evasion is raised by 2 ranks, their Critical Rate will be increased. |
| 615 | One-Foot Hop | Passive | - | - | - | While in the active party, reduces damage against and raises Evasion for allies who draw enemy hostility. |
| 616 | Spirited Synergy | Passive | - | - | - | While in the active party, allies who draw enemy hostility may survive a fatal blow with 1 HP. |
| 617 | Affable Hospitality | Passive | - | - | - | While in the active party, allies summoned in battle will gain the same support effects as user. |
| 618 | Saint's Prayer | Passive | - | - | - | While in the active party, allies in battle will recover from ailments when returning to the stock. |
| 619 | Ailed Resurgence | Passive | - | - | - | While in the active party, increases damage for allies that have ailments. |
| 620 | Willpower | Passive | - | - | - | While in the active party, allies afflicted with Charm will be more likely to perform the correct action. |
| 621 | Frontline Adaptability | Passive | - | - | - | While in the active party, allies afflicted with Confusion will be more likely to perform the correct action. |
| 622 | Summer Dream | Passive | - | - | - | While in the active party, when the Nahobino's HP reaches 0, an ally in the stock may be sacrificed to restore his full HP. |
| 623 | Sacrificial Proxy | Passive | - | - | - | While in the active party, when your HP reaches 0, an ally in the stock may be sacrificed to restore your full HP. |
| 624 | Price of Prosperity | Passive | - | - | - | While in the active party, slight HP recovery to all allies when an ally becomes incapacitated. |
| 625 | Righteous Cross | Passive | - | - | - | While in the active party, lowers all foes' stats to the minimum for 3 turns when an ally becomes incapacitated. (Once per battle) |
| 626 | Divine Dismantlement | Passive | - | - | - | While in the active party, all allies will gain the same buffs as any ally that becomes incapacitated. |
| 627 | Pine Tree's Rebirth | Passive | - | - | - | While in the active party, slight HP recovery to all allies when user becomes incapacitated. |
| 628 | Heart of Devotion | Passive | - | - | - | While in the active party, slight MP recovery to all allies when user becomes incapacitated. |
| 629 | Figment of Darkness | Passive | - | - | - | While in the active party, raises all allies' stats to the max for 3 turns when user becomes incapacitated. (Once per battle) |
| 630 | Trickery | Passive | - | - | - | While in the active party, increases the likelihood of all allies' innate skills triggering. |
| 631 | Shining Dragon Scales | Passive | - | - | - | While in the active party, allies with Omagatoki effects will have multi-hit attacks' damage increased. |
| 632 | Pandemonic Feast | Passive | - | - | - | While in the active party, allies with Omagatoki effects will have multi-hit attacks' Accuracy and max possible hits increased. |
| 633 | Servant of God | Passive | - | - | - | While in the active party, slight MP recovery when allies with Omagatoki effects take action. |
| 634 | Fickle Personality | Passive | - | - | - | While an Omagatoki effect is active, user's attacks with positive skill potential that strike a weakness will be Critical hits. |
| 635 | Fear of Death | Passive | - | - | - | While an Omagatoki effect is active, user's attacks with positive skill potential will deal increased damage and may instakill. |
| 636 | Magic Harp | Passive | - | - | - | While an Omagatoki effect is active, user's attacks with positive skill potential may inflict Sleep or instakill. |
| 637 | Virus Carrier | Passive | - | - | - | While an Omagatoki effect is active, if user inflicts an ailment on their action, it will not consume a Press Turn Icon. |
| 638 | Wisdom Unleashed | Passive | - | - | - | Slight MP recovery to all allies when user uses a Magatsuhi Skill. |
| 639 | Elephantine Ricochet | Passive | - | - | - | Increases damage dealt when Repelling an attack based on the number of weaknesses user has. |
| 640 | Hand You're Dealt | Passive | - | - | - | Increases user's Critical Rate based on the number of weaknesses user and allies in the active party have. |
| 641 | Vengeful Might | Passive | - | - | - | Increases user's Critical hit damage based on the number of weaknesses user and allies in the active party have. |
| 642 | Synergistic Replication | Passive | - | - | - | Increases damage based on the number of clones in the active party. |
| 643 | Herkeios | Passive | - | - | - | Raises user's Electric attacks' Accuracy and Critical Rate based on the number of able allies in the stock. |
| 644 | Avenger | Passive | - | - | - | Increases damage based on the number of incapacitated allies in the stock. |
| 645 | True Aim | Passive | - | - | - | Greatly raises attack Accuracy. |
| 646 | Phys Gestalt | Passive | - | - | - | Increases the damage of user's Physical attacks based on the Physical skill potentials of allies in the active party. |
| 647 | Fire Gestalt | Passive | - | - | - | Increases the damage of user's Fire attacks based on the Fire skill potentials of allies in the active party. |
| 648 | Ice Gestalt | Passive | - | - | - | Increases the damage of user's Ice attacks based on the Ice skill potentials of allies in the active party. |
| 649 | Elec Gestalt | Passive | - | - | - | Increases the damage of user's Electric attacks based on the Electric skill potentials of allies in the active party. |
| 650 | Force Gestalt | Passive | - | - | - | Increases the damage of user's Force attacks based on the Force skill potentials of allies in the active party. |
| 651 | Light Gestalt | Passive | - | - | - | Increases the damage of user's Light attacks based on the Light skill potentials of allies in the active party. |
| 652 | Dark Gestalt | Passive | - | - | - | Increases the damage of user's Dark attacks based on the Dark skill potentials of allies in the active party. |
| 653 | Yumi Nagashi | Passive | - | - | - | When user's action consumes more than 1 Press Turn Icon, adds 1 Press Turn Icon to the next turn. |
| 654 | Helmsman | Passive | - | - | - | Greatly raises Accuracy for the ally that acts after user, and lowers the chance of missing if they are afflicted with Mirage. |
| 655 | Faithful Companion | Passive | - | - | - | Increases damage for the ally that acts after user when striking a weakness. |
| 656 | Focused Assault | Passive | - | - | - | Raises Accuracy and Critical Rate when attacking the same single target as the ally that acted before user. |
| 657 | Ruler of Chaos | Passive | - | - | - | Foes' innate skills will not trigger when user attacks, and counterattacks triggered by innate skills will not trigger afterwards. |
| 658 | Scarlet Blade | Passive | - | - | - | Increases Critical Rate and damage of Critical hits based on the number of active effects on user. |
| 659 | Crippling Blow | Passive | - | - | - | Chance of instakill when striking a weakness or landing a Critical hit. |
| 660 | King's Ascendancy | Passive | - | - | - | Returns the target back to the stock after landing a Critical hit. |
| 661 | Beginner's Luck | Passive | - | - | - | Increases damage when attacking a target that has an ailment. |
| 662 | Unending Nightmare | Passive | - | - | - | When user attacks a target that is afflicted with Sleep, Sleep will not be removed. |
| 663 | Nation Builder | Passive | - | - | - | When casting a stat buff on an ally, ailments may be cured. |
| 664 | Nation Founder | Passive | - | - | - | When using a healing skill on an ally, the target may have a random stat raised by 1 rank for 3 turns. |
| 665 | Healing Hand | Passive | - | - | - | When restoring an ally's HP, ailments may be cured. |
| 666 | Pinpoint Vitals | Passive | - | - | - | Raises Accuracy and Critical Rate of user's Physical attacks. |
| 667 | Capricious Goddess | Passive | - | - | - | Greatly increases damage if user and allies have already taken a combined 8 actions during the turn. |
| 668 | Sankosho | Passive | - | - | - | Increases the damage of user's Physical attacks based on the number of hits dealt by allies during the turn. |
| 669 | Incendiary Stoning | Passive | - | - | - | Increases the damage of user's Fire attacks based on the number of hits dealt by allies during the turn. |
| 670 | Roaring Mist | Passive | - | - | - | Increases the damage of user's Ice attacks based on the number of hits dealt by allies during the turn. |
| 671 | Carpet Bolting | Passive | - | - | - | Increases the damage of user's Electric attacks based on the number of hits dealt by allies during the turn. |
| 672 | Catastrophic Gales | Passive | - | - | - | Increases the damage of user's Force attacks based on the number of hits dealt by allies during the turn. |
| 673 | Lighted Wheel | Passive | - | - | - | Increases the damage of user's Light attacks based on the number of hits dealt by allies during the turn. |
| 674 | Boon of Sloth | Passive | - | - | - | Increases the damage of user's Dark attacks based on the number of hits dealt by allies during the turn. |
| 675 | Ceaseless Crucifixion | Passive | - | - | - | Increases the damage of user's Almighty attacks based on the number of hits dealt by allies during the turn. |
| 676 | Grace Unto Service | Passive | - | - | - | When user receives a stat buff from an ally, slight MP recovery to that ally. |
| 677 | Blessings Abound | Passive | - | - | - | When user receives a stat debuff, slight HP recovery and cures ailments for all allies. (Once per turn) |
| 678 | Give Me Your Soul! | Passive | - | - | - | When user receives a stat debuff, slight MP recovery to all allies. (Once per turn) |
| 679 | Hammer of Judgment | Passive | - | - | - | When user receives a stat debuff, adds 1 Press Turn Icon at the start of user's next turn. |
| 680 | Universe Ring | Passive | - | - | - | When user Resists or Nulls an attack, chance to counter with a medium Physical attack with a chance of instakill. |
| 681 | Burning Aspiration | Passive | - | - | - | When user Resists or Nulls an attack, chance to counter with a medium Fire attack with a chance of instakill. |
| 682 | Wrath of Oyamatsumi | Passive | - | - | - | When user Resists or Nulls an attack, chance to counter with a medium Ice attack with a chance of instakill. |
| 683 | Guardian Beast | Passive | - | - | - | When user Resists or Nulls an attack, chance to counter with a medium Electric attack with a chance of instakill. |
| 684 | Tempest | Passive | - | - | - | When user Resists or Nulls an attack, chance to counter with a medium Force attack with a chance of instakill. |
| 685 | Righteous Sentence | Passive | - | - | - | When user Resists or Nulls an attack, chance to counter with a medium Light attack with a chance of instakill. |
| 686 | Death's Door | Passive | - | - | - | When user Resists or Nulls an attack, chance to counter with a medium Dark attack with a chance of instakill. |
| 687 | Firmament Restoration | Passive | - | - | - | When user Resists or Nulls an attack 2 times or more, adds 1 Press Turn Icon at the start of user's next turn. |
| 688 | Honey Trap | Passive | - | - | - | When user guards an attack, chance to counter with a severe Physical attack. |
| 689 | Vinyl Bomb | Passive | - | - | - | When user takes damage from an attack with a Pierce effect, deal equivalent Almighty damage to the attacker. |
| 690 | Adversary | Passive | - | - | - | When targeted by a skill that inflicts an ailment, counter with a severe Almighty attack. |
| 691 | Impenetrable Purity | Passive | - | - | - | When user guards or has Defense raised by 2 ranks, Pierce effects will be nullified. |
| 692 | Tablet of Destinies | Passive | - | - | - | Chance to nullify Physical attacks, but removes the ability to evade attacks that strike weaknesses. |
| 693 | Lightning Speed | Passive | - | - | - | Increases Critical Rate when Accuracy/Evasion is raised. |
| 694 | Speed Star | Passive | - | - | - | Attacks, including Magic, may become Critical hits against foes with lower Agility than user. |
| 695 | God's Aid | Passive | - | - | - | At the start of user's turn, slight HP recovery if either Depraved Arm or Depraved Wing are present. |
| 696 | Unwavering Faith | Passive | - | - | - | At the start of user's turn, removes stat debuffs from ally Abdiel. |
| 697 | Bit Conversion | Passive | - | - | - | At the start of user's turn, raises all stats by a number of ranks based on the number of active Thunder Bits for 3 turns. |
| 698 | Cleansing Jolt | Passive | - | - | - | At the start of user's turn, cures ally Nuwa's ailments. |
| 699 | Star Fragment | Passive | - | - | - | If user does not receive damage on a turn, adds 1 Press Turn Icon at the start of the next turn. |
| 700 | Mitama Soul | Passive | - | - | - | Randomizes weakness at the start of battle. |
| 701 | Qadištu Mandate | Passive | - | - | - | While in the active party, reduces damage taken for Qadištu demon allies. |
| 702 | Qadištu Artifice | Passive | - | - | - | While in the active party, attacks, including Magic, may become Critical hits for Qadištu demon allies. |
| 703 | Qadištu Deception | Passive | - | - | - | While in the active party, raises Accuracy/Evasion for Qadištu demon allies. |
| 704 | Qadištu Savagery | Passive | - | - | - | While in the active party, increases Critical Rate for Qadištu demon allies. |
| 705 | Mother Goddess's Love | Passive | - | - | - | Increases healing skill effects based on how low user's HP is. |
| 706 | Musmahhu | Passive | - | - | - | When user's HP reaches 0, drains HP from Tiamat and revives with full HP. |
| 707 | World Ingurgitation | Passive | - | - | - | At the start of user's turn, weaknesses struck on the previous turn will have their affinity resistances changed to Drain. |
| 708 | Oath of Plenteousness | Passive | - | - | - | When all stats are raised, greatly increases the amount of HP or MP restored by user's healing skills. |
| 709 | Qadištu Cohort | Passive | - | - | - | While in the active party, grants a Pierce effect against foes that have ailments for user and Qadištu demon allies. |
| 710 | Dawn of Demise | Passive | - | - | - | While in the active party, increases Critical Rate and grants a Pierce effect to the standard attack for all allies. |
| 711 | Magatsuhi Thriftiness | Passive | - | - | - | While in the active party, very slightly decreases the amount of Magatsuhi consumed when an ally uses a Magatsuhi Skill. |
| 712 | Might of Dawn | Passive | - | - | - | When user receives an attack with a Pierce effect, counter with a heavy Light attack with a Pierce effect. May inflict Mirage. |

## Enemy skills 801-950 (`skills_801`)

| ID | Name | Element | Type | MP | Target | Description |
| --- | --- | --- | --- | --- | --- | --- |
| 801 | Feline Fury | Physical | Extra attack | 0 | all foes | Severe level-based Physical attack with Pierce effect to all foes. Lowers Attack and Defense to the minimum for 3 turns. |
| 802 | Immolating Breath | Fire | Extra attack | 0 | all foes | Severe level-based Fire attack with Pierce effect to all foes. Lowers Attack and Defense to the minimum for 3 turns. |
| 803 | Frost Storm | Ice | Extra attack | 0 | all foes | Severe level-based Ice attack with Pierce effect to all foes. Lowers Attack and Defense to the minimum for 3 turns. |
| 804 | Calamitous Thunder | Electric | Extra attack | 0 | all foes | Severe level-based Electric attack with Pierce effect to all foes. Lowers Attack and Defense to the minimum for 3 turns. |
| 805 | Raging Whirlwind | Force | Extra attack | 0 | all foes | Severe level-based Force attack with Pierce effect to all foes. Lowers Attack and Defense to the minimum for 3 turns. |
| 806 | Holy Wrath | Light | Extra attack | 0 | all foes | Severe level-based Light attack with Pierce effect to all foes. Lowers Attack and Defense to the minimum for 3 turns. |
| 807 | Diabolical Deluge | Dark | Extra attack | 0 | all foes | Severe level-based Dark attack with Pierce effect to all foes. Lowers Attack and Defense to the minimum for 3 turns. |
| 808 | Harvest Festival | Healing | Recovery | 0 | all allies | Greatly recovers all allies above MAX HP. |
| 809 | Omagatoki: Exploit | Support | Support | 0 | all allies | Increases damage when striking a target's weakness for all allies for 1 turn. |
| 810 | Oni Formation | Support | Support | 0 | all allies | Greatly increases the damage of the next Strength-based attack and raises Attack to the max for 3 turns for all allies. |
| 811 | Four Heavenly Edicts | Support | Support | 0 | all allies | Greatly increases the damage of the next Magic-based attack and raises Attack to the max for 3 turns for all allies. |
| 812 | Fairies' Game | Healing | Recovery | 0 | 1 ally | Recovers 1 ally above MAX HP. Raises all stats to the max and draws enemy hostility for 3 turns. |
| 813 | Bouncy Body | Support | Support | 0 | all allies | Reflects a Physical attack once for all allies for 1 turn. |
| 814 | Guardian Angels | Support | Support | 0 | all allies | Reflects a Magic attack once for all allies for 1 turn. |
| 815 | Omagatoki: Bounty | Support | Support | 0 | all allies | Guarantees defeated enemies will drop items for 1 turn. |
| 816 | Dana's Wisdom | Special | Support | 0 | all allies | Restores Press Turn Icons to the state they were in at the start of the turn. |
| 817 | Waves of Order | Healing | Recovery | 0 | all allies | Moderate HP recovery to all allies. Removes ailments and debuffs and adds 1 Press Turn Icon to next turn. |
| 818 | Rains of Order | Healing | Recovery | 0 | 1 ally | Large MP recovery to 1 ally. Adds 1 Press Turn Icon to next turn. |
| 819 | Wellspring of Order | Healing | Recovery | 0 | self | Large recovery to self above MAX HP. Adds 1 Press Turn Icon to next turn. |
| 820 | Tides of Chaos | Almighty | Extra attack | 0 | random foes | 3~6 heavy level-based Almighty attacks to random foes. Removes 1 Press Turn Icon from foe's next turn. |
| 821 | Torrent of Chaos | Almighty | Extra attack | 0 | 1 foe | Severe level-based Almighty attack to 1 foe with a chance of instakill. Removes 1 Press Turn Icon from foe's next turn. |
| 822 | Fountain of Chaos | Almighty | Extra attack | 0 | all foes | Severe level-based Almighty attack to all foes and removes buffs. Removes 1 Press Turn Icon from foe's next turn. |
| 823 | Omagatoki: Momentum | Support | Support | 0 | all allies | Adds 1 Press Turn Icon for every defeated foe for all allies for 1 turn. |
| 824 | Omagatoki: Conserve | Support | Support | 0 | all allies | Press Turn Icon consumption is reduced by half for all allies for 1 turn. |
| 825 | Omagatoki: Strategize | Support | Support | 0 | all allies | Changing party members or passing a turn will not consume a Press Turn Icon for all allies for 1 turn. |
| 826 | Qadištu Entropy | Almighty | Extra attack | 0 | all foes | 2 heavy level-based Almighty attacks to all foes. High chance of inflicting Charm. Large HP recovery to all allies. |
| 830 | Gaea Rage | Physical | Physical attack | 250 | all foes | (Unique) Severe Physical attack to all foes. Ignores affinity resistance and Pierces through. |
| 831 | Glacial Dragon Spiral | Ice | Magic attack | 15 | 1 foe | (Unique) Weak Ice attack to 1 foe. Ignores affinity resistance and Pierces through. |
| 832 | Mirage Assailment | Force | Magic attack | 50 | all foes | (Unique) Heavy Force attack to all foes. Chance of inflicting Mirage. |
| 833 | Entangling Tendrils | Ailment | Ailment attack | 25 | all foes | (Unique) Chance of inflicting Seal to all foes. Lowers Attack by 1 rank for 3 turns. |
| 836 | Jack Agilao | Fire | Magic attack | 20 | 1 foe | (Unique) Medium Fire attack to 1 foe. Lowers Attack by 1 rank for 3 turns. |
| 837 | Gale Charge | Force | Physical attack | 25 | random foes | (Unique) 1 medium Strength-based Force attack to a random foe. Always lands Critical hits. |
| 838 | Haze Invocation | Special | Call | 66 | self | Summons heat haze born from Marici. |
| 839 | Maiden's Morsel | Almighty | Magic attack | 8 | 1 foe | (Unique) Medium Almighty HP/MP drain attack to 1 foe. Greater effect if target is afflicted with Charm. |
| 840 | Might of Dawn | Light | Magic attack | 0 | 1 foe |  |
| 841 | Gae Bolg | Force | Physical attack | 60 | 1 foe | (Unique) Medium Strength-based Force attack with Pierce effect to 1 foe. Always lands Critical hits. |
| 842 | Shield of God | Support | Support | 0 | all allies | Greatly decreases damage to all allies until the next turn. |
| 843 | Impaler's Glory | Support | Support | 0 | self | Greatly increases the damage of the next attack of self and adds Pierce effect. |
| 844 | Hell Gaze | Dark | Magic attack | 55 | 1 foe | (Unique) Medium Dark attack with Pierce effect to 1 foe. High chance of instakill when striking weakness. |
| 845 | Formless Arrows | Physical | Physical attack | 30 | 1 foe | (Unique) 5 weak Physical attacks to 1 foe. Greater effect if target is afflicted with Mirage. |
| 848 | Freikugel | Almighty | Physical attack | 80 | 1 foe | Severe Strength-based Almighty attack to 1 foe. High chance of landing Critical hits. |
| 849 | Recalcitrant Execution | Almighty | Physical attack | 150 | all foes | (Unique) Severe Strength-based Almighty attack to all foes. Greater effect if Critical. |
| 850 | Diarama | Healing | Recovery | 15 | 1 ally | Moderate HP recovery to 1 ally. |
| 851 | Dance of Mara | Ailment | Ailment attack | 35 | all foes | (Unique) Chance of inflicting Charm to all foes. Very high chance of instakill when target is afflicted with Charm. |
| 852 | Mediarama | Healing | Recovery | 60 | all allies | Moderate HP recovery to all allies. |
| 853 | Deicidal Poison | Ailment | Ailment attack | 50 | all foes | (Unique) High chance of inflicting Poison to all foes. Lowers Accuracy/Evasion by 2 ranks for 3 turns. |
| 854 | Shadow Summoning | Special | Call | 66 | self | Summons a shadow of one of Samael's partners. |
| 855 | Sakuya Sakura | Healing | Recovery | 180 | all allies | (Unique) Slight HP and MP recovery to all allies and raises all stats by 1 rank for 3 turns. |
| 856 | Sakuya Sakura | Healing | Recovery | 180 | all allies | (Unique) Slight HP and MP recovery to all allies and raises all stats by 1 rank for 3 turns. |
| 857 | Blossoming Sakura | Healing | Recovery | 0 | all allies | Moderate HP and MP recovery to all allies and raises all stats to the max for 3 turns. |
| 858 | Heliopolis Dawn | Fire | Magic attack | 140 | all foes | (Unique) Severe Fire attack with Pierce effect to all foes. Lowers Attack by 1 rank for 3 turns. |
| 861 | Abyssal Beckoning | Almighty | Magic attack | 10 | 1 foe | Weak Almighty HP/MP drain attack to 1 foe. Chance of inflicting Sleep. |
| 862 | Inception of Chaos | Almighty | Magic attack | 0 | all foes | Severe Almighty attack to all foes. Reverts user's affinity resistances to normal. |
| 863 | Seething Mansemat | Physical | Physical attack | 100 | all foes | Weak Physical attack to all foes. Always lands Critical hits, and greater effect when Critical. |
| 864 | Untainted Wind | Force | Magic attack | 240 | all foes | Heavy Force attack to all foes. Chance of inflicting Charm. Lowers all stats by 2 ranks for 3 turns. |
| 865 | Boundless Sea | Ice | Magic attack | 150 | all foes | Severe Ice attack to all foes. Ignores affinity resistance and Pierces through. Removes stat buffs. |
| 866 | Annihilation Ray | Physical | Physical attack | 0 | all foes | Severe Physical attack to all foes. |
| 867 | Annihilation Ray | Physical | Special attack | 0 | self |  |
| 868 | King of Tales | Support | Support | 20 | 1 ally | (Unique) Draws enemy hostility to 1 ally, but raises Attack to the max for 3 turns. |
| 869 | What Comes After Four | Dark | Magic attack | 20 | 1 foe | (Unique) Weak Dark attack to 1 foe. Chance of instakill. |
| 870 | Good Cheer | Healing | Recovery | 20 | all allies | (Unique) Removes status ailments and debuffs for all allies. |
| 871 | Lost Hit | Physical | Physical attack | 65 | 1 foe | (Unique) Severe Physical attack to 1 foe. Chance of instakill. |
| 872 | Jack Tempest | Ice | Physical attack | 70 | random foes | (Unique) 10 Weak Strength-based Ice attacks to random foes. Greater effect if Critical. |
| 873 | Judgment Light | Light | Magic attack | 60 | random foes | (Unique) 2~5 medium Light attacks to random foes. Ignores affinity resistance and Pierces through. |
| 874 | Recalcitrant Execution | Almighty | Physical attack | 150 | all foes | (Unique) Severe Strength-based Almighty attack to all foes. Greater effect if Critical. |
| 875 | Root of Evil | Almighty | Magic attack | 200 | all foes | (Unique) Severe Almighty attack to all foes. Removes target's Charge and barrier effects. |
| 879 | Mother Earth | Support | Support | 40 | all allies | (Unique) Nullifies 1 Physical attack for all allies for 1 turn and removes stat debuffs. |
| 880 | Queen's Decree | Almighty | Magic attack | 60 | random foes | (Unique) 12 minimal Almighty attacks to random foes. |
| 881 | Capitulate to Pleasure | Ailment | Ailment attack | 30 | all foes | (Unique) High chance of inflicting Charm to all foes. Removes stat buffs. |
| 882 | Voracious Salvation | Physical | Physical attack | 35 | 1 foe | (Unique) Heavy Physical HP drain attack to 1 foe. Greater effect if the target has an ailment. |
| 883 | Ice Shard | Ice | Magic attack | 0 | all foes | Weak Ice attack to all foes. |
| 884 | Light Shard | Light | Magic attack | 0 | all foes | Weak Light attack to all foes. Chance of instakill when striking weakness. |
| 885 | Sleep Gem | Ailment | Ailment attack | 0 | all foes | Chance of inflicting Sleep to all foes. |
| 886 | Revival Bead | Healing | Recovery | 0 | self | Revive one ally with half HP. |
| 887 | Sun's Radiance | Healing | Recovery | 12 | 1 ally | (Unique) Moderate HP recovery and cures ailments for 1 ally. |
| 888 | Diamrita | Healing | Recovery | 30 | 1 ally | Moderate HP recovery and cures ailments for 1 ally. |
| 889 | Qadištu Entropy | Almighty | Extra attack | 0 | all foes | 2 heavy level-based Almighty attacks to all foes. High chance of inflicting Charm. Large HP recovery to all allies. |
| 891 | Honey Trap | Physical | Physical attack | 0 | 1 foe |  |
| 892 | Vinyl Bomb | Almighty | Magic attack | 0 | 1 foe |  |
| 893 | Adversary | Almighty | Magic attack | 0 | 1 foe |  |
| 894 | Golden Ring | Physical | Physical attack | 0 | 1 foe |  |
| 895 | Burning Aspiration | Fire | Magic attack | 0 | 1 foe |  |
| 896 | Wrath of Oyamatsumi | Ice | Magic attack | 0 | 1 foe |  |
| 897 | Guardian Beast | Electric | Magic attack | 0 | 1 foe |  |
| 898 | Tempest | Force | Magic attack | 0 | 1 foe |  |
| 899 | Righteous Sentence | Light | Magic attack | 0 | 1 foe |  |
| 900 | Death's Door | Dark | Magic attack | 0 | 1 foe |  |
| 901 | Primordial Parturition | Special | Call | 66 | self | Revive and summon 1 ally with half HP. |
| 902 | Bufu | Ice | Magic attack | 10 | 1 foe | Weak Ice attack to 1 foe. |
| 903 | Rakunda | Support | Support | 8 | 1 foe | Lowers Defense of 1 foe by 1 rank for 3 turns. |
| 904 | Gram Slice | Physical | Physical attack | 10 | 1 foe | Weak Physical attack to 1 foe. High chance of landing Critical hits. |
| 905 | Charge | Support | Support | 10 | self | Greatly increases the damage of the next Strength-based attack for self. |
| 906 | Bufula | Ice | Magic attack | 20 | 1 foe | Medium Ice attack to 1 foe. |
| 907 | Qadištu Entropy | Almighty | Special attack | 0 | self |  |
| 908 | Carnage Fang | Physical | Physical attack | 20 | 1 foe | (Unique) Heavy Physical attack to 1 foe. Greater effect if Critical. |
| 909 | Sun's Radiance | Healing | Recovery | 12 | 1 ally | (Unique) Moderate HP recovery and cures ailments for 1 ally. |
| 910 | Witness Me | Support | Support | 5 | self | (Unique) Draws enemy hostility, but raises user's Accuracy/Evasion by 2 ranks for 3 turns. |
| 911 | Hama | Light | Magic attack | 15 | 1 foe | Weak Light attack to 1 foe. Chance of instakill when striking weakness. |
| 912 | Mahamaon | Light | Magic attack | 40 | all foes | Heavy Light attack to all foes. Chance of instakill when striking weakness. |
| 913 | Mirage Shot | Fire | Magic attack | 15 | 1 foe | (Unique) Medium Fire attack to 1 foe. Chance of inflicting Mirage. |
| 914 | Zanma | Force | Magic attack | 20 | 1 foe | Medium Force attack to 1 foe. |
| 915 | Trafuri | Special | Special attack | 6 | all allies | Guarantees escape from escapable battles. |
| 916 | Cautious Cheer | Support | Support | 50 | all allies | (Unique) Raises Defense/Accuracy/Evasion of all allies by 1 rank for 3 turns. |
| 917 | Toxic Cloud | Ailment | Ailment attack | 25 | all foes | Chance of inflicting Poison to all foes. |
| 918 | Paraselene Blur | Light | Physical attack | 45 | 1 foe | (Nahobino) 4 medium Strength-based Light attacks to 1 foe. (Only usable after evading an attack the previous turn) |
| 919 | Megido Ark | Almighty | Magic attack | 60 | 1 foe | (Unique) Medium to severe Almighty attack to 1 foe. Damage increases based on the number of foes. |
| 920 | Elusive Eclipse | Physical | Physical attack | 0 | 1 foe |  |
| 921 | Evergreen Dance | Support | Support | 25 | self | (Nahobino) Greatly fills the Magatsuhi Gauge. (Once per turn) |
| 922 | Inflaming Divinity | Support | Support | 50 | 1 ally | (Nahobino) Raises all stats of 1 ally by 2 ranks for 3 turns. |
| 923 | Heavenly Ikuyumi | Almighty | Magic attack | 65 | 1 foe | (Nahobino) Medium to severe Almighty attack to 1 foe. Damage increases based on the number of debuffs on the target. |
| 924 | Moonlight Frost | Ice | Magic attack | 100 | all foes | (Nahobino) Severe Ice attack to all foes. Ignores affinity resistance and Pierces through. |
| 925 | Lunar Hurricane | Force | Physical attack | 40 | 1 foe | (Nahobino) Multiple weak Strength-based Force attacks to 1 foe. Number of hits depends on user's and target's Agility. |
| 926 | Luminescent Mirage | Support | Support | 100 | self | (Nahobino) Guarantees evasion from 1 attack for self for 1 turn. |
| 927 | Lunation Flux | Healing | Recovery | 10 | self | (Nahobino) Slight MP recovery to self. Does not consume a Press Turn Icon. |
| 928 | Omnipotent Succession | Support | Support | 0 | self | Causes the next attack of self to be performed 4 times consecutively. |
| 929 | Riberama | Support | Special attack | 35 | all allies | Prevents enemies from fleeing in the field and increases chance of consecutive encounters until the next new moon. |
| 930 | Megido Ark | Almighty | Magic attack | 36 | 1 foe | (Unique) Medium to severe Almighty attack to 1 foe. Damage increases based on the number of foes. |
| 931 | Magatsuhi Plunder | Special | Magic attack | 35 | 1 ally | Drain HP from 1 ally. User's affinity resistances, skills, and Magatsuhi Skills will change depending on the drained ally. |
| 933 | Magatsuhi Harvest | Special | Special attack | 0 | all allies |  |
| 934 | Big Bang | Almighty | Extra attack | 0 | all foes | Severe level-based Almighty attack to all foes. |
| 935 | Freikugel EX | Almighty | Extra attack | 0 | 1 foe | Severe level-based Almighty attack to 1 foe. |
| 936 | Soul Drain | Almighty | Extra attack | 0 | 1 foe | Heavy level-based Almighty HP/MP drain attack to 1 foe. |
| 937 | Twilight Wave | Physical | Physical attack | 0 | all foes | Heavy Physical attack to all foes. Chance of inflicting Sleep. |
| 938 | Eternal Prayer | Healing | Recovery | 0 | all allies | Fully restores HP and cures ailments for all allies. |
| 939 | Waters of Youth | Healing | Recovery | 0 | self | Fully restores HP and MP for self. |
| 940 | Accursed Poison | Ailment | Ailment attack | 0 | all foes | High chance of inflicting an ailment to all foes and lowers all stats by 1 rank for 3 turns. |
| 941 | Rasetsu Feast | Support | Support | 0 | all foes | Lowers all stats of all foes to the minimum for 3 turns. |
| 942 | Fairy Banquet | Support | Support | 0 | all allies | Raises all stats of all allies to the max for 3 turns. |
| 943 | Shield of God | Support | Support | 0 | all allies | Greatly decreases damage to all allies until the next turn. |
| 944 | Impaler's Glory | Support | Support | 0 | self | Greatly increases the damage of the next attack of self and adds Pierce effect. |
| 945 | Dekajaon | Support | Support | 0 | all foes | Removes all stat buff effects on all foes, and returns ailment resistances to their original states. |
| 946 | Call Allies | Special | Call | 66 | self |  |
| 950 | Magatsuhi Harvest | Special | Special attack | 0 | all allies |  |

## Unused IDs

The name label says `NOT USED` for these 185 IDs. They do have a record, but no name or help text, so a new skill should not take one without writing those too.

2, 4, 6, 15, 17, 19, 21, 30, 32, 34, 36, 45, 47, 49, 51, 141, 241, 290, 323-324, 344, 346, 351, 375-377, 387, 391, 393, 396, 400, 433, 445-446, 448-449, 453-463, 466-467, 473, 476, 482-488, 507-509, 512-530, 713-800, 827-829, 834-835, 846-847, 859-860, 876-878, 890, 932, 947-949
